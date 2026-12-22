# ESP8266 Si4703 FM Radio (ESPHome)

A DIY FM stereo radio built with an **ESP8266** (D1 Mini / NodeMCU) and an **Si4703** FM tuner module, powered by **ESPHome** and integrated with **Home Assistant**.

## Features
- **Frequency Tuning**: 87.5 – 108.0 MHz (0.1 MHz steps)
- **Software Volume Control**: 0 – 15 over I2C
- **Mute Toggle**: Instant mute/unmute switch
- **RDS Support**: Displays the FM station name (PS) as a Home Assistant text sensor

## Parts List (Canada)
- **ESP8266 Dev Board** (NodeMCU / D1 Mini / ESP-12F) — e.g., [BC Robotics](https://bc-robotics.com/product-category/esp8266/), Mouser Canada, or DigiKey Canada
- **Si4703 FM Stereo Receiver Module** (with 3.5 mm jack) — e.g., [Universal-Solder.ca](https://www.universal-solder.ca/product/si4703-fm-stereo-receiver-module-with-rds/)
- **3.5 mm Wired Headphones or Powered Speaker** (acts as both audio output and FM antenna)
- **Jumper Wires & Breadboard**

## Wiring (ESP8266 to Si4703)

> **Warning:** Use **3.3V only**. Do not connect the Si4703 to 5V.

| Si4703 Pin | ESP8266 (D1 Mini / NodeMCU) | Notes |
| :--- | :--- | :--- |
| **3.3V** | `3V3` | Power (3.3V logic) |
| **GND** | `GND` | Common ground |
| **SDIO** | `D2` (`GPIO4`) | I2C Data (`SDA`) |
| **SCLK** | `D1` (`GPIO5`) | I2C Clock (`SCL`) |
| **RST** | `D5` (`GPIO14`) | Hardware reset (forces 2-wire I2C mode on boot) |

## Setup Instructions
1. Copy `esp8266-si4703-radio.yaml` and `si4703_esphome.h` into your ESPHome configuration directory (e.g., `/config/esphome/`).
2. Ensure you have a `secrets.yaml` file in the same directory (see `secrets.yaml.example`).
3. Flash the firmware to your ESP8266:
   ```bash
   esphome run esp8266-si4703-radio.yaml
   ```
4. Plug in 3.5 mm wired headphones or a speaker cable before powering on so the radio has an antenna.

## Troubleshooting
- **Compile error about `custom_component`**: Newer ESPHome releases (2025.x+) deprecated `custom_component` in favor of native `external_components`. If your version rejects it, use an older ESPHome version or migrate the C++ class to a local `external_components:` folder.
- **Static / No Audio**: Verify the 3.5 mm cable is fully inserted and check that `SDIO` (`D2`) and `SCLK` (`D1`) are not swapped.
- **No RDS Text**: Tune to a strong local commercial FM station and wait 10–15 seconds for the polling interval to lock onto the RDS stream.
