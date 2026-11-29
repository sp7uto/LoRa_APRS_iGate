# 💾 Instalacja / Installation

## PL

Nie instaluj wersji eksperymentalnej na działającej bramce przed pomyślnymi testami. Zachowaj oficjalny firmware, kopię JSON i dostęp USB. Używaj oddzielnego egzemplarza testowego z TX wyłączonym. Artefakt CI jest obrazem aplikacji (OTA), nie pełnym obrazem flash. Nie wgrywaj go pod offset 0x0. Instalator przeglądarkowy i wydanie stabilne nie są jeszcze dostępne.

## EN

Do not install the experimental branch on a production gateway before successful testing. Keep the official firmware, JSON backup and USB access. Use a separate test device with TX disabled. The CI artifact is an application/OTA image, not a full flash image; do not flash it at offset 0x0. Web installer and stable release are not yet available.

[Build status](https://github.com/sp7uto/LoRa_APRS_iGate/actions) · [Recovery](Backup-and-Restore)

## Experimental package / Pakiet eksperymentalny

CI builds an application OTA image and (when packaging succeeds) a factory image with default SPIFFS, using upstream ESP32-S3 offsets. SHA256SUMS.txt and COMMIT.txt identify the build. Factory image starts at 0x0000 and overwrites existing configuration; OTA is for the official compatible web updater only. Do not install before verifying backup and actual board/partition compatibility.

CI tworzy obraz OTA oraz (po udanym pakowaniu) obraz fabryczny z domyślnym SPIFFS według układu upstream ESP32-S3. SHA256SUMS.txt i COMMIT.txt identyfikują kompilację. Obraz fabryczny nadpisuje konfigurację; OTA wyłącznie przez zgodny aktualizator WWW. Instalator Pages nie jest jeszcze wdrożony. Przed instalacją sprawdź kopie, model płytki i zgodność partycji.

[Oficjalny podręcznik PDF / Official PDF manual](https://drive.google.com/file/d/1Hff_Szd7ks8RC7_RiV6POxPJlclbO05M/view?usp=sharing) — opis oryginalnego firmware. / Upstream firmware documentation.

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
