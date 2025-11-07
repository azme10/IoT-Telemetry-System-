# 📌 Pin Reference Guide

## Quick Pin Lookup

### Standard Connection
```
STM32 PA2 (TX)  →  ESP32 GPIO16 (RX2)
STM32 GND       →  ESP32 GND
```

---

## STM32 UART Pins by Board

### Nucleo-64 Boards (F401RE, F446RE, L476RG, etc.)

**USART2 (Recommended):**
- TX: PA2 (CN9 pin 1)
- RX: PA3 (CN9 pin 2)
- Available on all Nucleo-64 boards
- Connected to ST-Link Virtual COM port

**USART1 (Alternative):**
- TX: PA9 (CN10 pin 21)
- RX: PA10 (CN10 pin 33)

**USART6 (Alternative on some models):**
- TX: PC6 (CN10 pin 4)
- RX: PC7 (CN10 pin 19)

**GND Pins:**
- CN7 pin 8
- CN9 pin 10
- Multiple locations

### Blue Pill (STM32F103C8T6)

**USART1 (Recommended):**
- TX: PA9 (labeled A9)
- RX: PA10 (labeled A10)

**USART2:**
- TX: PA2 (labeled A2)
- RX: PA3 (labeled A3)

**USART3:**
- TX: PB10 (labeled B10)
- RX: PB11 (labeled B11)

**GND Pins:**
- Multiple GND pins on both sides

### STM32F4 Discovery

**USART2:**
- TX: PA2
- RX: PA3

**USART3:**
- TX: PD8
- RX: PD9

**USART6:**
- TX: PC6
- RX: PC7

**GND Pins:**
- Multiple GND pins around the board

### STM32F769I-EVAL

**USART1:**
- TX: PA9
- RX: PA10

**USART6:**
- TX: PC6
- RX: PC7

**GND Pins:**
- Multiple locations

---

## ESP32 UART Pins

### ESP32 DevKit V1 (Most Common)

**UART0 (Used by USB, avoid):**
- TX: GPIO1
- RX: GPIO3

**UART1 (Internal, not accessible):**
- Not available on most boards

**UART2 (Recommended for this project):**
- TX: GPIO17 (labeled 17 or TX2)
- RX: GPIO16 (labeled 16 or RX2)

**Alternative UART2 Pins (if GPIO16/17 conflict):**
You can reassign UART2 to almost any GPIO in code:
```cpp
Serial2.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);
```

Popular alternatives:
- RX: GPIO15, GPIO4, GPIO5
- TX: GPIO18, GPIO19, GPIO21

**GND Pins:**
- Multiple GND pins (labeled GND)

### ESP32-WROOM-32

Same as DevKit V1:
- UART2 RX: GPIO16
- UART2 TX: GPIO17

### ESP32-C3 (Different pinout!)

**UART1:**
- TX: GPIO21
- RX: GPIO20

**Note:** ESP32-C3 is RISC-V based, slightly different from regular ESP32

---

## Pin Identification Tips

### Finding Pins on STM32

**Method 1: Board Silkscreen**
- Look at the printed labels on the board
- Pin names are usually printed next to headers
- Example: "PA2", "PA3", "GND"

**Method 2: User Manual**
- Download from ST website
- Search for your board model
- Check "Pin assignment" or "Connector CN9/CN10" sections

**Method 3: STM32CubeMX**
- Create project for your board
- Open .ioc file
- Hover over pins to see names
- Click pins to see alternate functions

**Method 4: Schematic**
- Download from ST website
- More detailed than user manual
- Shows all connections

### Finding Pins on ESP32

**Method 1: Board Silkscreen**
- Pin numbers printed on board
- Usually clear and easy to read
- Look for "16", "17", "GND"

**Method 2: Pinout Diagram**
- Search "ESP32 pinout" in Google Images
- Many versions available
- Print one and keep it handy!

**Method 3: Multimeter**
- Set to continuity mode
- Trace pins from chip to header

---

## Connector Reference

### Nucleo-64 Connectors

**CN7 (Left side, inner row):**
- Analog pins, some digital I/O
- GND at pin 8

**CN5 (Left side, outer row):**
- Morpho header with additional pins

**CN9 (Right side, inner row):**
- USART2 TX (pin 1)
- USART2 RX (pin 2)
- GND (pin 10)

**CN10 (Right side, outer row):**
- Morpho header
- Additional UARTs, SPI, I2C

---

## Voltage Levels

### STM32
- **Logic Level**: 3.3V
- **Power Input**: 5V (via USB or VIN)
- **I/O Pins**: 3.3V (5V tolerant on most pins - check datasheet!)
- **Max Current per Pin**: 20-25mA

### ESP32
- **Logic Level**: 3.3V
- **Power Input**: 5V (via USB or VIN)
- **I/O Pins**: 3.3V (NOT 5V tolerant!)
- **Max Current per Pin**: 40mA

**Compatibility:**
- STM32 (3.3V output) → ESP32 (3.3V input) ✅ Safe!
- Both operate at same voltage level
- No level shifters needed for UART

---

## Multiple UART Configuration

### If You Need Multiple Connections

**Example: 2 STM32s to 1 ESP32**

STM32 #1:
- TX (PA2) → ESP32 GPIO16 (UART2 RX)

STM32 #2:
- TX (PA2) → ESP32 GPIO15 (Custom RX)

ESP32 Code:
```cpp
// UART2 for first STM32
Serial2.begin(115200, SERIAL_8N1, 16, 17);

// Create software serial or third UART for second STM32
// (Advanced - requires library)
```

---

## Testing Connections

### Multimeter Continuity Test

1. **Disconnect power** from both boards
2. Set multimeter to continuity mode (🔊 symbol)
3. **Test TX-RX**:
   - Probe on STM32 TX pin
   - Probe on ESP32 RX pin
   - Should beep (continuity exists)
4. **Test GND-GND**:
   - Probe on STM32 GND
   - Probe on ESP32 GND
   - Should beep

### Visual Inspection Checklist
- [ ] TX pin identified correctly on STM32
- [ ] RX pin identified correctly on ESP32
- [ ] Wires firmly connected
- [ ] No bent pins
- [ ] No loose connections
- [ ] Correct color coding (helps debugging)

---

## Common Mistakes

### ❌ Wrong Pin Connections

**Mistake:** TX to TX, RX to RX
```
STM32 TX → ESP32 TX  ❌ WRONG!
STM32 RX → ESP32 RX  ❌ WRONG!
```

**Correct:** TX to RX (cross connection)
```
STM32 TX → ESP32 RX  ✅ Correct!
```

### ❌ Voltage Mismatch

**Mistake:** Connecting 5V to 3.3V pin
```
STM32 5V → ESP32 VIN  ❌ Never!
```

**Correct:** Only TX, RX, and GND
```
STM32 TX  → ESP32 RX   ✅
STM32 GND → ESP32 GND  ✅
```

### ❌ Missing Ground

**Mistake:** Only connecting TX/RX
```
STM32 TX → ESP32 RX   (GND not connected)  ❌
```

**Correct:** ALWAYS connect ground
```
STM32 TX  → ESP32 RX   ✅
STM32 GND → ESP32 GND  ✅ Critical!
```

---

## Pin Function Verification

### STM32CubeMX Check

1. Open your .ioc file
2. Click on the pin (e.g., PA2)
3. Check "Configuration" panel
4. Should show: "USART2_TX"
5. If not, right-click → select USART2_TX

### ESP32 Code Check

```cpp
// Verify these values in code:
#define RX2_PIN 16  // Must match your wiring!
#define TX2_PIN 17  // Not used in this project

Serial2.begin(115200, SERIAL_8N1, RX2_PIN, TX2_PIN);
```

---

## Pinout Diagram Resources

### Download Printable Pinouts

**STM32 Nucleo-64:**
- User manual: https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf

**Blue Pill:**
- Search "STM32F103C8T6 pinout" (many available)

**ESP32 DevKit:**
- Search "ESP32 DevKit V1 pinout" (print and laminate!)

### Useful Websites
- **STM32**: https://www.st.com
- **ESP32**: https://docs.espressif.com
- **Pinout.xyz**: Various microcontroller pinouts
- **GitHub**: Many community-made pinout diagrams

---

## Quick Reference Card

Print this and keep near your workspace:

```
╔═══════════════════════════════════════╗
║   TELEMETRY SYSTEM PIN CONNECTIONS    ║
╠═══════════════════════════════════════╣
║                                       ║
║  STM32        Wire         ESP32      ║
║  ─────────────────────────────────    ║
║  PA2 (TX)  →  Orange  →  GPIO16 (RX) ║
║  GND       →  Black   →  GND         ║
║                                       ║
║  Settings:                            ║
║  • Baud Rate: 115200                  ║
║  • Data Bits: 8                       ║
║  • Parity: None                       ║
║  • Stop Bits: 1                       ║
║                                       ║
║  ⚠️  NEVER connect 5V or 3.3V!        ║
║  ⚠️  ALWAYS connect GND!              ║
╚═══════════════════════════════════════╝
```

---

**Need help finding pins? Check your board's manual or ask in forums!**
