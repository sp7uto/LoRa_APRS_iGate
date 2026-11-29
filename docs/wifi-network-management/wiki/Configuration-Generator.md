# Generator konfiguracji / Configuration Generator

[**Uruchom generator / Launch configuration generator**](https://sp7uto.github.io/LoRa_APRS_iGate/config-generator/) — GitHub Pages (requires activation / wymaga aktywacji).

[Standalone HTML / Samodzielny HTML](https://github.com/sp7uto/LoRa_APRS_iGate/blob/feature/wifi-network-management/docs/config-generator/index.html) — use Download raw file and open locally. / Pobierz surowy plik i otwórz lokalnie.

## PL
Tryb nowej konfiguracji obsługuje bramki ESP32 RX-only (Heltec V3/V3.1). Podaj znak -10, własny passcode APRS-IS, pozycję, sieć Wi-Fi oraz profil radiowy odpowiadający trackerom. Zaawansowane ustawienia są opcjonalne; hasła Auto AP, WWW i OTA są generowane lokalnie i zapisane w JSON. Generator nie przechowuje ani nie wysyła danych. Pozycja i znak będą publiczne po uruchomieniu APRS-IS. Najpierw zachowaj kopię konfiguracji urządzenia, następnie w konfiguratorze wybierz Restore, wskaż JSON, sprawdź wszystkie ustawienia i dopiero wtedy Save. W trybie nowej konfiguracji JSON zastępuje konfigurację; do zachowania istniejących wartości użyj trybu importu opisanego niżej. Nie wgrywaj go do produkcyjnej bramki przed testami. W trybie nowej konfiguracji TX, RF beacon i digipeater są wyłączone.

## EN
New configuration mode creates ESP32 RX-only iGate configurations for Heltec V3/V3.1. Enter callsign -10, your APRS-IS passcode, position, Wi-Fi and a matching radio profile. Advanced settings are optional; recovery AP, web and OTA passwords are generated locally and stored in the JSON. No storage or transmission of form data. Callsign and location become public when APRS-IS is used. Back up the device first, use Restore in its web UI, select the JSON, inspect all settings, then Save. New configuration mode replaces the configuration; to preserve existing settings use import below. No production installation before hardware tests. In new configuration mode TX, RF beacons and digipeater remain off.

GitHub Pages: planned URL [Configuration Generator](https://sp7uto.github.io/LoRa_APRS_iGate/config-generator/) — requires Pages activation (development branch, /docs). / Wymaga aktywacji Pages (gałąź rozwojowa, /docs).

## Import i edycja kopii / Import and edit a backup

PL: Wczytaj istniejący JSON przyciskiem **Wczytaj istniejący JSON**. Oryginał i niezmienione pola pozostają zachowane, także hasła i nieznane klucze. Przycisk uzupełniania Wi-Fi dodaje tylko brakujące pola DHCP/static i APRS-IS failover (bez nadpisania istniejących). Można zmieniać kolejność AP, parametry radiowe i pozostałe znane ustawienia; brakujące pola są oznaczone. Profile RX-only, RX/TX, WIDE1, WIDE2, samodzielny WIDE1 i awaryjny digi są opcjonalne i wymagają świadomego zastosowania. Przed eksportem sprawdź różnice (hasła zamaskowane). Zmiana ustawień nadawania wymaga potwierdzenia. Eksport to osobny plik JSON; nie zapisuje nic na urządzeniu. Nieznane klucze zachowuje generator, ale firmware może je ignorować lub usunąć po zapisaniu. Nie importować pliku innego urządzenia, np. trackera lub RP2350 Ethernet. Test na fizycznym urządzeniu nadal wymagany.

EN: Import an existing iGate JSON with **Import existing JSON**. Original and untouched values, passwords and unknown keys remain intact. Wi-Fi upgrade adds missing DHCP/static and APRS-IS failover keys only. Edit priority, radio and other known settings; missing fields are marked. Optional RX-only, RX/TX, WIDE1, WIDE2, standalone WIDE1 and backup digi profiles require explicit application. Review masked differences and confirm RF changes before export. Export is a separate JSON, not a device write. Unknown keys are preserved by the generator, but firmware may discard them on Save. Tracker and RP2350 Ethernet backups are unsupported. Hardware testing still required.

## Współrzędne / Coordinates

W obu trybach / Both modes: DD (decimal degrees), DDM (degrees and decimal minutes), DMS (degrees, minutes, seconds) and APRS compact with hemisphere. Dot or comma, N/S/E/W prefix or suffix, signed decimal degrees, spaces or colons. / Kropka lub przecinek, kierunek przed lub po liczbie, znak +/−, spacje lub dwukropki.

| Format | Latitude | Longitude |
| --- | --- | --- |
| DD | 51.590333 | 18.737 |
| DD with comma | 51,590333 | 18,737 |
| DDM | 51°35.42′ N | 18°44.22′ E |
| DMS | 51°35′25.2″ N | 18°44′13.2″ E |
| APRS | 5135.42N | 01844.22E |

All edited coordinates are exported as numeric WGS84 decimal degrees; S/W negative. Invalid ranges, minutes or seconds ≥60, conflicting sign/direction or wrong hemisphere are rejected. Untouched imported coordinates are preserved. / Eksport edytowanych współrzędnych w liczbowych stopniach dziesiętnych WGS84; S/W ujemne. Błędne zakresy, minuty/sekundy ≥60 i sprzeczne kierunki odrzucane. Nieedytowane współrzędne importu pozostają bez zmian.

## Walidacja znaku / Callsign input validation

PL: W polach Callsign i Tactical Callsign dozwolone są litery ASCII, cyfry i myślnik, bez spacji (także na początku i końcu), tabulatorów oraz niewidocznych znaków Unicode. Błędny znak nie jest automatycznie poprawiany. Panel odrzuca błędny import, a firmware odrzuca POST przed zmianą konfiguracji. Generator pozwala otworzyć wadliwą kopię, poprawić znak i dopiero wtedy wyeksportować JSON. Puste Tactical Callsign jest dopuszczalne. To kontrola znaków wejściowych, nie weryfikacja przydziału znaku ani pełna walidacja formatu APRS. Lista Managers nadal używa spacji jako separatorów. 

EN: Callsign and Tactical Callsign allow ASCII letters, digits and hyphens only; no whitespace, including tabs, leading/trailing spaces or invisible Unicode characters. No silent correction. The web UI rejects invalid restores and the firmware rejects invalid POSTs before modifying configuration. The generator permits repairing an invalid backup but blocks export until corrected. Empty Tactical Callsign is permitted. This is an input-character guard, not a callsign allocation or full APRS syntax check. Managers still use spaces as separators.

## LoRa APRS Mobile App (Android) / Aplikacja mobilna

PL: W generatorze dostępny jest opcjonalny profil KISS TCP. Nowa konfiguracja nadal jest RX-only. Przy imporcie użyj „Ustaw KISS TCP dla aplikacji”: zachowuje rolę, TX, parametry RF, beacon, Wi-Fi i APRS-IS, ustawia `tnc.enableServer=true`, `tnc.kissProtocol=true`, `tnc.acceptOwn=false`, `tnc.aprsBridgeActive=false`. Istniejący Serial pozostaje bez zmian, ale protokół jest wspólny. Wymagane Normal Mode (0) i LoRa RX. Przy aktywnym TX klient może nadawać. Port 8001 jest stały. Generator wymaga potwierdzenia zaufanej LAN/VPN przy włączeniu/zmianie dostępu. Nie przekierowywać portu 8001 do Internetu: brak uwierzytelniania i TLS. Użyj osobnego znaku/SSID aplikacji, nie znaku iGate ani aktywnego trackera. W aplikacji wybierz TCP/IP, podaj rzeczywisty adres IP bramki i port 8001. Dla DHCP sprawdź IP na urządzeniu; statyczne IP są wyświetlane w podsumowaniu. Nie zakładaj, że po zmianie AP adres się nie zmieni. APRS Bridge jest opcjonalny i przekazuje ruch APRS-IS do TNC oraz ramki klienta do APRS-IS; nie zastępuje Messages to RF. Profil pozostawia Bridge OFF, nie zmienia Messages to RF. Brak automatycznego połączenia, konfiguracji APK lub testu sprzętu. Funkcje specyficzne dla SQ2CPA nie są gwarantowane przez CA2RXU.

EN: Optional TCP KISS preset. New configs remain RX-only. Imported configs retain station role, TX, radio, beacon, Wi-Fi and APRS-IS; the preset sets `tnc.enableServer=true`, `tnc.kissProtocol=true`, `tnc.acceptOwn=false`, `tnc.aprsBridgeActive=false`. Existing serial enable stays unchanged; TCP and serial share framing. Requires Normal Mode (0) and LoRa RX. If TX is enabled, clients can transmit. Fixed port 8001, no authentication/TLS: trusted LAN or restricted VPN only, never public port forwarding. Use a separate app callsign/SSID, not the gateway or an active tracker. Select TCP/IP in the app, enter the actual device IP and port 8001. DHCP needs lookup on the device; static addresses appear in the summary. IP may change on Wi-Fi failover. APRS Bridge is optional and sends APRS-IS traffic to TNC and client frames to APRS-IS; it is not Messages to RF. Preset leaves Bridge OFF and does not change Messages to RF. No APK configuration, automatic connection or hardware testing; SQ2CPA-specific features are not guaranteed.

- [LoRa APRS App](https://lora-aprs.pl/aplikacja-android)
- [Official app documentation](https://wiki.lora-aprs.pl/lora_aprs_mobile_app/index/)
- [CA2RXU fork TNC implementation](https://github.com/sp7uto/LoRa_APRS_iGate/blob/feature/wifi-network-management/src/tnc_utils.cpp)

### Źródło aplikacji i podziękowania / App source and acknowledgements

**PL:** LoRa APRS App jest niezależną aplikacją projektu [LoRa-APRS.pl](https://lora-aprs.pl/aplikacja-android), a nie częścią forka SP7UTO ani aplikacją stworzoną przez CA2RXU. Dziękujemy **SQ2CPA i SP2ATJ**, wymienionym jako autorzy serwisu LoRa-APRS.pl, oraz wszystkim twórcom i współpracownikom projektu za rozwój aplikacji, dokumentacji i polskiej sieci LoRa APRS. Wyrazy uznania za udostępnienie interfejsu standardowego KISS, który umożliwia współpracę z innymi rozwiązaniami krótkofalarskimi. Dziękujemy również Ricardo Guzmánowi (CA2RXU) za oryginalny firmware iGate/Digipeater, na którym opiera się nasz fork. 73!

**EN:** LoRa APRS App is an independent application from the [LoRa-APRS.pl project](https://lora-aprs.pl/aplikacja-android), not part of the SP7UTO fork or an app developed by CA2RXU. We thank **SQ2CPA and SP2ATJ**, credited as authors of the LoRa-APRS.pl website, and all project developers and contributors for advancing the app, its documentation and the Polish LoRa APRS network. We appreciate the use of standard KISS, enabling interoperability with other amateur radio solutions. We also thank Ricardo Guzmán (CA2RXU) for the original iGate/Digipeater firmware on which this fork is based. 73!

- [Oficjalna strona aplikacji / Official app page](https://lora-aprs.pl/aplikacja-android)
- [Oficjalne pobieranie / Official download](https://app.lora-aprs.pl/download)
- [Dokumentacja aplikacji / App documentation](https://wiki.lora-aprs.pl/lora_aprs_mobile_app/index/)
- [Oryginalny firmware / Original firmware – CA2RXU](https://github.com/richonguzman/LoRa_APRS_iGate)

PL: Powyższe odnośniki prowadzą do oficjalnych źródeł dystrybucji i dokumentacji aplikacji; nie oznaczają, że jej kod źródłowy znajduje się w naszym repozytorium. EN: These links point to official app distribution and documentation, not to application source code in our repository.


## Home Assistant and AWTRIX / Home Assistant i AWTRIX

PL: Włącz MQTT na zaufanym brokerze i opcję `tnc.mqttStats`. Przykładowy topic bazowy: `lora`, znak SP7UTO-10; wynik: `lora/_tnc/SP7UTO-10/stats`. Dostosuj topic do istniejącego brokera. Nie zmieniaj działającej konfiguracji MQTT bez sprawdzenia ACL. Agregaty nie zawierają IP klientów ani treści wiadomości. Dane nie są retained, licznik od startu; brak danych przez 90 s oznacza unavailable (nie zero). Przykładowe pliki poniżej wymagają dostosowania identyfikatorów encji, MQTT i nazwy urządzenia AWTRIX. Automatyzacja alarmuje przy zatrzymaniu listenera lub braku danych przez 90 s i publikuje prosty licznik na AWTRIX; nie steruje radiem. Nie ma instalacji ani testów na rzeczywistym HA/AWTRIX.

EN: Enable MQTT on a trusted broker and `tnc.mqttStats`. Example base topic `lora`, callsign SP7UTO-10: `lora/_tnc/SP7UTO-10/stats`. Adapt to your broker and ACL. Aggregate data has no client IP or message contents, non-retained, counters reset at boot; expire after 90 s, never treat unavailable as zero. Example YAML requires adaptation of entity IDs, MQTT prefix and AWTRIX device name. Notification on listener stopped or missing updates and an AWTRIX counter; no radio control. Not deployed or hardware-tested.

- [Home Assistant MQTT sensors and automation examples](https://github.com/sp7uto/LoRa_APRS_iGate/blob/feature/wifi-network-management/docs/examples/tnc-home-assistant.yaml)
- [AWTRIX example automation](https://github.com/sp7uto/LoRa_APRS_iGate/blob/feature/wifi-network-management/docs/examples/tnc-awtrix.yaml)

Generator: in edit mode expand TNC, set exact client IPv4 addresses, opt in to TCP injection if needed, and enable MQTT stats only with configured MQTT. New configuration remains RX-only. The mobile preset resets TCP injection to OFF. Existing standard station TX and digipeater are unaffected. / W edytorze rozwiń TNC, podaj listę IPv4, jawnie zezwól na nadawanie TCP, opcjonalnie włącz MQTT. Nowa konfiguracja pozostaje RX-only; profil mobilny wyłącza nadawanie TCP, nie zmienia TX stacji.

## Unified iGate / Tracker generator / Wspólny generator iGate i Tracker

PL: Na górze generatora wybierz typ urządzenia. Tryb iGate zachowuje dotychczasowe możliwości, a Tracker obsługuje oryginalny schemat CA2RXU sprawdzony w [commicie 971d5b4](https://github.com/richonguzman/LoRa_APRS_Tracker/tree/971d5b4aad9202eb5dfcc5349dddd51cf2b71261). Nie wgrywaj pliku jednego typu do drugiego. Przełączanie nie kasuje edycji. Nowy tracker: wybierz Heltec V3/V3.1 GPS lub TNC bez GPS (70 cm), albo inną płytkę po weryfikacji pasma i GPIO; podaj znak bazowy bez SSID. Profile: rower -4 (symbol /b, SmartBeacon 1), biegacz -7 (/[ , SmartBeacon 0), samochód -9 (/> , SmartBeacon 2), pociąg -6 (symbol /=, SmartBeacon 2). Wybrany jest pierwszy, startowy; dwa pozostałe profile wybiera użytkownik spośród czterech typów. SSID -6 dla pociągu jest propozycją lokalną, nie standardem kolejowym APRS; ikonę określa symbol /=. Oryginał CA2RXU zapisuje 3 profile beacon, fork SP7UTO 4; oba mają 4 profile LoRa. Wszystkie cztery profile nowej konfiguracji początkowo mają wybrane parametry RF (434.855 SF9 CR4/7 BW125 lub 433.775 SF12 CR4/5 BW125, moc 10 dBm jako punkt startowy, nie zalecenie krajowe). Można edytować wszystkie. BLE/KISS opcjonalnie, nazwa urządzenia według pierwszego znaku, NMEA OFF; przy TNC bez GPS disableGPS=true. SmartBeacon parametry czasowe są wbudowane w firmware, wybór 0/1/2, bez fikcyjnych pól. Dostępna edycja beaconów, RF, Bluetooth, GPS/SmartBeaconing, ścieżki APRS, wyświetlacza, akumulatora, telemetrii, powiadomień/LED/buzzera, PTT, Winlink, WiFi AP. GPIO i napięcia wymagają weryfikacji dla sprzętu. Import lokalny zachowuje nieznane pola i hasła; jawne uzupełnianie brakujących pól, reset, maskowane podsumowanie różnic. Błędne znaki/spacje blokują eksport. Import nie konwertuje iGate do Trackera. Pliki: TrackerConfigurationBackup.json i TrackerConfigurationModified.json. Kopia przed Restore/Save; aplikacja mobilna [LoRa APRS](https://lora-aprs.pl/aplikacja-android) wybiera BLE/KISS. Generator nie dodaje zabezpieczeń TCP z iGate do firmware trackera; BLE może pozwalać na nadawanie. Generator nie łączy się z urządzeniem; testy sprzętowe oczekują. Starsze kopie o innej liczbie profili wymagają odrębnej migracji.

EN: Select iGate or Tracker at the top; edits are retained when switching. Tracker follows original CA2RXU JSON schema at the linked commit; no cross-device restore. New config supports Heltec V3/V3.1 GPS or no-GPS TNC (70 cm), or other board after checking hardware. Base callsign without SSID; bicycle -4 (symbol /b, SmartBeacon 1), runner -7 (/[ , 0), car -9 (/> , 2), train -6 (/=, 2). Select the startup profile and two distinct companion profiles from the four presets. SSID -6 is a suggested local choice, not a dedicated railway APRS standard; /= is the locomotive symbol. CA2RXU has 3 beacon profiles, SP7UTO has 4; both have 4 LoRa profiles. New RF profiles initially share selected local or upstream parameters, 10 dBm starting value, individually editable; not a universal band plan. Optional BLE/KISS, first callsign as device name, NMEA OFF, no-GPS TNC disables GPS. SmartBeacon timing presets are firmware-defined, not editable arbitrary intervals. All known fields editable: beacons, RF, Bluetooth, GPS, SmartBeaconing, path, display, battery, telemetry, notification, PTT, Winlink and WiFi AP. Verify GPIO and voltage on hardware. Local import preserves unknown fields/passwords, explicit fill/reset, masked diff, callsign and RF validation. Separate export filenames. Backup before Restore/Save. No firmware modification by the generator, no live device connection, no added BLE access control; physical tests pending. Nonstandard legacy array sizes require separate migration.

- [Generator](https://sp7uto.github.io/LoRa_APRS_iGate/config-generator/)
- [CA2RXU Tracker source](https://github.com/richonguzman/LoRa_APRS_Tracker)
- [LoRa APRS Android project](https://lora-aprs.pl/aplikacja-android) — thanks to SQ2CPA, SP2ATJ and all contributors; tracker and iGate firmware by Ricardo Guzmán CA2RXU.

### Pociąg / Train

PL: Profil kolejowy wykorzystuje standardowy symbol lokomotywy ` /= ` (tabela `/`, kod `=`), istniejący profil SmartBeacon Car/Fast (2) i proponowany SSID -6. Nie zmienia częstotliwości ani parametrów wybranego profilu RF. Cztery typy w generatorze; CA2RXU ma trzy pozycje, SP7UTO cztery. EN: Train uses standard locomotive symbol `/=`, existing Car/Fast SmartBeacon (2), suggested SSID -6. No RF preset change. Four preset types; CA2RXU has three slots, SP7UTO four.

[APRS symbol table](https://www.aprspedia.com/doku.php?id=reference%3Aaprs_symbol_tables)

## SP7UTO Tracker — four slots / cztery profile

PL: Wybierz docelowy firmware: CA2RXU (3 profile) lub SP7UTO (4 profile, eksperymentalne). Czwarty profil jest widoczny w formularzu SP7UTO i automatycznie pokazuje pozostały typ. Import rozpoznaje liczbę profili; walidacja blokuje eksport niezgodny z wybranym firmware. Nie używaj czterech profili w oryginalnym CA2RXU. [Tracker fork](https://github.com/sp7uto/LoRa_APRS_Tracker/tree/feature/tracker-enhancements).

EN: Select CA2RXU (3 slots) or SP7UTO (4 slots, experimental). The fourth profile is visible in SP7UTO mode and shows the remaining preset. Import detects slot count; validation blocks export when the target count differs. Do not use four slots with upstream CA2RXU.

### Firmware variants and migration / Warianty firmware i migracja

PL: Wybór CA2RXU Original / SP7UTO Enhanced Fork jest odrębny od wyboru sprzętu. Rejestr możliwości w kodzie generatora rozdziela warianty; nie dodaje nieobsługiwanych pól do JSON. SP7UTO to gałąź eksperymentalna [feature/tracker-enhancements](https://github.com/sp7uto/LoRa_APRS_Tracker/tree/feature/tracker-enhancements), potwierdzona w [338578d](https://github.com/sp7uto/LoRa_APRS_Tracker/commit/338578df97741b589e04c4ded36b788235d5e8ca), a nie niezmodyfikowana main. Import sugeruje wariant na podstawie liczby profili, nie potwierdza zainstalowanego firmware. Aby migrować 3→4, wczytaj kopię, wybierz SP7UTO, wybierz dodatkowy typ i kliknij „Dodaj profil”. Znak bazowy pochodzi z pierwszego profilu; duplikat znaku blokowany. Dotychczasowe trzy profile, RF, hasła i nieznane pola pozostają bez zmian. 4→3 nie usuwa żadnych danych i blokuje eksport. Plik forka ma sufiks -SP7UTO.json; oryginał zachowuje dotychczasową nazwę. Nowe funkcje specyficzne dla forka należy dodać do rejestru po potwierdzeniu obsługi w firmware. Testy fizyczne wymagane.

EN: Firmware variant is separate from hardware. Capability registry supports only confirmed firmware features. SP7UTO targets the experimental feature branch at the linked commit, not unchanged main. Import suggests variant by slot count, not installed firmware detection. Explicit 3→4 migration: choose SP7UTO, select and append a distinct preset; base callsign from first profile, duplicate callsign blocked. All existing profiles, RF, credentials and unknown fields preserved. 4→3 never deletes data; mismatched export blocked. Fork exports end in -SP7UTO.json. Add future fork-specific fields only after verifying support in firmware. Hardware tests pending.
