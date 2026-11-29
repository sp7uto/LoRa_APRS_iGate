# 📝 Changelog

## Development / Rozwój

- [2311c36](https://github.com/sp7uto/LoRa_APRS_iGate/commit/2311c360673cb56b926ae7bfef4f60b36e0a16c3): per-network IPv4 profiles / indywidualna adresacja.
- [d2e6ab7](https://github.com/sp7uto/LoRa_APRS_iGate/commit/d2e6ab7e3f8d503cd60d7fd9f2645511ea6da62d): DHCP reset fix, validation, network order / poprawka DHCP, walidacja i priorytety.
- [83fda28](https://github.com/sp7uto/LoRa_APRS_iGate/commit/83fda28aba025f80d778d0816a3e0dda7ef36ebd): branch-scoped CI / kompilacja automatyczna.

No stable release has been published / Nie opublikowano wersji stabilnej.

- [e5bc430](https://github.com/sp7uto/LoRa_APRS_iGate/commit/e5bc4305c750dd9268014a97274b29634793117b): opt-in APRS-IS failover, 3 minute grace, 5 minute cooldown, bounded reconnect attempts / opcjonalny failover i ograniczenie prób.
- Experimental packaging and full flash recovery documentation / Pakiet eksperymentalny i procedura kopii całego flash.

- Offline generator: import existing iGate JSON, preserve untouched keys, add missing Wi-Fi fields, edit known values, optional station profiles, masked diff and separate export. / Import i edycja JSON bez nadpisywania pozostałych pól.

- Configuration generator: DD, DDM, DMS and compact APRS coordinate parsing in new and imported configurations. / Obsługa wielu formatów współrzędnych.

## Walidacja znaku / Callsign input validation

PL: W polach Callsign i Tactical Callsign dozwolone są litery ASCII, cyfry i myślnik, bez spacji (także na początku i końcu), tabulatorów oraz niewidocznych znaków Unicode. Błędny znak nie jest automatycznie poprawiany. Panel odrzuca błędny import, a firmware odrzuca POST przed zmianą konfiguracji. Generator pozwala otworzyć wadliwą kopię, poprawić znak i dopiero wtedy wyeksportować JSON. Puste Tactical Callsign jest dopuszczalne. To kontrola znaków wejściowych, nie weryfikacja przydziału znaku ani pełna walidacja formatu APRS. Lista Managers nadal używa spacji jako separatorów. 

EN: Callsign and Tactical Callsign allow ASCII letters, digits and hyphens only; no whitespace, including tabs, leading/trailing spaces or invisible Unicode characters. No silent correction. The web UI rejects invalid restores and the firmware rejects invalid POSTs before modifying configuration. The generator permits repairing an invalid backup but blocks export until corrected. Empty Tactical Callsign is permitted. This is an input-character guard, not a callsign allocation or full APRS syntax check. Managers still use spaces as separators.

- Optional LoRa APRS Android TCP KISS preset in both generator modes; LAN/VPN confirmation, port 8001, preserved station role and RF settings; PL/EN instructions. / Opcjonalny profil KISS TCP dla aplikacji Android z kontrolą dostępu LAN/VPN i zachowaniem ustawień stacji.

## TNC TCP access control / Kontrola dostępu TNC TCP

PL: `tnc.tcpAllowlist` przyjmuje do 16 różnych IPv4 rozdzielonych spacjami, bez CIDR. Pusta lista pozwala odbierać z zaufanej sieci; niepusta ogranicza połączenia. `tnc.tcpInjection` domyślnie OFF. Wysyłanie ramek klienta do RF/APRS-IS wymaga włączenia opcji i niepustej listy. Normalne TX iGate/digi i Serial bez zmian. Starsza konfiguracja po aktualizacji wymaga świadomego ponownego włączenia wysyłania TCP. IP nie jest uwierzytelnianiem: tylko zaufana LAN/VPN, bez publicznego portu 8001. ESP32 i RP2350. Testy sprzętowe wymagane.

EN: Up to 16 distinct IPv4 addresses separated by spaces, no CIDR. Empty `tnc.tcpAllowlist` allows receive clients, nonempty restricts connections. `tnc.tcpInjection` defaults OFF; TCP-originated RF/APRS-IS requires explicit opt-in and nonempty valid list. Normal iGate/digi TX and serial are unchanged. Legacy TCP clients become receive-only until explicitly enabled. IP filtering is not authentication; trusted LAN/VPN only, never expose port 8001 publicly. ESP32 and RP2350. Hardware tests pending.

- PL/EN: [TNC monitoring](Configuration#tnc-monitoring--monitoring-tnc) — ESP32 session monitoring, link recovery and optional MQTT. Hardware validation pending.

## Home Assistant and AWTRIX / Home Assistant i AWTRIX

PL: Włącz MQTT na zaufanym brokerze i opcję `tnc.mqttStats`. Przykładowy topic bazowy: `lora`, znak SP7UTO-10; wynik: `lora/_tnc/SP7UTO-10/stats`. Dostosuj topic do istniejącego brokera. Nie zmieniaj działającej konfiguracji MQTT bez sprawdzenia ACL. Agregaty nie zawierają IP klientów ani treści wiadomości. Dane nie są retained, licznik od startu; brak danych przez 90 s oznacza unavailable (nie zero). Przykładowe pliki poniżej wymagają dostosowania identyfikatorów encji, MQTT i nazwy urządzenia AWTRIX. Automatyzacja alarmuje przy zatrzymaniu listenera lub braku danych przez 90 s i publikuje prosty licznik na AWTRIX; nie steruje radiem. Nie ma instalacji ani testów na rzeczywistym HA/AWTRIX.

EN: Enable MQTT on a trusted broker and `tnc.mqttStats`. Example base topic `lora`, callsign SP7UTO-10: `lora/_tnc/SP7UTO-10/stats`. Adapt to your broker and ACL. Aggregate data has no client IP or message contents, non-retained, counters reset at boot; expire after 90 s, never treat unavailable as zero. Example YAML requires adaptation of entity IDs, MQTT prefix and AWTRIX device name. Notification on listener stopped or missing updates and an AWTRIX counter; no radio control. Not deployed or hardware-tested.

- [Home Assistant MQTT sensors and automation examples](https://github.com/sp7uto/LoRa_APRS_iGate/blob/feature/wifi-network-management/docs/examples/tnc-home-assistant.yaml)
- [AWTRIX example automation](https://github.com/sp7uto/LoRa_APRS_iGate/blob/feature/wifi-network-management/docs/examples/tnc-awtrix.yaml)

Generator: in edit mode expand TNC, set exact client IPv4 addresses, opt in to TCP injection if needed, and enable MQTT stats only with configured MQTT. New configuration remains RX-only. The mobile preset resets TCP injection to OFF. Existing standard station TX and digipeater are unaffected. / W edytorze rozwiń TNC, podaj listę IPv4, jawnie zezwól na nadawanie TCP, opcjonalnie włącz MQTT. Nowa konfiguracja pozostaje RX-only; profil mobilny wyłącza nadawanie TCP, nie zmienia TX stacji.

- PL/EN: Added official LoRa APRS App sources and acknowledgements to SQ2CPA, SP2ATJ, project contributors and CA2RXU. / Dodano oficjalne źródła aplikacji i podziękowania.

- PL/EN: Unified iGate / Tracker generator with separate schemas, three beacon and four RF profiles, BLE/KISS and offline import/validation. See [Configuration Generator](Configuration-Generator). Hardware validation pending. / Generator obu urządzeń, profile i walidacja; testy sprzętowe oczekują.

- PL/EN: Added Train / Pociąg preset (-6 suggested, `/=` locomotive, SmartBeacon Fast), with explicit selection of three distinct beacon slots from four presets. / Dodano profil pociągu i wybór trzech profili spośród czterech.

- PL/EN: Explicit CA2RXU/SP7UTO firmware capability registry, visible fourth slot, safe 3→4 migration, mismatch guard and distinct fork filenames. / Rozdzielone warianty firmware, widoczny czwarty profil, migracja 3→4 bez utraty danych.

- PL/EN: Reorganized Configuration Generator Wiki by device and workflow, with mobile app integration and acknowledgements at the end; corrected outdated Pages activation and TCP injection notes. / Uporządkowano Wiki generatora według urządzeń i toku konfiguracji, z aplikacją i podziękowaniami na końcu.

- PL/EN: Added explicit CA2RXU Original / SP7UTO Enhanced iGate firmware selection, separate capability registry, upstream JSON schema guard and firmware-specific filenames. / Wybór firmware iGate, odrębne możliwości, kontrola zgodności JSON oraz nazwy plików.

- PL/EN: Shared iGate/Tracker Web Installer with checked build catalog, partition checks and SHA-256. / Wspólny programator USB iGate i Trackera; testy sprzętowe oczekują.

- Four named RX/TX RF profiles and default selection; legacy migration preserves current settings in CUSTOM. / Cztery profile radiowe, domyślny CUSTOM po migracji. Hardware validation pending.
