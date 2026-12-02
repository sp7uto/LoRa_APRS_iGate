// SP7UTO, GPL-3.0-or-later
#pragma once

#include "rf_profiles_json.h"
#include "lora_utils.h"

inline const char* readRFProfileForm(const String& raw, bool confirmed, const RFProfile& active,
                                     RFProfile (&profiles)[4], int& slot) {
    JsonDocument bank;
    if (raw.length() > 4096 || deserializeJson(bank, raw) ||
        !rfReadBank(bank.as<JsonVariantConst>(), profiles, slot)) {
        return "Invalid RF profile bank";
    }
    const RFProfile& selected = profiles[slot - 1];
#if defined(HAS_SX1276) || defined(HAS_SX1278)
    const int minSF = 6, maxSF = 12;
#elif defined(HAS_LLCC68)
    const int minSF = 5, maxSF = 11;
#else
    const int minSF = 5, maxSF = 12;
#endif
    if (selected.rxSpreadingFactor < minSF || selected.rxSpreadingFactor > maxSF ||
        selected.txSpreadingFactor < minSF || selected.txSpreadingFactor > maxSF ||
        LoRa_Utils::validPower(selected.power) != selected.power) {
        return "Selected RF profile is incompatible with radio SF/power limits";
    }
    if (!confirmed && !rfSameParameters(selected, active)) {
        return "Confirm changed RF parameters before save";
    }
    return nullptr;
}
