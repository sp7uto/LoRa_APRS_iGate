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
static tnc_access::Policy access;


namespace TNC_Utils {

    void setup() {
        if (Config.tnc.enableServer && Config.digi.ecoMode == 0 && networkManager->hasActiveInterface()) {   // no WiFi STA/AP or Ethernet started = no TCP/IP stack
            access=tnc_access::parse(Config.tnc.tcpAllowlist);
            if(!access.valid)return;
            tncServer.stop();
            tncServer.begin();
            String host = "igate-" + Config.callsign;
            if (!MDNS.begin(host.c_str())) {
                Serial.println("Error Starting mDNS");
                tncServer.stop();
                return;
            }
            if (Config.tnc.kissProtocol) {      // "_kiss-tnc._tcp" (TCP-KISS-DNS-SD spec): only announce when the server really talks KISS
                MDNS.setInstanceName("LoRa APRS iGate " + Config.callsign);     // user-friendly name shown by DNS-SD clients (aprs.fi iOS)
                if (!MDNS.addService("kiss-tnc", "tcp", TNC_PORT)) {
                    Serial.println("Error: Could not add mDNS service");
                }
            }
            Serial.println("TNC server started successfully");
            Serial.println("mDNS Host: " + host + ".local");
        }
    }

    void checkNewClients() {
        WiFiClient new_client = tncServer.accept();
        if (new_client.connected()) {
            if(!access.permits(tnc_access::key(new_client.remoteIP()))){new_client.stop();return;}
            for (int i = 0; i < MAX_CLIENTS; i++) {
                WiFiClient* client = clients[i];
                if (client == nullptr) {
                    clients[i] = new WiFiClient(new_client);
                    inputServerBuffer[2+i]="";
                    Utils::println("New TNC client connected");
                    return;
                }
            }
            new_client.stop();
        }
    }

    void processInputFrame(const String& frame, int bufferIndex, const String& protocolLabel) {
        if(bufferIndex>=2 && bufferIndex<2+MAX_CLIENTS && (!clients[bufferIndex-2] || !access.permitsInjection(tnc_access::key(clients[bufferIndex-2]->remoteIP()),Config.tnc.tcpInjection)))return;
        if (bufferIndex != -1) {
            Utils::print("<--- Got from TNC (" + protocolLabel + ") : ");
            Utils::println(frame);
        }

        String sender = frame.substring(0,frame.indexOf(">"));

        if (Config.tnc.acceptOwn || sender != Config.callsign) {
            if (Config.loramodule.txActive) STATION_Utils::addToOutputPacketBuffer(frame);
            if (Config.tnc.aprsBridgeActive && Config.aprs_is.active && passcodeValid && aprsIsClient.connected()) APRS_IS_Utils::upload(frame);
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
                    delete client;
                    clients[i] = nullptr;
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
        String cleanPacket = stripBytes ? packet.substring(3): packet;

        const String encoded = Config.tnc.kissProtocol ? encodeKISS(cleanPacket) : (cleanPacket + "\r\n");

        for (int i = 0; i < MAX_CLIENTS; i++) {
            auto client = clients[i];
            if (client != nullptr) {
                if (client->connected()) {
                    client->print(encoded);
                    client->flush();
                } else {
                    delete client;
                    clients[i] = nullptr;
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
        if (Config.digi.ecoMode == 0) {
            if (Config.tnc.enableServer) {
                checkNewClients();
                readFromClients();
            }
            if (Config.tnc.enableSerial) {
                readFromSerial();
            }
        }
    }
}