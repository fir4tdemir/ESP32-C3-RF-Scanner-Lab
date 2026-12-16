# ESP32-C3 2.4 GHz RF Spectrum Analyzer & Scanner Lab

![Platform](https://img.shields.io/badge/Platform-ESP32--C3-blue.svg)
![Module](https://img.shields.io/badge/RF_Module-nRF24L01+-green.svg)
![License](https://img.shields.io/badge/License-MIT-yellow.svg)

<img width="1863" height="920" alt="ESP32 1-2" src="https://github.com/user-attachments/assets/e45e257d-eb4a-4f63-8d38-b96018840504" />
<img width="1873" height="1048" alt="ESP32 1-1" src="https://github.com/user-attachments/assets/26d93516-c22e-467a-a6ea-fef8f3b0888c" />
<img width="3024" height="4032" alt="rf1" src="https://github.com/user-attachments/assets/a5bf0381-4915-403c-91d4-416709304b9d" />
<img width="3024" height="4032" alt="rf2" src="https://github.com/user-attachments/assets/4525754a-c2aa-4025-8942-009efdd9a0d3" />


An embedded systems laboratory developed using the **ESP32-C3 Super Mini** and **nRF24L01+** RF transceiver module; offering real-time 2.4 GHz spectrum analysis, waterfall graphing, Wi-Fi/Bluetooth (BLE) scanning, proximity radar, and client stress-test simulation via a built-in web server.

---

## 🚀 Features

- **Live 2.4 GHz Spectrum & Waterfall Graph:** Real-time carrier signal and interference density visualization across 80 frequency channels (2400 MHz – 2479 MHz) using the nRF24L01+.
- **Wi-Fi & Bluetooth (BLE) Scanner:** Detection of surrounding wireless networks and BLE devices, encryption type identification, and Wi-Fi channel density graphing across channels 1–13.
- **OUI Vendor Lookup & FSPL Distance Estimation:** Hardware manufacturer identification (Apple, Samsung, Espressif, TP-Link, ASUS, etc.) via MAC address and approximate distance calculation based on RSSI values.
- **Target Tracking Radar:** Lock onto a single selected Wi-Fi network or Bluetooth device for a real-time signal bar and Web Audio API-based audible proximity alerts.
- **High-Density Connection (Stress Test) Simulation:** Virtual client traffic and spectrum load simulation on a selected channel for educational and laboratory testing purposes.
- **Live Event Log & CSV Reporting:** Real-time logging of devices entering or leaving the environment and one-click export of scan results in `.csv` format.

---

## 🛠️ Hardware Connections

To ensure stable system operation and prevent the ESP32-C3 from resetting during instantaneous current draws by the nRF24L01+ module, it is recommended to connect a **10µF – 47µF electrolytic capacitor and a 100nF ceramic capacitor between 3.3V and GND**.

| nRF24L01+ Pin | ESP32-C3 Super Mini Pin | Board Location | Function |
| :--- | :--- | :--- | :--- |
| **1 - GND** | `GND` | Right Header - Pin 2 | Common Ground |
| **2 - VCC** | `3V3` | Right Header - Pin 3 | **3.3V** Power Supply *(Do not connect 5V)* |
| **3 - CE** | `GPIO20` | Left Header - Pin 7 | Chip Enable |
| **4 - CSN** | `GPIO21` | Left Header - Pin 8 | SPI Chip Select |
| **5 - SCK** | `GPIO4` | Right Header - Pin 4 | SPI Clock Signal |
| **6 - MOSI** | `GPIO6` | Left Header - Pin 2 | SPI Data Out |
| **7 - MISO** | `GPIO5` | Left Header - Pin 1 | SPI Data In |
| **8 - IRQ** | Not Connected | - | Unused |

### Circuit Schematic
- 📄 [ESP32-C3-RF-Scanner-Lab.pdf](https://github.com/user-attachments/files/36347741/ESP32-C3-RF-Scanner-Lab.pdf)

---

## 💻 Installation & Setup

1. Ensure that the `esp32` board package is installed in **Arduino IDE**.
2. Install the following libraries from the **Library Manager**:
   - `RF24` (by TMRh20)
   - `NimBLE-Arduino` (by h2zero)
3. Open the `.ino` source code and select the following settings from the **Tools** menu:
   - **Board:** `ESP32C3 Dev Module`
   - **USB CDC On Boot:** `Enabled` *(For serial port output)*
   - **Partition Scheme:** `Huge APP (3MB No OTA/1MB SPIFFS)` *(Mandatory for compiling Wi-Fi + BLE together)*
4. Upload the code to the board and press the **RST** button on the board once afterward.

---

## 🌐 Usage

1. From your phone or computer's Wi-Fi settings, connect to the access point created by the device:
   - **Network Name (SSID):** `RF_Scanner_Lab`
   - **Password:** `12345678`
2. Open your browser and navigate to **`http://192.168.4.1`**.
3. Click the **Start Full Scan** button to analyze surrounding Wi-Fi and Bluetooth devices.
