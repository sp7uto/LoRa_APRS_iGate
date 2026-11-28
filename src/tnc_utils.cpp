/* Copyright (C) 2026 Ricardo Guzman - CA2RXU
 *
 * This file is part of LoRa APRS iGate.
 *
 * LoRa APRS iGate is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * LoRa APRS iGate is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with LoRa APRS iGate. If not, see <https://www.gnu.org/licenses/>.
 */

#include <WiFi.h>
#include "ESPmDNS.h"
#include "network_manager.h"
#include "configuration.h"
#include "station_utils.h"
#include "kiss_protocol.h"
#include "aprs_is_utils.h"
#include "kiss_utils.h"
#include "tnc_utils.h"
#include "utils.h"
#include "tnc_access_policy.h"
#include "tnc_stats.h"
#include <ArduinoJson.h>


extern Configuration    Config;
extern NetworkManager   *networkManager;
extern WiFiClient       aprsIsClient;
extern bool             passcodeValid;

#define MAX_CLIENTS 4
#define INPUT_BUFFER_SIZE (2 + MAX_CLIENTS)

#define TNC_PORT 8001

WiFiClient* clients[MAX_CLIENTS];

WiFiServer tncServer(TNC_PORT);

String inputServerBuffer[INPUT_BUFFER_SIZE];
String inputSerialBuffer = "";
static tnc_access::Policy tcpAccessPolicy;
static tnc_stats::Stats stats, snapshot;
static portMUX_TYPE snapshotMux = portMUX_INITIALIZER_UNLOCKED;
static bool serverRunning = false, mdnsOwned = false, networkObserved = false;
static uint32_t lastGeneration = 0, lastNetworkCheck = 0, lastSnapshot = 0, lastStartAttempt = 0;
static String lastNetworkKey;

static void publishSnapshot() {
    stats.listening=serverRunning; stats.uptime=millis()/1000;
    portENTER_CRITICAL(&snapshotMux); snapshot=stats; portEXIT_CRITICAL(&snapshotMux);
}
static void closeClient(int i) {
    if(clients[i]) { clients[i]->stop(); delete clients[i]; clients[i]=nullptr; }
    inputServerBuffer[2+i]=""; stats.disconnect(i,millis());
}
static void stopServer() {
    for(int i=0;i<MAX_CLIENTS;++i) closeClient(i);
    if(serverRunning) tncServer.stop();
    if(mdnsOwned) { MDNS.end(); mdnsOwned=false; }
    serverRunning=false;
}
static String ipText(uint32_t ip) {
    return IPAddress(uint8_t(ip>>24),uint8_t(ip>>16),uint8_t(ip>>8),uint8_t(ip)).toString();
}
static void maintainServer(bool force=false) {
    uint32_t now=millis();
    if(!force && now-lastNetworkCheck<500) return;
    lastNetworkCheck=now;
    String key;
    if(networkManager->isWiFiConnected()) key="STA:"+networkManager->getWiFiSSID()+":"+networkManager->getWiFiIP().toString();
    if(networkManager->isWifiAPActive() && networkManager->getWiFiAPIP()!=IPAddress(0,0,0,0)) key+="|AP:"+networkManager->getWiFiAPIP().toString();
    if(networkManager->isEthernetConnected()) key+="|ETH:"+networkManager->getEthernetIP().toString();
    uint32_t generation=networkManager->linkGeneration();
    bool changed=!networkObserved||key!=lastNetworkKey||generation!=lastGeneration;
    if(changed) {
        if(networkObserved && serverRunning) {++stats.restarts;stats.event(tnc_stats::LinkReset,0,now);}
        stopServer(); networkObserved=true;lastNetworkKey=key;lastGeneration=generation;
    }
    if(!Config.tnc.enableServer || Config.digi.ecoMode!=0 || key.isEmpty()) {if(serverRunning)stopServer();return;}
    if(serverRunning || (!changed && !force && now-lastStartAttempt<5000))return;
    lastStartAttempt=now;
    tcpAccessPolicy=tnc_access::parse(Config.tnc.tcpAllowlist);
    if(!tcpAccessPolicy.valid)return;
    tncServer.begin();
    serverRunning=bool(tncServer);
    if(!serverRunning)return;
    String host="igate-"+Config.callsign;
    mdnsOwned=MDNS.begin(host.c_str());
    if(mdnsOwned && Config.tnc.kissProtocol) {MDNS.setInstanceName("LoRa APRS iGate "+Config.callsign);MDNS.addService("kiss-tnc","tcp",TNC_PORT);}
    Serial.println("[TNC] TCP server ready");
}



namespace TNC_Utils {

    void setup() { maintainServer(true);publishSnapshot(); }

    String statsJson(bool detailed) {
        tnc_stats::Stats v;
        portENTER_CRITICAL(&snapshotMux);v=snapshot;portEXIT_CRITICAL(&snapshotMux);
        JsonDocument d;
        d["listening"]=v.listening;d["clients"]=v.active();d["accepted"]=v.accepted;d["disconnected"]=v.disconnected;d["denied"]=v.denied;d["full"]=v.full;
        d["restarts"]=v.restarts;d["input"]=v.input;d["output"]=v.output;d["blocked"]=v.blocked;d["rfQueued"]=v.rfQueued;d["isSubmitted"]=v.isSubmitted;d["uptime"]=v.uptime;
        if(detailed) {
            JsonArray cs=d["sessions"].to<JsonArray>();
            for(unsigned i=0;i<4;++i) if(v.clients[i].active) {
                const auto& c=v.clients[i];JsonObject o=cs.add<JsonObject>();o["slot"]=i;o["ip"]=ipText(c.ip);o["sinceMs"]=c.since;o["input"]=c.input;o["output"]=c.output;o["blocked"]=c.blocked;o["rfQueued"]=c.rfQueued;o["isSubmitted"]=c.isSubmitted;
            }
            JsonArray hs=d["history"].to<JsonArray>();
            for(unsigned i=0;i<v.used;++i) {
                const auto& e=v.history[(v.next+16-v.used+i)%16];JsonObject o=hs.add<JsonObject>();o["atMs"]=e.at;o["event"]=e.event;if(e.ip)o["ip"]=ipText(e.ip);
            }
        }
        String out;serializeJson(d,out);return out;
    }

    void checkNewClients() {
        WiFiClient new_client=tncServer.accept();
        if(!new_client.connected())return;
        uint32_t ip=tnc_access::key(new_client.remoteIP());
        if(!tcpAccessPolicy.permits(ip)){++stats.denied;stats.event(tnc_stats::Denied,ip,millis());new_client.stop();return;}
        for(int i=0;i<MAX_CLIENTS;++i) {
            if(clients[i] && !clients[i]->connected())closeClient(i);
            if(!clients[i]) {
                clients[i]=new WiFiClient(new_client);
                inputServerBuffer[2+i]="";stats.connect(i,ip,millis());return;
            }
        }
        ++stats.full;stats.event(tnc_stats::Full,ip,millis());new_client.stop();
    }

    void processInputFrame(const String& frame, int bufferIndex, const String& protocolLabel) {
        tnc_stats::Client* session=nullptr;
        if(bufferIndex>=2 && bufferIndex<2+MAX_CLIENTS) {
            session=&stats.clients[bufferIndex-2];++stats.input;++session->input;
            if(!tcpAccessPolicy.permitsInjection(session->ip,Config.tnc.tcpInjection)) {++stats.blocked;++session->blocked;return;}
        }
        if (bufferIndex != -1) {
            Utils::print("<--- Got from TNC (" + protocolLabel + ") : ");
            Utils::println(frame);
        }

        String sender = frame.substring(0,frame.indexOf(">"));

        if (Config.tnc.acceptOwn || sender != Config.callsign) {
            if (Config.loramodule.txActive) {STATION_Utils::addToOutputPacketBuffer(frame);if(session){++stats.rfQueued;++session->rfQueued;}}
            if (Config.tnc.aprsBridgeActive && Config.aprs_is.active && passcodeValid && aprsIsClient.connected()) {APRS_IS_Utils::upload(frame);if(session){++stats.isSubmitted;++session->isSubmitted;}}
        } else {
            Utils::println("Ignored own frame from " + protocolLabel);
        }
    }

    void handleInputDataKISS(char character, int bufferIndex) {
        String* data = (bufferIndex == -1) ? &inputSerialBuffer : &inputServerBuffer[bufferIndex];
        if (data->length() == 0 && character != (char)FEND) return;

        data->concat(character);

        if (character == (char)FEND && data->length() > 3) {
            bool isDataFrame = false;
            const String& frame = decodeKISS(*data, isDataFrame);

            if (isDataFrame) {
                processInputFrame(frame, bufferIndex, "KISS");
            }
            data->clear();
        }

        if (data->length() > 255) {
            data->clear();
        }
    }

    void handleInputDataTNC2(char character, int bufferIndex) {
        String* data = (bufferIndex == -1) ? &inputSerialBuffer : &inputServerBuffer[bufferIndex];

        if (character == '\r') return;

        if (character == '\n') {
            String frame = *data;
            frame.trim();
            data->clear();

            if (frame.length() > 0 && frame.indexOf(':') != -1 && frame.indexOf('>') != -1) {
                processInputFrame(frame, bufferIndex, "TNC2");
            }
            return;
        }

        data->concat(character);
        if (data->length() > 255) {
            data->clear();
        }
    }

    void handleInputData(char character, int bufferIndex) {
        if (Config.tnc.kissProtocol) {
            handleInputDataKISS(character, bufferIndex);
        } else {
            handleInputDataTNC2(character, bufferIndex);
        }
    }

    void readFromClients() {
        for (int i = 0; i < MAX_CLIENTS; i++) {
            auto client = clients[i];
            if (client != nullptr) {
                if (client->connected()) {
                    unsigned int budget=256;
                    while (budget-- && client->available() > 0) {
                        char character = client->read();
                        handleInputData(character, 2 + i);
                    }
                } else {
                    closeClient(i);
                }
            }
        }
    }

    void readFromSerial() {
        while (Serial.available() > 0) {
            char character = Serial.read();
            handleInputData(character, -1);
        }
    }

    void sendToClients(const String& packet, bool stripBytes) {
        if(!serverRunning)return;
        String cleanPacket = stripBytes ? packet.substring(3): packet;

        const String encoded = Config.tnc.kissProtocol ? encodeKISS(cleanPacket) : (cleanPacket + "\r\n");

        for (int i = 0; i < MAX_CLIENTS; i++) {
            auto client = clients[i];
            if (client != nullptr) {
                if (client->connected()) {
                    if(client->print(encoded)==encoded.length()){++stats.output;++stats.clients[i].output;}
                    client->flush();
                } else {
                    closeClient(i);
                }
            }
        }
        Utils::print("---> Sent to TNC       : ");
        Utils::println(cleanPacket);
    }

    void sendToSerial(const String& packet, bool stripBytes) {
        String cleanPacket = stripBytes ? packet.substring(3): packet;
        Serial.print(Config.tnc.kissProtocol ? encodeKISS(cleanPacket) : (cleanPacket + "\r\n"));
        Serial.flush();
    }

    void loop() {
        maintainServer();
        if (Config.digi.ecoMode == 0) {
            if (serverRunning) {
                checkNewClients();
                readFromClients();
            }
            if (Config.tnc.enableSerial) {
                readFromSerial();
            }
        }
        if(millis()-lastSnapshot>=1000){lastSnapshot=millis();publishSnapshot();}
    }
}