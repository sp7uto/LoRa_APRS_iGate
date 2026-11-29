# Konfiguracja / Configuration


![Original CA2RXU Web UI menu](images/ca2rxu/web-menu.png)

*Menu oryginalnego firmware; nowe pola IPv4 i failover opisano niżej / Upstream menu; new fork settings are described below — [CA2RXU upstream](https://github.com/richonguzman/LoRa_APRS_iGate).*

PL: Connectivity → WiFi Access → Add network. Wpisz SSID i hasło. Wybierz DHCP lub Static IPv4. W trybie statycznym podaj wolny adres urządzenia, maskę, bramę i DNS1; DNS2 jest opcjonalny. Brama musi leżeć w tej samej podsieci. Move up / Move down ustala kolejność prób. Zachowaj Auto AP jako drogę odzyskania.

EN: Connectivity → WiFi Access → Add network. Enter SSID and passphrase, then DHCP or Static IPv4. For static addressing supply an unused IP, subnet mask, gateway and primary DNS; secondary DNS is optional. Gateway must be on the same subnet. Use Move up / Move down to set connection order. Keep Auto AP enabled for recovery.

Example only / Przykład (nie kopiować bez sprawdzenia): 192.168.2.50, 255.255.255.0, gateway 192.168.2.1, DNS 9.9.9.9.

## Experimental APRS-IS WiFi failover

PL: Domyślnie OFF. Włączenie jest opcjonalne po testach podstawowych. Wymaga minimum dwóch SSID, aktywnego APRS-IS i wyłączonego Backup Digi. Szczegóły: [Network Failover](Network-Failover).

EN: Default OFF. Enable only after basic connectivity tests. Requires at least two SSIDs, active APRS-IS and backup digi disabled. See [Network Failover](Network-Failover).

## 📸 Nowe pola AP / New AP settings

Zrzuty wygenerowane automatycznie z kodu konfiguratora, z fikcyjnymi danymi. Nie są to zrzuty pracującego urządzenia. / Screenshots rendered automatically from the configuration source with fictional example data, not captured from a live device.

### DHCP

![DHCP profile](images/sp7uto/ap-dhcp.png)

PL: W trybie DHCP pola statycznego IPv4 są ukryte. / EN: Static IPv4 fields are hidden in DHCP mode.

### Static IPv4

![Static IPv4 profile](images/sp7uto/ap-static-ipv4.png)

PL: IP address, Default gateway, Subnet mask i Primary DNS są wymagane; Secondary DNS jest opcjonalne. / EN: IP address, Default gateway, Subnet mask and Primary DNS are required; Secondary DNS is optional.

### Priorytety i failover / Priorities and failover

![Two AP profiles and Auto AP failover](images/sp7uto/ap-priority-failover.png)

PL: Move up i Move down ustalają kolejność; opcjonalny failover APRS-IS i Auto AP są osobnymi funkcjami. / EN: Move up and Move down set priority; optional APRS-IS failover and Auto AP are separate functions.

## Generator konfiguracji / Configuration Generator

[Offline RX-only configuration generator](Configuration-Generator) — creates a complete JSON for Restore; no device access. / Tworzy kompletny JSON, bez łączenia z urządzeniem.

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


## TNC TCP access control / Kontrola dostępu TNC TCP

PL: `tnc.tcpAllowlist` przyjmuje do 16 różnych IPv4 rozdzielonych spacjami, bez CIDR. Pusta lista pozwala odbierać z zaufanej sieci; niepusta ogranicza połączenia. `tnc.tcpInjection` domyślnie OFF. Wysyłanie ramek klienta do RF/APRS-IS wymaga włączenia opcji i niepustej listy. Normalne TX iGate/digi i Serial bez zmian. Starsza konfiguracja po aktualizacji wymaga świadomego ponownego włączenia wysyłania TCP. IP nie jest uwierzytelnianiem: tylko zaufana LAN/VPN, bez publicznego portu 8001. ESP32 i RP2350. Testy sprzętowe wymagane.

EN: Up to 16 distinct IPv4 addresses separated by spaces, no CIDR. Empty `tnc.tcpAllowlist` allows receive clients, nonempty restricts connections. `tnc.tcpInjection` defaults OFF; TCP-originated RF/APRS-IS requires explicit opt-in and nonempty valid list. Normal iGate/digi TX and serial are unchanged. Legacy TCP clients become receive-only until explicitly enabled. IP filtering is not authentication; trusted LAN/VPN only, never expose port 8001 publicly. ESP32 and RP2350. Hardware tests pending.

## TNC monitoring / Monitoring TNC

PL: ESP32 monitoruje interfejs i zdarzenia sieciowe, zamyka stare sesje i uruchamia serwer na nowym łączu; aplikacja musi ponownie się połączyć. W Services → TNC odczyt JSON aktualnego stanu; `/tnc-stats.json` wymaga aktywnego Web Admin i uwierzytelnienia. Historia 16 zdarzeń w RAM (1=connect, 2=disconnect, 3=denied, 4=full, 5=link reset), czas od startu w ms, liczniki od startu; `rfQueued` i `isSubmitted` oznaczają zlecenie, nie potwierdzenie emisji/dostarczenia. MQTT opcjonalnie publikuje co 30 s agregaty bez IP i treści ramek na `<mqtt.topic>/_tnc/<callsign>/stats`, non-retained. RP2350: lista IP i blokada wysyłania TCP; statystyki, MQTT i restart Wi-Fi dotyczą ESP32. Testy sprzętowe wymagane.

EN: ESP32 tracks link changes, closes stale sessions and restarts listener; clients must reconnect. Services → TNC shows runtime JSON; `/tnc-stats.json` requires active Web Admin authentication. 16 RAM events (1 connect, 2 disconnect, 3 denied, 4 full, 5 link reset), uptime timestamps in ms, counters since boot; `rfQueued` and `isSubmitted` count submissions, not confirmed delivery. Optional MQTT non-retained aggregate every 30 s at `<mqtt.topic>/_tnc/<callsign>/stats`, no client IPs or frame contents. RP2350 supports access policy only. Hardware tests pending.

## Home Assistant and AWTRIX / Home Assistant i AWTRIX

PL: Włącz MQTT na zaufanym brokerze i opcję `tnc.mqttStats`. Przykładowy topic bazowy: `lora`, znak SP7UTO-10; wynik: `lora/_tnc/SP7UTO-10/stats`. Dostosuj topic do istniejącego brokera. Nie zmieniaj działającej konfiguracji MQTT bez sprawdzenia ACL. Agregaty nie zawierają IP klientów ani treści wiadomości. Dane nie są retained, licznik od startu; brak danych przez 90 s oznacza unavailable (nie zero). Przykładowe pliki poniżej wymagają dostosowania identyfikatorów encji, MQTT i nazwy urządzenia AWTRIX. Automatyzacja alarmuje przy zatrzymaniu listenera lub braku danych przez 90 s i publikuje prosty licznik na AWTRIX; nie steruje radiem. Nie ma instalacji ani testów na rzeczywistym HA/AWTRIX.

EN: Enable MQTT on a trusted broker and `tnc.mqttStats`. Example base topic `lora`, callsign SP7UTO-10: `lora/_tnc/SP7UTO-10/stats`. Adapt to your broker and ACL. Aggregate data has no client IP or message contents, non-retained, counters reset at boot; expire after 90 s, never treat unavailable as zero. Example YAML requires adaptation of entity IDs, MQTT prefix and AWTRIX device name. Notification on listener stopped or missing updates and an AWTRIX counter; no radio control. Not deployed or hardware-tested.

- [Home Assistant MQTT sensors and automation examples](https://github.com/sp7uto/LoRa_APRS_iGate/blob/feature/wifi-network-management/docs/examples/tnc-home-assistant.yaml)
- [AWTRIX example automation](https://github.com/sp7uto/LoRa_APRS_iGate/blob/feature/wifi-network-management/docs/examples/tnc-awtrix.yaml)

Generator: in edit mode expand TNC, set exact client IPv4 addresses, opt in to TCP injection if needed, and enable MQTT stats only with configured MQTT. New configuration remains RX-only. The mobile preset resets TCP injection to OFF. Existing standard station TX and digipeater are unaffected. / W edytorze rozwiń TNC, podaj listę IPv4, jawnie zezwól na nadawanie TCP, opcjonalnie włącz MQTT. Nowa konfiguracja pozostaje RX-only; profil mobilny wyłącza nadawanie TCP, nie zmienia TX stacji.

## Profile radiowe / RF profiles (SP7UTO)

PL: WebUI → LoRa → Default LoRa profile. Cztery edytowalne sloty EU (433775000/SF12/CR5), PL (434855000/SF9/CR7), UK (439912500/SF12/CR5) i CUSTOM. Presety 125 kHz, 10 dBm, osobne RX/TX; sprawdź pasmo i sprzęt. Przy migracji CUSTOM przejmuje dokładnie dotychczasowe parametry i pozostaje aktywny. Wybierz slot, edytuj nazwę (1–16 ASCII: litery/cyfry/-/_) oraz RX/TX, następnie pozostaw wybrany profil startowy i Save. Zmiana parametrów wymaga potwierdzenia i restartu. RX/TX enable i CAD pozostają globalne. Klucz `rfProfiles` zawiera selected (1–4) i profiles (4 obiekty); legacy `lora` jest aktywnym odzwierciedleniem wybranego slotu. Niespójny bank nie przestroi iGate automatycznie: bieżący lora trafia do CUSTOM. Nie jest to wielokanałowy odbiornik. Nie zmieniaj działającej bramki bez kopii i testu sprzętu.

EN: WebUI → LoRa → Default LoRa profile. Four editable EU, PL, UK and CUSTOM slots, separate RX/TX, 125 kHz and 10 dBm presets. Legacy migration captures the exact active parameters in CUSTOM and keeps it selected. Select/edit the label (1–16 ASCII letters/digits/-/_), RX/TX, then leave the desired boot slot selected and Save. RF parameter changes require confirmation and reboot. RX/TX enable and CAD remain global. `rfProfiles.selected` (1–4) and four `profiles` mirror the active legacy `lora` parameters; inconsistent banks fall back to existing settings in CUSTOM rather than retuning. One active channel only; verify hardware band and rollback before use.
