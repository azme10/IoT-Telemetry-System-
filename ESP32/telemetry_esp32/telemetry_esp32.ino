/*
 * ESP32 Telemetry System - UART Receiver & Web Server
 * 
 * Description:
 *   - Receives sensor data from STM32 via UART
 *   - Hosts web server with real-time dashboard
 *   - Uses HTTP polling for instant data updates (fetches every 2 seconds)
 *   - FreeRTOS multitasking
 * 
 * Hardware Connections:
 *   STM32 TX  -->  ESP32 GPIO16 (RX2)
 *   STM32 GND -->  ESP32 GND
 * 
 * Author: Telemetry Project
 * Date: 2025
 */

#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>

// ============================================================================
// CONFIGURATION - CHANGE THESE VALUES!
// ============================================================================

// WiFi credentials - REPLACE WITH YOUR WIFI!
const char* ssid = "wifi's name";            // Your WiFi name
const char* password = "pwd"; // Change this to your actual password!

// UART Configuration
#define RX2_PIN 16  // ESP32 RX2 pin (connected to STM32 TX)
#define TX2_PIN 17  // ESP32 TX2 pin (not used in this project)
#define UART_BAUD 115200

// ============================================================================
// GLOBAL VARIABLES
// ============================================================================

// Web server on port 80
AsyncWebServer server(80);

// WebSocket for real-time updates
AsyncWebSocket ws("/ws");

// Sensor data structure (shared between tasks)
struct SensorData {
  float temperature;
  float pressure;
  float altitude;
  bool dataValid;
};

// Shared data protected by semaphore
SensorData currentData = {0.0, 0.0, 0.0, false};
SemaphoreHandle_t dataMutex;

// ============================================================================
// HTML WEB PAGE (with embedded CSS and JavaScript)
// ============================================================================

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>IoT Telemetry Dashboard</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }
        
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: #333;
            padding: 20px;
            min-height: 100vh;
        }
        
        .container {
            max-width: 1200px;
            margin: 0 auto;
        }
        
        header {
            text-align: center;
            color: white;
            margin-bottom: 30px;
        }
        
        h1 {
            font-size: 2.5em;
            margin-bottom: 10px;
            text-shadow: 2px 2px 4px rgba(0,0,0,0.3);
        }
        
        .subtitle {
            font-size: 1.1em;
            opacity: 0.9;
        }
        
        .status-bar {
            background: white;
            border-radius: 10px;
            padding: 15px;
            margin-bottom: 20px;
            box-shadow: 0 4px 6px rgba(0,0,0,0.1);
            display: flex;
            justify-content: space-around;
            flex-wrap: wrap;
        }
        
        .status-item {
            text-align: center;
            padding: 10px;
        }
        
        .status-label {
            font-size: 0.9em;
            color: #666;
            margin-bottom: 5px;
        }
        
        .status-value {
            font-size: 1.5em;
            font-weight: bold;
            color: #667eea;
        }
        
        .connection-status {
            display: inline-block;
            padding: 5px 15px;
            border-radius: 20px;
            font-size: 0.9em;
            font-weight: bold;
        }
        
        .connected {
            background: #10b981;
            color: white;
        }
        
        .disconnected {
            background: #ef4444;
            color: white;
        }
        
        .last-update {
            text-align: center;
            color: white;
            margin-top: 20px;
            font-size: 0.9em;
        }
        
        .data-table {
            background: white;
            border-radius: 10px;
            padding: 20px;
            box-shadow: 0 4px 6px rgba(0,0,0,0.1);
            margin-bottom: 20px;
        }
        
        .data-row {
            display: flex;
            justify-content: space-between;
            padding: 10px;
            border-bottom: 1px solid #eee;
        }
        
        .data-row:last-child {
            border-bottom: none;
        }
    </style>
</head>
<body>
    <div class="container">
        <header>
            <h1>🛰️ IoT Telemetry Dashboard</h1>
            <p class="subtitle">Real-time Sensor Monitoring System</p>
        </header>
        
        <div class="status-bar">
            <div class="status-item">
                <div class="status-label">Temperature</div>
                <div class="status-value" id="tempValue">--</div>
            </div>
            <div class="status-item">
                <div class="status-label">Pressure</div>
                <div class="status-value" id="presValue">--</div>
            </div>
            <div class="status-item">
                <div class="status-label">Altitude</div>
                <div class="status-value" id="altValue">--</div>
            </div>
            <div class="status-item">
                <div class="status-label">Connection</div>
                <div class="connection-status connected" id="status">Connected</div>
            </div>
        </div>
        
        <div class="data-table">
            <h2 style="text-align: center; margin-bottom: 15px;">Recent Data</h2>
            <div id="dataHistory"></div>
        </div>
        
        <div class="last-update">
            Last update: <span id="lastUpdate">Never</span> | Updates every 2 seconds
        </div>
    </div>

    <script>
        // Fetch data every 2 seconds
        function fetchData() {
            fetch('/data')
                .then(response => response.json())
                .then(data => {
                    // Update displays
                    document.getElementById('tempValue').textContent = data.temp.toFixed(1) + ' °C';
                    document.getElementById('presValue').textContent = data.pres.toFixed(1) + ' hPa';
                    document.getElementById('altValue').textContent = data.alt.toFixed(1) + ' m';
                    
                    // Update timestamp
                    const now = new Date();
                    document.getElementById('lastUpdate').textContent = now.toLocaleTimeString();
                    
                    // Update status
                    document.getElementById('status').className = 'connection-status connected';
                    document.getElementById('status').textContent = 'Connected';
                    
                    // Add to history
                    addToHistory(data, now);
                })
                .catch(error => {
                    console.error('Error fetching data:', error);
                    document.getElementById('status').className = 'connection-status disconnected';
                    document.getElementById('status').textContent = 'Disconnected';
                });
        }
        
        // Add data to history table
        function addToHistory(data, time) {
            const historyDiv = document.getElementById('dataHistory');
            const timeStr = time.toLocaleTimeString();
            
            const row = document.createElement('div');
            row.className = 'data-row';
            row.innerHTML = `
                <span>${timeStr}</span>
                <span>🌡️ ${data.temp.toFixed(1)}°C</span>
                <span>🌪️ ${data.pres.toFixed(1)} hPa</span>
                <span>⛰️ ${data.alt.toFixed(1)} m</span>
            `;
            
            historyDiv.insertBefore(row, historyDiv.firstChild);
            
            // Keep only last 10 entries
            while (historyDiv.children.length > 10) {
                historyDiv.removeChild(historyDiv.lastChild);
            }
        }
        
        // Start fetching data
        fetchData(); // Fetch immediately
        setInterval(fetchData, 2000); // Then every 2 seconds
    </script>
</body>
</html>
)rawliteral";

// ============================================================================
// WEBSOCKET EVENT HANDLER
// ============================================================================

void onWebSocketEvent(AsyncWebSocket *server, AsyncWebSocketClient *client,
                      AwsEventType type, void *arg, uint8_t *data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    Serial.printf("WebSocket client #%u connected from %s\n", 
                  client->id(), client->remoteIP().toString().c_str());
  } 
  else if (type == WS_EVT_DISCONNECT) {
    Serial.printf("WebSocket client #%u disconnected\n", client->id());
  }
}

// ============================================================================
// BROADCAST DATA TO ALL WEBSOCKET CLIENTS
// ============================================================================

void broadcastSensorData() {
  if (ws.count() > 0) {
    // Take mutex to safely read shared data
    if (xSemaphoreTake(dataMutex, portMAX_DELAY) == pdTRUE) {
      if (currentData.dataValid) {
        // Create JSON document
        StaticJsonDocument<200> doc;
        doc["temp"] = currentData.temperature;
        doc["pres"] = currentData.pressure;
        doc["alt"] = currentData.altitude;
        
        // Serialize to string
        String jsonString;
        serializeJson(doc, jsonString);
        
        // Broadcast to all connected clients
        ws.textAll(jsonString);
        
        Serial.printf("Broadcasted to %d clients: %s\n", ws.count(), jsonString.c_str());
      }
      xSemaphoreGive(dataMutex);
    }
  }
}

// ============================================================================
// FREERTOS TASK: UART RECEIVER
// ============================================================================

void uartTask(void *parameter) {
  String uartBuffer = "";
  
  Serial.println("UART Task started - listening for STM32 data...");
  
  while (true) {
    // Check if data available on UART2
    while (Serial2.available()) {
      char c = Serial2.read();
      
      if (c == '\n' || c == '\r') {
        // End of JSON message
        if (uartBuffer.length() > 0) {
          Serial.printf("Received: %s\n", uartBuffer.c_str());
          
          // Parse JSON
          StaticJsonDocument<200> doc;
          DeserializationError error = deserializeJson(doc, uartBuffer);
          
          if (!error) {
            // Take mutex to safely write shared data
            if (xSemaphoreTake(dataMutex, portMAX_DELAY) == pdTRUE) {
              currentData.temperature = doc["temp"];
              currentData.pressure = doc["pres"];
              currentData.altitude = doc["alt"];
              currentData.dataValid = true;
              
              xSemaphoreGive(dataMutex);
              
              // Broadcast to web clients
              broadcastSensorData();
            }
          } else {
            Serial.printf("JSON parse error: %s\n", error.c_str());
          }
          
          // Clear buffer for next message
          uartBuffer = "";
        }
      } else {
        // Accumulate characters
        uartBuffer += c;
        
        // Safety: prevent buffer overflow
        if (uartBuffer.length() > 256) {
          Serial.println("Buffer overflow - clearing");
          uartBuffer = "";
        }
      }
    }
    
    // Small delay to prevent task hogging CPU
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

// ============================================================================
// SETUP FUNCTION
// ============================================================================

void setup() {
  // Initialize Serial for debugging
  Serial.begin(115200);
  Serial.println("\n\n=================================");
  Serial.println("ESP32 Telemetry System Starting...");
  Serial.println("=================================\n");
  
  // Initialize UART2 for STM32 communication
  Serial2.begin(UART_BAUD, SERIAL_8N1, RX2_PIN, TX2_PIN);
  Serial.printf("UART2 initialized: RX=%d, TX=%d, Baud=%d\n", RX2_PIN, TX2_PIN, UART_BAUD);
  
  // Create mutex for thread-safe data access
  dataMutex = xSemaphoreCreateMutex();
  if (dataMutex == NULL) {
    Serial.println("ERROR: Failed to create mutex!");
    while (1);
  }
  
  // Connect to WiFi
  Serial.printf("Connecting to WiFi: %s ", ssid);
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected!");
    Serial.printf("IP address: %s\n", WiFi.localIP().toString().c_str());
    Serial.printf("Open browser and go to: http://%s\n", WiFi.localIP().toString().c_str());
  } else {
    Serial.println("\nERROR: WiFi connection failed!");
    Serial.println("Please check your WiFi credentials and try again.");
    while (1) {
      delay(1000);
    }
  }
  
  // Setup WebSocket
  ws.onEvent(onWebSocketEvent);
  server.addHandler(&ws);
  
  // Serve web page
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/html", index_html);
  });
  
  // Serve JSON data endpoint
  server.on("/data", HTTP_GET, [](AsyncWebServerRequest *request) {
    String json = "{";
    
    if (xSemaphoreTake(dataMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
      if (currentData.dataValid) {
        json += "\"temp\":" + String(currentData.temperature, 1) + ",";
        json += "\"pres\":" + String(currentData.pressure, 1) + ",";
        json += "\"alt\":" + String(currentData.altitude, 1);
      } else {
        json += "\"temp\":0.0,\"pres\":0.0,\"alt\":0.0";
      }
      xSemaphoreGive(dataMutex);
    } else {
      json += "\"temp\":0.0,\"pres\":0.0,\"alt\":0.0";
    }
    
    json += "}";
    request->send(200, "application/json", json);
  });
  
  // Handle favicon request (prevent 500 error)
  server.on("/favicon.ico", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(204); // No Content - browser won't complain
  });
  
  // Start web server
  server.begin();
  Serial.println("Web server started!");
  Serial.println("Waiting for UART data from STM32...\n");
  
  // Create UART task on Core 0
  xTaskCreatePinnedToCore(
    uartTask,           // Task function
    "UART Task",        // Task name
    4096,               // Stack size
    NULL,               // Parameters
    1,                  // Priority
    NULL,               // Task handle
    0                   // Core (0 or 1)
  );
  
  Serial.println("Setup complete!\n");
}

// ============================================================================
// MAIN LOOP
// ============================================================================

void loop() {
  // Clean up disconnected WebSocket clients
  ws.cleanupClients();
  
  // Main loop runs on Core 1
  // UART task runs on Core 0
  
  delay(100);
}
