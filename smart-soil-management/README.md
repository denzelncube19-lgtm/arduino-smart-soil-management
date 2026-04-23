# 🌱 Smart Soil Management System
> **4th Place — Arduino Competition, Round 2** | Team Project

An automated smart agriculture system that monitors soil conditions in real time and automatically waters plants when the soil becomes too dry — no human intervention needed.

---

## 🎯 How It Works

The system continuously reads soil moisture using an analog sensor and environmental conditions using a DHT11. When the soil moisture drops below a set threshold, a relay triggers a water pump. Status is shown on a 16×2 LCD that alternates between moisture and temperature/humidity readings.

```
Soil Sensor → Arduino → Decision Logic
                  ↓
         [Dry?] → Relay ON → Water Pump
         [Wet?] → Relay OFF
                  ↓
              LCD Display + LEDs + Serial Log
```

---

## ✨ Features

- 📊 Real-time soil moisture monitoring (0–100%)
- 🌡️ Temperature & humidity sensing (DHT11)
- 💧 Automatic irrigation via relay-controlled pump
- 🖥️ 16×2 LCD with alternating data screens
- 🔴🟢 LED indicators (dry = red, healthy = green)
- 🔘 Manual pump override button
- 📡 Serial monitor logging for data tracking

---

## 🔧 Hardware Used

| Component | Purpose |
|-----------|---------|
| Arduino Uno | Main microcontroller |
| Soil Moisture Sensor | Reads soil water content |
| DHT11 Sensor | Reads temperature & humidity |
| 16×2 LCD (I2C) | Displays live readings |
| 5V Relay Module | Switches water pump on/off |
| Small Water Pump | Irrigates soil |
| Green LED | Soil moisture OK |
| Red LED | Soil too dry |
| Push Button | Manual pump override |

---

## 📌 Pin Connections

| Arduino Pin | Connected To |
|-------------|-------------|
| A0 | Soil Moisture Sensor (OUT) |
| 7 | DHT11 Data |
| 6 | Relay Module (IN) |
| 4 | Green LED |
| 5 | Red LED |
| 2 | Manual Override Button |
| A4 (SDA) | LCD I2C SDA |
| A5 (SCL) | LCD I2C SCL |

---

## 📚 Libraries Required

Install these via **Arduino IDE → Tools → Manage Libraries**:

- `DHT sensor library` by Adafruit
- `LiquidCrystal_I2C` by Frank de Brabander

---

## 🚀 How to Run

1. Install the required libraries
2. Open `smart_soil_management.ino` in Arduino IDE
3. Wire components per pin table above
4. Upload sketch to Arduino Uno
5. Open Serial Monitor at **9600 baud** to view live logs
6. Place soil sensor in soil — system runs automatically!

---

## ⚙️ Adjustable Settings (in code)

| Constant | Default | Meaning |
|----------|---------|---------|
| `MOISTURE_DRY` | 400 | Raw value below which pump turns ON |
| `MOISTURE_WET` | 700 | Raw value above which pump turns OFF |
| `PUMP_ON_TIME` | 5000ms | How long pump runs per cycle |
| `READ_INTERVAL` | 2000ms | How often sensors are read |

---

## 👥 Team
Built collaboratively as a team entry for the Arduino Competition, Round 2.

## 🏅 Result
**4th Place** — Arduino Competition, Round 2
