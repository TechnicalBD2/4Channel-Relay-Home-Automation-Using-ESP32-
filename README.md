ESP32 Smart Home Automation | Technical BD
Project Video link 👉https://youtu.be/gSNBhjxU2vc?si=hLaFP2zA7J5iHVqs
A simple and professional ESP32-based Smart Home Automation System featuring a local WiFi web dashboard and 4-channel relay control.

Control four lights or electrical devices directly from your smartphone using an ESP32-hosted web server. No internet connection or external cloud service is required.

Project Overview

This project uses an ESP32 development board and a 4-channel relay module to create a local smart home automation system.

The ESP32 creates its own WiFi Access Point and hosts a responsive web dashboard. Users can connect their smartphones to the ESP32 WiFi network and control four relay channels through a web browser.

Features

- ESP32-based local WiFi server
- Responsive web-based control dashboard
- 4-channel relay control
- Individual ON/OFF control for each channel
- All Lights ON control
- All Lights OFF control
- Real-time relay status updates
- Automatic dashboard status refresh
- No internet connection required
- Smartphone-based control
- Clean and modern dashboard interface

Hardware Requirements

Component| Quantity
ESP32 Development Board (30-Pin)| 1
4-Channel Relay Module| 1
Jumper Wires| As required
5V Power Supply| 1
Smartphone| 1

Pin Configuration

ESP32 GPIO| Relay Module
GPIO 26| IN1
GPIO 27| IN2
GPIO 25| IN3
GPIO 33| IN4
GND| GND
Suitable 5V Supply| VCC

Relay Type: Active LOW

- LOW = Relay ON
- HIGH = Relay OFF

Software Requirements

- Arduino IDE or ArduinoDroid
- ESP32 Board Package
- WiFi.h
- WebServer.h

The WiFi and WebServer libraries are included with the ESP32 Arduino Core.

WiFi Configuration

The ESP32 creates a local WiFi network.

Update the following settings in the source code before uploading:

const char* AP_SSID = "Your_WiFi_Name";
const char* AP_PASSWORD = "Your_Secure_Password";

Use a unique WiFi password of at least 8 characters.

Important: Do not publish your personal WiFi credentials in a public repository.

Installation & Setup

1. Download or clone this repository.
2. Open the Arduino source file.
3. Select your ESP32 development board.
4. Select the correct USB/COM port.
5. Connect the ESP32 to your computer or smartphone.
6. Upload the firmware.
7. Open the Serial Monitor at 115200 baud.
8. Find the WiFi network name and dashboard IP address.
9. Connect your smartphone to the ESP32 WiFi network.
10. Open the dashboard IP address in your browser.

Default ESP32 SoftAP address is generally:

"http://192.168.4.1"

Dashboard Controls

The web dashboard provides four individual relay controls.

Control| Function
Light 01| Relay Channel 1
Light 02| Relay Channel 2
Light 03| Relay Channel 3
Light 04| Relay Channel 4
ALL LIGHTS ON| Turns ON all four relays
ALL LIGHTS OFF| Turns OFF all four relays

API Endpoints

The ESP32 web server provides the following endpoints:

Endpoint| Description
"/"| Web dashboard
"/api/state"| Returns all relay states
"/api/relay?ch=1&state=1"| Turns ON Relay 1
"/api/relay?ch=1&state=0"| Turns OFF Relay 1
"/api/all?state=1"| Turns ON all relays
"/api/all?state=0"| Turns OFF all relays

Project Structure

ESP32-Smart-Home-Automation/
│
├── README.md
├── LICENSE
│
├── src/
│   └── SmartHomeAutomation.ino
│
└── docs/
    └── Wiring-Diagram.png

Safety Notice

This project is intended for educational and DIY electronics purposes.

- Check all connections before powering the circuit.
- Use a suitable and regulated power supply.
- Ensure proper electrical isolation.
- Never touch exposed AC mains wiring.
- Mains electrical connections should be handled by a qualified electrician.

The developer is not responsible for damage, injury, or loss caused by improper wiring or unsafe usage.

Author

Technical BD

YouTube: https://www.youtube.com/@technicalbdvrj

Focus Areas:

- IoT Automation
- ESP32 & ESP8266 Projects
- Arduino Programming
- Robotics
- DIY Electronics

License

This project is licensed under the MIT License. See the LICENSE file for details.

---

Developed by Technical BD

Learning • Building • Innovating
