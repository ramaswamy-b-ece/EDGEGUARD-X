# EDGEGUARD-X – TinyML Model Documentation

## 1. Model Overview
EDGEGUARD-X uses Edge Impulse and TinyML
for industrial motor condition monitoring
and fault classification.

## 2. Development Platform
- Platform: Edge Impulse
- Programming Environment: Arduino IDE
- Target Board: ESP32-S3 N16R8

## 3. Input Parameters
The model uses four input features:

1. Temperature_C
2. Current_A
3. Vibration
4. RPM

## 4. Classification Classes
- Normal
- Warning
- Critical

## 5. Data Acquisition
- Sampling Frequency: 1 Hz
- Sample Duration: 10 seconds
- Input Features: 4

## 6. Model Deployment
- Deployment Format: Edge Impulse Arduino Library
- Target: ESP32-S3

## 7. Application
- Real-time motor condition monitoring
- Abnormal condition classification
- Fault detection demonstration
- Predictive maintenance prototype

## 8. Project Limitations
This is an academic prototype.
Further testing with real industrial data
is required before practical deployment.

Health and Remaining Useful Life (RUL)
values are demonstration indicators and
are not validated industrial predictions.

## 9. Project Status
TinyML model training completed.
Arduino library exported for deployment.
