# 🔧 Troubleshooting Guide

## Table of Contents
1. [Hardware Issues](#hardware-issues)
2. [STM32 Issues](#stm32-issues)
3. [ESP32 Issues](#esp32-issues)
4. [Web Dashboard Issues](#web-dashboard-issues)
5. [Communication Issues](#communication-issues)

---

## Hardware Issues

### ❌ Problem: No power to board
**Symptoms**: Board not lighting up, no LED activity

**Solutions**:
1. Check USB cable is properly connected
2. Try different USB cable (some cables are charge-only, not data)
3. Try different USB port on computer
4. Check if USB port provides enough power (500mA minimum)
5. Look for damaged USB connector on board

---

### ❌ Problem: Boards resetting randomly
**Symptoms**: Boards restart unexpectedly, unstable operation

**Solutions**:
1. **Check ground connection** - Most common cause!
   - Verify GND wire is firmly connected
   - Try different GND pins
   - Use multimeter to test continuity

2. **Check power supply**:
   - Use separate USB ports (not a hub)
   - Don't power both boards from single USB port
   - Ensure USB ports can provide 500mA each

3. **Check for short circuits**:
   - Inspect all connections
   - Make sure wires aren't touching
   - Look for bent pins

---

### ❌ Problem: Jumper wires keep falling out
**Symptoms**: Loose connections, intermittent communication

**Solutions**:
1. Use female-to-female jumper wires for better grip
2. Push wires firmly into headers
3. Try different jumper wires (old ones lose tension)
4. Consider soldering header pins for permanent connection
5. Use breadboard as intermediate connection point

---

## STM32 Issues

### ❌ Problem: "No ST-Link detected" error
**Symptoms**: Can't upload code to STM32

**Solutions**:
1. **Install ST-Link drivers**:
   - Download from: https://www.st.com/en/development-tools/stsw-link009.html
   - Install and restart computer

2. **Check USB connection**:
   - Try different USB cable
   - Try different USB port
   - Make sure cable supports data (not just charging)

3. **Check board**:
   - Look for power LED on board
   - Press RESET button and try again
   - Try different computer if possible

4. **Driver conflicts**:
   - Windows: Check Device Manager for yellow warnings
   - Uninstall and reinstall ST-Link drivers

---

### ❌ Problem: "Timebase Source" warning with FreeRTOS
**Symptoms**: 
- CubeMX shows warning about timebase
- Message: "When RTOS is used, it is strongly recommended to use a HAL timebase source other than the Systick"

**Solution**:
1. Open your `.ioc` file in STM32CubeIDE
2. Click **System Core** → **SYS** on the left panel
3. Find **Timebase Source** dropdown
4. Change from **SysTick** to **TIM1** (or TIM6/TIM7 if available)
5. Save and regenerate code

**Why this is critical:**
- FreeRTOS uses SysTick for task scheduling
- HAL library also wants SysTick for delays
- This creates conflicts causing crashes
- Using a separate timer solves the issue

**Best timer choices:**
1. **TIM1** - Basic timer, usually available
2. **TIM6** - Basic timer (if your MCU has it)
3. **TIM7** - Basic timer (if your MCU has it)
4. Avoid TIM2/TIM3/TIM4 if you need them for PWM later

---

### ❌ Problem: "[NVIC] not configured or wrong parameter values"
**Symptoms**: 
- CubeMX shows red warning about NVIC
- Code generation warns about interrupt priorities

**Solution**:
1. Open your `.ioc` file
2. Go to **System Core** → **NVIC** on the left panel
3. Click **NVIC** tab
4. **Set interrupt priorities correctly:**

   **For peripherals using FreeRTOS API (USART, I2C, SPI, etc.):**
   - Preemption Priority: **5** or higher (5-15)
   - Sub Priority: **0**

   **For critical interrupts (Timebase timer):**
   - Preemption Priority: **0** (highest)
   - Sub Priority: **0**

5. Click **Code generation** tab
6. Enable **✓ Generate IRQ handler** for each interrupt you're using
7. Save and regenerate code

**FreeRTOS Priority Rules:**
- Priorities **0-4**: Critical interrupts (cannot use FreeRTOS API)
- Priorities **5-15**: Normal interrupts (can use FreeRTOS API)
- Lower number = Higher priority
- If interrupt calls FreeRTOS functions, it MUST be 5 or higher

**Example Configuration:**
```
TIM1 (Timebase):         Priority 0  ← Critical
USART2:                  Priority 5  ← Uses FreeRTOS queue
DMA:                     Priority 6  ← Uses FreeRTOS
External Interrupt:      Priority 7  ← Normal
```

---

### ❌ Problem: Hard Fault when using FreeRTOS
**Symptoms**: Program crashes immediately or after short time

**Common Causes & Solutions**:

1. **Wrong HAL Timebase (most common!)**
   - ✅ Change SYS → Timebase Source to TIM1
   - ❌ Never use SysTick with FreeRTOS

2. **Wrong NVIC Priorities**
   - ✅ Set USART/peripheral priorities to 5 or higher
   - ❌ Don't use priorities 0-4 for interrupts calling FreeRTOS

3. **Stack Overflow**
   - Increase task stack size in .ioc file
   - Default 128 words may be too small
   - Try 512 or 1024 words

4. **Heap too small**
   - In FreeRTOS → Config parameters
   - Increase TOTAL_HEAP_SIZE
   - Try 15360 or 20480 bytes

5. **Missing osDelay() in tasks**
   - Every FreeRTOS task MUST call osDelay() or blocking function
   - Without it, task hogs CPU and crashes

---

### ❌ Problem: Build errors in STM32CubeIDE
**Symptoms**: Code won't compile, errors in console

**Common Errors & Solutions**:

**Error**: `undefined reference to 'HAL_UART_Transmit'`
- **Fix**: Go to .ioc file, enable USART2, regenerate code

**Error**: `osMessageQueuePut undeclared`
- **Fix**: Make sure FreeRTOS is enabled in .ioc with CMSIS_V2 interface

**Error**: `'huart2' undeclared`
- **Fix**: Check USART2 is enabled in CubeMX configuration

**Error**: User code sections missing
- **Fix**: Never edit outside USER CODE BEGIN/END comments

---

### ❌ Problem: Code uploads but nothing happens
**Symptoms**: Upload successful but no UART output

**Solutions**:
1. **Check if code is running**:
   - Look for LED activity on board
   - Press RESET button

2. **Verify UART pins**:
   - Open .ioc file
   - Check USART2 pins (usually PA2/PA3)
   - Make sure they match your wiring

3. **Test with Serial Monitor**:
   - Connect STM32's ST-Link USB to computer
   - Find COM port in Device Manager
   - Open Serial Monitor at 115200 baud
   - Should see JSON data

4. **Debug output**:
   - Add LED toggle in your code
   - Use SWV ITM for debug messages

---

### ❌ Problem: FreeRTOS tasks not running
**Symptoms**: No periodic data, system seems frozen

**Solutions**:
1. Check FreeRTOS is enabled in .ioc
2. Verify `osKernelStart()` is called in main()
3. Check stack sizes are adequate (512 minimum)
4. Make sure tasks have infinite loops
5. Add `osDelay()` in task loops (mandatory!)

---

## ESP32 Issues

### ❌ Problem: Can't upload code - "Failed to connect"
**Symptoms**: Arduino IDE shows timeout or connection error

**Solutions**:
1. **Hold BOOT button method**:
   - Click Upload in Arduino IDE
   - When "Connecting..." appears, press and hold BOOT button
   - Release BOOT when upload starts

2. **Install drivers**:
   - **CH340 driver**: For most cheap ESP32 boards
     - Download: http://www.wch-ic.com/downloads/CH341SER_EXE.html
   - **CP2102 driver**: For some boards
     - Download: https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers

3. **Select correct settings**:
   - Tools → Board → ESP32 Dev Module
   - Tools → Upload Speed → 115200 (try lower if fails)
   - Tools → Flash Frequency → 40MHz (try lower if fails)

4. **Other solutions**:
   - Close Serial Monitor before uploading
   - Try different USB cable
   - Try different USB port
   - Press EN button after upload fails, then retry

---

### ❌ Problem: WiFi won't connect
**Symptoms**: "WiFi connection failed" in Serial Monitor

**Solutions**:
1. **Check credentials**:
   - SSID is case-sensitive: "MyWiFi" ≠ "mywifi"
   - Password must be exact
   - No extra spaces in credentials

2. **Check WiFi compatibility**:
   - ESP32 only supports 2.4GHz WiFi (NOT 5GHz)
   - Check router settings
   - Some enterprise WiFi networks won't work

3. **Signal strength**:
   - Move ESP32 closer to router
   - Check router is broadcasting 2.4GHz
   - Try different WiFi network (use phone hotspot to test)

4. **Code check**:
   ```cpp
   const char* ssid = "YourNetworkName";  // Exact name
   const char* password = "YourPassword";  // Exact password
   ```

---

### ❌ Problem: Compile errors with libraries
**Symptoms**: "library not found" or "undefined reference" errors

**Solutions**:
1. **ESPAsyncWebServer not found**:
   - Download manually from GitHub
   - Install AsyncTCP first, then ESPAsyncWebServer
   - See ESP32/README_ESP32.md for links

2. **ArduinoJson errors**:
   - Install from Library Manager
   - Make sure version 6.x or higher
   - Update to latest version

3. **ESP32 board not found**:
   - Check board manager URL is added
   - Reinstall ESP32 boards
   - Restart Arduino IDE

---

### ❌ Problem: Serial Monitor shows gibberish
**Symptoms**: Random characters instead of readable text

**Solutions**:
1. **Wrong baud rate**:
   - Set to 115200 in Serial Monitor (bottom right)
   - Make sure code uses same baud rate

2. **Wrong board selected**:
   - Select correct ESP32 board
   - Try "ESP32 Dev Module" if unsure

3. **USB connection issue**:
   - Try different USB cable
   - Press EN (reset) button

---

## Web Dashboard Issues

### ❌ Problem: Can't access web page
**Symptoms**: Browser shows "can't reach this page" or timeout

**Solutions**:
1. **Get correct IP address**:
   - Open Serial Monitor
   - Press EN button on ESP32
   - Look for "IP address: 192.168.x.x"
   - Use EXACT IP address

2. **Check network**:
   - Computer and ESP32 must be on SAME WiFi network
   - Disable VPN on computer
   - Disable cellular data on phone
   - Try from different device

3. **Browser issues**:
   - Type complete URL: `http://192.168.1.100` (your IP)
   - Don't use `https://` (use `http://`)
   - Clear browser cache (Ctrl+Shift+Delete)
   - Try different browser

4. **Firewall**:
   - Temporarily disable firewall to test
   - Add exception for port 80

---

### ❌ Problem: Web page loads but no data
**Symptoms**: Dashboard shows but displays show "--" or connection status shows "Disconnected"

**Solutions**:
1. **Data not being fetched**:
   - Check browser console (press F12) for JavaScript errors
   - Verify `/data` endpoint is working: Open `http://YOUR_ESP32_IP/data` directly
   - Should see JSON like: `{"temp":25.3,"pres":1013.2,"alt":150.0}`

2. **No data from STM32**:
   - Check UART connections (TX→RX, GND→GND)
   - Verify STM32 is running
   - Check ESP32 Serial Monitor for "Received:" messages

3. **Browser issues**:
   - Hard refresh (Ctrl+Shift+R) to clear cache
   - Try incognito/private window
   - Try different browser (Chrome, Firefox, Edge)

---

### ❌ Problem: Data not updating
**Symptoms**: Shows old data, not refreshing with new values

**Solutions**:
1. Check connection status indicator on page (should be green "Connected")
2. Verify ESP32 is receiving data (check Serial Monitor for "Received:" messages)
3. Test `/data` endpoint manually: Open `http://YOUR_ESP32_IP/data` and refresh several times - values should change
4. Check browser console (F12) for JavaScript errors
5. Press RESET on both boards (ESP32 and STM32)
6. Hard refresh browser (Ctrl+Shift+R)

---

## Communication Issues

### ❌ Problem: ESP32 receives no data from STM32
**Symptoms**: Serial Monitor shows "Waiting for UART data..." forever

**Solutions**:
1. **Verify wiring**:
   ```
   STM32 TX (PA2)  →  ESP32 RX2 (GPIO16)  ✓ Cross connection!
   STM32 GND       →  ESP32 GND            ✓ Must be connected!
   ```
   - NOT TX→TX or RX→RX!

2. **Test STM32 separately**:
   - Connect STM32 to computer
   - Open Serial Monitor on ST-Link COM port
   - Should see JSON messages
   - If not, STM32 code problem

3. **Test connections with multimeter**:
   - Continuity test on TX-RX wire
   - Continuity test on GND wire
   - Check for shorts between wires

4. **Try different GPIO**:
   - ESP32 has multiple UART pins
   - Try GPIO3 (RX) instead of GPIO16
   - Update code: `Serial2.begin(115200, SERIAL_8N1, 3, 1);`

---

### ❌ Problem: Garbled data / corrupt JSON
**Symptoms**: "JSON parse error" in ESP32 Serial Monitor

**Solutions**:
1. **Baud rate mismatch**:
   - STM32 and ESP32 must both use 115200
   - Check USART2 config in STM32 .ioc file
   - Check ESP32 code: `Serial2.begin(115200)`

2. **Ground not connected**:
   - This is the #1 cause of corrupt data
   - Double-check GND connection
   - Use multimeter to verify

3. **Electrical noise**:
   - Keep wires short (< 30cm)
   - Don't run wires parallel to power cables
   - Twist TX and GND wires together

4. **Wrong pins**:
   - Verify you're using correct TX pin on STM32
   - PA2 for USART2 (common)
   - PA9 for USART1 (alternative)

---

### ❌ Problem: Data occasionally drops out
**Symptoms**: Sometimes works, sometimes doesn't

**Solutions**:
1. **Loose connections**:
   - Push all wires firmly
   - Replace suspect jumper wires
   - Consider soldering for permanent project

2. **Power issues**:
   - Use separate USB ports for each board
   - Ensure stable power supply
   - Don't use USB hubs

3. **Buffer overflow**:
   - ESP32 code has 256 byte buffer limit
   - If STM32 sends too fast, may overflow
   - Increase buffer size or send rate

---

## General Debugging Tips

### 🔍 Systematic Approach

1. **Divide and Conquer**:
   - Test STM32 alone first
   - Test ESP32 alone second
   - Then connect together

2. **Use Serial Monitor extensively**:
   - STM32: Check JSON output
   - ESP32: Check received data and WiFi status

3. **Check one thing at a time**:
   - Don't change multiple things simultaneously
   - Document what you try

4. **Start simple**:
   - Get basic UART working first
   - Add WiFi next
   - Add web dashboard last

### 📸 Getting Help

If you need to ask for help online:

1. **Take clear photos**:
   - Overall setup
   - Close-up of connections
   - Board labels visible

2. **Provide information**:
   - Exact board models
   - Error messages (copy/paste)
   - Serial Monitor output
   - What you've already tried

3. **Share code snippets**:
   - Use code formatting
   - Include relevant sections only
   - Mention line numbers for errors

---

## Still Stuck?

### Quick Checklist
- [ ] All wires firmly connected?
- [ ] GND connected? (Most common issue!)
- [ ] Correct baud rate (115200)?
- [ ] WiFi credentials correct?
- [ ] Both boards powered?
- [ ] Correct board selected in IDE?
- [ ] Drivers installed?
- [ ] Serial Monitor at right baud rate?

### Reset Everything
Sometimes starting fresh helps:
1. Disconnect all wires
2. Close all software
3. Restart computer
4. Carefully rewire following guide
5. Upload code again
6. Test step by step

**Don't give up! These projects have a learning curve, but you'll get it! 💪**
