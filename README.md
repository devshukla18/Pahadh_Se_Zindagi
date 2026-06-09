# Pahad Se Zindagi

### Nature-Inspired IoT Disaster Early Warning System

## Overview

Pahad Se Zindagi is an AI-powered IoT Disaster Early Warning System designed to monitor environmental conditions and predict potential disaster risks in vulnerable regions. The system combines IoT sensors, edge AI, cloud connectivity, and real-time alerts to provide proactive disaster risk assessment.

Environmental parameters such as vibration, soil moisture, and water level are collected through sensors connected to an ESP32 microcontroller. The data is processed using an HHO-Optimized Artificial Neural Network (ANN) deployed with TensorFlow Lite for efficient edge inference. Based on predicted risk levels, the system triggers visual and audio alerts while simultaneously updating a cloud dashboard.

---

## Key Features

* Real-time environmental monitoring
* AI-based disaster risk prediction
* Edge AI inference using TensorFlow Lite
* ESP32-based low-power architecture
* Cloud-based monitoring dashboard
* RGB LED risk indication
* Buzzer alert system
* IoT-enabled remote monitoring
* Risk classification:

  * Normal
  * Medium
  * High

---

## System Architecture

The system integrates multiple environmental sensors with an ESP32 microcontroller. Sensor readings are analyzed by an HHO-Optimized ANN model, which predicts disaster risk levels and triggers cloud updates and local alerts.

---

https://drive.google.com/file/d/1QnUe_EfCrCSIt6gDPPHuovV-B8PaZLEC/view?usp=sharing

<img width="786" height="361" alt="image" src="https://github.com/user-attachments/assets/aaaf3e7a-4d9b-4e56-906f-6057a2e760d5" />

## Hardware Components

| Component                       | Purpose                   |
| ------------------------------- | ------------------------- |
| ESP32                           | Main Controller           |
| ADXL345                         | Vibration Monitoring      |
| Capacitive Soil Moisture Sensor | Soil Condition Monitoring |
| HC-SR04                         | Water Level Detection     |
| RGB LED                         | Visual Risk Indicator     |
| Buzzer                          | Emergency Alert           |
| Power Supply                    | System Operation          |

---

## Circuit Diagram


The circuit connects environmental sensors to the ESP32, enabling real-time data acquisition and AI-based risk assessment.


### Working Demonstration

https://drive.google.com/file/d/1V-jQixYDCXReh99ywjmB3Ejm1fW-nvmG/view?usp=sharing 

Here is the working video!!
---

## Working Flow

1. Sensors continuously collect environmental data.
2. ESP32 preprocesses incoming sensor readings.
3. TensorFlow Lite model performs risk prediction.
4. Risk level is classified as Normal, Medium, or High.
5. Results are sent to Firebase Cloud.
6. Dashboard displays real-time status.
7. RGB LED and buzzer provide immediate local alerts.

---

## Machine Learning Model

### Model

* Artificial Neural Network (ANN)

### Optimization Technique

* Harris Hawks Optimization (HHO)

### Deployment

* TensorFlow Lite (Edge AI)

### Objectives

* Anomaly Detection
* Risk Classification
* Early Warning Generation

---

## Results

* Reduced false-positive alerts by approximately 25%
* Improved disaster risk detection accuracy
* Real-time monitoring and alert generation
* Enhanced disaster preparedness and response

---

## Technology Stack

### Hardware

* ESP32
* ADXL345
* HC-SR04
* Capacitive Soil Moisture Sensor
* RGB LED
* Buzzer

### Software

* Arduino IDE
* TensorFlow Lite
* Firebase
* Python
* Machine Learning

### Cloud

* Firebase Realtime Database

---

## Future Enhancements

* Mobile Application
* GPS-based Location Tracking
* Multi-node Sensor Network
* Weather API Integration
* SMS and WhatsApp Emergency Alerts

---



---

## License

This project is intended for academic and research purposes.
The Patent is already in process.
