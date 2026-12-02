// SP7UTO, GPL-3.0-or-later. RF presets do not contain enable flags.
#ifndef IGATE_RF_PROFILES_H
#define IGATE_RF_PROFILES_H
#include <cstring>
struct RFProfile {
    char label[17];
    long rxFreq, rxSpreadingFactor, rxCodingRate4, rxSignalBandwidth;
    long txFreq, txSpreadingFactor, txCodingRate4, txSignalBandwidth, power;
};
inline bool rfLabelValid(const char* s) {
    if (!s || !*s || std::strlen(s)>16) return false;
    for (; *s; ++s) if (!((*s>='A'&&*s<='Z')||(*s>='a'&&*s<='z')||(*s>='0'&&*s<='9')||*s=='_'||*s=='-')) return false;
    return true;
}
inline bool rfBandwidthValid(long n) { return n==62500||n==125000||n==250000||n==500000; }
inline bool rfProfileValid(const RFProfile& p) {
    return rfLabelValid(p.label) && p.rxFreq>=137000000L && p.rxFreq<=1020000000L && p.txFreq>=137000000L && p.txFreq<=1020000000L &&
        p.rxSpreadingFactor>=5 && p.rxSpreadingFactor<=12 && p.txSpreadingFactor>=5 && p.txSpreadingFactor<=12 &&
        p.rxCodingRate4>=5 && p.rxCodingRate4<=8 && p.txCodingRate4>=5 && p.txCodingRate4<=8 &&
        rfBandwidthValid(p.rxSignalBandwidth) && rfBandwidthValid(p.txSignalBandwidth) && p.power>=2 && p.power<=30;
}
inline bool rfSameParameters(const RFProfile& a,const RFProfile& b) {
    return a.rxFreq==b.rxFreq && a.rxSpreadingFactor==b.rxSpreadingFactor && a.rxCodingRate4==b.rxCodingRate4 && a.rxSignalBandwidth==b.rxSignalBandwidth && a.txFreq==b.txFreq && a.txSpreadingFactor==b.txSpreadingFactor && a.txCodingRate4==b.txCodingRate4 && a.txSignalBandwidth==b.txSignalBandwidth && a.power==b.power;
}
template<class Lora> RFProfile rfCapture(const Lora& l,const char* label) {
    RFProfile p={}; std::strncpy(p.label,label,16);
    p.rxFreq=l.rxFreq;
    p.rxSpreadingFactor=l.rxSpreadingFactor;
    p.rxCodingRate4=l.rxCodingRate4;
    p.rxSignalBandwidth=l.rxSignalBandwidth;
    p.txFreq=l.txFreq;
    p.txSpreadingFactor=l.txSpreadingFactor;
    p.txCodingRate4=l.txCodingRate4;
    p.txSignalBandwidth=l.txSignalBandwidth;
    p.power=l.power;
    return p;
}
template<class Lora> void rfApply(Lora& l,const RFProfile& p) {
    l.rxFreq=p.rxFreq;
    l.rxSpreadingFactor=p.rxSpreadingFactor;
    l.rxCodingRate4=p.rxCodingRate4;
    l.rxSignalBandwidth=p.rxSignalBandwidth;
    l.txFreq=p.txFreq;
    l.txSpreadingFactor=p.txSpreadingFactor;
    l.txCodingRate4=p.txCodingRate4;
    l.txSignalBandwidth=p.txSignalBandwidth;
    l.power=p.power;
}
template<class Lora> void rfMigrate(const Lora& l,RFProfile (&p)[4]) {
    static const RFProfile presets[] = {
        {"EU",433775000,12,5,125000,433775000,12,5,125000,10},
        {"PL",434855000,9,7,125000,434855000,9,7,125000,10},
        {"UK",439912500,12,5,125000,439912500,12,5,125000,10}
    };
    for (unsigned i = 0; i < sizeof(presets) / sizeof(presets[0]); ++i) {
        p[i] = presets[i];
    }
    p[3]=rfCapture(l,"CUSTOM");
}
#endif
