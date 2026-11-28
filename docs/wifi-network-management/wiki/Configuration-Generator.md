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
