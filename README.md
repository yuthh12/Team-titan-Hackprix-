# 🛡️ LockShield

### Detect. Defend. Protect. Before the Break-In Happens.

LockShield is an AI-powered smart security system that proactively detects intrusion attempts, analyzes threats, captures evidence, and automatically responds before unauthorized entry occurs.

Unlike traditional CCTV systems that only record incidents, LockShield combines IoT, Embedded Systems, and Artificial Intelligence to provide real-time threat detection and automated protection.

---

## 🚨 Problem Statement

Most security systems notify users after a break-in has already occurred. Traditional surveillance solutions provide recordings but lack intelligent threat assessment and automated response mechanisms.

LockShield addresses this challenge by detecting suspicious door disturbances, analyzing threats using AI, and initiating protective actions before a break-in occurs.

---

## 💡 Solution

LockShield continuously monitors door vibrations using a vibration sensor connected to an ESP32.

When suspicious activity is detected:

1. Threat level is classified based on vibration patterns.
2. ESP32-CAM captures real-time images.
3. Images are analyzed using Google Gemini AI.
4. Telegram alerts are sent with evidence and threat assessment.
5. High-risk threats trigger automatic door locking and buzzer activation.

---

## ⚙️ System Workflow

Door Disturbance

↓

Vibration Detection

↓

Threat Classification

↓

ESP32-CAM Image Capture

↓

Local Storage

↓

Gemini AI Analysis

↓

Telegram Alert

↓

Owner Notification


High Threat

↓

Door Lock Activation

↓

Buzzer Alert


---

## 🔧 Technology Stack

### Hardware

* ESP32
* ESP32-CAM
* Vibration Sensor
* Door Lock Mechanism
* Buzzer
* SD Card

### Software

* Python
* Embedded C
* Flask
* Google Gemini AI
* Telegram Bot API

---

## ✨ Key Features

* Multi-Level Threat Detection
* Real-Time Image Capture
* AI-Powered Threat Assessment
* Instant Telegram Alerts
* Automatic Door Locking
* Buzzer-Based Intrusion Deterrence
* Low-Cost IoT Architecture
* Smart Home Ready

---

## 📱 Applications

* Homes
* Apartments
* Villas
* Offices
* Warehouses
* Gated Communities
* Smart City Security Systems

---

## 🚀 Future Scope

* Mobile Application
* Cloud Dashboard
* Face Recognition
* Multi-Sensor Fusion
* Police/Emergency Integration
* Smart City Deployment

---

## 🏆 Innovation

Traditional security systems focus on surveillance.

LockShield focuses on prevention.

By combining vibration-based intrusion detection, AI-powered image understanding, evidence collection, real-time alerts, and automated defensive actions, LockShield transforms passive surveillance into proactive protection.

---

## 👥 Team

Team Name: [Your Team Name]

Members:

* Yuthika Kanthi
* Vinay Patkari
* Anushka Bodapatla

---

## 📜 License

This project was developed as part of HackPrix 2026.
