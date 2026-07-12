# LockShield: Proactive AI-Powered Smart Security & Automated Edge-Defense Node

A modular, AI-driven perimeter defense and access-control prototype engineered for proactive threat mitigation in smart city environments. It integrates real-time vibration tracking, hardware-isolated photo verification, and localized automated defense mechanisms into a unified edge system.

---

## Project Overview

LockShield establishes an active monitoring state using a dual-stage architecture split between an ESP32 logic hub, an ESP32-CAM dedicated imaging peripheral, and a cloud-based AI analysis layer. 

The ecosystem consists of three foundational pipelines:
1. **Perimeter Disturbance Monitoring (Vibration Sensor):** Continuous tracking of physical door vibrations to classify spatial anomalies and structural threats.
2. **AI-Powered Threat Assessment (Google Gemini AI):** A cloud-assisted analytics pipeline that evaluates captured visual evidence to confirm active intrusion attempts.
3. **Automated Defensive Execution (Door Lock + Buzzer):** A low-latency hardware-triggered response loop that drives a local audio deterrent and initiates physical locking states during high-risk scenarios.

---

## System Architecture
┌────────────────────────┐              ┌────────────────────────┐
│         ESP32          │              │       ESP32-CAM        │
│  (Central Logic Hub)   │              │  (Imaging Peripheral)  │
├────────────────────────┤              ├────────────────────────┤
│  • Vibration Tracking  │  ──────────► │  • Instant Photo Snap  │
│  • State Classification│              │  • SD Card Logging     │
└───────────┬────────────┘              └───────────┬────────────┘
│                                       │
▼ (Cloud Interface)                     ▼ (Visual Link)
┌────────────────────────┐              ┌────────────────────────┐
│    Flask / Python      │◄─────────────────────┘   Google Gemini AI     │
│   (Telegram Bot API)   │────────────► (Threat Analysis Loop)   │
└───────────┬────────────┘              └────────────────────────┘
│
▼ (High Threat Feedback)
┌────────────────────────┐
│ Local Defense System   │──► Automated Door Lock & Active Piezo Buzzer
└────────────────────────┘
### 1. Perimeter Disturbance Pipeline (Vibration Sensor)
* **Hardware:** Digital/Analog Vibration Sensor, ESP32 Hub.
* **Pipeline Flow:** The sensor continuously monitors structural assets for kinetic variances. Upon physical impact, data streams pass directly into the ESP32 where threat levels are algorithmically classified based on vibration patterns, successfully filtering transient noise from intentional intrusion attempts.

### 2. AI-Powered Analysis & Alert Pipeline (ESP32-CAM + Gemini AI)
* **Hardware:** ESP32-CAM Module, SD Card Storage, Flask Web Framework.
* **Pipeline Flow:** Once a vibration pattern passes threshold bounds, the ESP32 activates the ESP32-CAM to execute an instant frame-capture sequence, logging the image to local storage. This image payload is routed via a Flask backend to the Google Gemini AI model for advanced contextual threat assessment. Verified threats trigger real-time notification alerts sent directly to the owner via the Telegram Bot API.

### 3. Automated Defensive Execution Pipeline (Lock + Piezo)
* **Hardware:** Electronic Door Lock Mechanism, Active Piezo Buzzer.
* **Pipeline Flow:** If the cloud evaluation or local pattern matching confirms a high-risk security breach, the central ESP32 drops into an emergency defense state. It fires a low-latency electrical pulse to engage the physical door lock mechanism, while a parallel frequency loop drives the local buzzer to act as an immediate auditory intrusion deterrent.

---

## Repository File Structure

| File Name / Path | Placement / Environment | Functional Purpose |
| :--- | :--- | :--- |
| `firmware/` | ESP32 / Embedded C | Orchestrates peripheral sensor monitoring, local state engines, and camera triggering events. |
| `server/` | Python / Flask | Manages incoming image payloads, routes queries to the Gemini AI endpoint, and fires Telegram Bot alerts. |

---

## Technical Specifications & Features

### System Configurations
* **Core Microcontrollers:** ESP32 (Logic Core) & ESP32-CAM (Imaging Node)
* **Local Caching:** On-board SD Card interface for hardware-isolated evidence logging.
* **AI Analysis Frame:** Cloud-assisted Google Gemini API integration for visual threat verification.

### Key Capabilities
* **Proactive Interception:** Shifting standard security from passive recording to active automated defense.
* **Multi-Level Threat Classification:** Pattern-based vibration monitoring prevents false positives.
* **Smart Home Ready Architecture:** Modular low-cost design optimized for seamless deployment across smart cities, offices, and residential environments.

---

## System Roadmap

### Current Features
* Automated multi-level structural vibration classification.
* Zero-latency hardware-triggered edge image capture.
* AI-assisted contextual image understanding and threat assessment.
* Instant Telegram communication network with attached photographic evidence.
* Automated physical lock activation and acoustic deterrence loops.

### Future Milestones
* **Multi-Sensor Fusion:** Integrate localized passive infrared and ultrasonic arrays to expand structural field metrics.
* **Local Facial Verification:** Implement edge-based facial recognition to bypass cloud latency for recognized residents.
* **Emergency Infrastructure Mesh:** Build out structural communication lines to route verified breach warnings to local law enforcement dashboards automatically.

---

## Project Metadata

* **Event:** HackPrix 2026
* **Team:** TechTitans
* **Members:** Yuthika Kanthi, Vinay Patkari, Anushka Bodapatla
