# GitHub Repository Details

**Repository Name:** `VayuKavach`

**Short GitHub Description (Copy into the "About" section on GitHub):**
> Industrial ammonia (NH3) early-warning and 10-minute predictive leak forecasting system built on ESP32, Firebase Realtime Database, and a Swiss safety control-room web dashboard.

**Suggested GitHub Topics (Tags):**
`esp32` `iot` `ammonia-detection` `industrial-safety` `firebase-realtime-database` `predictive-maintenance` `embedded-cpp` `niosh` `hackathon-project`

---

# VayuKavach // Predictive Industrial Ammonia ($NH_3$) Early-Warning System

**VayuKavach** (*"Air Shield"*) is an edge-computing industrial safety and predictive telemetry system designed to detect, forecast, and alert operators to ammonia ($NH_3$) leaks in cold storages, compressor rooms, ice plants, and chemical facilities **before** concentrations reach hazardous occupational exposure thresholds.

Unlike conventional threshold-only gas alarms that sound only after the air is already dangerous, VayuKavach tracks the **rate of concentration rise ($\text{ppm/min}$)** over a rolling 60-second window and projects gas levels **10 minutes into the future** against **NIOSH/OSHA** safety limits.

---

## Key Features

* **Predictive 10-Minute Trajectory Forecasting:** Computes real-time linear regression ($\text{ppm/min}$) on the ESP32 edge node to project future ammonia levels 10 minutes ahead, triggering pre-threshold warnings before crossing the **25 ppm NIOSH 8-hour TWA** limit.
* **Multi-Tier Occupational Safety Logic:**
  * **Safe (`0 – 15 ppm` → `NORMAL`):** Clean ambient baseline; silent monitoring.
  * **Moderate (`15 – 25 ppm` or projected $\ge 25\text{ ppm}$ → `WATCH` / `WARNING`):** Early leak buildup; intermittent buzzer alert and ventilation protocol.
  * **Dangerous (`> 35 ppm` or rapid spike $\ge 5\text{ ppm/min}$ → `DANGER`):** Exceeds **35 ppm NIOSH 15-minute STEL**; continuous siren and immediate evacuation protocol.
* **Offline-First Edge Fail-Safe:** Local 1.3" SH1106 OLED telemetry screen, active piezo buzzer, and DS3231 RTC timekeeping continue operating uninterrupted even if Wi-Fi or cloud connectivity drops.
* **Environmental Drift Compensation & Filtering:** Combines 10-sample ADC averaging with DHT22 temperature and relative humidity compensation to minimize false alarms in cold-room environments.
* **Zero-Build Industrial Control-Room Dashboard (`index.html`):** A standalone single-file HTML/CSS/JS mimic panel featuring live Firebase Realtime Database sync, interactive +10-minute trajectory plotting, hardware diagnostics, CSV audit export, and a built-in hackathon leak simulator.

---

## Hardware Architecture & Pinout

| Component | Interface / Signal | ESP32 DevKit V1 Pin | Role in System |
| :--- | :--- | :--- | :--- |
| **MQ-135 / MQ-137 Gas Sensor** | Analog (`A0`) | `GPIO 34` (ADC1) | Ammonia ($NH_3$) concentration sensing ($R_s / R_0$) |
| **DHT22 (AM2302)** | 1-Wire Digital | `GPIO 4` | Ambient temperature & humidity drift compensation |
| **1.3" SH1106 OLED (128×64)** | I2C (`SDA` / `SCL`) | `GPIO 21` / `GPIO 22` | Live local ppm readout, +10m forecast & boot self-check |
| **DS3231 RTC Module** | I2C (`SDA` / `SCL`) | `GPIO 21` / `GPIO 22` | Battery-backed accurate incident timestamps |
| **Active Piezo Buzzer** | Digital Output | `GPIO 27` | Multi-pattern local acoustic fail-safe alarm |

---

## Repository Structure

```text
├── firmware/
│   └── VayuKavach_ESP32.ino    # Complete ESP32 C++ firmware (PPM math, slope forecast, OLED, Firebase REST)
├── dashboard/
│   └── index.html              # Standalone Swiss safety industrial mimic dashboard (HTML5 Canvas + Firebase)
└── README.md                   # System documentation, wiring table & setup guide
```

---

## Quick Start & Setup

### 1. Firmware Setup (ESP32)
1. Open `firmware/VayuKavach_ESP32.ino` in **Arduino IDE**.
2. Install the required libraries via Library Manager:
   * `U8g2` by oliver
   * `RTClib` by Adafruit
   * `DHT sensor library` by Adafruit
3. Update your Wi-Fi credentials and Firebase Realtime Database URL at the top of the sketch:
   ```cpp
   const char* ssid        = "YOUR_WIFI_SSID";
   const char* password    = "YOUR_WIFI_PASSWORD";
   const char* firebaseURL = "https://your-project-default-rtdb.firebaseio.com";
   ```
4. Select **ESP32 Dev Module** and upload to your board. Allow the MQ sensor heater coil to stabilize in clean air and adjust `CLEAN_AIR_ADC` if needed.

### 2. Firebase Realtime Database Configuration
1. Create a **Realtime Database** in your Firebase Console in **Test Mode** (`.read: true`, `.write: true` during prototyping).
2. *(Optional)* Add a `/config` node with `"demo_mode": false` to trigger remote leak demonstrations from the cloud.

### 3. Launching the Web Dashboard
1. Open `dashboard/index.html` directly in any modern browser (Chrome, Edge, Firefox)—no build tools or local server required.
2. Paste your **Firebase Realtime Database URL** into the top `RTDB` bar and click **Connect RTDB** to stream live sensor data.
3. Use the **Demo Leak Sim** toggle in the header to simulate a gradual $2.5\text{ ppm/min}$ leak trajectory and verify early `WARNING` triggering before `25 ppm` is breached.

---

## Safety Reference Standards

* **NIOSH REL (TWA):** `25 ppm` — Maximum 8-hour time-weighted average workplace exposure limit.
* **NIOSH STEL:** `35 ppm` — Maximum 15-minute short-term exposure limit.
* **NIOSH IDLH:** `300 ppm` — Immediately Dangerous to Life or Health.
