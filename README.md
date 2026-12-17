# ESP32-Based WS2812B LED PWM Brightness & Colour Controller

![Platform](https://img.shields.io/badge/Platform-ESP32-E7352C?logo=espressif) ![LED Strip](https://img.shields.io/badge/LED-WS2812B%20%2F%20NeoPixel-blueviolet) ![Display](https://img.shields.io/badge/Display-16x2%20I2C%20LCD-green) ![Course](https://img.shields.io/badge/Course-IoT%20\(ELPEC505C\)-blue)

**Mini Project Report – Internet of Things (ELPEC505C)**\
Prepared by **Ratnadip Sanjay Patil**\
**AISSMS Institute of Information Technology, Pune**

---

## 📌 Overview

This project implements a simple, efficient, and user-friendly **ESP32-based RGB LED controller** for a **WS2812B / NeoPixel** LED strip. A **KY-040 rotary encoder** adjusts brightness from **0% to 100%** (in 5% steps), while a **push button** cycles through six predefined colours. Real-time colour and brightness status are displayed on a **16×2 I2C LCD**.

---

## ✨ Features

* **Smooth Brightness Control:** Rotary encoder adjusts PWM-scaled brightness from `0%` to `100%` (clockwise to increase, anticlockwise to decrease).
* **Predefined Colour Selection:** Push button cycles through **Red, Green, Blue, Yellow, Purple, and White**.
* **Real-Time LCD Feedback:** Displays the active colour name and brightness percentage on a `16×2` I2C LCD.
* **Debounced Button Handling:** Prevents accidental multiple colour triggers from a single button press.
* **Wokwi Simulation Ready:** Tested and simulated with virtual ESP32, WS2812B ring, KY-040 encoder, push button, and I2C LCD.

---

## 🛠️ Hardware Requirements

| Sr. No. | Component | Quantity | Function |
| :---: | :--- | :---: | :--- |
| 1 | **ESP32 Development Board** | 1 | Main microcontroller |
| 2 | **WS2812B / NeoPixel LED Strip** | 1 | Addressable RGB lighting output |
| 3 | **KY-040 Rotary Encoder** | 1 | Brightness control (0%–100%) |
| 4 | **16×2 LCD with I2C Module** | 1 | Displays colour and brightness |
| 5 | **Push Button** | 1 | Colour selection |
| 6 | **330Ω Resistor** | 1 | Data line protection |
| 7 | **1000µF Capacitor** | 1 | Power supply filtering |
| 8 | **5V Regulated Power Supply** | 1 | Powers the LED strip |
| 9 | **Logic Level Shifter** | 1 | Shifts ESP32 3.3V data to 5V (recommended) |
| 10 | **Breadboard & Jumper Wires** | As required | Circuit connections |

---

## 🔌 Circuit Connections

| Component Pin | ESP32 GPIO / Connection |
| :--- | :--- |
| **WS2812B `DIN`** | `GPIO 5` (via `330Ω` resistor) |
| **WS2812B `5V`** | External regulated `5V` supply |
| **WS2812B `GND`** | Common `GND` |
| **KY-040 `CLK`** | `GPIO 18` |
| **KY-040 `DT`** | `GPIO 19` |
| **KY-040 `SW`** | `GPIO 23` (optional) |
| **KY-040 `VCC`** | `3.3V` |
| **KY-040 `GND`** | `GND` |
| **Push Button** | `GPIO 25` and `GND` |
| **LCD `SDA`** | `GPIO 21` |
| **LCD `SCL`** | `GPIO 22` |
| **LCD `VCC`** | `5V` (or suitable supply) |
| **LCD `GND`** | `GND` |

> **Important:** Ensure all components share a **common ground**. Connecting a **1000µF capacitor** across the LED strip's `5V` and `GND` helps reduce voltage spikes.

---

## 💻 Software Requirements

* [Arduino IDE](https://www.arduino.cc/en/software)
* **ESP32 Board Package** (installed via Boards Manager)
* Required Libraries:
  * `Adafruit NeoPixel` (for WS2812B control)
  * `LiquidCrystal_I2C` (for 16×2 I2C LCD)
  * `Wire.h` (built-in I2C communication)

---

## ⚙️ Working Principle

1. The ESP32 initializes the I2C LCD, rotary encoder, push button, and WS2812B LED strip (default: **RED**, **50%** brightness).
2. Rotating the **KY-040 encoder**:
   * **Clockwise:** Increases brightness by `5%` (up to `100%`).
   * **Anticlockwise:** Decreases brightness by `5%` (down to `0%`).
3. Pressing the **push button** cycles through the predefined colour array: `RED` → `GREEN` → `BLUE` → `YELLOW` → `PURPLE` → `WHITE`.
4. The brightness percentage (`0–100%`) is mapped to `0–255` to scale each RGB channel before sending data to the WS2812B strip.
5. The **LCD** updates immediately with the selected colour and PWM percentage:

   ```text
   Color: YELLOW
   PWM: 55%
   ```

---

## 📂 Suggested Repository Structure

```text
esp32-ws2812b-led-controller/
├── src/
│   └── esp32_led_controller.ino   # Main Arduino sketch
├── docs/
│   ├── block_diagram.png          # System block diagram
│   └── simulation.png             # Circuit & simulation 
└── README.md
```

---

## 🚀 How to Run

1. Install **Arduino IDE** and add the **ESP32** board package.
2. Install **Adafruit NeoPixel** and **LiquidCrystal_I2C** from the Library Manager.
3. Open `src/esp32_led_controller.ino`.
4. If your LCD does not display text, change the I2C address in the code from `0x27` to `0x3F`.
5. Select your **ESP32** board and COM port, then click **Upload**.
6. Open the Serial Monitor at **115200 baud** to view real-time brightness and colour logs.

---

## 🔮 Future Scope

* Wi-Fi or Bluetooth wireless control (web dashboard or mobile app).
* Automatic colour-changing animations and lighting effects.
* Voice-controlled smart lighting integration.
* Ambient light sensor (LDR) for automatic brightness adjustment.
* Saving the last selected colour and brightness in **EEPROM / Preferences**.

---

## 📄 License

This project is open-source and intended for educational and academic use.