# Beater

An 8-channel MIDI solenoid driver board. It takes notes over a DIN-5 MIDI cable and fires up to eight 24 V solenoids, to build a percussion instrument with everyday objects.

Final degree project at the Universitat Oberta de Catalunya (UOC), 2026-27.

![3D render of the board](images/board-render.png)

The board is a shield for a Waveshare [ESP32-S3-Touch-LCD-1.47](https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.47) module. The screen shows one bar per channel and the tempo.

![The screen when idle and when playing](images/screen.png)

## Folders

| Folder | Contents |
|---|---|
| `hardware` | KiCad 10 files and gerbers for the board and the solenoid connector |
| `firmware` | Arduino sketches: the firmware and a channel test |
| `laser-cut` | Wood and acrylic parts |

## Firmware

1. In Arduino IDE, install the `esp32` package (3.3.12) and `GFX Library for Arduino` (1.6.9).
2. Open `firmware/beater/beater.ino`.
3. Select **ESP32S3 Dev Module** and set: USB CDC On Boot *Enabled*, Flash Size *16MB*, Partition Scheme *16M Flash (3MB APP/9.9MB FATFS)*, PSRAM *OPI PSRAM*.
4. Upload over USB with 24 V disconnected. Then unplug USB and connect 24 V.

It listens on MIDI channel 10. Notes C1 to G1 (36 to 43, Ableton naming) fire channels 1 to 8.

## Credits

- [dadamachines automat](https://github.com/dadamachines/automat), reference for the solenoid channels
- [automat toolkit adapters](https://github.com/dadamachines/automattoolkit-adapters-elements) (CC BY-SA), basis of the laser-cut parts
- [Adafruit solenoid driver](https://www.adafruit.com/product/6318), used in the first prototype
- [Waveshare demo package](https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.47/Resources-And-Documents), source of `lcd_init.h`
- [JetBrains Mono](https://github.com/JetBrains/JetBrainsMono) (OFL 1.1) and [GFX Library for Arduino](https://github.com/moononournation/Arduino_GFX)
- Some footprints and 3D models come from the LCSC/EasyEDA catalogue

## Licence

Hardware and documentation: [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). Firmware: [GPL-3.0](firmware/LICENSE).
