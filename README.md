# Firmware volantu AF-23
Tento repozitář obsahuje firmware pro volant formule AF-23.
Firmware je určen pro Raspberry Pi Pico / Pico W.

## Sestavení
1. Otevřete Visual Studio Code, s nainstalovaným rozšířením "PlatformIO"
2. Otevřete složku s projektem
3. Dole se nachází tlačítko "Switch PlatformIO Project Environment", klikněte na něj
4. Zvolte jednu z variant Pico a Pico W
5. Sestavit lze tlačítkem "Build", případně nahrát pomocí "Upload"

Pokud tlačítko "Upload" nefunguje (Error 1), může to být špatným ovladačem
K nainstalování se používá program Zadig:
https://arduino-pico.readthedocs.io/en/latest/install.html (V sekci "Windows 7 Driver Notes")

Po připojení Pi Pico v BOOTSEL režimu, najděte v programu "RP2 Boot (Interface 1)" a nainstalujte ovladač WinUSB

## Autoři
Autory programu jsou Patrik Švoma a Jakub Aldorf.

## Licence
Tento program je poskytován pod licencí [MIT](LICENSE).