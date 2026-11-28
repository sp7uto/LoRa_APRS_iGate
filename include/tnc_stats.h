#pragma once
#include <stdint.h>
namespace tnc_stats {
enum Event : uint8_t { Connected=1, Disconnected=2, Denied=3, Full=4, LinkReset=5 };
struct Client { uint32_t ip=0, since=0, input=0, output=0, blocked=0, rfQueued=0, isSubmitted=0; bool active=false; };
struct Entry { uint32_t at=0, ip=0; uint8_t event=0; };
struct Stats {
    Client clients[4];
    Entry history[16];
    uint32_t accepted=0, disconnected=0, denied=0, full=0, restarts=0, input=0, output=0, blocked=0, rfQueued=0, isSubmitted=0, uptime=0;
    uint8_t next=0, used=0;
    bool listening=false;
    void event(uint8_t kind,uint32_t ip,uint32_t now) {
        history[next].at=now;history[next].ip=ip;history[next].event=kind;
        next=(next+1)%16;if(used<16)++used;
    }
    void connect(unsigned i,uint32_t ip,uint32_t now) {
        clients[i]=Client{}; clients[i].ip=ip;clients[i].since=now;clients[i].active=true;++accepted;event(Connected,ip,now);
    }
    void disconnect(unsigned i,uint32_t now) {
        if(!clients[i].active)return;
        ++disconnected;event(Disconnected,clients[i].ip,now);clients[i]=Client{};
    }
    unsigned active() const {unsigned n=0;for(const auto& c:clients)if(c.active)++n;return n;}
};
}
