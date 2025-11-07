# 🚀 Quick Start Guide - For the Impatient!

**Want to get started FAST? Follow this abbreviated guide!**

## ⚡ 30-Second Overview
1. Wire STM32 TX → ESP32 RX, GND → GND
2. Program STM32 with sensor code
3. Program ESP32 with web server code
4. Open browser to ESP32's IP address
5. Watch real-time data updates! 📊

---

## 📦 What You Need
- ✅ STM32 board + USB cable
- ✅ ESP32 board + USB cable  
- ✅ 2-3 jumper wires
- ✅ Computer with internet

---

## 🔌 Step 1: Hardware (5 minutes)

### Connections
```
STM32 Pin    →    ESP32 Pin
─────────────────────────────
TX (PA2)     →    RX2 (GPIO16)
GND          →    GND
```

### Checklist
- [ ] TX to RX (NOT TX to TX!)
- [ ] GND to GND
- [ ] Both boards plugged into computer via USB
- [ ] No other connections (especially no 5V!)

**📸 Take a photo now - you'll thank yourself later!**

---

## 🔴 Step 2: Program STM32 (30 minutes)

### Install Software
1. Download **STM32CubeIDE**: https://www.st.com/stm32cubeide
2. Install and launch

### Create Project
1. File → New → STM32 Project
2. Select your board (e.g., NUCLEO-F446RE)
3. Project name: `STM32_Telemetry`
4. Click Finish

### Configure (CubeMX)
**UART:**
- Connectivity → USART2 → Mode: Asynchronous
- Baud: 115200, 8 bits, No parity, 1 stop bit

**FreeRTOS:**
- Middleware → FREERTOS → Interface: CMSIS_V2
- Rename `defaultTask` to `SensorTask`
- Add new task: `UartTask`
- Add queue: `sensorQueue` (size: 5, item: 64 bytes)

**Generate Code:**
- Save (Ctrl+S)
- Project → Generate Code

### Add Code
Open `main.c` and add code in USER CODE sections:

**Includes:**
```c
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* USER CODE END Includes */
```

**Sensor Data Structure:**
```c
/* USER CODE BEGIN PD */
typedef struct {
    float temperature;
    float pressure;
    float altitude;
} SensorData_t;
/* USER CODE END PD */
```

**Queue Handle:**
```c
/* USER CODE BEGIN PV */
extern osMessageQueueId_t sensorQueueHandle;
/* USER CODE END PV */
```

**SensorTask Function (find it in file):**
```c
void StartSensorTask(void *argument)
{
  /* USER CODE BEGIN StartSensorTask */
  SensorData_t sensorData;
  srand(osKernelGetTickCount());
  
  for(;;)
  {
    sensorData.temperature = 20.0f + (rand() % 100) / 10.0f;
    sensorData.pressure = 1000.0f + (rand() % 200) / 10.0f;
    sensorData.altitude = 100.0f + (rand() % 500) / 10.0f;
    
    osMessageQueuePut(sensorQueueHandle, &sensorData, 0, 0);
    osDelay(2000);
  }
  /* USER CODE END StartSensorTask */
}
```

**UartTask Function:**
```c
void StartUartTask(void *argument)
{
  /* USER CODE BEGIN StartUartTask */
  SensorData_t receivedData;
  char jsonBuffer[128];
  
  for(;;)
  {
    if(osMessageQueueGet(sensorQueueHandle, &receivedData, NULL, osWaitForever) == osOK)
    {
      snprintf(jsonBuffer, sizeof(jsonBuffer), 
               "{\"temp\":%.1f,\"pres\":%.1f,\"alt\":%.1f}\n",
               receivedData.temperature,
               receivedData.pressure,
               receivedData.altitude);
      
      HAL_UART_Transmit(&huart2, (uint8_t*)jsonBuffer, strlen(jsonBuffer), HAL_MAX_DELAY);
    }
  }
  /* USER CODE END StartUartTask */
}
```

### Build & Upload
1. Click hammer icon 🔨 to build
2. Click green arrow ▶️ to upload
3. Wait for "Download verified successfully"

### Test
- Open Serial Monitor at 115200 baud
- Should see: `{"temp":25.3,"pres":1013.2,"alt":150.0}`

**✅ STM32 done!**

---

## 🔵 Step 3: Program ESP32 (30 minutes)

### Install Software
1. Download **Arduino IDE 2.0**: https://www.arduino.cc/en/software
2. Install and launch

### Add ESP32 Support
1. File → Preferences
2. Additional Board Manager URLs:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. Tools → Board → Boards Manager
4. Search "esp32" → Install "esp32 by Espressif"

### Install Libraries
**ArduinoJson:**
- Tools → Manage Libraries → Search "ArduinoJson" → Install

**ESPAsyncWebServer (manual):**
1. Download: https://github.com/me-no-dev/ESPAsyncWebServer/archive/master.zip
2. Download: https://github.com/me-no-dev/AsyncTCP/archive/master.zip
3. Sketch → Include Library → Add .ZIP Library (install both)

### Create Sketch
1. File → New Sketch
2. Save as: `telemetry_esp32`
3. Copy code from `ESP32/telemetry_esp32/telemetry_esp32.ino`
4. **CHANGE WiFi credentials:**
   ```cpp
   const char* ssid = "YourWiFiName";
   const char* password = "YourWiFiPassword";
   ```

### Upload
1. Tools → Board → ESP32 Dev Module
2. Tools → Port → Select your ESP32's port
3. Click Upload ➡️
4. Press BOOT button if stuck on "Connecting..."

### Get IP Address
1. Tools → Serial Monitor (115200 baud)
2. Press EN button on ESP32
3. Note the IP address: `192.168.x.x`

**✅ ESP32 done!**

---

## 🌐 Step 4: Access Dashboard (2 minutes)

1. Open web browser
2. Type ESP32's IP: `http://192.168.1.100` (use your actual IP)
3. **See the dashboard with live data updates!** 🎉

---

## ✅ Success Checklist

- [ ] Both boards powered and connected
- [ ] STM32 sending JSON (check Serial Monitor)
- [ ] ESP32 connected to WiFi (check Serial Monitor)
- [ ] ESP32 receiving data: "Received: {..." in Serial Monitor
- [ ] Web page loads at ESP32's IP
- [ ] Dashboard showing current values and updating every 2 seconds
- [ ] Data table showing history of last 10 readings
- [ ] Connection status shows "Connected" (green)

---

## 🐛 Quick Troubleshooting

### No JSON from STM32
- Check USART2 is enabled in .ioc
- Verify code is in USER CODE sections
- Press RESET button

### ESP32 won't connect to WiFi
- Check SSID and password (case-sensitive!)
- Use 2.4GHz WiFi (not 5GHz)
- Move closer to router

### Web page won't load
- Computer on same WiFi as ESP32?
- Using correct IP from Serial Monitor?
- Try: `http://` not `https://`

### No data on ESP32
- Check wiring: TX→RX, GND→GND
- Press RESET on both boards
- Check ESP32 Serial Monitor for "Received:"

**More help? → See `Docs/TROUBLESHOOTING.md`**

---

## 📚 What Next?

Now that it works, learn more:
1. Read full guides in `STM32/` and `ESP32/` folders
2. Understand the code (comments explain everything)
3. Experiment: Change update rate, add sensors, etc.
4. Check `Docs/FAQ.md` for common questions

---

## 🎓 Understanding What You Built

**Data Flow:**
```
STM32 Sensors → Queue → UART TX
                           ↓
               ESP32 UART RX → Parse JSON → Store in memory
                                                ↓
                                         HTTP /data endpoint
                                                ↓
                                    Browser polls every 2 seconds
                                                ↓
                                         Dashboard updates
```

**Technologies Used:**
- UART serial communication (115200 baud)
- JSON data format
- FreeRTOS multitasking
- WiFi networking
- HTTP polling for real-time updates
- Responsive web design

**Congratulations! You built a professional IoT system! 🏆**

---

## 💡 Tips for Success

1. **Read error messages** - They usually tell you exactly what's wrong
2. **One step at a time** - Don't skip ahead
3. **Test as you go** - Verify each step works before moving on
4. **Take breaks** - Fresh eyes spot mistakes faster
5. **Document your changes** - You'll forget what you tried

**Stuck? Don't give up! Check the detailed guides and troubleshooting docs.**

**You've got this! 💪**
