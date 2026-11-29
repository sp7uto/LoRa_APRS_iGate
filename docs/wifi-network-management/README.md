# Wi-Fi management / Zarządzanie Wi-Fi

![SP7UTO-10 — LoRa APRS iGate in Sieradz](wiki/images/sp7uto/igate-cover.jpg)

*Mapa poglądowa — przykładowe stacje, pozycje, odległości i zasięg, nie dane z pomiarów. / Illustrative map — example stations, positions, distances and coverage, not measured data.*

**Experimental / Eksperymentalne** — CA2RXU upstream, GPL-3.0-or-later. Target ESP32 / Heltec V3.1.

![Original CA2RXU iGate](wiki/images/ca2rxu/igate-oled.jpeg)

*Oryginalne urządzenie / Upstream illustration: [CA2RXU](https://github.com/richonguzman/LoRa_APRS_iGate).*

## PL
Indywidualny DHCP lub statyczny IPv4 dla każdej sieci: IP, brama, maska, DNS1 i opcjonalny DNS2. Brak nowego pola w starszym JSON oznacza DHCP. Kolejność sieci pozostaje bez zmian. Brak IP oznacza nieudane połączenie. Nie instalować na bramce produkcyjnej przed testami.

Testy: stary JSON, DHCP, statyczny IPv4 bez DHCP, przełączenie przy braku DHCP, static -> DHCP, błędny IP, usunięcie środkowego profilu, restart, backup/restore, Auto AP, regresja W5500. Zachować kopię i dostęp USB. Walidacja podsieci, priorytety i kontrola APRS-IS pozostają do wykonania.

## EN
Per-network DHCP or static IPv4: IP, gateway, subnet, primary and optional secondary DNS. Older JSON defaults to DHCP. Existing network order retained. Missing IP means failed connection. Do not flash a production gateway before testing.

Tests: legacy JSON, DHCP, static-only AP, DHCP failure and next AP, static-to-DHCP, invalid IP, deleting middle profile, reboot, backup/restore, Auto AP, W5500 regression. Keep a backup and USB recovery. Subnet validation, priorities and APRS-IS health checks remain future work.

## Update 2 / Aktualizacja 2

PL: Kolejność AP można zmieniać przyciskami Move up / Move down (pierwszy profil ma najwyższy priorytet). Walidator sprawdza IPv4, ciągłą maskę /1–/30, adresy hosta, bramę w tej samej podsieci i DNS. DHCP resetuje adres do 0.0.0.0 zgodnie z Arduino-ESP32 2.0.17. Testy hosta: `g++ -std=c++11 -Wall -Wextra -Werror -Iinclude tests/wifi_ipv4_validation.cpp -o /tmp/wifi-ipv4-test && /tmp/wifi-ipv4-test`. Test fizyczny nadal wymagany.

EN: Move up / Move down controls set profile priority (first wins). Validator checks IPv4, contiguous /1–/30 masks, usable hosts, same-subnet gateway and DNS. DHCP reset uses 0.0.0.0 per Arduino-ESP32 2.0.17. The host test command above covers address validation only; hardware testing is still required.

## Update 3 / Aktualizacja 3

Opt-in APRS-IS session health failover, 3 min unhealthy window, 5 min cooldown, 90 s silent session timeout; no external probes or healthy failback. / Opcjonalny failover sesji APRS-IS, 3 min awarii, 5 min odstępu, 90 s ciszy; bez zewnętrznych sond i automatycznego powrotu. Boot authentication wait removed; bounded individual TCP attempts (DNS may still block). / Usunięto nieskończone oczekiwanie przy starcie; pojedyncze próby TCP, DNS może nadal blokować. See Wiki Network-Failover and Testing. Experimental, pending tests.

## Illustrations / Ilustracje

![Upstream web menu](wiki/images/ca2rxu/web-menu.png)

![Upstream APRS map](wiki/images/ca2rxu/aprs-map.jpg)

*Original upstream screenshots, not fork screenshots / Oryginalne zrzuty, nie interfejs forka.*

![SP7UTO failover diagram](wiki/images/sp7uto/failover.svg)

[Upstream PDF manual](https://drive.google.com/file/d/1Hff_Szd7ks8RC7_RiV6POxPJlclbO05M/view?usp=sharing) · [Wiki](https://github.com/sp7uto/LoRa_APRS_iGate/wiki)

## New configuration fields / Nowe pola konfiguracji

[DHCP screenshot](https://raw.githubusercontent.com/wiki/sp7uto/LoRa_APRS_iGate/images/sp7uto/ap-dhcp.png) · [Static IPv4 screenshot](https://raw.githubusercontent.com/wiki/sp7uto/LoRa_APRS_iGate/images/sp7uto/ap-static-ipv4.png) · [Priority and failover](https://raw.githubusercontent.com/wiki/sp7uto/LoRa_APRS_iGate/images/sp7uto/ap-priority-failover.png)

Generated from source during Wiki publishing; example values only. / Generowane z kodu podczas publikacji Wiki; wyłącznie dane przykładowe.

## Configuration generator / Generator konfiguracji

[**Uruchom generator / Launch configuration generator**](https://sp7uto.github.io/LoRa_APRS_Tools/config-generator/) — GitHub Pages.

[Standalone HTML](https://github.com/sp7uto/LoRa_APRS_Tools/blob/main/docs/config-generator/index.html) · [Wiki PL/EN](https://github.com/sp7uto/LoRa_APRS_iGate/wiki/Configuration-Generator). Download raw HTML and open offline. / Pobierz HTML i otwórz lokalnie. RX-only new configuration or import/edit existing ESP32 backup with optional station profiles and masked diff; no server or telemetry.

## Wspólny Web Installer / Shared Web Installer

[**Web Installer iGate / Tracker**](https://sp7uto.github.io/LoRa_APRS_Tools/web-installer/) · [Configuration Generator](https://sp7uto.github.io/LoRa_APRS_Tools/config-generator/)

PL: Jeden programator USB dla obu forków SP7UTO, hostowany w niezależnym repozytorium LoRa_APRS_Tools. Wybierz projekt, dokładny model i wariant GPS/TNC. Katalog obejmuje 16 środowisk kompilacji (7 iGate, 9 Tracker); tylko obrazy pomyślnie skompilowane i sprawdzone pod kątem rzeczywistej tablicy partycji, rozmiaru, chipu i SHA-256 są dostępne. Brak obrazu blokuje instalację. Wariant CA2RXU kieruje do oficjalnych wydań, nie flashuje ich automatycznie. Programator wymaga HTTPS, Web Serial i ESP Web Tools 10.1.0 (zalecany Chrome/Edge na komputerze). RP2350 wymaga osobnego UF2/BOOTSEL. Obraz factory może usunąć CAŁY flash; najpierw kopia JSON oraz dwie identyczne kopie pełnego flash z porównaniem SHA-256. Sprawdź model, pojemność flash, wariant GPS, pasmo i antenę. Identyfikacja chipu nie oznacza identyfikacji płytki. Przed udostępnieniem USB przeglądarka weryfikuje SHA-256 pobranych danych. To kontrola integralności, nie podpis cyfrowy ani potwierdzenie testów sprzętowych. OTA jest osobnym plikiem, dostępnym tylko gdy sprawdzona tablica ma odpowiedni drugi slot aplikacji; nie jest funkcją webowego flashowania. Nie używaj eksperymentalnych obrazów na jedynym działającym urządzeniu bez pewnego rollbacku. Generator JSON działa niezależnie.

EN: One USB installer for both SP7UTO forks, hosted on independent LoRa_APRS_Tools GitHub Pages. Select project, exact board and GPS/TNC variant. Catalog lists 16 build environments (7 iGate, 9 Tracker); only successfully compiled images with checked actual partition table, chip, size and SHA-256 become available. Missing images block installation. CA2RXU mode links to official releases, not automatic flashing. Requires HTTPS, Web Serial and ESP Web Tools 10.1.0 (desktop Chrome/Edge recommended). RP2350 requires separate UF2/BOOTSEL. Factory install may erase ALL flash; back up JSON and read full flash twice, compare SHA-256. Confirm exact board, flash size, GPS, band and antenna; chip detection does not identify a board. Browser checks downloaded SHA-256 before USB activation; integrity check is not a signature or physical validation. OTA is separate and displayed only when a checked second app slot fits the image; not browser OTA. Do not install experimental firmware on your only working unit without verified rollback. Configuration generator remains separate.

- [iGate fork](https://github.com/sp7uto/LoRa_APRS_iGate/tree/feature/wifi-network-management) · [iGate Wiki](https://github.com/sp7uto/LoRa_APRS_iGate/wiki)
- [Tracker fork](https://github.com/sp7uto/LoRa_APRS_Tracker/tree/feature/tracker-enhancements) · [Tracker Wiki](https://github.com/sp7uto/LoRa_APRS_Tracker/wiki)
- [Central build workflow](https://github.com/sp7uto/LoRa_APRS_Tools/actions/workflows/shared-web-installer.yml)
- [ESP Web Tools](https://esphome.github.io/esp-web-tools/) — thanks to ESPHome/Open Home Foundation and Ricardo Guzmán CA2RXU.

PL: Aktualny status obrazu i commit źródłowy są wyświetlane w programatorze. Katalog jest publikowany atomowo w repozytorium LoRa_APRS_Tools, w osobnej gałęzi web-installer-assets; jeśli wszystkie nowe kompilacje zawiodą, poprzedni katalog pozostaje dostępny i oznaczony swoim numerem uruchomienia. Zmiany obu firmware są pobierane przy następnym uruchomieniu centralnego workflow w Tools. Pierwsza publikacja 16/16 zakończyła się powodzeniem; test sprzętowy nadal wymagany.

EN: Check each image status and source commit in the installer. The catalog is published atomically on the Tools repository's dedicated asset branch; if all new builds fail, the previous catalog remains identifiable by its run number. Both firmware projects are included on the next Tools workflow run. First 16/16 publication succeeded; hardware validation remains pending.
