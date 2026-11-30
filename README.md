# 🎤 Guide Pro – Intelligent Presentation Assistance System

**An Intelligent, Real-Time Presentation Assistance Solution**

[![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP32-orange?logo=platformio)](https://platformio.org/)
[![Framework](https://img.shields.io/badge/Framework-Arduino-blue?logo=arduino)](https://www.arduino.cc/)
[![Mobile](https://img.shields.io/badge/Mobile-Flutter-02569B?logo=flutter)](https://flutter.dev/)
[![Speech Recognition](https://img.shields.io/badge/Speech%20Recognition-Vosk-green)](https://alphacephei.com/vosk/)
[![Project](https://img.shields.io/badge/Project-Creative%20Design%20Project%20I-purple)](https://www.kln.ac.lk/)

**Guide Pro** is an innovative intelligent presentation assistance system developed to improve presentation delivery in academic, professional, and corporate environments. The system combines embedded electronics, real-time audio processing, speech recognition, and mobile application technologies to help presenters manage time, identify repetitive speech patterns, and improve audience engagement.

The project was developed as part of **Group 08 – Creative Design Project I** at the University of Kelaniya, Sri Lanka.

---

## 📌 Table of Contents

- [1. Project Overview](#-1-project-overview)
- [2. Problem Statement](#-2-problem-statement)
- [3. Project Objectives](#-3-project-objectives)
- [4. Key Features](#-4-key-features)
- [5. System Architecture](#-5-system-architecture)
- [6. Hardware Components](#-6-hardware-components)
- [7. Hardware Design](#-7-hardware-design)
- [8. Firmware Development](#-8-firmware-development)
- [9. Mobile Application](#-9-mobile-application)
- [10. Communication Interfaces](#-10-communication-interfaces)
- [11. Repository Structure](#-11-repository-structure)
- [12. Development Environment](#-12-development-environment)
- [13. Getting Started](#-13-getting-started)
- [14. Building and Uploading Firmware](#-14-building-and-uploading-firmware)
- [15. Team Members](#-15-team-members)
- [16. Project Timeline](#-16-project-timeline)
- [17. Future Improvements](#-17-future-improvements)
- [18. Acknowledgements](#-18-acknowledgements)

---

## 🚀 1. Project Overview

Presentations are an essential part of academic education, professional communication, and corporate environments. However, presenters frequently experience challenges such as poor time management, repetitive speech patterns, and difficulty maintaining audience engagement.

Guide Pro addresses these challenges through an integrated hardware and software solution.

The system consists of an ESP32-based embedded device, an audio acquisition system, a visual and audio alert mechanism, and a Flutter-based mobile application.

The embedded device captures the presenter's voice through an INMP441 digital microphone and communicates audio data to the connected software system. Speech recognition using the Vosk framework enables speech-to-text processing and supports the identification of repetitive speech patterns.

A dedicated timing mechanism provides real-time presentation progress information through an OLED display, LEDs, and a buzzer.

The mobile application provides an interface for presentation monitoring, live feedback, and performance analysis.

**Project Details**

| Attribute | Description |
|---|---|
| Project Name | Guide Pro |
| Project Type | Intelligent Presentation Assistance System |
| Academic Project | Creative Design Project I |
| Institution | University of Kelaniya, Sri Lanka |
| Project Group | Group 08 |
| Project Period | November 2024 – January 2025 |
| Main Controller | ESP32 |
| Firmware Framework | Arduino Framework with PlatformIO |
| Mobile Application | Flutter |
| Speech Recognition | Vosk |
| Microphone | INMP441 |

---

## 🎯 2. Problem Statement

Presenters often encounter difficulties that negatively affect the quality and effectiveness of their presentations.

The major problems addressed by Guide Pro include:

- **Poor Time Management:** Presenters may exceed their allocated presentation time or struggle to distribute time effectively between presentation sections.
- **Repetitive Speech Patterns:** Frequent repetition of words and phrases can reduce presentation quality and audience engagement.
- **Limited Real-Time Feedback:** Presenters may not recognize speaking habits or timing issues while delivering a presentation.
- **Presentation Anxiety:** A lack of awareness about presentation progress can increase uncertainty and reduce confidence.
- **Limited Accessibility:** Presentation assistance tools that depend entirely on continuous internet connectivity may not be suitable for every environment.

Guide Pro aims to address these challenges through an intelligent, modular, and user-oriented assistance system.

---

## 💡 3. Project Objectives

The primary objectives of Guide Pro are:

1. Develop an embedded system capable of capturing presentation audio in real time.
2. Implement speech-to-text transcription using the Vosk speech recognition framework.
3. Identify repetitive words and speech patterns to provide useful feedback.
4. Develop an intelligent presentation timer with visual and audio alerts.
5. Integrate LEDs, a buzzer, and an OLED display for immediate hardware feedback.
6. Develop a Flutter-based mobile application for presentation monitoring.
7. Provide presentation performance information for post-presentation analysis.
8. Design a modular hardware platform integrating the required electronic components.
9. Explore offline-capable operation to improve accessibility and reliability.

---

## ✨ 4. Key Features

### 🎙️ Real-Time Speech Recognition

- Captures the presenter's voice through the INMP441 digital microphone.
- Acquires digital audio samples using the ESP32 I2S peripheral.
- Supports audio transmission to the speech-processing system.
- Uses the Vosk framework for speech-to-text transcription.

### 🔄 Repetition Detection

- Processes recognized speech to identify repeated words and phrases.
- Provides feedback when repetitive speech patterns are detected.
- Uses visual and audio notifications to make presenters aware of their speaking habits.

### ⏱️ Intelligent Presentation Timer

- Allows the presentation duration to be configured through the mobile application.
- Provides a countdown mechanism.
- Displays the remaining presentation time on the OLED display.
- Uses different LED indications according to the remaining time.
- Activates the buzzer during the final countdown period.

### 💡 Visual and Audio Feedback

- Green LED: Early presentation warning stage.
- Orange LED: Intermediate presentation warning stage.
- Red LED: Final warning stage.
- Buzzer: Audio notification during the final countdown.

### 📱 Mobile Application

- Flutter-based user interface.
- Presentation timer configuration.
- Real-time presentation feedback.
- Presentation monitoring.
- Post-presentation performance analysis.

### 🌐 Wireless Communication

- Wi-Fi connectivity between the embedded device and connected software.
- HTTP-based control and timer management.
- TCP-based audio streaming.

### 🔌 Modular Hardware Architecture

- ESP32-based embedded processing.
- Dedicated digital microphone interface.
- OLED display interface.
- Independent LED and buzzer feedback components.
- Custom-designed PCB integration.

---

## 🏗️ 5. System Architecture

Guide Pro follows a modular hardware-software architecture in which audio acquisition, embedded control, speech processing, and user interaction operate as interconnected components.

### Overall System Architecture

```text
                  PRESENTER
                      |
                      v
               INMP441 MICROPHONE
                      |
                      v
                 ESP32 DEVICE
                      |
          +-----------+-----------+
          |           |           |
          v           v           v
       I2S Audio   Presentation   OLED Display
       Acquisition   Timer
          |           |
          |      +----+---------+
          |      |              |
          |      v              v
          |    LED Alerts    Buzzer
          |
          v
      Wi-Fi Communication
          |
          v
     Audio Streaming
          |
          v
   SPEECH PROCESSING SYSTEM
          |
          v
    VOSK SPEECH RECOGNITION
          |
          v
    TRANSCRIPTION ANALYSIS
          |
          v
    REPETITION DETECTION
          |
          v
     FLUTTER MOBILE APP
          |
          v
    LIVE FEEDBACK AND
    PERFORMANCE ANALYSIS
```

*Conceptual system architecture illustrating the project's major functional components.*

### Main System Modules

| Module | Responsibility |
|---|---|
| Audio Acquisition | Captures microphone audio samples |
| Embedded Controller | Manages hardware and communication |
| Timer Management | Controls presentation countdown |
| Feedback System | Controls LEDs, buzzer, and OLED |
| Speech Processing | Converts speech into text |
| Repetition Analysis | Identifies repeated speech patterns |
| Mobile Application | Displays feedback and performance information |

---

## 🔧 6. Hardware Components

The hardware platform integrates the following major components.

| Component | Purpose |
|---|---|
| ESP32 Development Board | Main embedded controller |
| INMP441 Microphone | Digital voice acquisition |
| OLED Display (128 × 64) | Presentation timer and status display |
| Green LED | Early warning indication |
| Orange LED | Intermediate warning indication |
| Red LED | Final warning indication |
| Buzzer | Audio warning and notification |
| Custom PCB | Hardware integration and interconnection |

### Main Controller – ESP32

The ESP32 is responsible for:

- Microphone data acquisition.
- I2S peripheral management.
- Wi-Fi connectivity.
- TCP audio streaming.
- HTTP server operations.
- Countdown timer management.
- OLED display updates.
- LED and buzzer control.
- FreeRTOS task execution.

### INMP441 Digital Microphone

The INMP441 is used to capture the presenter's voice.

It communicates with the ESP32 using the I2S digital audio interface.

The main firmware configuration uses:

- Sampling frequency: 48 kHz.
- Sample format: 16-bit.
- Channel configuration: Left channel.
- Audio acquisition: I2S peripheral.

---

## 🔌 7. Hardware Design

A custom hardware design was developed to integrate the ESP32, microphone, display, and presentation feedback components into a single platform.

The hardware design resources are maintained separately from the firmware source code.

The complete Guide Pro workspace includes:

- Hardware design reference images.
- Electronic circuit design resources.
- PCB design resources.
- EasyEDA project files.
- Hardware development information.

The EasyEDA project files are maintained in the separate hardware design directory to preserve the original circuit and PCB design data.

---

## 💻 8. Firmware Development

The embedded firmware was originally developed using the Arduino IDE and subsequently migrated into a PlatformIO-based development environment.

The firmware repository maintains three independent development targets.

### 8.1 Main Guide Pro Firmware

**Environment:** `guide_pro_final_working`

This is the primary embedded firmware responsible for the integrated Guide Pro device.

Its main responsibilities include:

- ESP32 initialization.
- Wi-Fi connection management.
- I2S microphone configuration.
- Audio acquisition and transmission.
- HTTP server configuration.
- Presentation countdown management.
- OLED display control.
- LED and buzzer notifications.
- FreeRTOS task management.

### 8.2 Display, LEDs and Buzzer Firmware

**Environment:** `display_and_LEDs_Buzzer`

This is a separate firmware target used for developing and testing the visual and audio feedback components.

It supports independent testing of the display, LEDs, and buzzer without requiring the complete main firmware.

### 8.3 Microphone Data Streaming Firmware

**Environment:** `mic_sending_data`

This is a separate firmware target dedicated to microphone-related audio acquisition and data transmission development.

It supports independent development and testing of the microphone data streaming functionality.

### Firmware Development Framework

| Technology | Purpose |
|---|---|
| C++ | Embedded firmware development |
| Arduino Framework | ESP32 hardware abstraction |
| PlatformIO | Project configuration and build management |
| FreeRTOS | Concurrent firmware task execution |
| I2S | Digital audio communication |
| Wi-Fi | Wireless connectivity |
| HTTP | Device control interface |
| TCP | Audio data transmission |

---

## 🌐 9. Mobile Application

The Guide Pro mobile application was developed using Flutter.

It provides the user-facing interface for interacting with the embedded device and monitoring presentation performance.

### Main Application Functions

- Presentation timer configuration.
- Live presentation monitoring.
- Speech transcription integration.
- Repetition-related feedback.
- Presentation performance tracking.
- Post-presentation analysis.

The mobile application forms an important part of the overall Guide Pro ecosystem by connecting embedded hardware functionality with user interaction.

---

## 📡 10. Communication Interfaces

The main embedded firmware implements two network communication interfaces.

### HTTP Control Server

The ESP32 hosts an HTTP server on port `5000`.

The available endpoints in the main firmware are:

| Endpoint | Method | Purpose |
|---|---|---|
| `/set-time?seconds=300` | GET | Configure and start the presentation countdown |
| `/stop-timer` | GET | Stop the countdown |
| `/status` | GET | Retrieve timer status |

**Example: Start a five-minute timer**

```http
GET /set-time?seconds=300
```

Example response:

```json
{
  "status": "success",
  "message": "Timer started",
  "seconds": 300
}
```

**Example: Retrieve timer status**

```http
GET /status
```

Example response:

```json
{
  "status": "active",
  "remainingSeconds": 240,
  "totalSeconds": 300
}
```

**Example: Stop the timer**

```http
GET /stop-timer
```

### TCP Audio Streaming

The main firmware implements a TCP audio server on port `12345`.

The ESP32:

1. Initializes the I2S microphone interface.
2. Waits for a TCP client connection.
3. Reads audio samples from the INMP441 microphone.
4. Transmits the acquired audio data through the TCP connection.
5. Closes the connection after the streaming operation.

The current main firmware uses 16-bit audio samples at a 48 kHz sampling rate.

---

## 📂 11. Repository Structure

The Guide Pro project is organized to separate firmware, original development sketches, and supporting project documentation.

```text
Guide-Pro/
│
├── Gallery/
│   │
│   ├── Demo videos/
│   │
│   ├── Hardware design images/
│   │
│   ├── Team members/
│   │
│   └── What it can do videos/
│
├── Guide Pro Code/
│   │
│   ├── .pio/
│   │
│   ├── display_and_LEDs_Buzzer/
│   │
│   ├── guide_pro_final_working/
│   │
│   ├── mic_sending_data/
│   │
│   ├── src/
│   │   └── main.cpp
│   │
│   ├── .gitignore
│   │
│   ├── platformio.ini
│   │
│   └── README.md
│
└── Guide Pro Hardware design EasyEDA/
    │
    ├── Creative design project Guide Pro.json
    │
    ├── PCB Creative design project Guide Pro.json
    │
    └── info
```

### Directory Description

| Directory / File | Description |
|---|---|
| `Gallery/` | Project videos, photographs, and presentation resources |
| `Guide Pro Code/` | Main firmware repository |
| `.pio/` | PlatformIO build and development data |
| `guide_pro_final_working/` | Original main firmware sketch |
| `display_and_LEDs_Buzzer/` | Original display and feedback sketch |
| `mic_sending_data/` | Original microphone streaming sketch |
| `src/` | PlatformIO source entry point |
| `platformio.ini` | PlatformIO build configuration |
| `README.md` | Project and development documentation |
| `Guide Pro Hardware design EasyEDA/` | Original circuit and PCB design resources |

**Note:** The Gallery and hardware design directories are supporting project resources. They are not part of the PlatformIO compilation process.

---

## 🛠️ 12. Development Environment

The firmware development environment uses PlatformIO with the Arduino framework.

### Required Software

| Software | Purpose |
|---|---|
| Visual Studio Code | Development environment |
| PlatformIO IDE | Embedded project management |
| ESP32 Platform | ESP32 compilation and upload |
| Git | Version control |
| Arduino Framework | Embedded firmware framework |

### Main Libraries

The main firmware uses the following libraries and ESP32 framework components:

| Library | Purpose |
|---|---|
| Wire | I2C communication |
| Adafruit GFX | Graphics support |
| Adafruit SSD1306 | OLED display control |
| WiFi | ESP32 Wi-Fi connectivity |
| WebServer | HTTP server |
| ESP-IDF I2S Driver | Digital audio acquisition |

PlatformIO manages the required framework packages and external library dependencies.

---

## 🚀 13. Getting Started

### Step 1: Clone the Repository

```bash
git clone [<YOUR-GITHUB-REPOSITORY-URL>](https://github.com/Ganamoorthy/Guide-Pro.git)
```

### Step 2: Open the Firmware Project

Open the `Guide Pro Code` directory in Visual Studio Code.

Ensure that the PlatformIO extension is installed.

### Step 3: Install Dependencies

Open the PlatformIO project and allow PlatformIO to resolve the configured framework and library dependencies.

### Step 4: Configure Wi-Fi Credentials

Configure the appropriate Wi-Fi network credentials for your development environment.

**Security recommendation:** Never commit personal Wi-Fi credentials, passwords, or other secrets to a public repository. Use a separate local configuration header or an appropriate build-time secrets configuration.

### Step 5: Connect the ESP32

Connect the development board to your computer using USB.

Select the correct serial port when uploading firmware.

---

## ⚙️ 14. Building and Uploading Firmware

The repository contains three independent PlatformIO environments.

Open the VS Code terminal inside the `Guide Pro Code` directory.

### Build Main Firmware

```bash
pio run -e guide_pro_final_working
```

### Build Display, LEDs and Buzzer Firmware

```bash
pio run -e display_and_LEDs_Buzzer
```

### Build Microphone Streaming Firmware

```bash
pio run -e mic_sending_data
```

### Upload Main Firmware

```bash
pio run -e guide_pro_final_working -t upload
```

### Upload Display and Feedback Firmware

```bash
pio run -e display_and_LEDs_Buzzer -t upload
```

### Upload Microphone Firmware

```bash
pio run -e mic_sending_data -t upload
```

### Open Serial Monitor

```bash
pio device monitor -b 115200
```

**Important:** Build and upload only one firmware environment at a time. Each environment represents a separate firmware target.

---

## 👥 15. Team Members

Guide Pro was developed by Group 08 as part of Creative Design Project I at the University of Kelaniya.

| Team Member | Registration Number |
|---|---|
| [Prinshiga Chandrasegaram](https://www.linkedin.com/in/prinshiga/) | EC/2021/045 |
| [Hashmithan Sugumar](https://www.linkedin.com/in/hashmithan/) | EC/2021/056 |
| [Ganamoorthy Sivadhas](https://www.linkedin.com/in/ganamoorthy-sivadhas-334668285/) | EC/2021/063 |
| [Siboshan Anthonippillai](https://www.linkedin.com/in/siboshan-anthonippillai-74174b246/) | EC/2021/067 |
| Mathivany Vivekanantharasa | EC/2021/072 |
| [Chankavi Thayananthan](https://www.linkedin.com/in/chankavithaya/) | EC/2021/079 |

---

## 📅 16. Project Timeline

| Period | Activity |
|---|---|
| November 2024 | Project development and initial implementation |
| November – December 2024 | Hardware development and embedded software integration |
| December 2024 – January 2025 | Mobile application integration, system refinement, and testing |
| January 2025 | Project completion and presentation |

---

## 🔮 17. Future Improvements

Guide Pro provides a foundation for further development in intelligent presentation assistance.

Potential improvements include:

### 🌍 Multilingual Speech Recognition
Expand speech recognition capabilities to support multiple languages and improve accessibility.

### 🧠 AI-Driven Presentation Analytics
Introduce advanced AI-based analysis to evaluate presentation structure, speaking habits, and communication effectiveness.

### ☁️ Cloud-Based Collaboration
Explore cloud-based storage and collaborative features for sharing presentation performance information.

### 📊 Advanced Performance Evaluation
Introduce additional presentation metrics, including speaking speed, filler-word frequency, and speech pattern analysis.

### 🎯 Personalized Presentation Recommendations
Provide presenters with personalized feedback and suggestions to improve their presentation skills.

---

## 🙏 18. Acknowledgements

We would like to express our sincere gratitude to the University of Kelaniya and everyone who supported us throughout the development of Guide Pro.

This project provided valuable practical experience in embedded systems, electronics, PCB design, audio processing, wireless communication, mobile application development, and system integration.

The project also strengthened our teamwork, problem-solving, research, and engineering design skills.

---

## 📬 Connect With Us

We welcome opportunities to discuss the project, share technical knowledge, and explore potential collaborations.

**Project:** Guide Pro – Intelligent Presentation Assistance System

**Institution:** University of Kelaniya, Sri Lanka

**Developed by:** Group 08 – Creative Design Project I

**Project Period:** November 2024 – January 2025

**Connect:** [Ganamoorthy Sivadhas – LinkedIn](https://www.linkedin.com/in/ganamoorthy-sivadhas-334668285/)

---

## 🏷️ Technologies and Topics

`ESP32` · `Embedded Systems` · `Arduino` · `PlatformIO` · `C++` · `Flutter` · `Vosk` · `Speech Recognition` · `Audio Processing` · `INMP441` · `I2S` · `Wi-Fi` · `TCP/IP` · `HTTP` · `OLED` · `PCB Design` · `IoT`

**Guide Pro – Helping Presenters Deliver with Confidence.** 🎤💡
