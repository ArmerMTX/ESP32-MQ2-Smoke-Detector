<p align="center"><strong>ESP32-MQ2-Smoke-Detector (OUTDATED)</strong></p>
<p align="center">
<a href="https://opensource.org/licenses/MIT"><img src="https://img.shields.io/badge/License-MIT-green.svg" alt="License: MIT"></a>
</p>
<p align="center">
<strong>Why I choose to do this project<strong>

When I was grade 10, There are Team-Project Subject that include using ESP32 as an IOTs Devices, I thought that in my life I heard so many fire accident case which resident lost their belonging, Their Family and Their Life. So, I consider with my friend to make this project

</p>

## Features
- **Detect gas** Detect any gas leak from CO,LPG,Smoke
- **Buzzer Alert** Alert Nearby People that there are accident happened here 
- **Notify by LINE** Notify when some accidents happened.

## Hardware & Required Materials
**Required Parts:**
- ESP32 WROOM32
- 1x Buzzer Module
- MQ-2 Sensor
- Wires

**Required Arduino Libraries:**

- `WiFi.h`
- `ArtronShop_LineNotify`
- `WiFiManager`

**Wiring Diagram:**
<p align="center">

</p>

#### Board Setup (Arduino IDE)
1. Open Arduino 2.x IDE.
2. Go to **File < Preferences**.
3. Click the icon on the right-hand side of "Additional boards manager URLs".
4. Add the following URL lines into the text box and click OK:
* `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
5. Go to the boardmanager (**Tools > Board > Board Manager**).
6. Search for "esp32"
7. Find "esp32" by Expressif Systems Click "Install"
8. Go to **Tools > Board > esp32 > ESP32-WROOM-DA Module**
9. Plug your board to a Your PC USB Port, Go to **Tools > Port > (Relevant Port)** 

## QuickStart

### Instructions

1. Click the `<> Code` button and download the ZIP
2. Open the `Rauchmolder/` folder and open `.ino` file in the Auduino IDE
3. Upload the sketch to your board

## WARNING 
- If You Already Buy Newly MQ-2 Left it heat for 48 hours for more accurate sensor results
- Enable this Device in Good Condition (No Smoke or Pollution) Because each new session this device need to calibrate itself 
## AI Disclosure
- GPT 3.5 **(since I do project at January 2024)**


