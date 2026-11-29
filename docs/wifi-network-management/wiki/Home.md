# LoRa APRS iGate — Wi-Fi Network Management

![SP7UTO-10 — LoRa APRS iGate in Sieradz](images/sp7uto/igate-cover.jpg)

*Mapa poglądowa — przykładowe stacje, pozycje, odległości i zasięg, nie dane z pomiarów. / Illustrative map — example stations, positions, distances and coverage, not measured data.*

**SP7UTO experimental fork • CA2RXU upstream • GPL-3.0-or-later**


![Original CA2RXU iGate OLED display](images/ca2rxu/igate-oled.jpeg)

*Oryginalna bramka CA2RXU / Original CA2RXU iGate — [CA2RXU upstream](https://github.com/richonguzman/LoRa_APRS_iGate).*

## 🇵🇱 Polski

Rozszerzenie o indywidualną adresację IPv4 i zarządzanie wieloma sieciami Wi-Fi w bezobsługowych bramkach APRS. Główna gałąź pozostaje zgodna z projektem CA2RXU; nasze zmiany są rozwijane osobno. Nie jest to jeszcze wydanie produkcyjne.

## 🇬🇧 English

Per-network IPv4 addressing and Wi-Fi management for unattended APRS gateways. The upstream main branch is preserved; our changes live in a separate development branch. This is not a production release yet.

[**Uruchom generator / Launch configuration generator**](https://sp7uto.github.io/LoRa_APRS_iGate/config-generator/) — GitHub Pages (requires activation / wymaga aktywacji).

PL: Konfigurator umożliwia migrację oryginalnych kopii CA2RXU do obu forków SP7UTO bez nadpisywania dotychczasowych ustawień. EN: The generator migrates original CA2RXU backups to both SP7UTO forks without overwriting existing settings.

[Migracja CA2RXU → SP7UTO / Migration guide](Configuration-Generator#migracja-ca2rxu--sp7uto--migration-from-ca2rxu-to-sp7uto)

## 📚 Dokumentacja / Documentation

- [Hardware](Hardware)
- [Installation](Installation)
- [Configuration](Configuration)
- [Configuration Generator](Configuration-Generator)
- [Network failover](Network-Failover)
- [APRS-IS](APRS-IS)
- [Backup and restore](Backup-and-Restore)
- [Testing](Testing)
- [Troubleshooting](Troubleshooting)
- [Changelog](Changelog)
- [Roadmap](Roadmap)

[Development branch](https://github.com/sp7uto/LoRa_APRS_iGate/tree/feature/wifi-network-management) · [Upstream CA2RXU](https://github.com/richonguzman/LoRa_APRS_iGate)

## 📖 Oryginalny podręcznik / Upstream manual

[LoRa APRS iGate CA2RXU Firmware Manual (PDF)](https://drive.google.com/file/d/1Hff_Szd7ks8RC7_RiV6POxPJlclbO05M/view?usp=sharing) · [Original Wiki](https://github.com/richonguzman/LoRa_APRS_iGate/wiki)

Ilustracje oryginalnego firmware są materiałem referencyjnym, nie zrzutami naszej wersji. / Original firmware illustrations are references, not screenshots of the SP7UTO fork.

## Wspólny Web Installer / Shared Web Installer

[**Web Installer iGate / Tracker**](https://sp7uto.github.io/LoRa_APRS_iGate/web-installer/) · [Configuration Generator](https://sp7uto.github.io/LoRa_APRS_iGate/config-generator/)

PL: Jeden programator USB dla obu forków SP7UTO, hostowany na istniejących GitHub Pages iGate. Wybierz projekt, dokładny model i wariant GPS/TNC. Katalog obejmuje 16 środowisk kompilacji (7 iGate, 9 Tracker); tylko obrazy pomyślnie skompilowane i sprawdzone pod kątem rzeczywistej tablicy partycji, rozmiaru, chipu i SHA-256 są dostępne. Brak obrazu blokuje instalację. Wariant CA2RXU kieruje do oficjalnych wydań, nie flashuje ich automatycznie. Programator wymaga HTTPS, Web Serial i ESP Web Tools 10.1.0 (zalecany Chrome/Edge na komputerze). RP2350 wymaga osobnego UF2/BOOTSEL. Obraz factory może usunąć CAŁY flash; najpierw kopia JSON oraz dwie identyczne kopie pełnego flash z porównaniem SHA-256. Sprawdź model, pojemność flash, wariant GPS, pasmo i antenę. Identyfikacja chipu nie oznacza identyfikacji płytki. Przed udostępnieniem USB przeglądarka weryfikuje SHA-256 pobranych danych. To kontrola integralności, nie podpis cyfrowy ani potwierdzenie testów sprzętowych. OTA jest osobnym plikiem, dostępnym tylko gdy sprawdzona tablica ma odpowiedni drugi slot aplikacji; nie jest funkcją webowego flashowania. Nie używaj eksperymentalnych obrazów na jedynym działającym urządzeniu bez pewnego rollbacku. Generator JSON działa niezależnie.

EN: One USB installer for both SP7UTO forks, hosted on existing iGate GitHub Pages. Select project, exact board and GPS/TNC variant. Catalog lists 16 build environments (7 iGate, 9 Tracker); only successfully compiled images with checked actual partition table, chip, size and SHA-256 become available. Missing images block installation. CA2RXU mode links to official releases, not automatic flashing. Requires HTTPS, Web Serial and ESP Web Tools 10.1.0 (desktop Chrome/Edge recommended). RP2350 requires separate UF2/BOOTSEL. Factory install may erase ALL flash; back up JSON and read full flash twice, compare SHA-256. Confirm exact board, flash size, GPS, band and antenna; chip detection does not identify a board. Browser checks downloaded SHA-256 before USB activation; integrity check is not a signature or physical validation. OTA is separate and displayed only when a checked second app slot fits the image; not browser OTA. Do not install experimental firmware on your only working unit without verified rollback. Configuration generator remains separate.

- [iGate fork](https://github.com/sp7uto/LoRa_APRS_iGate/tree/feature/wifi-network-management) · [iGate Wiki](https://github.com/sp7uto/LoRa_APRS_iGate/wiki)
- [Tracker fork](https://github.com/sp7uto/LoRa_APRS_Tracker/tree/feature/tracker-enhancements) · [Tracker Wiki](https://github.com/sp7uto/LoRa_APRS_Tracker/wiki)
- [Central build workflow](https://github.com/sp7uto/LoRa_APRS_Tracker/actions/workflows/shared-web-installer.yml)
- [ESP Web Tools](https://esphome.github.io/esp-web-tools/) — thanks to ESPHome/Open Home Foundation and Ricardo Guzmán CA2RXU.

PL: Aktualny status obrazu i commit źródłowy są wyświetlane w programatorze. Katalog jest publikowany atomowo w repozytorium Tracker, w osobnej gałęzi web-installer-assets; jeśli wszystkie nowe kompilacje zawiodą, poprzedni katalog pozostaje dostępny i oznaczony swoim numerem uruchomienia. Zmiany Trackera są pobierane przy następnym uruchomieniu centralnego workflow (także ręcznie z gałęzi rozwojowej). Test sprzętowy i weryfikacja publikacji nadal wymagane.

EN: Check each image status and source commit in the installer. The catalog is published atomically on the Tracker repository's dedicated asset branch; if all new builds fail, the previous catalog remains identifiable by its run number. Tracker changes are included on the next central workflow run (including manual execution on the development branch). Physical testing and deployment verification remain pending.
