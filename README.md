# IoT Telemetry System - Complete Beginner's Guide

## 📋 Project Overview
This project creates a professional IoT telemetry system where:
## 🎯 Features

- ✅ **Real-time sensor data simulation** (Temperature, Pressure, Altitude)
- ✅ **UART communication** between STM32 and ESP32
- ✅ **FreeRTOS multitasking** on both microcontrollers
- ✅ **Web-based dashboard** with HTTP polling (updates every 2 seconds)
- ✅ **Beautiful responsive UI** that works on any device
- ✅ **Live data history** showing last 10 readings
- ✅ **JSON data format** for easy integration
- ✅ **WiFi connectivity** for remote monitoring

## 🛠️ Hardware Requirements
1. STM32 Board (any of these):
   - STM32F4 Discovery
   - STM32 Nucleo-64 (F401RE, F446RE)
   - Blue Pill (STM32F103C8T6)
   - STM32F769I-EVAL
2. ESP32 Development Board
3. 3x Jumper Wires (Female-to-Female recommended)
4. 2x USB Cables (Micro-USB or USB-C depending on boards)
5. Computer with Windows/Linux/Mac

## 💻 Software Requirements
- STM32CubeIDE (free from ST website)
- Arduino IDE (version 2.0+) or PlatformIO
- Serial Monitor (built into Arduino IDE)
- Web Browser (Chrome, Firefox, Edge)

## 📁 Project Structure
```
Telemetry System/
├── STM32/                  # STM32 project files
│   ├── Core/
│   │   ├── Inc/           # Header files
│   │   └── Src/           # Source files
│   └── README_STM32.md    # STM32 setup guide
├── ESP32/                  # ESP32 project files
│   ├── telemetry_esp32/   # Arduino sketch
│   └── README_ESP32.md    # ESP32 setup guide
├── WebDashboard/          # Web interface files
│   ├── index.html
│   ├── style.css
│   └── script.js
├── Docs/                  # Documentation
│   ├── WIRING_GUIDE.md
│   ├── TROUBLESHOOTING.md
│   └── FAQ.md
└── README.md             # This file

```

## 🚀 Quick Start Guide

### Step 1: Hardware Setup
1. Connect STM32 TX pin to ESP32 RX2 (GPIO16)
2. Connect both GND pins together
3. Connect both boards to your computer via USB
4. See `Docs/WIRING_GUIDE.md` for detailed instructions

### Step 2: Program STM32
1. Install STM32CubeIDE
2. Follow instructions in `STM32/README_STM32.md`
3. Upload the code to your STM32 board

### Step 3: Program ESP32
1. Install Arduino IDE
2. Follow instructions in `ESP32/README_ESP32.md`
3. Configure your WiFi credentials
4. Upload the code to your ESP32 board

### Step 4: Access Dashboard
1. Open Serial Monitor to see ESP32's IP address
2. Open web browser and navigate to the IP address
3. Watch real-time data updates!

## 📊 System Architecture

```
┌─────────────┐         ┌─────────────┐         ┌─────────────┐
│   STM32     │  UART   │    ESP32    │  WiFi   │   Browser   │
│             │────────▶│             │────────▶│  Dashboard  │
│ Sensor Sim  │ 115200  │ Web Server  │  HTTP   │  Real-time  │
│ FreeRTOS    │  baud   │   /data     │ Polling │   Updates   │
└─────────────┘         └─────────────┘         └─────────────┘
     │                        │                        │
     │ Generates JSON         │ Serves HTML            │ Fetches data
     │ Every 2 seconds        │ + JSON endpoint        │ Every 2 seconds
     └────────────────────────┴────────────────────────┘
```

## 🎯 Learning Objectives
- Understanding UART communication between microcontrollers
- Working with FreeRTOS tasks and queues
- Creating web servers on ESP32
- Real-time data updates with HTTP polling
- JSON data formatting and parsing

## 🆘 Need Help?
- Check `Docs/TROUBLESHOOTING.md` for common issues
- Read `Docs/FAQ.md` for frequently asked questions
- Each folder has its own README with detailed instructions

## 📝 License
This is an educational project. Feel free to use and modify!

---
**Ready to start? Go to `Docs/WIRING_GUIDE.md` first!**
