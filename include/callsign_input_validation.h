#pragma once
// Configuration input guard: not a regulatory callsign allocator or a full
// APRS callsign validator. Keep existing tactical and placeholder support.
// ASCII allowlist also rejects tabs, Unicode spaces, NUL and line breaks.
namespace callsign_input {
template<class Text> bool valid(const Text& value, bool allowEmpty = false) {
    if (value.length() == 0) return allowEmpty;
    for (unsigned int i = 0; i < value.length(); ++i) {
        const char c = value[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
              (c >= '0' && c <= '9') || c == '-')) return false;
    }
    return true;
}
}
