# Undergraduate thesis  
## Wireless Home Environment Monitoring System (STM32 + ESP8266 + MQTT)

**A low-cost, low-power, open-source solution for real-time indoor sensing, alarming and remote control.**

---

### 1. Project Overview
| Item | Detail |
|---|---|
| Title | Design & Implementation of a Wireless Home Environment Monitoring System |
| Author | Kuang Zihao (Dongguan University of Technology, Cyberspace Security 2021) |
| Core MCU | STM32F407VET6 (168 MHz, Cortex-M4, FPU) |
| Connectivity | ESP-01S Wi-Fi module (MQTT/JSON) |
| Sensors | DHT11 (T/H), BH1750 (Light), MQ-2 (Smoke) |
| RTOS | FreeRTOS 10.4.3 |
| Remote UI | Fei-Yan IoT mobile APP (ready-made cloud) |
| Language | C |

---

### 2. System Architecture  

The system adopts a layered architecture consisting of four main levels:

- **Perception Layer**: Composed of DHT11 (temperature & humidity), MQ2 (smoke) and BH1750 (light) sensors to collect indoor environmental data.
- **Control Layer**: Centered on an STM32F407VET6 microcontroller running FreeRTOS for task scheduling, data processing and logic control.
- **Communication Layer**: An ESP8266 (ESP-01S) Wi-Fi module provides wireless connectivity and exchanges data with the cloud platform via MQTT.
- **Application Layer**: Includes a local OLED display, matrix keypad and a remote mobile App (Fei-Yan platform), enabling human-machine interaction and remote monitoring/control.

**Overall workflow**:  
sensors acquire data → STM32 processes and displays locally → ESP8266 uploads to the cloud → users view real-time values and control devices (lights, door lock) through the App; when an anomaly (e.g., smoke threshold exceeded) is detected, the system triggers on-board audio/visual alarms and pushes notifications to the App.

---

### 3. Module List
| Module | Part | Interface | Pin (example) | Feature |
|---|---|---|---|---|
| Core Board | STM32F407VET6 minimal | — | — | 512 K Flash, 196 K RAM |
| Temperature & Humidity | DHT11 | 1-Wire | PG9 | ±2 ℃ / ±5 %RH |
| Illuminance | BH1750 | I²C1 | PB8/PB9 | 0-65535 lx, 16-bit |
| Smoke | MQ-2 | ADC + DO | PA0 + PE7 | 0-4095 raw, adjustable threshold |
| Wi-Fi | ESP-01S (ESP8266) | USART3 | PB10/PB11 | 802.11 b/g/n, MQTT |
| Display | 0.96" OLED 128×64 | I²C2 | PB6/PB7 | SSD1306 driver |
| Actuator | 5 V Stepper Motor | GPIO | PA8/PB3/PE6/PC9 | 180° door lock simulation |
| Alarm | Active Buzzer + LED | GPIO | PE8 + PF9 | 85 dB, auto turn-on |
| Input | 4×4 Matrix Keypad | GPIO | PD6-7/PD11-14/PC6/PC8 | password *, 1-3 menu |

---

### 4. Technology Stack
* **Firmware**: STM32CubeMX + Keil MDK 5.38  
* **RTOS**: FreeRTOS (tickless idle, priority-based preemptive)  
* **Protocols**: I²C, SPI, USART, ADC, EXTI, PWM  
* **Network**: MQTT 3.1.1, JSON payload, QoS0, 60 s keep-alive  
* **Security**: Password login (stored in W25Q16 Flash), CRC-8 checksum on down-link  
* **Power**: 5 V ➜ AMS1117-3.3 V, idle ≈ 35 mA, peak 180 mA (Wi-Fi TX)  

---

### 5. Feature Checklist
| Category | Detail | Status |
|---|---|---|
| **Sensing** | Real-time T/H, light, smoke acquisition | ✅ |
| **Display** | Local OLED cycles date-time + data | ✅ |
| **Upload** | Auto publish sensor JSON every 3 s | ✅ |
| **Remote Control** | App buttons for LED & door lock | ✅ |
| **Alarm** | Smoke > threshold ➜ buzzer + LED + App push | ✅ |
| **Password** | Matrix keypad admin mode (*/123456/#) | ✅ |
| **Persistence** | Password saved in W25Q16 Flash | ✅ |
| **Recovery** | Wi-Fi/MQTT auto-reconnect, max 30 s back-off | ✅ |
| **Low Power** | Tickless Idle, reduce 25 % consumption | ✅ |
| **Expandable** | Task & driver template for extra sensors | ✅ |

---  
If this project helps you, please give it a ⭐ star—thank you!