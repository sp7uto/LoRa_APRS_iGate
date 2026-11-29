# Generator konfiguracji / Configuration Generator

**Dokumentacja centralna / Canonical guide:** [LoRa APRS Tools Wiki](https://github.com/sp7uto/LoRa_APRS_Tools/wiki/Configuration-Generator). This page retains device-specific guidance. / Ta strona zachowuje instrukcje dotyczące urządzenia.

[**Uruchom generator / Launch configuration generator**](https://sp7uto.github.io/LoRa_APRS_Tools/config-generator/) — GitHub Pages.

[Web Installer iGate / Tracker](https://sp7uto.github.io/LoRa_APRS_Tools/web-installer/) — oddzielny programator USB / separate USB installer.

[Standalone HTML / Samodzielny HTML](https://github.com/sp7uto/LoRa_APRS_Tools/blob/main/docs/config-generator/index.html) — use Download raw file and open locally. / Pobierz surowy plik i otwórz lokalnie.

## Wprowadzenie i wybór urządzenia / Introduction and device selection

PL: Jeden generator offline obsługuje iGate/Digipeater oraz Tracker/TNC. Najpierw wybierz typ urządzenia, następnie docelowy firmware, a dla Trackera również sprzęt. Tryby korzystają z osobnych schematów JSON; nie zamieniaj ich plików. Przełączanie urządzeń zachowuje rozpoczętą edycję.

EN: One offline generator supports iGate/Digipeater and Tracker/TNC. Select device type, then target firmware, and tracker hardware if applicable. The modes use separate JSON schemas; do not interchange their files. Switching devices retains edits.

| Urządzenie / Device | Firmware | Profile beacon / Beacon slots |
| --- | --- | --- |
| iGate / Digipeater | CA2RXU Original (ESP32) | Station beacon |
| iGate / Digipeater | SP7UTO Enhanced (ESP32, experimental) | Station beacon |
| Tracker / TNC | CA2RXU Original | 3 |
| Tracker / TNC | SP7UTO Enhanced (experimental) | 4 |

### Spis treści / Contents

1. [Konfiguracja iGate / iGate configuration](#konfiguracja-igate--igate-configuration)
2. [Konfiguracja Trackera / Tracker configuration](#konfiguracja-trackera--tracker-configuration)
3. [Migracja CA2RXU → SP7UTO / Migration](#migracja-ca2rxu--sp7uto--migration-from-ca2rxu-to-sp7uto)
4. [Walidacja i bezpieczny eksport / Validation and safe export](#walidacja-i-bezpieczny-eksport--validation-and-safe-export)
5. [Home Assistant i AWTRIX / Home Assistant and AWTRIX](#home-assistant-and-awtrix--home-assistant-i-awtrix)
6. [Aplikacja mobilna / Mobile app](#lora-aprs-mobile-app-android--aplikacja-mobilna)
7. [Podziękowania / Acknowledgements](#źródło-aplikacji-i-podziękowania--app-source-and-acknowledgements)

## Konfiguracja iGate / iGate configuration

### Wariant firmware / Firmware variant

PL: Wybierz CA2RXU Original lub SP7UTO Enhanced Fork. Wariant oryginalny jest oparty na rzeczywistym odczycie/zapisie JSON w [CA2RXU 6460b4b](https://github.com/richonguzman/LoRa_APRS_iGate/blob/6460b4be2ab193e147e52e69ba517004032b953d/src/configuration.cpp), nie na niepełnym pliku przykładowym. Oba warianty obejmują ESP32 (Heltec V3/V3.1); konfiguracje RP2350 Ethernet nie są obsługiwane. Domyślnie wybrany SP7UTO, zgodnie z dotychczasowym działaniem generatora. W oryginale Wi-Fi używa DHCP, a KISS TCP nie posiada niezależnej blokady nadawania, listy IPv4 ani statystyk MQTT TNC. Nie należy mylić tego z istniejącym zwykłym MQTT.

EN: Choose CA2RXU Original or SP7UTO Enhanced Fork. Original schema is based on actual serialization at the linked CA2RXU commit. Both target ESP32; RP2350 Ethernet is unsupported. SP7UTO remains the default for backward compatibility. Original Wi-Fi uses DHCP, and standard TCP KISS lacks the fork's separate TX permission, IP allowlist and MQTT TNC statistics (ordinary MQTT remains available).

| Funkcja / Feature | CA2RXU Original | SP7UTO Enhanced |
| --- | --- | --- |
| Wi-Fi, multiple APs | DHCP | DHCP / static IPv4 |
| APRS-IS-driven Wi-Fi failover | — | Yes |
| KISS TCP / TNC2, port 8001 | Yes | Yes |
| TCP IPv4 allowlist / injection policy | — | Yes |
| TNC session statistics / MQTT TNC stats | — | Yes |
| KISS listener recovery on link change | — (fork enhancement absent) | Yes |

PL: Nowy JSON CA2RXU nie zawiera pól specyficznych dla SP7UTO. Import zachowuje nieznane klucze i wartości; wybór wariantu nie usuwa danych. Wykrycie znanych pól forka blokuje eksport dla oryginału, nawet jeśli są wyłączone. Wczytaj osobną kopię oryginału zamiast automatycznej konwersji w dół. W drugą stronę wybierz SP7UTO i kliknij „Migruj do SP7UTO — uzupełnij pola forka”. Dodawane są brakujące pola Wi-Fi i TNC; istniejące wartości pozostają bez zmian. Generator nie rozpoznaje zainstalowanego firmware — wybór należy do użytkownika. Nazwy nowych i zmodyfikowanych plików mają sufiksy -CA2RXU.json lub -SP7UTO.json.

EN: New upstream JSON omits fork-specific fields. Imports preserve unknown keys and values; changing targets never deletes data. Known fork keys block upstream export even if disabled. Use a separate original backup instead of automatic downgrade. To migrate upstream to SP7UTO, select SP7UTO and click Migrate to SP7UTO — add fork fields. Missing Wi-Fi and TNC fields are added without changing existing values. Installed firmware is not detected. Export filenames end in -CA2RXU.json or -SP7UTO.json.

Tryb nowej konfiguracji obsługuje bramki ESP32 RX-only (Heltec V3/V3.1). Podaj znak -10, własny passcode APRS-IS, pozycję, sieć Wi-Fi oraz profil radiowy odpowiadający trackerom. Zaawansowane ustawienia są opcjonalne; hasła Auto AP, WWW i OTA są generowane lokalnie i zapisane w JSON. Generator nie zapisuje danych w pamięci trwałej przeglądarki ani nie wysyła zawartości konfiguracji do serwera. Pozycja i znak będą publiczne po uruchomieniu APRS-IS. Najpierw zachowaj kopię konfiguracji urządzenia, następnie w konfiguratorze wybierz Restore, wskaż JSON, sprawdź wszystkie ustawienia i dopiero wtedy Save. W trybie nowej konfiguracji JSON zastępuje konfigurację; do zachowania istniejących wartości użyj trybu importu opisanego niżej. Nie wgrywaj go do produkcyjnej bramki przed testami. W trybie nowej konfiguracji TX, RF beacon i digipeater są wyłączone.

New configuration mode creates ESP32 RX-only iGate configurations for Heltec V3/V3.1. Enter callsign -10, your APRS-IS passcode, position, Wi-Fi and a matching radio profile. Advanced settings are optional; recovery AP, web and OTA passwords are generated locally and stored in the JSON. No persistent browser storage or transmission of configuration data. Callsign and location become public when APRS-IS is used. Back up the device first, use Restore in its web UI, select the JSON, inspect all settings, then Save. New configuration mode replaces the configuration; to preserve existing settings use import below. No production installation before hardware tests. In new configuration mode TX, RF beacons and digipeater remain off.

### Import i edycja kopii / Import and edit a backup

PL: Wczytaj istniejący JSON przyciskiem **Wczytaj istniejący JSON**. Oryginał i niezmienione pola pozostają zachowane, także hasła i nieznane klucze. W wariancie SP7UTO przycisk uzupełniania Wi-Fi dodaje tylko brakujące pola DHCP/static i APRS-IS failover (bez nadpisania istniejących). Można zmieniać kolejność AP, parametry radiowe i pozostałe znane ustawienia; brakujące pola są oznaczone. Profile RX-only, RX/TX, WIDE1, WIDE2, samodzielny WIDE1 i awaryjny digi są opcjonalne i wymagają świadomego zastosowania. Przed eksportem sprawdź różnice (hasła zamaskowane). Zmiana ustawień nadawania wymaga potwierdzenia. Eksport to osobny plik JSON; nie zapisuje nic na urządzeniu. Nieznane klucze zachowuje generator, ale firmware może je ignorować lub usunąć po zapisaniu. W trybie iGate nie importuj plików trackera ani RP2350 Ethernet; dla trackera wybierz jego osobny tryb. Test na fizycznym urządzeniu nadal wymagany.

EN: Import an existing iGate JSON with **Import existing JSON**. Original and untouched values, passwords and unknown keys remain intact. In SP7UTO mode, Wi-Fi upgrade adds missing DHCP/static and APRS-IS failover keys only. Edit priority, radio and other known settings; missing fields are marked. Optional RX-only, RX/TX, WIDE1, WIDE2, standalone WIDE1 and backup digi profiles require explicit application. Review masked differences and confirm RF changes before export. Export is a separate JSON, not a device write. Unknown keys are preserved by the generator, but firmware may discard them on Save. Tracker and RP2350 Ethernet backups are not supported in iGate mode; select Tracker mode for tracker backups. Hardware testing still required.

### Współrzędne / Coordinates

W obu trybach iGate / Both iGate workflows: DD (decimal degrees), DDM (degrees and decimal minutes), DMS (degrees, minutes, seconds) and APRS compact with hemisphere. Dot or comma, N/S/E/W prefix or suffix, signed decimal degrees, spaces or colons. / Kropka lub przecinek, kierunek przed lub po liczbie, znak +/−, spacje lub dwukropki.

| Format | Latitude | Longitude |
| --- | --- | --- |
| DD | 51.590333 | 18.737 |
| DD with comma | 51,590333 | 18,737 |
| DDM | 51°35.42′ N | 18°44.22′ E |
| DMS | 51°35′25.2″ N | 18°44′13.2″ E |
| APRS | 5135.42N | 01844.22E |

All edited coordinates are exported as numeric WGS84 decimal degrees; S/W negative. Invalid ranges, minutes or seconds ≥60, conflicting sign/direction or wrong hemisphere are rejected. Untouched imported coordinates are preserved. / Eksport edytowanych współrzędnych w liczbowych stopniach dziesiętnych WGS84; S/W ujemne. Błędne zakresy, minuty/sekundy ≥60 i sprzeczne kierunki odrzucane. Nieedytowane współrzędne importu pozostają bez zmian.

## Konfiguracja Trackera / Tracker configuration

PL: Na górze generatora wybierz typ urządzenia. Tryb iGate zachowuje dotychczasowe możliwości, a Tracker obsługuje oryginalny schemat CA2RXU sprawdzony w [commicie 971d5b4](https://github.com/richonguzman/LoRa_APRS_Tracker/tree/971d5b4aad9202eb5dfcc5349dddd51cf2b71261). Nie wgrywaj pliku jednego typu do drugiego. Przełączanie nie kasuje edycji. Nowy tracker: wybierz Heltec V3/V3.1 GPS lub TNC bez GPS (70 cm), albo inną płytkę po weryfikacji pasma i GPIO; podaj znak bazowy bez SSID. Profile: rower -4 (symbol /b, SmartBeacon 1), biegacz -7 (/[ , SmartBeacon 0), samochód -9 (/> , SmartBeacon 2), pociąg -6 (symbol /=, SmartBeacon 2). Wybrany profil jest pierwszy (startowy). W CA2RXU wybierz dwa pozostałe; w SP7UTO dostępne są wszystkie cztery typy. SSID -6 dla pociągu jest propozycją lokalną, nie standardem kolejowym APRS; ikonę określa symbol /=. Oryginał CA2RXU zapisuje 3 profile beacon, fork SP7UTO 4; oba mają 4 profile LoRa. Wszystkie cztery profile nowej konfiguracji początkowo mają wybrane parametry RF (434.855 SF9 CR4/7 BW125 lub 433.775 SF12 CR4/5 BW125, moc 10 dBm jako punkt startowy, nie zalecenie krajowe). Można edytować wszystkie. BLE/KISS opcjonalnie, nazwa urządzenia według pierwszego znaku, NMEA OFF; przy TNC bez GPS disableGPS=true. SmartBeacon parametry czasowe są wbudowane w firmware, wybór 0/1/2, bez fikcyjnych pól. Dostępna edycja beaconów, RF, Bluetooth, GPS/SmartBeaconing, ścieżki APRS, wyświetlacza, akumulatora, telemetrii, powiadomień/LED/buzzera, PTT, Winlink, WiFi AP. GPIO i napięcia wymagają weryfikacji dla sprzętu. Import lokalny zachowuje nieznane pola i hasła; jawne uzupełnianie brakujących pól, reset, maskowane podsumowanie różnic. Błędne znaki/spacje blokują eksport. Import nie konwertuje iGate do Trackera. Nazwy plików zależą od wybranego wariantu firmware (patrz migracja poniżej). Kopia przed Restore/Save; aplikacja mobilna [LoRa APRS](https://lora-aprs.pl/aplikacja-android) wybiera BLE/KISS. Generator nie dodaje zabezpieczeń TCP z iGate do firmware trackera; BLE może pozwalać na nadawanie. Generator nie łączy się z urządzeniem; testy sprzętowe oczekują. Starsze kopie o innej liczbie profili wymagają odrębnej migracji.

EN: Select iGate or Tracker at the top; edits are retained when switching. Tracker follows original CA2RXU JSON schema at the linked commit; no cross-device restore. New config supports Heltec V3/V3.1 GPS or no-GPS TNC (70 cm), or other board after checking hardware. Base callsign without SSID; bicycle -4 (symbol /b, SmartBeacon 1), runner -7 (/[ , 0), car -9 (/> , 2), train -6 (/=, 2). Select the startup profile and two distinct companions for CA2RXU; SP7UTO includes all four presets. SSID -6 is a suggested local choice, not a dedicated railway APRS standard; /= is the locomotive symbol. CA2RXU has 3 beacon profiles, SP7UTO has 4; both have 4 LoRa profiles. New RF profiles initially share selected local or upstream parameters, 10 dBm starting value, individually editable; not a universal band plan. Optional BLE/KISS, first callsign as device name, NMEA OFF, no-GPS TNC disables GPS. SmartBeacon timing presets are firmware-defined, not editable arbitrary intervals. All known fields editable: beacons, RF, Bluetooth, GPS, SmartBeaconing, path, display, battery, telemetry, notification, PTT, Winlink and WiFi AP. Verify GPIO and voltage on hardware. Local import preserves unknown fields/passwords, explicit fill/reset, masked diff, callsign and RF validation. Separate export filenames. Backup before Restore/Save. No firmware modification by the generator, no live device connection, no added BLE access control; physical tests pending. Nonstandard legacy array sizes require separate migration.

### SP7UTO Tracker — four slots / cztery profile

PL: Wybierz docelowy firmware: CA2RXU (3 profile) lub SP7UTO (4 profile, eksperymentalne). Czwarty profil jest widoczny w formularzu SP7UTO i automatycznie pokazuje pozostały typ. Import rozpoznaje liczbę profili; walidacja blokuje eksport niezgodny z wybranym firmware. Nie używaj czterech profili w oryginalnym CA2RXU. [Tracker fork](https://github.com/sp7uto/LoRa_APRS_Tracker/tree/feature/tracker-enhancements).

EN: Select CA2RXU (3 slots) or SP7UTO (4 slots, experimental). The fourth profile is visible in SP7UTO mode and shows the remaining preset. Import detects slot count; validation blocks export when the target count differs. Do not use four slots with upstream CA2RXU.

### Firmware variants and migration / Warianty firmware i migracja

PL: Wybór CA2RXU Original / SP7UTO Enhanced Fork jest odrębny od wyboru sprzętu. Rejestr możliwości w kodzie generatora rozdziela warianty; nie dodaje nieobsługiwanych pól do JSON. SP7UTO to gałąź eksperymentalna [feature/tracker-enhancements](https://github.com/sp7uto/LoRa_APRS_Tracker/tree/feature/tracker-enhancements), potwierdzona w [338578d](https://github.com/sp7uto/LoRa_APRS_Tracker/commit/338578df97741b589e04c4ded36b788235d5e8ca), a nie niezmodyfikowana main. Import sugeruje wariant na podstawie liczby profili, nie potwierdza zainstalowanego firmware. Aby migrować 3→4, wczytaj kopię, wybierz SP7UTO, wybierz dodatkowy typ i kliknij „Dodaj profil”. Znak bazowy pochodzi z pierwszego profilu; duplikat znaku blokowany. Dotychczasowe trzy profile, RF, hasła i nieznane pola pozostają bez zmian. 4→3 nie usuwa żadnych danych i blokuje eksport. Plik forka ma sufiks -SP7UTO.json; oryginał zachowuje dotychczasową nazwę. Nowe funkcje specyficzne dla forka należy dodać do rejestru po potwierdzeniu obsługi w firmware. Testy fizyczne wymagane.

EN: Firmware variant is separate from hardware. Capability registry supports only confirmed firmware features. SP7UTO targets the experimental feature branch at the linked commit, not unchanged main. Import suggests variant by slot count, not installed firmware detection. Explicit 3→4 migration: choose SP7UTO, select and append a distinct preset; base callsign from first profile, duplicate callsign blocked. All existing profiles, RF, credentials and unknown fields preserved. 4→3 never deletes data; mismatched export blocked. Fork exports end in -SP7UTO.json. Add future fork-specific fields only after verifying support in firmware. Hardware tests pending.

### Pociąg / Train

PL: Profil kolejowy wykorzystuje standardowy symbol lokomotywy `/=` (tabela `/`, kod `=`), istniejący profil SmartBeacon Car/Fast (2) i proponowany SSID -6. Nie zmienia częstotliwości ani parametrów wybranego profilu RF. Cztery typy w generatorze; CA2RXU ma trzy pozycje, SP7UTO cztery. EN: Train uses standard locomotive symbol `/=`, existing Car/Fast SmartBeacon (2), suggested SSID -6. No RF preset change. Four preset types; CA2RXU has three slots, SP7UTO four.

[APRS symbol table](https://www.aprspedia.com/doku.php?id=reference%3Aaprs_symbol_tables)

## Migracja CA2RXU → SP7UTO / Migration from CA2RXU to SP7UTO

PL: Wspólny [konfigurator](https://sp7uto.github.io/LoRa_APRS_Tools/config-generator/) pozwala wczytać oryginalny JSON CA2RXU i przygotować osobny plik dla eksperymentalnego forka SP7UTO. Nie zmienia pliku wejściowego ani firmware urządzenia. Wybierz właściwy typ urządzenia, zaimportuj kopię i ustaw docelowy firmware SP7UTO. 

EN: The shared [generator](https://sp7uto.github.io/LoRa_APRS_Tools/config-generator/) imports an original CA2RXU JSON and produces a separate file for the experimental SP7UTO fork. Neither the input file nor device firmware is changed. Select the matching device type, import its backup and choose SP7UTO as the target firmware.

| Typ / Device | Operacja / Action | Plik wynikowy / Output |
| --- | --- | --- |
| Tracker | Dodaj profil / Append profile (3 → 4) | `TrackerConfigurationModified-SP7UTO.json` |
| iGate | Migruj do SP7UTO — uzupełnij pola forka / Migrate to SP7UTO — add fork fields | `iGateConfigurationModified-SP7UTO.json` |

### Tracker: trzy → cztery profile / Three → four slots

PL: W trybie Tracker wczytaj kopię CA2RXU, wybierz sprzęt i SP7UTO Enhanced Fork, wybierz brakujący profil (np. pociąg) i kliknij **Dodaj profil**. Generator wyprowadza znak bazowy z pierwszego profilu, blokuje duplikat znaku i zachowuje pozostałe trzy profile, ich kolejność, parametry LoRa, hasła, GPS, BLE i nieznane klucze. Przykładowy czwarty profil: SP7UTO-6, symbol `/=`, SmartBeacon 2 (Car/Fast). Import sugeruje wariant według liczby profili, nie wykrywa firmware urządzenia. Sprawdź ustawienia, potwierdź RF/sprzęt, zweryfikuj konfigurację i pobierz JSON.

EN: In Tracker mode import the CA2RXU backup, select hardware and SP7UTO Enhanced Fork, choose a missing preset (e.g. train) and click **Append profile**. The generator derives the base callsign from the first profile, blocks duplicate callsigns, preserves the original three slots and their order, LoRa, passwords, GPS, BLE and unknown keys. Example fourth profile: SP7UTO-6, symbol `/=`, SmartBeacon 2 (Car/Fast). Import suggests the target by slot count, not actual device firmware. Review settings, confirm RF/hardware, validate and download JSON.

### iGate: uzupełnienie pól forka / Add fork fields

PL: W trybie iGate wczytaj kopię CA2RXU, wybierz SP7UTO Enhanced Fork i kliknij **Migruj do SP7UTO — uzupełnij pola forka**. Dodawane są tylko brakujące ustawienia; istniejące wartości nie są nadpisywane. Kolejna migracja nie powiela pól. Dotychczasowe sieci i ich kolejność, hasła, znak, pozycja, APRS-IS/passcode, TX, digi, MQTT i nieznane klucze pozostają zachowane w JSON. Jeśli nie ma sekcji TNC, generator dodaje ją z wartościami domyślnymi.

EN: In iGate mode import the CA2RXU backup, select SP7UTO Enhanced Fork and click **Migrate to SP7UTO — add fork fields**. Only missing settings are added, existing values are never overwritten. Repeated migration is idempotent. Networks and their order, credentials, callsign, position, APRS-IS/passcode, TX, digi, MQTT and unknown keys are retained in the JSON. If TNC is absent, the generator adds the default TNC section.

| Nowe pole / New field | Domyślnie / Default |
| --- | --- |
| `wifi.AP[].dhcp` | true |
| `wifi.AP[].ip`, `gateway`, `subnet`, `dns1`, `dns2` | Empty / Puste |
| `wifi.aprsFailover` | false |
| `tnc.tcpAllowlist` | Empty / Pusta |
| `tnc.tcpInjection` | false |
| `tnc.mqttStats` | false |

PL: Pusta lista IPv4 pozwala na odbiór przez klientów TCP w zaufanej sieci, nie na nadawanie. Dotychczasowy klient KISS TCP może utracić możliwość nadawania do czasu jawnego włączenia injection i wpisania jego adresu IPv4. Nie włączaj nowych funkcji automatycznie. Sprawdź różnice i przeprowadź walidację przed eksportem. W przypadku urządzeń RP2350/Ethernet ten tryb nie jest obsługiwany.

EN: Empty IPv4 allowlist permits TCP reception on a trusted network, not transmission. Existing KISS TCP clients may lose transmission capability until injection is explicitly enabled and their IPv4 addresses are listed. Do not automatically enable new features. Review differences and validate before export. RP2350/Ethernet backups are not supported by this mode.

### Bezpieczny import i powrót / Safe restore and rollback

PL: Zachowaj oryginalny JSON i firmware poza urządzeniem. Podsumowanie maskuje hasła, ale plik JSON zawiera je jawnie. Generator pracuje lokalnie i nie aktualizuje urządzenia. Przywracaj zmodyfikowany JSON tylko do odpowiedniego forka po weryfikacji sprzętowej; Restore → sprawdzenie → Save. Eksport czterech profili Trackera lub znanych pól iGate SP7UTO do CA2RXU jest blokowany; nie ma automatycznego usuwania danych. Powrót: oryginalny firmware i oryginalna kopia JSON. Zachowanie nieznanych pól przez generator nie gwarantuje ich zachowania przez firmware po Save. Test logiki generatora wykonano, fizyczne testy migracji pozostają wymagane.

EN: Keep the original JSON and firmware separately. Diff review masks passwords, but JSON stores them in plaintext. The generator runs locally and does not update the device. Restore the migrated JSON only to the matching fork after hardware verification; Restore → inspect → Save. Export of four tracker slots or known iGate fork fields to CA2RXU is blocked; no automatic destructive downgrade. Rollback uses original firmware and original JSON. Unknown fields preserved by the generator may be discarded by firmware on Save. Generator logic has been tested; physical migration tests are still required.

[Tracker Wiki](https://github.com/sp7uto/LoRa_APRS_Tracker/wiki) · [iGate Wiki](https://github.com/sp7uto/LoRa_APRS_iGate/wiki)

## Walidacja i bezpieczny eksport / Validation and safe export

PL: Przed eksportem sprawdź typ urządzenia, wersję firmware, parametry RF i sprzęt, poprawność znaku oraz podsumowanie różnic. Hasła są maskowane w podglądzie, lecz zapisane jawnie w JSON. Zachowaj kopię oryginalnej konfiguracji. Generator nie zapisuje nic na radiu; Restore i Save wykonujesz w panelu odpowiedniego urządzenia. Zgodność na sprzęcie pozostaje do potwierdzenia.

EN: Before export, verify device type, firmware variant, RF and hardware settings, callsign and the change summary. Passwords are masked in the review but stored in plaintext in JSON. Keep an original backup. The generator does not write to the radio; Restore and Save are separate actions in the matching device UI. Hardware validation remains pending.

### Walidacja znaku / Callsign input validation

PL: W polach Callsign i Tactical Callsign dozwolone są litery ASCII, cyfry i myślnik, bez spacji (także na początku i końcu), tabulatorów oraz niewidocznych znaków Unicode. Błędny znak nie jest automatycznie poprawiany. Panel odrzuca błędny import, a firmware odrzuca POST przed zmianą konfiguracji. Generator pozwala otworzyć wadliwą kopię, poprawić znak i dopiero wtedy wyeksportować JSON. Puste Tactical Callsign jest dopuszczalne. To kontrola znaków wejściowych, nie weryfikacja przydziału znaku ani pełna walidacja formatu APRS. Lista Managers nadal używa spacji jako separatorów. 

EN: Callsign and Tactical Callsign allow ASCII letters, digits and hyphens only; no whitespace, including tabs, leading/trailing spaces or invisible Unicode characters. No silent correction. The web UI rejects invalid restores and the firmware rejects invalid POSTs before modifying configuration. The generator permits repairing an invalid backup but blocks export until corrected. Empty Tactical Callsign is permitted. This is an input-character guard, not a callsign allocation or full APRS syntax check. Managers still use spaces as separators.

PL: Tracker: generator waliduje znak każdego profilu i blokuje eksport przy błędach. Opis odrzucania POST i Restore powyżej dotyczy zmodyfikowanego iGate, a nie wszystkich wersji Trackera.

EN: Tracker: the generator validates each profile callsign and blocks invalid exports. The POST/Restore behavior above refers to the modified iGate, not every tracker firmware.

## Home Assistant and AWTRIX / Home Assistant i AWTRIX

PL: Tylko w wariancie SP7UTO iGate: włącz MQTT na zaufanym brokerze i opcję `tnc.mqttStats`. Przykładowy topic bazowy: `lora`, znak SP7UTO-10; wynik: `lora/_tnc/SP7UTO-10/stats`. Dostosuj topic do istniejącego brokera. Nie zmieniaj działającej konfiguracji MQTT bez sprawdzenia ACL. Agregaty nie zawierają IP klientów ani treści wiadomości. Dane nie są retained, licznik od startu; brak danych przez 90 s oznacza unavailable (nie zero). Przykładowe pliki poniżej wymagają dostosowania identyfikatorów encji, MQTT i nazwy urządzenia AWTRIX. Automatyzacja alarmuje przy zatrzymaniu listenera lub braku danych przez 90 s i publikuje prosty licznik na AWTRIX; nie steruje radiem. Nie ma instalacji ani testów na rzeczywistym HA/AWTRIX.

EN: SP7UTO iGate only: enable MQTT on a trusted broker and `tnc.mqttStats`. Example base topic `lora`, callsign SP7UTO-10: `lora/_tnc/SP7UTO-10/stats`. Adapt to your broker and ACL. Aggregate data has no client IP or message contents, non-retained, counters reset at boot; expire after 90 s, never treat unavailable as zero. Example YAML requires adaptation of entity IDs, MQTT prefix and AWTRIX device name. Notification on listener stopped or missing updates and an AWTRIX counter; no radio control. Not deployed or hardware-tested.

- [Home Assistant MQTT sensors and automation examples](https://github.com/sp7uto/LoRa_APRS_iGate/blob/feature/wifi-network-management/docs/examples/tnc-home-assistant.yaml)
- [AWTRIX example automation](https://github.com/sp7uto/LoRa_APRS_iGate/blob/feature/wifi-network-management/docs/examples/tnc-awtrix.yaml)

Generator: in edit mode expand TNC, set exact client IPv4 addresses, opt in to TCP injection if needed, and enable MQTT stats only with configured MQTT. New configuration remains RX-only. The mobile preset resets TCP injection to OFF. Existing standard station TX and digipeater are unaffected. / W edytorze rozwiń TNC, podaj listę IPv4, jawnie zezwól na nadawanie TCP, opcjonalnie włącz MQTT. Nowa konfiguracja pozostaje RX-only; profil mobilny wyłącza nadawanie TCP, nie zmienia TX stacji.

## LoRa APRS Mobile App (Android) / Aplikacja mobilna

PL: Ta sama aplikacja mobilna może korzystać ze stacjonarnego iGate przez TCP/IP lub z przenośnego Trackera przez Bluetooth. Generator konfiguruje urządzenia radiowe, a aplikację należy skonfigurować osobno.

EN: The same mobile app can use a fixed iGate over TCP/IP or a portable tracker over Bluetooth. The generator configures the radio; configure the app separately.

### iGate — KISS TCP

PL: W generatorze dostępny jest opcjonalny profil KISS TCP. Nowa konfiguracja nadal jest RX-only. Przy imporcie użyj „Ustaw KISS TCP dla aplikacji”: zachowuje rolę, TX, parametry RF, beacon, Wi-Fi i APRS-IS, ustawia `tnc.enableServer=true`, `tnc.kissProtocol=true`, `tnc.acceptOwn=false`, `tnc.aprsBridgeActive=false`. Istniejący Serial pozostaje bez zmian, ale protokół jest wspólny. Wymagane Normal Mode (0) i LoRa RX. W SP7UTO nadawanie klienta TCP wymaga aktywnego TX, TCP Injection oraz jawnej listy IPv4. W CA2RXU każdy klient z dostępem może nadawać przy aktywnym TX. Port 8001 jest stały. Generator wymaga potwierdzenia zaufanej LAN/VPN przy włączeniu/zmianie dostępu. Nie przekierowywać portu 8001 do Internetu: brak uwierzytelniania i TLS. Znak/SSID aplikacji dobierz zgodnie z dokumentacją aplikacji i faktyczną rolą urządzenia. Profil pozostawia Accept own frames OFF; jeśli używasz tego samego znaku co iGate, sprawdź wpływ tej opcji na odbiór i potwierdzenia ACK. W aplikacji wybierz TCP/IP, podaj rzeczywisty adres IP bramki i port 8001. Dla DHCP sprawdź IP na urządzeniu; statyczne IP są wyświetlane w podsumowaniu. Nie zakładaj, że po zmianie AP adres się nie zmieni. APRS Bridge jest opcjonalny i przekazuje ruch APRS-IS do TNC oraz ramki klienta do APRS-IS; nie zastępuje Messages to RF. Profil pozostawia Bridge OFF, nie zmienia Messages to RF. Brak automatycznego połączenia, konfiguracji APK lub testu sprzętu. Funkcje specyficzne dla SQ2CPA nie są gwarantowane przez CA2RXU.

EN: Optional TCP KISS preset. New configs remain RX-only. Imported configs retain station role, TX, radio, beacon, Wi-Fi and APRS-IS; the preset sets `tnc.enableServer=true`, `tnc.kissProtocol=true`, `tnc.acceptOwn=false`, `tnc.aprsBridgeActive=false`. Existing serial enable stays unchanged; TCP and serial share framing. Requires Normal Mode (0) and LoRa RX. In SP7UTO client RF transmission requires TX, explicit TCP Injection and a nonempty IPv4 allowlist. In CA2RXU any connected client can transmit with TX enabled. Fixed port 8001, no authentication/TLS: trusted LAN or restricted VPN only, never public port forwarding. Choose the app callsign/SSID according to the app documentation and actual device role. The preset leaves Accept own frames OFF; if using the iGate callsign, verify its effect on reception and ACKs. Select TCP/IP in the app, enter the actual device IP and port 8001. DHCP needs lookup on the device; static addresses appear in the summary. IP may change on Wi-Fi failover. APRS Bridge is optional and sends APRS-IS traffic to TNC and client frames to APRS-IS; it is not Messages to RF. Preset leaves Bridge OFF and does not change Messages to RF. No APK configuration, automatic connection or hardware testing; SQ2CPA-specific features are not guaranteed.

### Tracker — BLE / KISS

PL: W trybie Trackera wybierz opcję BLE + KISS lub zastosuj profil BLE/KISS w edytorze. Generator włącza Bluetooth, BLE oraz KISS i wyłącza NMEA. W aplikacji wybierz połączenie BLE oraz KISS i znak odpowiadający wybranemu profilowi trackera. Heltec V3/V3.1 nie obsługuje Bluetooth Classic. Tracker z GPS może nadal nadawać własne beacony niezależnie od aplikacji. Interfejs BLE może umożliwiać nadawanie ramek; zabezpieczenia TCP z forka iGate nie dotyczą Trackera. Zgodność konkretnej aplikacji z BLE oraz ACK wymaga testów.

EN: Select BLE + KISS when creating a tracker configuration or apply the BLE/KISS preset in the editor. It enables Bluetooth, BLE and KISS, disables NMEA. In the app choose BLE and KISS and the callsign of the selected tracker profile. Heltec V3/V3.1 does not support Bluetooth Classic. GPS trackers may continue autonomous beacons. BLE may allow originating RF frames; iGate TCP access controls do not apply to the tracker. Actual app BLE compatibility and ACK behavior require testing.

- [CA2RXU Tracker BLE implementation](https://github.com/richonguzman/LoRa_APRS_Tracker/blob/main/src/ble_utils.cpp)
- [SP7UTO iGate TNC implementation](https://github.com/sp7uto/LoRa_APRS_iGate/blob/feature/wifi-network-management/src/tnc_utils.cpp)

### Oficjalne źródła aplikacji / Official app sources

- [Oficjalna strona / Official app page](https://lora-aprs.pl/aplikacja-android)
- [Pobieranie / Official download](https://app.lora-aprs.pl/download)
- [Dokumentacja / App documentation](https://wiki.lora-aprs.pl/lora_aprs_mobile_app/index/)

PL: Odnośniki prowadzą do niezależnego projektu aplikacji, nie do jej kodu źródłowego w naszym repozytorium. EN: These links point to independent app distribution and documentation, not to application source code in our repository.

## Źródło aplikacji i podziękowania / App source and acknowledgements

**PL:** LoRa APRS App jest niezależną aplikacją projektu [LoRa-APRS.pl](https://lora-aprs.pl/aplikacja-android), a nie częścią forka SP7UTO ani aplikacją stworzoną przez CA2RXU. Dziękujemy **SQ2CPA i SP2ATJ**, wymienionym jako autorzy serwisu LoRa-APRS.pl, oraz wszystkim twórcom i współpracownikom projektu za rozwój aplikacji, dokumentacji i polskiej sieci LoRa APRS. Wyrazy uznania za udostępnienie interfejsu standardowego KISS, który umożliwia współpracę z innymi rozwiązaniami krótkofalarskimi. Dziękujemy również Ricardo Guzmánowi (CA2RXU) za oryginalne firmware iGate/Digipeater oraz Tracker, na których opierają się nasze forki. 73!

**EN:** LoRa APRS App is an independent application from the [LoRa-APRS.pl project](https://lora-aprs.pl/aplikacja-android), not part of the SP7UTO fork or an app developed by CA2RXU. We thank **SQ2CPA and SP2ATJ**, credited as authors of the LoRa-APRS.pl website, and all project developers and contributors for advancing the app, its documentation and the Polish LoRa APRS network. We appreciate the use of standard KISS, enabling interoperability with other amateur radio solutions. We also thank Ricardo Guzmán (CA2RXU) for the original iGate/Digipeater and Tracker firmware on which our forks are based. 73!

- [Oryginalny iGate / Original iGate – CA2RXU](https://github.com/richonguzman/LoRa_APRS_iGate)
- [Oryginalny Tracker / Original Tracker – CA2RXU](https://github.com/richonguzman/LoRa_APRS_Tracker)

## Profile radiowe / RF profiles (SP7UTO)

PL: WebUI → LoRa → Default LoRa profile. Cztery edytowalne sloty EU (433775000/SF12/CR5), PL (434855000/SF9/CR7), UK (439912500/SF12/CR5) i CUSTOM. Presety 125 kHz, 10 dBm, osobne RX/TX; sprawdź pasmo i sprzęt. Przy migracji CUSTOM przejmuje dokładnie dotychczasowe parametry i pozostaje aktywny. Wybierz slot, edytuj nazwę (1–16 ASCII: litery/cyfry/-/_) oraz RX/TX, następnie pozostaw wybrany profil startowy i Save. Zmiana parametrów wymaga potwierdzenia i restartu. RX/TX enable i CAD pozostają globalne. Klucz `rfProfiles` zawiera selected (1–4) i profiles (4 obiekty); legacy `lora` jest aktywnym odzwierciedleniem wybranego slotu. Niespójny bank nie przestroi iGate automatycznie: bieżący lora trafia do CUSTOM. Nie jest to wielokanałowy odbiornik. Nie zmieniaj działającej bramki bez kopii i testu sprzętu.

EN: WebUI → LoRa → Default LoRa profile. Four editable EU, PL, UK and CUSTOM slots, separate RX/TX, 125 kHz and 10 dBm presets. Legacy migration captures the exact active parameters in CUSTOM and keeps it selected. Select/edit the label (1–16 ASCII letters/digits/-/_), RX/TX, then leave the desired boot slot selected and Save. RF parameter changes require confirmation and reboot. RX/TX enable and CAD remain global. `rfProfiles.selected` (1–4) and four `profiles` mirror the active legacy `lora` parameters; inconsistent banks fall back to existing settings in CUSTOM rather than retuning. One active channel only; verify hardware band and rollback before use.
