<h1 align="center">💧 Smart Water Leak Detection System</h1>

<p align="center">
  <img src="https://img.shields.io/badge/ESP32-blue?style=flat-square&logo=espressif&logoColor=white"/>
  <img src="https://img.shields.io/badge/Arduino%20IoT%20Cloud-00979D?style=flat-square&logo=arduino&logoColor=white"/>
</p>

<p align="center"><strong>İrem Dinç</strong> · 20210808041 · IoT Term Project</p>

---

## 🎯 What Is This Project?

Water leaks in homes often go unnoticed until they cause serious damage. This project solves that problem by building a **smart detection system** that monitors for leaks in real time, alerts the user both locally and remotely, and **automatically shuts off the water supply** before damage occurs.

The system is built around an **ESP32 microcontroller** that reads two sensors: a **DHT11** for ambient humidity and a **rain sensor module** for direct water leak detection. When the rain sensor detects water, the system responds immediately:

1. An **OLED screen** switches from "STABLE" to "ALERT" mode so anyone nearby can see the problem instantly.
2. A **buzzer** sounds an alarm to draw attention.
3. A **solenoid valve**, controlled through a relay, **automatically opens to cut the water supply** — no human intervention needed.

All sensor data is also streamed to **Arduino IoT Cloud**, where a dashboard lets users monitor humidity, temperature, and leak status from anywhere. In addition to the automatic leak response, users can also **manually control the valve from the dashboard** — useful during vacations or maintenance.

### Components Used

| Component | Model | Role |
|:--|:--|:--|
| Microcontroller | ESP32 DOIT DevKit V1 | Central controller & WiFi |
| Humidity Sensor | DHT11 | Measures ambient humidity & temperature |
| Water Sensor | Rain Sensor Module | Detects water leakage |
| Display | SH1106 OLED 128×64 | Shows system status locally |
| Alarm | Active Buzzer | Audible alert on leak detection |
| Valve Control | 5V Relay + 12V Solenoid Valve | Cuts water supply on leak detection + manual dashboard control |

---

## 🏗️ How Does It Work?

<p align="center">
  <img src="images/system_architecture.png" alt="System Architecture" width="80%"/>
</p>

The system runs in a continuous loop. Every cycle, the ESP32 reads the rain sensor's analog value. If the reading drops below **3000** (meaning water is present on the sensor surface), the system enters **alert mode** automatically: it activates the buzzer, opens the solenoid valve to cut the water supply, updates the OLED to show a warning, and sends a danger message to the cloud dashboard. **No user action is required** — the system handles it on its own.

On top of this automatic response, users can also toggle the **manual control switch** on the dashboard to open or close the valve at any time. When manual control is active, the OLED shows "MANUAL CONTROL" so it's clear the valve is being operated remotely.

When the leak stops (sensor value returns above 3000) and no manual override is active, the system goes back to **stable mode** automatically: the buzzer goes silent, the valve closes, and a recovery message is sent to the cloud.

### System Behavior by State

<p align="center">
  <img src="images/system_flow.png" alt="System Flow Diagram" width="85%"/>
</p>

| | ✅ Stable | 🚨 Leak Detected | 🎛️ Manual Override |
|:--|:-:|:-:|:-:|
| **Rain Sensor** | ≥ 3000 | < 3000 | ≥ 3000 |
| **Buzzer** | Off | 🔔 1kHz alarm | — |
| **Solenoid Valve** | Closed | Opened automatically | Controlled from dashboard |
| **OLED** | `STABIL` | `SIZINTI` | `MANUEL KONTROL` |
| **Cloud Message** | — | Danger alert sent | Manual action confirmed |

The key strength is this **dual-mode design**: the system protects your home automatically when a leak occurs, but also gives you full manual control from the dashboard whenever you need it.

---

## 🔌 Hardware & Wiring

The circuit is straightforward. The **DHT11** connects to GPIO 15 for humidity/temperature data. The **rain sensor's** analog output goes to GPIO 34 so the ESP32 can read the water level as a value between 0–4095. 

On the output side, a **buzzer** on GPIO 12 handles the local alarm, and a **relay module** on GPIO 13 switches the **12V solenoid valve** on and off. The **SH1106 OLED display** communicates over I²C (SDA/SCL pins).

| ESP32 Pin | Component | Function |
|:-:|:--|:--|
| GPIO 15 | DHT11 | Temperature & humidity data |
| GPIO 34 | Rain Sensor | Analog water level reading |
| GPIO 13 | Relay Module | Solenoid valve switching |
| GPIO 12 | Active Buzzer | Alarm signal |
| SDA / SCL | OLED Display | I²C communication |

> ⚠️ The solenoid valve runs on 12V from an external power supply — it cannot be powered from the ESP32 directly.

---

## 🖥️ What Does the OLED Show?

The OLED display is split into two sections by a horizontal line. The **top half** shows the current system state — whether everything is safe, a leak is detected, or the valve is being controlled manually. The **bottom half** always shows the latest temperature and humidity readings from the DHT11.

| Situation | What You See |
|:--|:--|
| Everything is fine | `Sistem: STABIL` / `Vana: KAPALI` |
| Water leak detected | `!!! SIZINTI !!!` / `VALF: ACIK` |
| Dashboard override active | `MANUEL KONTROL` / `VALF: KAPALI` |

---

## ☁️ Cloud Dashboard

The Arduino IoT Cloud dashboard lets users **monitor and control the system remotely**. It displays real-time humidity and temperature gauges, shows the current valve status, and provides a **switch widget** to manually toggle the solenoid valve from anywhere. This works alongside the automatic leak detection — the system protects your home on its own, but you can also step in and control the valve manually whenever needed.

### Cloud Variables

| Variable | Type | Direction | What It Does |
|:--|:--|:-:|:--|
| `nem` | float | → Cloud | Sends humidity reading |
| `sicaklik` | float | → Cloud | Sends temperature reading |
| `vanaDurum` | bool | ↔ | Reports valve open/closed |
| `vana_kontrol` | bool | ↔ | Manual valve toggle from dashboard |
| `mesaj` | String | → Cloud | System alert messages |

The system also sends **contextual messages** to the dashboard:
- When a leak is first detected: *"TEHLIKE: Sızıntı algılandı! Valf tahliye moduna alındı."*
- When the leak stops: *"Sistem normale döndü, sızıntı kesildi."*
- When the user manually toggles the valve, the message confirms the action.

This way, even if you're away from home, you always know exactly what's happening.

---

<p align="center">
  <sub>Made by <strong>İrem Dinç</strong> · 2026</sub>
</p>
