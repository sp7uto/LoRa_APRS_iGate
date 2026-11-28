#pragma once
#include <stdint.h>
#include <stddef.h>
namespace tnc_access {
struct Policy {
    uint32_t ips[16] = {};
    size_t count = 0;
    bool valid = true;
    bool contains(uint32_t ip) const {
        for (size_t i=0;i<count;++i) if (ips[i]==ip) return true;
        return false;
    }
    bool permits(uint32_t ip) const { return valid && (count==0 || contains(ip)); }
    bool permitsInjection(uint32_t ip, bool enabled) const { return enabled && valid && count>0 && contains(ip); }
};
template<class Text> Policy parse(const Text& text) {
    Policy p; size_t i=0, n=text.length();
    while(i<n) {
        while(i<n && text[i]==' ') ++i;
        if(i==n) break;
        uint32_t ip=0;
        for(int part=0;part<4;++part) {
            unsigned int octet=0, digits=0;
            if(i<n && text[i]=='0' && i+1<n && text[i+1]>='0' && text[i+1]<='9') {p.valid=false;return p;}
            while(i<n && text[i]>='0' && text[i]<='9') {
                octet=octet*10+text[i++]-'0'; if(++digits>3 || octet>255) {p.valid=false;return p;}
            }
            if(!digits) {p.valid=false;return p;}
            ip=(ip<<8)|octet;
            if(part<3 && (i==n || text[i++]!='.')) {p.valid=false;return p;}
        }
        if((i<n && text[i]!=' ') || (ip>>24)==0 || (ip>>24)==127 || (ip>>24)>=224 || p.count==16 || p.contains(ip)) {p.valid=false;return p;}
        p.ips[p.count++]=ip;
    }
    return p;
}
template<class IP> uint32_t key(const IP& ip) {return (uint32_t(ip[0])<<24)|(uint32_t(ip[1])<<16)|(uint32_t(ip[2])<<8)|uint32_t(ip[3]);}
}
