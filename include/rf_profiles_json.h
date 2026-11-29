#ifndef IGATE_RF_PROFILES_JSON_H
#define IGATE_RF_PROFILES_JSON_H
#include <ArduinoJson.h>
#include "rf_profiles.h"
inline bool rfReadBank(JsonVariantConst root,RFProfile (&out)[4],int& selected) {
    if (!root.is<JsonObjectConst>() || !root["selected"].is<int>()) return false;
    int slot=root["selected"].as<int>();
    JsonArrayConst list=root["profiles"].as<JsonArrayConst>();
    if(slot<1 || slot>4 || list.size()!=4) return false;
    RFProfile temp[4]={};
    for(int i=0;i<4;++i) {
        JsonObjectConst obj=list[i].as<JsonObjectConst>();
        const char* name=obj["label"].as<const char*>();
        if(!rfLabelValid(name)) return false;
        std::strncpy(temp[i].label,name,16);
        if(!obj["rxFreq"].is<long>()) return false;
        temp[i].rxFreq=obj["rxFreq"].as<long>();
        if(!obj["rxSpreadingFactor"].is<long>()) return false;
        temp[i].rxSpreadingFactor=obj["rxSpreadingFactor"].as<long>();
        if(!obj["rxCodingRate4"].is<long>()) return false;
        temp[i].rxCodingRate4=obj["rxCodingRate4"].as<long>();
        if(!obj["rxSignalBandwidth"].is<long>()) return false;
        temp[i].rxSignalBandwidth=obj["rxSignalBandwidth"].as<long>();
        if(!obj["txFreq"].is<long>()) return false;
        temp[i].txFreq=obj["txFreq"].as<long>();
        if(!obj["txSpreadingFactor"].is<long>()) return false;
        temp[i].txSpreadingFactor=obj["txSpreadingFactor"].as<long>();
        if(!obj["txCodingRate4"].is<long>()) return false;
        temp[i].txCodingRate4=obj["txCodingRate4"].as<long>();
        if(!obj["txSignalBandwidth"].is<long>()) return false;
        temp[i].txSignalBandwidth=obj["txSignalBandwidth"].as<long>();
        if(!obj["power"].is<long>()) return false;
        temp[i].power=obj["power"].as<long>();
        if(!rfProfileValid(temp[i])) return false;
    }
    for(int i=0;i<4;++i)out[i]=temp[i];
    selected=slot;return true;
}
inline void rfWriteBank(JsonDocument& doc,const RFProfile (&p)[4],int slot) {
    doc["rfProfiles"]["selected"]=slot;
    for(int i=0;i<4;++i) {
        doc["rfProfiles"]["profiles"][i]["label"]=p[i].label;
        doc["rfProfiles"]["profiles"][i]["rxFreq"]=p[i].rxFreq;
        doc["rfProfiles"]["profiles"][i]["rxSpreadingFactor"]=p[i].rxSpreadingFactor;
        doc["rfProfiles"]["profiles"][i]["rxCodingRate4"]=p[i].rxCodingRate4;
        doc["rfProfiles"]["profiles"][i]["rxSignalBandwidth"]=p[i].rxSignalBandwidth;
        doc["rfProfiles"]["profiles"][i]["txFreq"]=p[i].txFreq;
        doc["rfProfiles"]["profiles"][i]["txSpreadingFactor"]=p[i].txSpreadingFactor;
        doc["rfProfiles"]["profiles"][i]["txCodingRate4"]=p[i].txCodingRate4;
        doc["rfProfiles"]["profiles"][i]["txSignalBandwidth"]=p[i].txSignalBandwidth;
        doc["rfProfiles"]["profiles"][i]["power"]=p[i].power;
    }
}
#endif
