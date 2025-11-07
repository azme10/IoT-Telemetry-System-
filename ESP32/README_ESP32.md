# 🔵 ESP32 Programming Guide for Beginners

## 📋 What You'll Do
1. Install Arduino IDE and ESP32 board support
2. Install required libraries
3. Configure WiFi credentials
4. Upload code to ESP32
5. Access web dashboard

---

## 📥 Step 1: Install Arduino IDE

### Download Arduino IDE 2.0+
1. Go to: https://www.arduino.cc/en/software
2. Download for your OS (Windows/Linux/Mac)
3. Install and launch Arduino IDE

### Add ESP32 Board Support
1. Open Arduino IDE
2. Go to **File** → **Preferences**
3. In **Additional Board Manager URLs**, paste:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Click **OK**
5. Go to **Tools** → **Board** → **Boards Manager**
6. Search for "**esp32**"
7. Install "**esp32 by Espressif Systems**" (version 2.0.0 or higher)
8. Wait for installation (may take 5-10 minutes)

---

## 📚 Step 2: Install Required Libraries

### Install ArduinoJson Library
1. Go to **Tools** → **Manage Libraries** (or **Sketch** → **Include Library** → **Manage Libraries**)
2. Search for "**ArduinoJson**"
3. Install "**ArduinoJson by Benoit Blanchon**" (version 6.x or higher)

### Install ESPAsyncWebServer Library
This library requires manual installation:

1. Download **ESPAsyncWebServer**:
   - Go to: https://github.com/me-no-dev/ESPAsyncWebServer
   - Click **Code** → **Download ZIP**

2. Download **AsyncTCP** (dependency):
   - Go to: https://github.com/me-no-dev/AsyncTCP
   - Click **Code** → **Download ZIP**

3. Install both libraries:
   - In Arduino IDE: **Sketch** → **Include Library** → **Add .ZIP Library**
   - Select `AsyncTCP-master.zip` first
   - Then select `ESPAsyncWebServer-master.zip`

---

## 📂 Step 3: Create Arduino Sketch

### Create New Sketch
1. In Arduino IDE, click **File** → **New Sketch**
2. Save it as: `telemetry_esp32`
3. Arduino will create a folder: `telemetry_esp32/telemetry_esp32.ino`

### Copy the Code
1. Open the file: `ESP32/telemetry_esp32/telemetry_esp32.ino` from this project
2. Copy all the code
3. Paste into your Arduino sketch
4. **IMPORTANT**: Update WiFi credentials (see next step)

---

## 📡 Step 4: Configure WiFi Credentials

In the code, find these lines near the top:

```cpp
// WiFi credentials - CHANGE THESE!
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

**Replace with your actual WiFi details:**

```cpp
const char* ssid = "MyHomeWiFi";        // Your WiFi network name
const char* password = "mypassword123";  // Your WiFi password
```

⚠️ **Important Notes**:
- WiFi name is case-sensitive
- Make sure ESP32 is in range of your WiFi router
- Use 2.4GHz WiFi (ESP32 doesn't support 5GHz)

---

## ⚙️ Step 5: Select Board and Port

### Select ESP32 Board
1. Go to **Tools** → **Board** → **esp32**
2. Select your board:
   - **ESP32 Dev Module** (most common)
   - Or your specific board model

### Configure Board Settings
Go to **Tools** menu and set:
- **Upload Speed**: `115200`
- **CPU Frequency**: `240MHz`
- **Flash Frequency**: `80MHz`
- **Flash Mode**: `QIO`
- **Flash Size**: `4MB` (or match your board)
- **Partition Scheme**: `Default 4MB with spiffs`

### Select COM Port
1. Connect ESP32 to computer via USB
2. Go to **Tools** → **Port**
3. Select the port showing your ESP32:
   - **Windows**: `COM3`, `COM4`, etc.
   - **Linux**: `/dev/ttyUSB0`, `/dev/ttyACM0`
   - **Mac**: `/dev/cu.usbserial-...`

**Can't see the port?**
- Try different USB cable (some are charge-only)
- Install CH340/CP2102 drivers if needed
- Check Device Manager (Windows) or `lsusb` (Linux)

---

## 📤 Step 6: Upload Code to ESP32

### Upload
1. Click the **Upload** button (→) or press **Ctrl+U**
2. Watch the console at bottom:
   - Should say "Connecting..."
   - If stuck, press and hold **BOOT** button on ESP32
   - Release **BOOT** when upload starts
3. Wait for upload to complete (30-60 seconds)
4. Should see: "**Leaving... Hard resetting via RTS pin...**"

---

## 🖥️ Step 7: Open Serial Monitor

### View ESP32 Output
1. Click **Tools** → **Serial Monitor** (or press **Ctrl+Shift+M**)
2. Set baud rate to **115200** (bottom right)
3. Press **EN** (reset) button on ESP32

### What You Should See
```
ESP32 Telemetry System Starting...
Connecting to WiFi: MyHomeWiFi
WiFi connected!
IP address: 192.168.1.100
Web server started!
Waiting for UART data from STM32...
```

**⚠️ Note the IP address! You'll need it to access the dashboard.**

---

## 🌐 Step 8: Access Web Dashboard

### Open in Browser
1. Make sure your computer is on the **same WiFi network** as ESP32
2. Open web browser (Chrome/Firefox/Edge)
3. Enter the IP address from Serial Monitor:
   ```
   http://192.168.1.100
   ```
4. You should see the **Telemetry Dashboard**!

### What You'll See
- Large display showing current sensor readings
- Live data table with the last 10 readings
- Data updates every 2 seconds via HTTP polling
- Connection status indicator

---

## 🔗 Step 9: Connect to STM32

### Wire Connection
Make sure you have:
- STM32 TX → ESP32 RX2 (GPIO16)
- STM32 GND → ESP32 GND

### Power Everything On
1. Connect STM32 to computer via USB (powers STM32)
2. ESP32 is already connected
3. Press RESET on both boards

### Verify Data Flow
In ESP32 Serial Monitor, you should now see:
```
Received: {"temp":25.3,"pres":1013.2,"alt":150.0}
Received: {"temp":26.1,"pres":1015.7,"alt":145.2}
```

### Check Web Dashboard
Refresh your browser - graphs should now be updating with real data!

---

## 🔧 Testing Without STM32

If you don't have STM32 ready yet, you can test ESP32 alone:

### Use Test Data Button
The web dashboard includes a "Test Data" button that generates random data.

### Or Use Serial Monitor
In ESP32 Serial Monitor, manually type JSON and press Enter:
```json
{"temp":25.5,"pres":1013.2,"alt":150.0}
```

---

## 🐛 Troubleshooting

### Problem: WiFi connection failed
**Solutions**:
1. Double-check SSID and password (case-sensitive!)
2. Make sure you're using 2.4GHz WiFi (not 5GHz)
3. Move ESP32 closer to router
4. Try different WiFi network

### Problem: Can't upload code - "Failed to connect"
**Solutions**:
1. Press and hold **BOOT** button during upload
2. Try different USB cable
3. Install CH340 or CP2102 drivers
4. Select correct COM port
5. Close Serial Monitor before uploading

### Problem: No IP address shown
**Solutions**:
1. Open Serial Monitor at 115200 baud
2. Press **EN** (reset) button on ESP32
3. Check WiFi credentials in code

### Problem: Can't access web page
**Solutions**:
1. Make sure computer is on same WiFi as ESP32
2. Use exact IP address from Serial Monitor
3. Include `http://` in browser URL
4. Try different browser
5. Disable VPN if active

### Problem: No data from STM32
**Solutions**:
1. Check wiring: TX → RX, GND → GND
2. Verify STM32 is running (check its LED)
3. Test STM32 UART separately with Serial Monitor
4. Check ESP32 Serial Monitor for "Received:" messages
5. Try pressing RESET on both boards

### Problem: Web page loads but no data showing
**Solutions**:
1. Check browser console for errors (F12)
2. Make sure data is being received (check Serial Monitor for "Received:" messages)
3. Try different browser
4. Clear browser cache (Ctrl+Shift+R for hard refresh)

---

## 📊 Understanding the Code

### Main Components

1. **UART Task (FreeRTOS)**:
   - Runs on Core 0
   - Reads data from STM32 via UART2 (GPIO16)
   - Parses JSON data
   - Stores in shared variables (mutex protected)

2. **Web Server**:
   - Serves HTML/CSS/JavaScript dashboard
   - Provides `/data` endpoint for HTTP polling
   - Returns current sensor data as JSON
   - Runs on ESP32's async web server

3. **HTTP Polling**:
   - Browser fetches new data every 2 seconds
   - Uses JavaScript `fetch()` API
   - Updates display and data table
   - Shows connection status

4. **WiFi**:
   - Connects ESP32 to your network
   - Gets IP address via DHCP

---

## 🎨 Customizing the Dashboard

### Change Update Frequency
In the HTML section of `telemetry_esp32.ino`, find:
```javascript
setInterval(fetchData, 2000); // Fetch data every 2000ms (2 seconds)
```

Change `2000` to your desired milliseconds (e.g., `1000` for 1 second, `5000` for 5 seconds).

### Change Data History Length
Find this line:
```javascript
if (dataHistory.length > 10) {
```

Change `10` to show more or fewer entries in the data table.

### Modify Colors
In the CSS section, find:
```css
background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
```

Change color codes for different appearance.

### Add More Sensors
1. Update STM32 to send additional fields in JSON (e.g., `{"temp":25.5,"pres":1013.2,"alt":150.0,"humidity":65.5}`)
2. Update ESP32 parsing code to read new fields
3. Add new display boxes and table columns in HTML

---

## ✅ Final Verification Checklist

- [ ] Arduino IDE installed ✓
- [ ] ESP32 board support added ✓
- [ ] Libraries installed ✓
- [ ] WiFi credentials configured ✓
- [ ] Code uploaded successfully ✓
- [ ] ESP32 connected to WiFi ✓
- [ ] Web dashboard accessible ✓
- [ ] Dashboard updating every 2 seconds ✓
- [ ] Data table showing readings ✓

---

## 🎉 Success!

Your ESP32 is now:
- ✅ Connected to WiFi
- ✅ Receiving data from STM32 via UART
- ✅ Hosting a professional web server
- ✅ Providing real-time data via HTTP polling (every 2 seconds)
- ✅ Displaying live sensor readings and data history

**Congratulations! Your telemetry system is complete! 🚀**

---

## 📚 Next Steps

1. Add more sensors to STM32
2. Store data in ESP32's SPIFFS
3. Add data logging to SD card
4. Send data to cloud (ThingSpeak, MQTT)
5. Add email/SMS alerts for threshold violations

**You've built something amazing! Keep learning! 💪**
