# EDGEGUARD-X 

## Edge AI Enabled Real-Time Fault Diagnosis and Predictive Maintenance for Industrial Assets Using TinyML

![Project](https://img.shields.io/badge/Project-Academic%20Prototype-blue)
![Platform](https://img.shields.io/badge/Platform-ESP32--S3-orange)
![AI](https://img.shields.io/badge/AI-TinyML-green)
![IoT](https://img.shields.io/badge/Technology-IoT-purple)

---

## 1. Project Overview

EDGEGUARD-X is an Edge AI-enabled academic prototype developed to monitor industrial motor operating parameters and identify abnormal operating conditions using TinyML.

The system collects real-time sensor data, processes the measurements through an ESP32-S3 microcontroller, and performs machine-learning-based condition classification.

The prototype aims to demonstrate an intelligent approach to industrial motor condition monitoring, fault identification, and predictive maintenance.

## 2. Problem Statement

Industrial motors may experience abnormal operating conditions due to temperature rise, excessive current consumption, vibration, and speed variations.

Manual monitoring may not always identify abnormal conditions at an early stage.

EDGEGUARD-X demonstrates an embedded Edge AI approach to monitor these parameters and classify motor operating conditions.

## 3. Project Objectives

- Monitor industrial motor parameters in real time.
- Measure temperature, current, vibration, and RPM.
- Identify Normal, Warning, and Critical operating conditions.
- Implement TinyML-based condition classification.
- Display sensor readings and system status.
- Demonstrate IoT-based remote monitoring.
- Explore predictive maintenance indicators.

## 4. Hardware Components

| Component | Purpose |
|---|---|
| ESP32-S3 N16R8 | Main microcontroller |
| DS18B20 | Temperature measurement |
| ACS712 5A | Current measurement |
| ADXL345 | Vibration measurement |
| A3144 Hall Sensor | RPM measurement |
| RS775 DC Motor | Industrial motor prototype |
| BTS7960 | Motor driver |
| OLED Display | Real-time information display |
| Relay Module | Motor power control |

## 5. Software and Technologies

- Programming: Embedded C/C++
- Development Environment: Arduino IDE
- Microcontroller: ESP32-S3
- Machine Learning: Edge Impulse
- AI Technology: TinyML / Edge AI
- IoT Platform: Blynk
- PCB Design: KiCad
- Data Acquisition: Edge Impulse Data Forwarder

## 6. System Architecture

The system follows this workflow:

1. Sensor data acquisition.
2. Sensor data processing.
3. Feature preparation.
4. TinyML model-based classification.
5. Operating condition identification.
6. OLED display output.
7. IoT monitoring through Blynk.

## 7. Sensor Parameters

The prototype monitors four important parameters:

| Parameter | Sensor |
|---|---|
| Temperature (°C) | DS18B20 |
| Current (A) | ACS712 |
| Vibration | ADXL345 |
| Motor Speed (RPM) | A3144 Hall Sensor |

Sampling configuration:
- Sampling frequency: 1 Hz
- Sample duration: 10 seconds
- Input parameters: 4

## 8. Fault Classification

The prototype uses three operating-condition classes:

### Normal
Motor operating conditions are within the configured normal range.

### Warning
One or more monitored parameters indicate an abnormal operating condition.

### Critical
The measured operating conditions indicate a critical state requiring attention.

## 9. Key Features

- Real-time sensor monitoring.
- Temperature and current measurement.
- Vibration monitoring.
- Motor RPM measurement.
- TinyML-based condition classification.
- Normal, Warning and Critical status.
- OLED-based monitoring.
- Blynk IoT integration.
- Motor control using relay and BTS7960.
- Predictive maintenance demonstration.

## 10. Predictive Maintenance Concept

The project demonstrates health-status and Remaining Useful Life (RUL) indicators as prototype outputs.

These indicators are intended for academic demonstration and are not validated industrial lifetime predictions.

## 11. PCB Design

The custom PCB is designed using KiCad.

PCB design considerations:
- Two-layer PCB.
- FR-4 material.
- ESP32-S3 interface.
- Sensor connections.
- Separate motor power and logic sections.
- External motor driver interface.

## 12. Project Applications

Potential application areas include:

- Industrial motor condition monitoring.
- Predictive maintenance research.
- Embedded AI applications.
- Smart manufacturing demonstrations.
- Industrial IoT learning and prototyping.

## 13. Project Limitations

- Academic prototype, not an industrially validated product.
- Demonstration dataset includes simulated/synthetic data.
- Fault classification performance depends on the trained model and test conditions.
- RUL values are demonstration indicators, not validated lifetime estimates.

## 14. Future Enhancements

- Collect more real-world motor datasets.
- Improve model accuracy through additional training.
- Expand fault classification categories.
- Perform extended hardware testing.
- Improve PCB protection and reliability.
- Validate predictive maintenance indicators using long-term operational data.

## 15. Project Status

Academic prototype and demonstration.

Hardware prototyping, sensor interfacing, Edge Impulse model development, IoT integration, and PCB design are part of the project development.

## 16. Project Maintainer

**Ramaswamy B**

USN : 4GE24EC407

Electronics and Communication Engineering

Government Engineering College, Chamarajanagara, Karnataka, India.

## 17. Repository Contents

- Project documentation
- System block diagram
- Circuit diagram
- ESP32-S3 source code
- TinyML model information
- PCB design files
- Hardware prototype photographs

---

## Acknowledgement

Developed as an academic project in the Department of Electronics and Communication Engineering, Government Engineering College, Chamarajanagara.

Copyright and Usage Restrictions

Copyright © 2026 Ramaswamy B.

All Rights Reserved.

This project, including its original source code, documentation, and project design, is protected by applicable copyright laws.

No permission is granted to copy, modify, redistribute, or commercially use this work without prior written permission from the copyright holder.

Third-party libraries and tools remain subject to their respective licenses.
