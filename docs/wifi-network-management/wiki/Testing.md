# Testy i odzyskiwanie / Tests and recovery

| Test / Próba | Expected / Oczekiwany wynik |
|---|---|
| Legacy JSON | DHCP by default |
| DHCP AP | Valid lease and APRS-IS |
| No DHCP, static profile | Configured IP and APRS-IS |
| No DHCP, DHCP profile | Next configured AP |
| Static → DHCP | New lease, no stale IP |
| Wrong static subnet | Rejected profile |
| Reorder/delete profile | Persisted order and settings |
| All APs fail | Auto AP if enabled |
| Reboot / restore | Correct persistent values |

PL: Przed testami zachowaj kopię JSON i oficjalny firmware. Nie zmieniaj produkcyjnej bramki. Na stanowisku testowym utrzymuj TX wyłączony. W razie problemu wróć przez USB do oficjalnego obrazu i przywróć konfigurację. Test walidatora nie zastępuje kompilacji ani testu sprzętowego.

EN: Save JSON and the official firmware before testing. Use a separate test unit, with TX disabled. If needed, restore official firmware via USB and reload configuration. Validator tests are not a substitute for compilation and hardware verification.

## APRS-IS failover / Testy failover

- Default off: no APRS-driven switching / domyślnie wyłączone.
- Block APRS-IS on AP A, keep AP B working; check 3 min unhealthy window and login on B.
- Block server on all APs: no switch more often than every 5 min; no RF changes.
- Invalid passcode: no rotation after APRS-IS disabled.
- Restore healthy service during grace period: no switch.
- Boot without APRS-IS: no infinite authentication wait.
- Confirm single AP, Auto AP and backup digi behavior unchanged by opt-in policy.

- PL/EN: [TNC monitoring](Configuration#tnc-monitoring--monitoring-tnc) — ESP32 session monitoring, link recovery and optional MQTT. Hardware validation pending.

- PL: W generatorze wybierz firmware docelowy. Tracker CA2RXU ma trzy profile APRS, fork SP7UTO obsługuje cztery. Osobną tablicę stanowią cztery profile radiowe Trackera. Bank iGate zawiera cztery sloty z parametrami RX i TX. [Generator i migracja](Configuration-Generator).
- EN: Select the target firmware in the generator. The CA2RXU Tracker has three APRS beacon profiles and the SP7UTO fork supports four. The four Tracker radio profiles use a separate array. The iGate RF bank has four slots with independent RX and TX parameters. [Generator and migration](Configuration-Generator).

RF profile regression: `tests/rf_profiles.cpp` covers migration, parameter validation, selection and global RX/TX/CAD preservation. Physical: backup, verify CUSTOM after upgrade, switch to PL, reboot, check RX/TX flags and RF, restore. Hardware tests pending.

## Zapis banku przez WebUI / Saving the RF bank from the WebUI

PL: W rewizji [3448f739](https://github.com/sp7uto/LoRa_APRS_iGate/commit/3448f739a28d7a0248dfbc0b33e0279ae331b09f) ścieżka ESP32 przetwarza pole formularza `rfProfiles`. Osobny handler RP2350 w `src/rp2350/config_post.cpp` nie odczytuje tego pola. Zapis całego banku z WebUI na RP2350 pozostaje otwarty. Test hosta sprawdza model danych. Próba akceptacyjna na zapasowej płytce powinna porównać eksport przed zapisem i po restarcie, uwzględniając wybrany slot, etykiety, parametry wszystkich czterech slotów oraz flagi RX, TX i CAD.

EN: At the linked revision the ESP32 form handler reads `rfProfiles`. The separate RP2350 POST handler does not read that field. Full-bank WebUI saving on RP2350 remains open. The host test covers the data model. For bench acceptance, compare a pre-save export with the post-reboot export, including selected slot, labels, all four parameter sets, and RX, TX and CAD flags.

PL: Poprawka RP2350 przetwarza cały bank przed zapisem formularza, korzystając z tego samego walidatora co ESP32. Sprawdź również formularz ze starszego WebUI bez pola banku oraz odrzucenie niepoprawnego slotu bez modyfikacji konfiguracji. Test na płytce pozostaje otwarty.

EN: The RP2350 fix validates the complete submitted bank before applying form changes, using the same validator as ESP32. Include legacy forms without a bank and rejection of an invalid slot with the prior configuration intact. Board validation is pending.
