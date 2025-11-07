# ❓ Frequently Asked Questions (FAQ)

## General Questions

### Q: What is this project about?
**A:** This is an IoT telemetry system where:
- STM32 microcontroller simulates sensors (temperature, pressure, altitude)
- Data is sent via UART to an ESP32
- ESP32 hosts a web server showing real-time data display
- Dashboard updates every 2 seconds via HTTP polling
- You can access the dashboard from any device on your WiFi network

---

### Q: I'm a complete beginner. Can I do this project?
**A:** Yes! This guide is written for beginners. Follow the steps carefully:
1. Start with hardware setup (wiring)
2. Program STM32 (step-by-step instructions)
3. Program ESP32 (detailed guide provided)
4. Access web dashboard
Take your time and don't skip steps!

---

### Q: How long does it take to complete?
**A:** Timeline:
- **Hardware setup**: 15-30 minutes
- **STM32 programming**: 1-2 hours (including learning CubeMX)
- **ESP32 programming**: 1 hour
- **Testing & debugging**: 30 minutes - 2 hours
- **Total**: 3-6 hours for first-time completion

With practice, you can set it up in under 1 hour!

---

### Q: Do I need prior programming experience?
**A:** Helpful but not required! You should:
- Know how to copy/paste code
- Be comfortable following instructions
- Have patience for troubleshooting

The guides explain everything step by step.

---

## Hardware Questions

### Q: Which STM32 board should I buy?
**A:** Recommended options:
1. **Best for beginners**: STM32 Nucleo-64 (F446RE or F401RE)
   - Official board, well-documented
   - ~$15-25

2. **Budget option**: Blue Pill (STM32F103C8T6)
   - Very cheap (~$2-5)
   - Requires ST-Link programmer separately

3. **Advanced**: STM32F4 Discovery
   - More features, bigger
   - ~$20-30

Any STM32 with UART will work!

---

### Q: Which ESP32 board should I buy?
**A:** Recommended:
- **ESP32 DevKit V1** (most common, ~$5-10)
- ESP32-WROOM-32 development board
- Any ESP32 board with WiFi and UART

Avoid ESP8266 - different pinout and code.

---

### Q: Can I use Arduino Uno instead of STM32?
**A:** Yes! Arduino Uno can replace STM32:
- Use Arduino Serial library
- Send same JSON format
- Connect TX pin to ESP32 RX2
- No FreeRTOS needed (simpler!)

Code example:
```cpp
void loop() {
  float temp = random(200, 300) / 10.0;
  float pres = random(10000, 10200) / 10.0;
  float alt = random(1000, 1500) / 10.0;
  
  Serial.print("{\"temp\":");
  Serial.print(temp);
  Serial.print(",\"pres\":");
  Serial.print(pres);
  Serial.print(",\"alt\":");
  Serial.print(alt);
  Serial.println("}");
  
  delay(2000);
}
```

---

### Q: Can I use NodeMCU or ESP8266 instead of ESP32?
**A:** Yes, with modifications:
- Code is similar but libraries differ
- ESP8266 has less memory (simpler web page needed)
- No dual-core FreeRTOS
- WiFi setup is same

Not recommended for beginners - stick with ESP32.

---

### Q: Do both boards need to be powered separately?
**A:** Yes! Each board gets power from its own USB cable:
- STM32 → Computer USB port
- ESP32 → Computer USB port (or phone charger)

**Never cross-connect 5V or 3.3V between boards!**
Only connect: TX→RX and GND→GND

---

### Q: What if my STM32 is 5V and ESP32 is 3.3V?
**A:** Most STM32 boards have 3.3V I/O (even if they have 5V power):
- STM32F4 series: 3.3V I/O (safe!)
- STM32F1 (Blue Pill): 3.3V I/O (safe!)
- Check your specific board datasheet

ESP32 UART pins are 3.3V tolerant. You should be fine!

If concerned, use a voltage divider or level shifter.

---

## Software Questions

### Q: Which operating system can I use?
**A:** Works on all:
- **Windows 10/11**: Easiest, most drivers available
- **Linux** (Ubuntu, Mint, etc.): Works great, may need permissions
- **macOS**: Works, some driver challenges

All the software (STM32CubeIDE, Arduino IDE) is cross-platform.

---

### Q: Can I use PlatformIO instead of Arduino IDE?
**A:** Yes! PlatformIO is excellent:
- Better code completion
- Better library management
- Works in VS Code

You'll need to:
- Create ESP32 project
- Add libraries to `platformio.ini`
- Copy the .ino code to main.cpp

Great choice if you know VS Code!

---

### Q: Do I need paid software?
**A:** No! Everything is free:
- STM32CubeIDE: Free from ST
- Arduino IDE: Free and open-source
- Libraries: All free
- No subscriptions needed

Total cost = hardware only!

---

### Q: Where do I get the code?
**A:** All code is in this project:
- `STM32/Core/Src/main_reference.c` - STM32 code
- `ESP32/telemetry_esp32/telemetry_esp32.ino` - ESP32 code
- Copy-paste into your projects
- Read the README files for instructions

---

## WiFi & Networking Questions

### Q: Can I access the dashboard from my phone?
**A:** Yes!
- Make sure phone is on same WiFi network
- Open browser on phone
- Type the ESP32's IP address
- Dashboard is mobile-responsive!

---

### Q: Can I access it from outside my home?
**A:** Not by default (security!), but you can:
1. **Port forwarding** (not recommended - security risk)
2. **VPN** to your home network
3. **Cloud service** (send data to ThingSpeak, Blynk, etc.)
4. **ngrok** or similar tunneling service

For learning, keep it local only.

---

### Q: Why can't I connect to 5GHz WiFi?
**A:** ESP32 hardware limitation:
- Only supports 2.4GHz WiFi
- Check router settings - enable 2.4GHz band
- Most routers broadcast both, ESP32 will use 2.4GHz

---

### Q: How many devices can connect to the dashboard?
**A:** Tested with 10+ simultaneous connections!
- Each device gets live updates
- Performance depends on ESP32 and router
- Practical limit: ~20 devices

---

### Q: Does it work without internet?
**A:** Yes! You only need:
- Local WiFi network (can be router without internet)
- Or create WiFi hotspot from phone
- ESP32 and your device on same network

Internet is NOT required for this project!

---

## Functionality Questions

### Q: How often does data update?
**A:** Currently:
- STM32 sends data every **2 seconds**
- ESP32 receives and stores the latest data
- Browser fetches new data every **2 seconds** via HTTP polling
- Dashboard updates automatically with the latest values

You can change the browser update frequency in the HTML:
```javascript
// In ESP32 telemetry_esp32.ino, find:
setInterval(fetchData, 2000); // Change 2000 to your desired milliseconds
```

---

### Q: Can I add real sensors instead of simulation?
**A:** Absolutely! Replace simulation code with real sensor reading:

Example for DHT22 temperature sensor on STM32:
```cpp
// Instead of:
sensorData.temperature = 25.0f + randomFloat(-5.0f, 5.0f);

// Use real sensor:
sensorData.temperature = DHT22_Read_Temperature();
```

Popular sensors:
- **BME280**: Temperature, pressure, humidity
- **DHT22**: Temperature, humidity
- **BMP180**: Pressure, temperature
- **MPU6050**: Accelerometer, gyroscope

---

### Q: Can I log data to SD card or database?
**A:** Yes! Extensions you can add:
1. **SD card logging** (ESP32 with SD card module)
2. **SPIFFS** (ESP32 internal storage)
3. **MySQL database** (over WiFi)
4. **Google Sheets** (via HTTP POST)
5. **InfluxDB** (time-series database)

These are advanced topics - get basic system working first!

---

### Q: Can I add alerts/alarms?
**A:** Yes! Add to ESP32 code:
```cpp
if (currentData.temperature > 30.0) {
  // Send email
  // Trigger buzzer
  // Show alert on dashboard
}
```

Can integrate:
- Email notifications (SMTP)
- Telegram bot messages
- SMS via Twilio
- On-screen alerts (JavaScript)

---

### Q: How accurate is the simulated data?
**A:** It's random! For learning purposes:
- Temperature: 20-30°C (realistic room temp)
- Pressure: 990-1030 hPa (realistic atmospheric)
- Altitude: 100-200m (realistic ground level)

With real sensors, accuracy depends on:
- Sensor quality (BME280 is ±0.5°C)
- Calibration
- Placement

---

## Communication Questions

### Q: What is UART?
**A:** UART = Universal Asynchronous Receiver/Transmitter
- Serial communication protocol
- Two wires: TX (transmit), RX (receive)
- Simple, reliable, widely used
- Both devices must use same baud rate (115200 in our case)

---

### Q: Can I use I2C or SPI instead of UART?
**A:** Yes, but:
- **I2C**: Good for sensors, not ideal for microcontroller-to-microcontroller
- **SPI**: Faster than UART, but needs 4 wires
- **UART**: Best for this project (simple, 2 wires)

Stick with UART for learning!

---

### Q: What is HTTP polling?
**A:** HTTP polling = Browser regularly requests fresh data:
- Browser asks ESP32: "Do you have new data?" every 2 seconds
- ESP32 responds with latest sensor readings
- Simple and reliable
- Works on all browsers without compatibility issues

Our project: Browser fetches `/data` endpoint → ESP32 returns JSON → Display updates

**Advantages:**
- No WebSocket library needed
- Better browser compatibility
- Simpler to debug
- Still feels real-time at 2-second intervals

---

### Q: What is JSON?
**A:** JSON = JavaScript Object Notation
- Way to format data
- Easy for humans to read
- Easy for computers to parse
- Example: `{"temp":25.3,"pres":1013.2,"alt":150}`

Why we use it:
- Simple to create on STM32
- Simple to parse on ESP32
- JavaScript can read it natively

---

## FreeRTOS Questions

### Q: What is FreeRTOS?
**A:** FreeRTOS = Real-Time Operating System
- Runs multiple tasks "simultaneously"
- Each task is like a mini-program
- OS switches between tasks very fast
- Great for embedded systems

Our tasks:
- **STM32**: SensorTask, UartTask
- **ESP32**: UartTask (web server runs separately)

---

### Q: Do I need to learn FreeRTOS?
**A:** Not deeply! For this project:
- Just follow the templates
- Understand: each task has infinite loop
- Must call `osDelay()` or `vTaskDelay()`
- Rest is automatic!

Advanced learning is optional.

---

### Q: Why do I get "Timebase Source" warning in CubeMX?
**A:** When using FreeRTOS, you MUST change HAL timebase!

**The Problem:**
- FreeRTOS uses SysTick for scheduling
- HAL library also wants SysTick
- Both fighting = system crashes!

**The Solution:**
1. Open .ioc file
2. System Core → SYS
3. Timebase Source: Change **SysTick** to **TIM1**
4. Save and regenerate

**Best timers to use:**
- TIM1 (recommended)
- TIM6 or TIM7 (if available)
- Any basic timer

---

### Q: What is NVIC and why are the priorities wrong?
**A:** NVIC = Nested Vectored Interrupt Controller (handles interrupts)

**FreeRTOS Priority Rules:**
- Priorities **0-4**: Critical (CANNOT use FreeRTOS API)
- Priorities **5-15**: Normal (CAN use FreeRTOS API)
- Lower number = Higher priority

**Common Configuration:**
```
Timebase Timer:    Priority 0  (critical)
USART2:           Priority 5  (uses FreeRTOS)
DMA:              Priority 6  (uses FreeRTOS)
```

**How to Fix:**
1. Open .ioc file
2. System Core → NVIC
3. Set USART2 priority to **5**
4. Set Timebase priority to **0**
5. Enable IRQ handlers in Code generation tab

---

### Q: My STM32 crashes when using FreeRTOS. Why?
**A:** Usually one of these issues:

**1. Wrong Timebase (most common!)**
- ❌ Using SysTick with FreeRTOS
- ✅ Change to TIM1

**2. Wrong NVIC Priorities**
- ❌ USART set to priority 3 (too high!)
- ✅ Change to priority 5 or higher

**3. Stack too small**
- ❌ Task stack size 128 words
- ✅ Increase to 512 or 1024 words

**4. No delay in task**
- ❌ Task has infinite loop without osDelay()
- ✅ Add osDelay(100) in loop

**5. Heap too small**
- ❌ Default heap may be insufficient
- ✅ Increase TOTAL_HEAP_SIZE in FreeRTOS config

---

### Q: Can I do this without FreeRTOS?
**A:** Yes! Simpler alternatives:
- Use Arduino-style loop()
- Check timers with `millis()`
- Simpler but less organized

FreeRTOS teaches good habits for complex projects.

---

## Troubleshooting Questions

### Q: Nothing is working! Where do I start?
**A:** Systematic approach:
1. **Test STM32 alone**: See JSON in Serial Monitor?
2. **Test ESP32 alone**: Connects to WiFi? Web page loads?
3. **Test wiring**: Multimeter continuity check
4. **Connect together**: Check ESP32 Serial for received data

See `TROUBLESHOOTING.md` for detailed help!

---

### Q: I get compile errors. What do I do?
**A:** Common solutions:
1. Read the error message carefully
2. Check line number mentioned
3. Copy error to Google search
4. See TROUBLESHOOTING.md
5. Make sure all libraries installed
6. Verify board selection

Most errors are typos or missing libraries!

---

### Q: How do I know if it's hardware or software problem?
**A:** Tests:
- **Hardware**: Multimeter continuity test, try different wires
- **Software**: Compile errors = software, runtime errors = might be either
- **LED blinking**: Board is running (software loaded)
- **Serial output**: Communication working

Swap components one at a time to isolate issue.

---

## Advanced Questions

### Q: Can I make this battery-powered?
**A:** Yes!
- STM32: 3.7V LiPo battery (with voltage regulator)
- ESP32: 3.7V LiPo (most boards have built-in regulator)
- Add power management (sleep modes)
- Expect: 6-24 hours depending on battery size and sleep settings

---

### Q: How do I add authentication to web page?
**A:** Add to ESP32 code:
```cpp
server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
  if(!request->authenticate("admin", "password")) {
    return request->requestAuthentication();
  }
  request->send_P(200, "text/html", index_html);
});
```

For production, use proper authentication library!

---

### Q: Can I use HTTPS instead of HTTP?
**A:** Yes, but challenging:
- Need SSL certificate
- ESP32 can do HTTPS but uses more memory
- Self-signed certificates cause browser warnings
- For local network, HTTP is fine

For public access, use cloud service instead.

---

### Q: Can multiple ESP32s connect to one STM32?
**A:** Not easily with UART (one-to-one):
- Could use RS485 (multi-drop)
- Or use CAN bus
- Or STM32 sends to one ESP32, that ESP32 forwards via WiFi

Better: Multiple STM32s, each with own ESP32.

---

### Q: What's next after completing this project?
**A:** Extend it!
1. Add real sensors
2. Add actuators (relay, servo)
3. Add data logging
4. Cloud integration (ThingSpeak, AWS IoT)
5. Mobile app (Blynk, React Native)
6. Machine learning (TinyML on STM32)
7. Multiple sensor nodes
8. Battery power & sleep modes

The possibilities are endless!

---

## Where to Learn More

### Documentation
- **STM32**: STMicroelectronics website, application notes
- **ESP32**: Espressif documentation, Arduino ESP32 docs
- **FreeRTOS**: FreeRTOS.org
- **Web tech**: MDN Web Docs (JavaScript, HTML, CSS)

### Communities
- **Reddit**: r/embedded, r/esp32, r/stm32
- **Forums**: ST Community, ESP32 Forum, Arduino Forum
- **Discord**: Many embedded systems servers
- **YouTube**: Many tutorials on STM32 and ESP32

### Practice Projects
- Home automation
- Weather station
- Security system
- Robot control
- Data logger

---

## Still Have Questions?

### Before Asking for Help:
1. ✅ Read all README files
2. ✅ Check TROUBLESHOOTING.md
3. ✅ Search error messages online
4. ✅ Try basic debugging steps
5. ✅ Take photos of your setup

### When Asking for Help:
- Describe what you've tried
- Include error messages (exact text)
- Share relevant code snippets
- Photos of hardware connections
- Serial Monitor output

**Good luck with your project! You've got this! 🚀**
