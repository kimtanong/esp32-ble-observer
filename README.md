# ESP32 BLE Observer

[![Firmware checks](https://github.com/kimtanong/esp32-ble-observer/actions/workflows/tests.yml/badge.svg?branch=main)](https://github.com/kimtanong/esp32-ble-observer/actions/workflows/tests.yml)

A passive Bluetooth Low Energy survey prototype for authorized IoT environments. Reports an RSSI histogram, median signal bucket and sample counts in successive operator-triggered windows. No device addresses, names, payloads, connections, active scan requests or tracking are emitted by the application.

## Firmware downloads

[Versioned build assets and checksums](https://github.com/kimtanong/esp32-ble-observer/releases) are available for the documented ESP32-S3 build configuration. They are CI-compiled previews, not hardware-certified images. Verify the SHA-256 checksum and confirm your board, flash layout and upload settings before use. Prefer compiling the sketch for your exact board if compatibility is uncertain. Physical radio validation is still pending.

## Hardware

ESP32-S3 development board, Arduino IDE 2.x, Espressif Arduino-ESP32 **3.2.1** legacy BLE API. Later releases may change APIs. Firmware compilation passed in GitHub Actions for the generic ESP32-S3 board with Arduino-ESP32 3.2.1. Physical testing remains pending. See the live checks above. BLE only, not Bluetooth Classic.

Open `BLEObserver/BLEObserver.ino`, select your board and USB CDC setting, compile and upload. Open Serial Monitor at 115200 baud with newline enabled; enter `scan` to take one five-second passive scan. Save a complete JSON output line to a local file if desired.

## Interpretation

The histogram contains observed scan entries, not individual physical devices or packet counts. Rotating addresses, radio conditions and duplicate filtering affect results. At most 200 entries are processed per window, with a truncation flag. The BLE library may hold identifiers temporarily in RAM; its result cache is cleared after the scan. Use only in authorized locations. Signal strength does not establish location, identity, compromise or device proximity.

RSSI bins: below -90, -90 to -81, -80 to -71, -70 to -61, -60 to -51, -50 and above (dBm). Median is reported as the lower median bin index, or null for no observations. Invalid positive RSSI values are not counted.

## Test the independent histogram

```sh
g++ -std=c++11 -Wall -Wextra -pedantic tests/test_histogram.cpp -o /tmp/ble-histogram-test
/tmp/ble-histogram-test
```

Host-side histogram tests passed in GitHub Actions. See the live CI status for subsequent checks.

API reference: https://github.com/espressif/arduino-esp32/blob/3.2.1/libraries/BLE/src/BLEScan.h

## Contribute

Hardware compatibility reports and focused changes are welcome. Never publish real device identifiers or private wireless captures.

Maintainer: Kim Angelo Tanong (Kim Tanong) — https://github.com/kimtanong

[MIT License](LICENSE).
