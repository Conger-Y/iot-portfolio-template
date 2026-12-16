# Module 07 – Actuators, Closed-Loop Control & MQTT Connectivity

## Learning Goals
By completing this module, the following core engineering competencies were achieved:
1. **Actuator Driving & Electrical Characterization:** Master H-bridge direction/PWM control for DC motors, PWM pulse-width mapping and mechanical end-stop optimization for micro servos (`SG90`), full-step vs. half-step sequencing for unipolar stepper motors (`28BYJ-48`), and series current / thermal dissipation ($P = I^2 R$) measurements.
2. **Closed-Loop Sensor-Actuator Control & Hysteresis:** Implement real-time closed-loop state machines combining ultrasonic distance feedback (`RCWL-1601`) with servo actuation, applying dual-threshold hysteresis dead-bands (`7.0 cm`) to eliminate boundary chattering.
3. **Fail-Safe Interlocks & Thermal Protection:** Design software safety interlocks that force actuators into safe states upon sensor timeout/disconnection, and protect high-power inductive loads (`12 V` electromagnetic lock) using relay isolation, `DS18B20` temperature monitoring, cooldown lockouts, and automatic energize timeouts.
4. **IoT Telemetry & Bidirectional MQTT Communication:** Establish reliable `2.4 GHz` Wi-Fi and MQTT (`broker.hivemq.com`) connectivity on `ESP32` for live numeric telemetry publishing (`hsbi/conger/m7`), mobile dashboard visualization (`IoT MQTT Panel`), and remote command subscription.
5. **Embedded Project Workflow & Version Control:** Structure multi-task embedded projects in `PlatformIO` and maintain reproducible lab documentation via `Git` and `GitHub`.

---
## 1. Overview
This module covers the hardware interfacing, electrical characterization, safety interlock design, and IoT cloud integration of common electromechanical actuators using **Arduino UNO R4 WiFi** and **ESP32**:
1. **Task 1 (`task1-motors`):** DC Motor (Didacta Uno-F5 Dual H-Bridge), SG90 Micro Servo, and 28BYJ-48 Unipolar Stepper Motor (ULN2003).
2. **Task 2 (`task2-sensor-loop`):** Closed-loop control combining an RCWL-1601 ultrasonic distance sensor with an SG90 servo actuator, featuring hysteresis dead-band filtering and fail-safe timeout interlocks.
3. **Task 3 (`task3-lock`):** 12 V electromagnetic solenoid lock driven via isolated relay switching, thermal rise monitoring (DS18B20), and automatic timeout cut-off protection.
4. **Task 4 (`task4-connectivity`):** Bidirectional MQTT telemetry and remote command integration via Wi-Fi (`broker.hivemq.com`).

---

## 2. Task 1 – Motor Characterization & Current Measurements

### 2.1 DC Motor (H-Bridge Truth Table & Current Measurements)
* **Hardware:** Arduino UNO R4 WiFi + Didacta Uno-F5 Dual H-Bridge Shield (`M1_A = D3`, `M1_B = D5`).
* **Truth Table & Measured Supply Current (Series Ammeter):**

| Command | Mode | Logic State | Measured Current |
| :--- | :--- | :--- | :--- |
| `f` | Forward (Full Speed) | `D3 = HIGH`, `D5 = LOW` | `0.06 A` |
| `r` | Reverse (Full Speed) | `D3 = LOW`, `D5 = HIGH` | `0.06 A` |
| `p130` | PWM Speed Control (~51% duty) | `D3 = PWM(130)`, `D5 = LOW` | `0.06 A` |
| `s` | Stop / Coast | `D3 = LOW`, `D5 = LOW` | `0.00 A` |

* **Measurement Note:** An initial reading mistakenly recorded voltage instead of series current; re-measuring in series confirmed a steady no-load operating current of `0.06 A` across `f`, `r`, and `p130`.

### 2.2 SG90 Micro Servo
* **Hardware:** `5 V` supply, common `GND`, PWM signal on `GPIO 13` / `D9` (`50 Hz`, `500–2400 µs`).
* **Measured Current:**
  * Active actuation (`a0`): `0.16 A`
  * Stationary / idle (`s`): `0.00 A`
* **Mechanical Limit Observation:** Setting `0°` (`500 µs`) caused slight gear jitter against the internal physical stop; adjusting the closed angle to `15°` (`~600 µs`) and open angle to `105°` eliminated idle vibration.

### 2.3 28BYJ-48 Stepper Motor (ULN2003 Driver)
* **Drive Modes:**
  * Full-step mode (`f2048`): 2048 steps per `360°` shaft revolution, higher holding torque.
  * Half-step mode (`h4096`): 4096 steps per `360°` shaft revolution, smoother angular resolution.
* **Thermal Observation:** Noticeable coil warming occurs during stationary holding when phase coils remain energized without releasing pins (`LOW`), illustrating static holding current dissipation ($P = I^2 R$).
### ** Task1 Picture: ** :https://github.com/liusihan54/iot-portfolio-templateSihan/tree/main/Module07
---

## 3. Task 2 – Ultrasonic Closed-Loop Control (`task2-sensor-loop`)

### 3.1 System Architecture
* **Controller:** ESP32 Dev Module
* **Sensor:** RCWL-1601 Ultrasonic Distance Sensor (`Trig = GPIO 5`, `Echo = GPIO 18`, `VCC = 5 V`)
* **Actuator:** SG90 Servo (`GPIO 13`, `5 V` supply)

### 3.2 Hysteresis & Safety Interlock Verification
* **Thresholds:** Open trigger at `dist < 15.0 cm` (`90°`/`105°`), close reset at `dist > 22.0 cm` (`0°`/`15°`), creating a **`7.0 cm` hysteresis dead-band**.

| Test Scenario | Experimental Condition | Observed Serial & Actuator Behavior | Verified Mechanism |
| :--- | :--- | :--- | :--- |
| **Normal Loop Response** | Hand moves `< 15.0 cm` (`14.6 cm`, `13.1 cm`), then retreats `> 22.0 cm` (`36.2 cm`, `29.2 cm`) | `[ACTION]` logs printed; servo smoothly transitions to `OPEN` and resets to `CLOSED` | Closed-loop sensor-actuator feedback |
| **Hysteresis Dead-Band** | Target fluctuates inside `15.2 cm – 18.7 cm` | `[HOLD]` logged continuously; servo remains completely stationary without chattering | **Hysteresis** eliminates boundary oscillation |
| **Sensor Fault / Timeout** | Echo wire disconnected or object inside `< 2 cm` blind zone | `[SAFETY] Echo timeout / out-of-range -> Forced CLOSED` printed; servo forced to safe closed position | **Safety Interlock (Fail-Safe)** prevents runaway actuation |
### **Task2 Video:https://github.com/liusihan54/iot-portfolio-templateSihan/tree/main/Module07**
---

## 4. Task 3 – 12 V Electromagnetic Lock & Thermal Protection (`task3-lock`)

### 4.1 Hardware & Protection Design
* **Actuator:** 12 V Solenoid Drawer Lock isolated from ESP32 `3.3 V` logic via relay module (`RELAY_PIN = GPIO 23` / `GPIO 26`, common `GND`).
* **Thermal & Safety Monitoring:** DS18B20 1-Wire temperature sensor (`GPIO 4`) + software energize timeout & cooldown lockouts.

### 4.2 Experimental Results
* **Thermal Rise Test (`t`):**
  * At `t = 30 s`: `30s Temperature: 22.81 °C` (coil warming under continuous excitation).
  * At `t = 60 s`: `60s Temperature: 23.44 °C`, automatic cut-off triggered (`Lock OFF - Cooling down`).
* **Interlock & Timeout Protection:**
  * Sending repeat activation commands (`t` / `o`) during active operation, cooldown, or sensor error (`-127.00 °C` transient disconnect) immediately triggers `Request rejected`.
  * Auto-release timer (`MAX_ENERGIZE_MS = 5000 ms` / `60000 ms`) cuts relay power automatically (`[SAFETY] Energize timeout reached -> Auto OFF`), preventing coil overheating.
### **Task3 Video:https://github.com/liusihan54/iot-portfolio-templateSihan/tree/main/Module07**
---

## 5. Task 4 – MQTT Connectivity & Mobile Dashboard (`task4-connectivity`)

### 5.1 Network & Broker Configuration
* **Transport:** Wi-Fi (`2.4 GHz`) + MQTT (`TCP Port 1883`)
* **Broker:** `broker.hivemq.com`
* **Topics:**
  * Telemetry Publish: `hsbi/conger/m7` (plain numeric payload, e.g., `20.5` – `28.0`)
  * Remote Command Subscribe: `hsbi/conger/m7/cmd` (`1`/`ON` and `0`/`OFF` controlling onboard indicator `GPIO 2`)

### 5.2 Verification
* **ESP32 Serial Monitor:** Confirmed Wi-Fi IP assignment, `[MQTT] Connected!`, and periodic publishing `[MQTT TX] Topic: hsbi/conger/m7 | Payload: 23.5 (OK)`.
* **Mobile Client (IoT MQTT Panel):** Dashboard `Module07` (`Sensor value: hsbi/conger/m7`) connected with cloud status active and displayed live updating values (`23.5`) with receive timestamps.
### **Task4 Pictures:https://github.com/liusihan54/iot-portfolio-templateSihan/tree/main/Module07**
