#include "rf_profiles.h"
#include <cassert>
struct Lora {long rxFreq,rxSpreadingFactor,rxCodingRate4,rxSignalBandwidth,txFreq,txSpreadingFactor,txCodingRate4,txSignalBandwidth,power;bool rxActive,txActive,cadActive;};
int main(){
 Lora l={434855000,9,7,125000,433775000,12,5,125000,20,true,false,true};
 RFProfile p[4];rfMigrate(l,p);
 assert(rfSameParameters(p[3],rfCapture(l,"CUSTOM")));
 for(auto& v:p)assert(rfProfileValid(v));
 rfApply(l,p[1]);assert(l.rxFreq==434855000&&l.txFreq==434855000&&l.power==10&&l.rxActive&&!l.txActive&&l.cadActive);
 p[2].rxFreq=0;assert(!rfProfileValid(p[2]));
 assert(!rfLabelValid("bad label"));assert(!rfLabelValid("12345678901234567"));
}
