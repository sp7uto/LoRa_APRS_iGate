#include "tnc_access_policy.h"
#include "tnc_stats.h"
#include <string>
#include <cassert>
int main(){
 using tnc_access::parse;
 auto empty=parse(std::string(""));assert(empty.permits(0xc0a80102));assert(!empty.permitsInjection(0xc0a80102,true));
 auto p=parse(std::string("192.168.1.2 10.0.0.2"));assert(p.valid&&p.count==2);assert(p.permits(0xc0a80102));assert(!p.permits(0xc0a80103));assert(!p.permitsInjection(0xc0a80102,false));assert(p.permitsInjection(0xc0a80102,true));
 for(auto s:{"1.2.3.256","192.168.1.02","1.2.3","1.2.3.4/24","1.2.3.4,5.6.7.8","1.2.3.4\t5.6.7.8","127.0.0.1","0.0.0.0","255.255.255.255","1.2.3.4 1.2.3.4"}){auto b=parse(std::string(s));assert(!b.valid&&!b.permits(0x01020304)&&!b.permitsInjection(0x01020304,true));}
 tnc_stats::Stats st;st.connect(0,1,10);assert(st.active()==1);st.clients[0].input=2;st.disconnect(0,20);assert(st.active()==0&&st.disconnected==1);st.connect(0,2,30);assert(st.clients[0].input==0);for(int i=0;i<20;++i)st.event(tnc_stats::Denied,i,i);assert(st.used==16);
}
