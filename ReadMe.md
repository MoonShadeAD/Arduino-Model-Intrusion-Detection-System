# Arduino-Based Model Intrusion Detection System

A miniature room-security prototype using Arduino UNO to monitor movement, proximity and environmental changes.

## Overview

The **Arduino-Based Model Intrusion Detection System** is an embedded electronics project designed to demonstrate how a protected room can be monitored using multiple sensors. The system is intended for a model environment representing a museum room, house, gallery or secured display area. It detects selected changes within the monitored space and generates local alerts when sensor observations indicate possible activity.

The project combines an IR sensor, ultrasonic sensor and light-dependent resistor (LDR) to demonstrate basic intrusion detection and temporal correlation of sensor events.

> **NOTE:** This is an educational prototype and is not intended to replace professional security or alarm systems.

## Objectives

- Build a low-cost model room monitoring system using Arduino UNO.
- Detect movement or presence using an IR sensor.
- Monitor distance changes using an ultrasonic sensor.
- Detect significant changes in light intensity using an LDR.
- Combine sensor observations to demonstrate multi-sensor event correlation.
- Generate visual and audible alerts.
- Display event information through the Arduino Serial Monitor.

## Features

- **Movement detection:** Uses an IR sensor to detect activity within its sensing range.
- **Proximity monitoring:** Uses an ultrasonic sensor to measure distance and detect significant changes.
- **Light-change detection:** Uses an LDR to identify changes in illumination.
- **Multi-sensor correlation:** Evaluates whether events from different sensors occur within a short time window.
- **Alert indication:** Uses LEDs and a buzzer to indicate the system's alert level.
- **Serial event logging:** Displays sensor events and system status on the Serial Monitor.
- **Arm/disarm control:** Uses a physical switch to enable or disable monitoring.

## Hardware Components

| Component | Purpose |
|---|---|
| Arduino UNO | Main controller |
| IR sensor | Movement or presence detection |
| Ultrasonic sensor | Distance measurement |
| LDR | Light intensity monitoring |
| LEDs | Visual status and alert indication |
| Buzzer | Audible alert |
| Switch | Arm/disarm control |
| Resistors and wires | Circuit connections |

## System Architecture

The system follows a simple sensor-monitoring workflow:

1. Sensors continuously monitor the model room while the system is armed.
2. The Arduino reads sensor values and compares them with configured thresholds.
3. Significant sensor changes are recorded as events.
4. Events from different sensor channels are evaluated within a defined time window.
5. The system assigns an alert level based on the number of sensor channels reporting recent events.
6. LEDs, the buzzer and Serial Monitor provide feedback.

## Event Correlation

The prototype uses a **Multi-Sensor Temporal Event Correlation Algorithm (MSTECA)**, a descriptive name for the project's own logic. The current implementation considers sensor events occurring within a configurable time window.

| Correlated sensor channels | Demonstration alert level |
|---|---|
| One sensor | Level 1 – Single sensor observation |
| Two sensors | Level 2 – Multi-sensor observation |
| Three sensors | Level 3 – Multiple-channel observation |

The alert level represents the number of sensor channels reporting recent events. It does not establish that an intrusion has occurred.

## Software and Tools

- Arduino UNO
- Arduino IDE
- Arduino C/C++
- Arduino Serial Monitor

## Getting Started

### 1. Clone the repository

```bash
git clone https://github.com/MoonShadeAD/Arduino-Model-Intrusion-Detection-System
```

Open the downloaded project folder.

### 2. Open the Arduino sketch

Open the `.ino` file in Arduino IDE.

### 3. Connect the hardware

Connect the sensors, LEDs, buzzer and switch according to the project's wiring diagram.

![Architecture Diagram](Images/Architecture%20Diagram.png)  

### 4. Select the board and port

In Arduino IDE:

- Select **Tools → Board → Arduino AVR Boards → Arduino Uno**
- Select the correct Arduino COM port under **Tools → Port**

### 5. Upload the code

Click **Upload** and wait for the IDE to report that the upload has completed.

### 6. Monitor the system

Open **Tools → Serial Monitor** and set the baud rate to **9600**.

Use the physical switch to arm or disarm the monitoring system.

## Sample Serial Monitor Output

### 1. System initialization and arm/disarm

```txt
FORENSIC MONITORING SYSTEM
System initialized.
Switch ON to arm monitoring.
```

When you close the switch (D8 connected to GND):

```txt
SYSTEM ARMED
```

When you open the switch:

```txt
SYSTEM DISARMED
```

### 2. Five sample readings at each detection level

#### Level 1 — Single sensor detection

We assume the system is armed and the sensors are initially stable. Only one sensor has registered an event within the 5-second correlation window. For example, the IR sensor detects movement:

```txt
========== EVENT RECORD ==========
EVENT ID: 1
ELAPSED TIME (ms): 12500
SOURCE: IR SENSOR - DETECTION
MEASURED VALUE: 1.00
CORRELATED SENSOR COUNT: 1
CLASSIFICATION: LEVEL 1 - SINGLE OBSERVATION
==================================
```

#### Level 2 — Multi-sensor correlation

Two different sensors register events within 5 seconds. Example: IR detects movement, followed by an ultrasonic distance change.

```txt
========== EVENT RECORD ==========
EVENT ID: 6
ELAPSED TIME (ms): 21000
SOURCE: IR SENSOR - DETECTION
MEASURED VALUE: 1.00
CORRELATED SENSOR COUNT: 1
CLASSIFICATION: LEVEL 1 - SINGLE OBSERVATION
==================================

========== EVENT RECORD ==========
EVENT ID: 7
ELAPSED TIME (ms): 22400
SOURCE: ULTRASONIC - DISTANCE CHANGE
MEASURED VALUE: 38.00
CORRELATED SENSOR COUNT: 2
CLASSIFICATION: LEVEL 2 - MULTI-SENSOR CORRELATION
==================================
```

#### Level 3 — Multiple-channel correlation

All three sensors register events within the 5-second window. Example sequence:

```txt
========== EVENT RECORD ==========
EVENT ID: 11
ELAPSED TIME (ms): 30000
SOURCE: IR SENSOR - DETECTION
MEASURED VALUE: 1.00
CORRELATED SENSOR COUNT: 1
CLASSIFICATION: LEVEL 1 - SINGLE OBSERVATION
==================================

========== EVENT RECORD ==========
EVENT ID: 12
ELAPSED TIME (ms): 31200
SOURCE: ULTRASONIC - DISTANCE CHANGE
MEASURED VALUE: 32.00
CORRELATED SENSOR COUNT: 2
CLASSIFICATION: LEVEL 2 - MULTI-SENSOR CORRELATION
==================================

========== EVENT RECORD ==========
EVENT ID: 13
ELAPSED TIME (ms): 32800
SOURCE: LDR - LIGHTING CHANGE
MEASURED VALUE: 780.00
CORRELATED SENSOR COUNT: 3
CLASSIFICATION: LEVEL 3 - MULTIPLE-CHANNEL CORRELATION
==================================
```

### 3. What the LEDs and buzzer should do

| System state   | Green LED | Yellow LED | Red LED | Buzzer |
| -------------- | --------- | ---------- | ------- | ------ |
| Disarmed       | OFF       | OFF        | OFF     | OFF    |
| Armed, Level 1 | ON        | OFF        | OFF     | OFF    |
| Armed, Level 2 | OFF       | ON         | OFF     | Pulses |
| Armed, Level 3 | OFF       | OFF        | ON      | Pulses |

## Model Images

![](Images/1.jpeg)
![](Images/2.jpeg)
![](Images/3.jpeg)

> **NOTE:** I didn't have enough $330\Omega$ resistors so I wasn't able to add them to the LEDs.

## Current Limitations

- Sensor readings depend on the sensor module, placement and surrounding conditions.
- The IR sensor may not reliably detect every type of movement or object.
- The ultrasonic sensor has a limited sensing range and can produce inaccurate readings.
- LDR readings vary with ambient lighting and circuit configuration.
- The current event log is displayed through Serial Monitor and is not stored permanently.
- The system does not identify individuals or determine intent.
- Sensor correlation can produce false alerts and should not be treated as proof of intrusion.

## Applications

This project can be used as a learning model for:

- Museum or gallery room monitoring
- Model house security
- Protected display or exhibit monitoring
- Embedded systems and sensor integration demonstrations
- Introductory intrusion-detection concepts
- Multi-sensor event correlation experiments

## Future Improvements

Possible future extensions include:

- Sensor clusters
- Improved sensor calibration and noise filtering
- More robust event correlation
- Persistent event storage
- A dedicated display interface
- Wireless monitoring and remote notifications
- A larger-scale model room with multiple monitored zones

These are possible future developments and are not part of the current hardware implementation.

## Disclaimer

This project is developed for educational and demonstration purposes. It is a model intrusion-detection system and has not been validated for real-world security use. It should not be relied upon to protect valuable property or ensure personal safety.

## Contributors

Developed by [Anik Dasgupta](https://github.com/MoonShadeAD) as a student electronics and embedded systems project.

Contributions, suggestions and improvements are welcome at anik.bsmsfs7242906@nfsu.ac.in