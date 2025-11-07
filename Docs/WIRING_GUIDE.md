# 🔌 Hardware Wiring Guide

## ⚠️ IMPORTANT: Read This First!
- **NEVER connect 5V from one board to another board**
- **ALWAYS connect GND pins together**
- **Double-check connections before powering on**

## 📌 Pin Connections Table

| STM32 Pin | ESP32 Pin | Wire Color (Suggested) | Description |
|-----------|-----------|------------------------|-------------|
| TX (PA2 or PA9) | RX2 (GPIO16) | Orange/Yellow | Data transmission |
| GND | GND | Black | Common ground |

## 🔍 Finding the Right Pins

### STM32 Boards

#### Nucleo-64 Boards (F401RE, F446RE, etc.)
- **TX Pin**: PA2 (located on CN9 connector, pin 1)
- **GND Pin**: Any GND pin on the board (multiple available)
- Look for the CN9 connector on your board (usually on the left side)

#### Blue Pill (STM32F103C8T6)
- **TX Pin**: PA9 (labeled A9 on the board)
- **GND Pin**: Any GND pin (labeled G or GND)

#### STM32F4 Discovery
- **TX Pin**: PA2 (check the board silkscreen)
- **GND Pin**: Any GND pin

### ESP32 Boards

#### ESP32 DevKit V1 (Most Common)
- **RX2 Pin**: GPIO16 (labeled as "16" or "RX2")
- **GND Pin**: Any GND pin (usually labeled "GND")

#### ESP32 WROOM-32
- **RX2 Pin**: GPIO16
- **GND Pin**: Any GND pin

## 🛠️ Step-by-Step Wiring Instructions

### What You'll Need
- 2-3 Female-to-Female jumper wires
- Your STM32 board
- Your ESP32 board
- Good lighting and a clear workspace

### Step 1: Identify STM32 Pins
1. **Find the TX pin on your STM32**:
   - For Nucleo boards: Look for PA2 on CN9 connector
   - For Blue Pill: Find pin PA9
   - Tip: Use a multimeter to verify pin locations if unsure

2. **Find a GND pin on your STM32**:
   - Any GND pin will work
   - Usually labeled "GND" or "G"

### Step 2: Identify ESP32 Pins
1. **Find GPIO16 (RX2) on your ESP32**:
   - Look for pin labeled "16" or "RX2"
   - Usually on the right side of the board

2. **Find a GND pin on your ESP32**:
   - Multiple GND pins available
   - Choose the one closest to GPIO16

### Step 3: Make the Connections

#### Connection 1: UART Data Line
```
STM32 TX (PA2/PA9)  ──[Orange Wire]──▶  ESP32 RX2 (GPIO16)
```
1. Take an orange/yellow jumper wire
2. Connect one end to STM32's TX pin
3. Connect the other end to ESP32's GPIO16

#### Connection 2: Ground
```
STM32 GND  ──[Black Wire]──  ESP32 GND
```
1. Take a black jumper wire
2. Connect one end to STM32's GND
3. Connect the other end to ESP32's GND

### Step 4: Verify Connections
✅ **Checklist**:
- [ ] STM32 TX connected to ESP32 RX2
- [ ] STM32 GND connected to ESP32 GND
- [ ] No loose connections
- [ ] Wires not touching each other
- [ ] Both boards unplugged from power

## 🖼️ Visual Reference

```
    STM32 BOARD                        ESP32 BOARD
    ┌──────────┐                       ┌──────────┐
    │          │                       │          │
    │  PA2(TX) ●─────Orange Wire──────▶● GPIO16  │
    │          │                       │  (RX2)   │
    │      GND ●──────Black Wire───────● GND      │
    │          │                       │          │
    │          │                       │          │
    └────┬─────┘                       └────┬─────┘
         │                                  │
         │USB Cable                         │USB Cable
         ▼                                  ▼
    ┌────────────────────────────────────────┐
    │          YOUR COMPUTER                 │
    └────────────────────────────────────────┘
```

## ⚡ Power Connections

### Method 1: Dual USB (Recommended for Beginners)
- Connect STM32 to computer via USB cable
- Connect ESP32 to computer via USB cable
- Both boards get power from USB
- **No external power supply needed!**

### Method 2: Single USB + External Power (Advanced)
- Not recommended for beginners
- Risk of damage if done incorrectly

## 🧪 Testing Your Connections

### Visual Check
1. Look at all connections from different angles
2. Make sure wires are firmly inserted
3. Check for bent pins

### Multimeter Check (Optional but Recommended)
1. Set multimeter to continuity mode
2. **Before connecting boards**:
   - Test STM32 TX to ESP32 RX2 (should beep)
   - Test STM32 GND to ESP32 GND (should beep)
3. If no continuity, re-check wire connections

## ⚠️ Common Mistakes to Avoid

❌ **DON'T**:
- Connect TX to TX or RX to RX
- Connect 5V from STM32 to ESP32 (can damage ESP32!)
- Forget to connect GND (most common mistake!)
- Use damaged or loose jumper wires

✅ **DO**:
- Connect TX to RX (cross connection)
- Connect GND to GND
- Use good quality jumper wires
- Double-check before powering on

## 🔧 Troubleshooting Wiring Issues

### Problem: No data received on ESP32
**Solutions**:
1. Check if TX-RX connection is correct (not TX-TX)
2. Verify GND is connected
3. Test jumper wires with multimeter
4. Try different GPIO pins and update code

### Problem: Boards resetting randomly
**Solutions**:
1. Check for short circuits
2. Ensure GND is properly connected
3. Use separate USB ports (not a hub)

### Problem: Intermittent connection
**Solutions**:
1. Push jumper wires firmly into pins
2. Try different jumper wires
3. Clean pins with isopropyl alcohol

## ✅ Final Checklist Before Programming

- [ ] STM32 TX → ESP32 RX2 ✓
- [ ] GND → GND ✓
- [ ] No 5V connections between boards ✓
- [ ] All connections are firm ✓
- [ ] No short circuits ✓
- [ ] Both boards connected to computer via USB ✓

## 📸 Taking Photos for Troubleshooting

If you need help, take clear photos of:
1. Overall setup showing both boards
2. Close-up of STM32 connections
3. Close-up of ESP32 connections
4. Top view showing wire routing

---

**🎉 Wiring complete? Next step: Program your STM32!**
**Go to: `STM32/README_STM32.md`**
