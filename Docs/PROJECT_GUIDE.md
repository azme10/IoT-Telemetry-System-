# 📁 Project File Guide

## Where to Find Everything

### 📂 Project Structure
```
Telemetry System/
│
├── README.md                          ⭐ START HERE! Main overview
│
├── STM32/                             🔴 STM32 microcontroller files
│   ├── README_STM32.md               📖 Complete STM32 guide
│   └── Core/
│       └── Src/
│           └── main_reference.c      💾 Complete STM32 code
│
├── ESP32/                             🔵 ESP32 microcontroller files
│   ├── README_ESP32.md               📖 Complete ESP32 guide
│   └── telemetry_esp32/
│       └── telemetry_esp32.ino       💾 Complete ESP32 code
│
└── Docs/                              📚 Documentation & guides
    ├── QUICK_START.md                🚀 Fast setup (30 min)
    ├── WIRING_GUIDE.md               🔌 Hardware connections
    ├── PIN_REFERENCE.md              📌 Pin lookup for all boards
    ├── TROUBLESHOOTING.md            🔧 Fix common problems
    └── FAQ.md                        ❓ Frequently asked questions
```

---

## 🗺️ Navigation Guide

### I want to... Where do I go?

#### Get Started Quickly
→ `Docs/QUICK_START.md`
- Condensed version
- For experienced users
- ~30 minutes total

#### Learn Step-by-Step (Beginners)
→ `README.md` first, then:
1. `Docs/WIRING_GUIDE.md` - Hardware setup
2. `STM32/README_STM32.md` - Program STM32
3. `ESP32/README_ESP32.md` - Program ESP32

#### Find Pin Connections
→ `Docs/PIN_REFERENCE.md`
- Pin lookup by board
- Connector diagrams
- Voltage reference

#### Fix a Problem
→ `Docs/TROUBLESHOOTING.md`
- Hardware issues
- Software errors
- Communication problems
- Step-by-step fixes

#### Answer a Question
→ `Docs/FAQ.md`
- 50+ common questions
- Hardware choices
- Software tips
- Project extensions

#### Get the Code
→ For STM32: `STM32/Core/Src/main_reference.c`
→ For ESP32: `ESP32/telemetry_esp32/telemetry_esp32.ino`

---

## 📖 Reading Order for Beginners

### First Time? Follow This Path:

**Day 1: Understanding (30 minutes)**
1. ✅ Read `README.md` - Get overview
2. ✅ Read `Docs/FAQ.md` - Understand concepts
3. ✅ Gather your hardware

**Day 2: Hardware (1 hour)**
1. ✅ Read `Docs/WIRING_GUIDE.md`
2. ✅ Use `Docs/PIN_REFERENCE.md` for your boards
3. ✅ Make connections carefully
4. ✅ Take photos for reference

**Day 3: STM32 Programming (2-3 hours)**
1. ✅ Follow `STM32/README_STM32.md` completely
2. ✅ Don't skip steps!
3. ✅ Test with Serial Monitor
4. ✅ Verify JSON output

**Day 4: ESP32 Programming (2 hours)**
1. ✅ Follow `ESP32/README_ESP32.md` completely
2. ✅ Configure WiFi
3. ✅ Get IP address
4. ✅ Test web dashboard

**Day 5: Integration & Testing**
1. ✅ Connect both boards
2. ✅ Watch data flow
3. ✅ Celebrate success! 🎉

**Having Issues?**
→ Check `Docs/TROUBLESHOOTING.md` at any point

---

## 📄 File Descriptions

### Main Documentation

**README.md**
- Project overview
- Quick start summary
- System architecture
- Learning objectives
- License information

### STM32 Files

**STM32/README_STM32.md**
- STM32CubeIDE installation
- Project creation steps
- CubeMX configuration
- FreeRTOS setup
- Code implementation
- Upload instructions
- Troubleshooting

**STM32/Core/Src/main_reference.c**
- Complete working code
- Heavily commented
- Shows all USER CODE sections
- Two FreeRTOS tasks
- Queue implementation
- UART transmission
- JSON formatting

### ESP32 Files

**ESP32/README_ESP32.md**
- Arduino IDE installation
- ESP32 board support
- Library installation
- WiFi configuration
- Code explanation
- Upload instructions
- Web dashboard access
- Troubleshooting

**ESP32/telemetry_esp32/telemetry_esp32.ino**
- Complete Arduino sketch
- WiFi connection code
- UART receiver task
- Web server setup
- HTTP /data endpoint for polling
- Embedded HTML/CSS/JavaScript
- Real-time dashboard with HTTP polling

### Documentation Files

**Docs/QUICK_START.md**
- Abbreviated instructions
- For experienced users
- Minimal explanations
- Fast path to working system

**Docs/WIRING_GUIDE.md**
- Step-by-step wiring
- Safety warnings
- Visual diagrams (ASCII art)
- Connection verification
- Common mistakes
- Testing procedures

**Docs/PIN_REFERENCE.md**
- Pin lookup tables
- Board-specific pinouts
- Connector reference
- Voltage levels
- Multiple UART configurations
- Testing methods
- Printable reference card

**Docs/TROUBLESHOOTING.md**
- Hardware problems
- STM32 issues
- ESP32 issues
- Web dashboard problems
- Communication errors
- Systematic debugging
- Getting help tips

**Docs/FAQ.md**
- 50+ questions & answers
- General questions
- Hardware advice
- Software tips
- WiFi networking
- Functionality questions
- Communication protocols
- FreeRTOS basics
- Advanced topics
- Next steps

---

## 📝 Code Comments Guide

### Understanding the Code

Both code files are heavily commented:

**Comment Types:**

```cpp
// Single line comment - Quick note

/* Multi-line comment
   Longer explanation
   of complex code */

/**
 * @brief Function documentation
 * @param parameter Description
 * @retval Return value description
 */
```

**Code Sections in STM32:**

All editable code is between:
```c
/* USER CODE BEGIN section_name */
// Your code here
/* USER CODE END section_name */
```

**Never edit outside these sections!** Code will be deleted when regenerating.

**Code Sections in ESP32:**

Organized by function:
- Configuration (top)
- HTML/CSS/JavaScript (embedded)
- Helper functions
- setup() function
- loop() function

---

## 🎯 Common Tasks Quick Reference

### Task: Upload code to STM32
**File:** `STM32/README_STM32.md`
**Section:** "Step 8: Upload to STM32"
**Time:** 2 minutes

### Task: Change WiFi password
**File:** `ESP32/telemetry_esp32/telemetry_esp32.ino`
**Lines:** ~40-41
```cpp
const char* ssid = "YourWiFi";
const char* password = "YourPassword";
```

### Task: Change sensor update rate
**File:** `STM32/Core/Src/main_reference.c`
**Function:** `StartSensorTask`
**Line:** Find `osDelay(2000);` and change 2000 (milliseconds)

### Task: Find my ESP32's IP address
**Action:** 
1. Connect ESP32 via USB
2. Open Arduino Serial Monitor at 115200 baud
3. Press EN button on ESP32
4. Look for "IP address: x.x.x.x"

### Task: Test STM32 alone
**Action:**
1. Connect STM32 via USB
2. Open Serial Monitor on ST-Link COM port at 115200
3. Should see JSON data every 2 seconds

### Task: Add more sensors
**Files to modify:**
1. `STM32/Core/Src/main_reference.c` - Add sensor reading code
2. `ESP32/telemetry_esp32/telemetry_esp32.ino` - Add JSON parsing
3. HTML section in ESP32 code - Add new graph

---

## 🔖 Bookmarks

### Keep These Handy

**Most Important Files:**
1. `Docs/QUICK_START.md` - Fast reference
2. `Docs/TROUBLESHOOTING.md` - When things go wrong
3. `Docs/PIN_REFERENCE.md` - Pin connections

**Code Files:**
1. `STM32/Core/Src/main_reference.c`
2. `ESP32/telemetry_esp32/telemetry_esp32.ino`

**Learning Files:**
1. `README.md` - Overview
2. `Docs/FAQ.md` - Questions

---

## 📱 Mobile Access

### Reading on Phone/Tablet

All documentation is in Markdown format:
- Readable in GitHub
- Readable in VS Code
- Readable in any text editor
- Readable in specialized Markdown apps

**Recommended Apps:**
- **Android:** Markor, Obsidian
- **iOS:** iA Writer, 1Writer
- **Any platform:** GitHub Mobile app

---

## 🖨️ Printing Guide

### What to Print

**Essential (1-page front/back):**
- Pin reference card from `Docs/PIN_REFERENCE.md`
- Quick troubleshooting from `Docs/TROUBLESHOOTING.md`

**Helpful:**
- `Docs/QUICK_START.md` (4-5 pages)
- ESP32 pinout diagram (search online)
- STM32 Nucleo pinout (from user manual)

**Full Documentation:**
- All markdown files (50+ pages)
- Great for offline reference

---

## 💾 Backup Recommendation

### Save Your Work!

**Before making changes:**
1. Copy entire project folder
2. Name it: `Telemetry System - Backup YYYY-MM-DD`
3. Keep original pristine

**After successful modifications:**
1. Copy working code to new files
2. Add comments about what you changed
3. Keep version history

**Use version control (advanced):**
```bash
git init
git add .
git commit -m "Initial working version"
```

---

## 🎓 Learning Resources

### After Completing This Project

**Next Steps:**
1. Modify the code (change sensors, add features)
2. Read the FAQ for extension ideas
3. Explore STM32 HAL documentation
4. Learn more about FreeRTOS
5. Study web development (HTML/CSS/JavaScript)
6. Research IoT protocols (MQTT, HTTP REST)

**Recommended Reading:**
- STM32 reference manuals (ST website)
- ESP32 technical documentation (Espressif)
- FreeRTOS documentation (freertos.org)
- HTTP polling vs WebSocket comparison articles

---

## ✅ Completion Checklist

### How to Know You're Done

- [ ] Hardware correctly wired
- [ ] STM32 programmed and sending JSON
- [ ] ESP32 programmed and connected to WiFi
- [ ] Web dashboard accessible at ESP32 IP
- [ ] Dashboard showing current values and data history
- [ ] Data updating every 2 seconds
- [ ] Understand basic data flow
- [ ] Able to modify update rate
- [ ] Able to reset and restart system

**Bonus Learning:**
- [ ] Understand FreeRTOS tasks
- [ ] Understand JSON format
- [ ] Understand HTTP polling
- [ ] Can explain project to someone else
- [ ] Modified code successfully
- [ ] Added own sensor or feature

---

## 🆘 Need Help?

### Decision Tree

```
Having a problem?
    ↓
Is it in TROUBLESHOOTING.md?
    ↓ Yes → Follow the solution
    ↓ No
    ↓
Is it in FAQ.md?
    ↓ Yes → Read the answer
    ↓ No
    ↓
Check relevant README:
- Hardware → WIRING_GUIDE.md
- STM32 → STM32/README_STM32.md
- ESP32 → ESP32/README_ESP32.md
    ↓
Still stuck?
    ↓
Post in forums with:
- Error messages
- Photos of setup
- What you've tried
- Relevant code snippets
```

**Good luck! You've got this! 🚀**

---

**This guide last updated:** 2025-11-07
**Project version:** 1.0
**Difficulty level:** Beginner to Intermediate
