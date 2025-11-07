# 🛒 Shopping List & Resources

## 📦 What to Buy

### Essential Hardware

#### STM32 Board (Choose One)

**Option 1: STM32 Nucleo-64 (Recommended for Beginners)**
- Model: NUCLEO-F446RE or NUCLEO-F401RE
- Price: $15-25 USD
- Includes: Built-in programmer (ST-Link)
- Where to buy:
  - DigiKey: https://www.digikey.com
  - Mouser: https://www.mouser.com
  - Amazon: Search "STM32 Nucleo F446RE"
  - AliExpress: ~$12 (longer shipping)
- Why recommended: Official board, great support, easy to use

**Option 2: Blue Pill (Budget Option)**
- Model: STM32F103C8T6
- Price: $2-5 USD
- Requires: Separate ST-Link V2 programmer ($3-8)
- Where to buy:
  - Amazon: Search "Blue Pill STM32F103C8T6"
  - AliExpress: Very cheap (~$2)
  - eBay: Many sellers
- Why consider: Very cheap, compact, good for learning
- Note: Need to buy ST-Link separately!

**Option 3: STM32F4 Discovery**
- Model: STM32F407G-DISC1
- Price: $20-30 USD
- Includes: Many peripherals, accelerometer, audio
- Where to buy: Same as Nucleo
- Why consider: More features for future projects

#### ESP32 Board (Choose One)

**Option 1: ESP32 DevKit V1 (Recommended)**
- Generic ESP32 development board
- Price: $5-10 USD
- Includes: USB to serial chip, voltage regulator
- Where to buy:
  - Amazon: Search "ESP32 DevKit V1"
  - AliExpress: ~$3 (30-pin version)
  - Adafruit: Quality boards, $10
  - SparkFun: Quality boards, $10-15
- Why recommended: Most common, lots of tutorials

**Option 2: ESP32-WROOM-32**
- Similar to DevKit V1
- Price: $5-12 USD
- Where to buy: Same retailers
- Why consider: Slightly different form factor

**Option 3: ESP32-C3 (Advanced)**
- Newer RISC-V based ESP32
- Price: $5-8 USD
- Note: Different architecture, may need code changes
- For experienced users only

#### USB Cables

**Quantity: 2**
- Type: Depends on your boards
  - Micro-USB (most common)
  - USB-C (newer boards)
  - Mini-USB (some older boards)
- Price: $2-5 each
- Where to buy: Amazon, local electronics store
- **Important:** Must support data, not just charging!
- Test: If cable doesn't work for programming, it's charge-only

#### Jumper Wires

**Quantity: 3 minimum (buy a set)**
- Type: Female-to-Female (recommended)
- Alternative: Male-to-Female or Male-to-Male (depends on boards)
- Price: $3-8 for set of 40
- Where to buy:
  - Amazon: Search "jumper wires female to female"
  - Local electronics store
  - AliExpress: Very cheap sets
- Suggested: Buy variety pack with all types

### Optional but Helpful

**Multimeter**
- Price: $10-30
- Use: Testing connections, debugging
- Recommended: Any digital multimeter with continuity test
- Where: Amazon, Harbor Freight, local hardware store

**Breadboard**
- Price: $3-8
- Use: Prototyping, stable connections
- Size: 400 or 830 tie points
- Where: Amazon, AliExpress

**ST-Link V2 Programmer** (Only if using Blue Pill)
- Price: $3-8
- Required for Blue Pill programming
- Where: Amazon, AliExpress
- Note: Nucleo boards have built-in programmer!

**USB Hub (Powered)**
- Price: $10-20
- Use: Connect both boards to one computer
- Important: Must be powered (not bus-powered)
- Where: Amazon, local electronics store

---

## 💻 Software (All Free!)

### Required Software

**STM32CubeIDE**
- Cost: FREE
- Download: https://www.st.com/en/development-tools/stm32cubeide.html
- Size: ~2 GB
- Platforms: Windows, Linux, macOS
- Requirements: Create free ST account
- Installation time: 10-20 minutes

**Arduino IDE 2.0+**
- Cost: FREE
- Download: https://www.arduino.cc/en/software
- Size: ~200 MB
- Platforms: Windows, Linux, macOS
- Alternative: Use Arduino IDE 1.8.x (older but works)
- Installation time: 5 minutes

### Required Libraries (Free)

**ArduinoJson**
- Cost: FREE
- Install: Through Arduino Library Manager
- Version: 6.x or higher
- Author: Benoit Blanchon
- Documentation: https://arduinojson.org

**ESPAsyncWebServer**
- Cost: FREE
- Install: Manual (download ZIP)
- Download: https://github.com/me-no-dev/ESPAsyncWebServer
- Dependency: AsyncTCP (also free)
- AsyncTCP: https://github.com/me-no-dev/AsyncTCP

### Optional Software

**PlatformIO**
- Cost: FREE
- Download: https://platformio.org
- Use: Alternative to Arduino IDE
- Platform: Works in VS Code
- Recommended for: Advanced users

**Serial Monitor Alternatives**
- PuTTY (Windows): https://www.putty.org
- CoolTerm (All platforms): https://freeware.the-meiers.org
- Arduino Serial Monitor (built into Arduino IDE)
- STM32CubeIDE Serial Monitor (built-in)

**Git**
- Cost: FREE
- Download: https://git-scm.com
- Use: Version control (optional but good practice)
- Platform: All

---

## 💰 Total Cost Breakdown

### Budget Build (~$15-25)
- Blue Pill STM32: $3
- ST-Link V2: $5
- ESP32 DevKit: $5
- Jumper wires: $3
- USB cables (2): $4
- **Total: ~$20**

### Recommended Build (~$30-40)
- STM32 Nucleo-F446RE: $20
- ESP32 DevKit V1: $7
- Jumper wires: $5
- USB cables (2): $5
- **Total: ~$37**

### Premium Build (~$50-70)
- STM32F4 Discovery: $25
- Quality ESP32 (Adafruit/SparkFun): $12
- Good jumper wires: $8
- Quality USB cables: $8
- Multimeter: $15
- Breadboard: $5
- **Total: ~$73**

All options include FREE software worth $0!

---

## 🌍 Where to Buy by Region

### North America (USA/Canada)

**Fast Shipping:**
- Amazon.com / Amazon.ca
- DigiKey (electronics distributor)
- Mouser (electronics distributor)
- Adafruit (maker-friendly)
- SparkFun (great tutorials)

**Local:**
- Best Buy (limited selection)
- Micro Center (USA, great selection)
- Fry's Electronics (limited locations)

### Europe

**Fast Shipping:**
- Amazon (country-specific sites)
- Mouser EU
- RS Components
- Farnell
- Conrad Electronic (Germany)
- PiHut (UK)

### Asia

**Fast & Cheap:**
- Taobao (China)
- AliExpress (worldwide from China)
- Banggood
- Local electronics markets

### Australia

**Local:**
- Core Electronics
- Jaycar Electronics
- element14
- Amazon.au
- AliExpress (slower but cheaper)

### General Tips

**Online Shopping:**
- Compare prices across sites
- Check shipping costs (can be expensive!)
- Read reviews carefully
- Watch for fake components
- AliExpress is cheap but 2-6 week shipping

**Local Shopping:**
- Often more expensive
- But instant availability
- Good for urgent needs
- Support local business

---

## ✅ Shopping Checklist

### Before You Buy

- [ ] Identified exact STM32 board model you want
- [ ] Identified exact ESP32 board model you want
- [ ] Checked what USB cables you need (Micro/Mini/USB-C)
- [ ] Decided on jumper wire type (F-F/M-F/M-M)
- [ ] Compared prices from at least 2 sellers
- [ ] Read product reviews
- [ ] Checked estimated delivery time
- [ ] Verified return policy

### Verify You Have

- [ ] STM32 board
- [ ] ESP32 board
- [ ] USB cable for STM32
- [ ] USB cable for ESP32
- [ ] At least 3 jumper wires (F-F recommended)
- [ ] Computer with USB ports
- [ ] WiFi network (2.4GHz)
- [ ] Internet connection (for downloads)

### Software Installed

- [ ] STM32CubeIDE installed
- [ ] Arduino IDE installed
- [ ] ESP32 board support added
- [ ] ArduinoJson library installed
- [ ] ESPAsyncWebServer library installed
- [ ] AsyncTCP library installed

---

## 🔍 How to Verify Authentic Boards

### STM32 Boards

**Check for:**
- ✅ Clear ST logo
- ✅ Smooth PCB (not rough)
- ✅ Good solder joints
- ✅ Serial number sticker
- ✅ Comes in ST packaging (if new)

**Red flags:**
- ❌ Very cheap price (<$5 for Nucleo)
- ❌ Poor quality PCB
- ❌ Missing labels
- ❌ Doesn't work with STM32CubeIDE

### ESP32 Boards

**Check for:**
- ✅ Espressif logo on ESP32 chip
- ✅ Clear pin labels
- ✅ Good solder quality
- ✅ USB chip present (CP2102 or CH340)

**Red flags:**
- ❌ No chip markings
- ❌ Very poor solder
- ❌ Bent pins
- ❌ Doesn't connect to computer

**Note:** Most ESP32 boards are clones - that's okay! Just make sure they work.

---

## 📚 Free Learning Resources

### Documentation

**STM32:**
- ST Website: https://www.st.com
- Reference Manuals: Free PDF downloads
- Application Notes: Hundreds of free guides
- STM32 Community: https://community.st.com

**ESP32:**
- Espressif Docs: https://docs.espressif.com
- Arduino ESP32 Docs: https://docs.espressif.com/projects/arduino-esp32
- ESP32 Forum: https://www.esp32.com

### Video Tutorials

**YouTube Channels:**
- **Phil's Lab**: Professional embedded tutorials
- **GreatScott!**: Electronics projects
- **Andreas Spiess**: ESP32 expert (#352 guy)
- **Mitch Davis**: STM32 tutorials
- **Embedded Systems**: Official ST channel

### Online Courses (Free)

- **edX**: Embedded systems courses
- **Coursera**: IoT courses
- **YouTube**: Complete tutorial series
- **GitHub**: Example projects

### Books (Free Online)

- **"Mastering STM32"** by Carmine Noviello
- **ESP32 Technical Reference** (Espressif)
- **FreeRTOS Reference Manual** (FreeRTOS.org)

### Forums & Communities

- **Reddit**: r/embedded, r/esp32, r/stm32
- **Stack Overflow**: electronics tag
- **Discord**: Many embedded systems servers
- **Element14 Community**: Forums and blogs

---

## 🎓 Skill Prerequisites

### You Should Know (Helpful)

- ✅ Basic C programming (variables, functions, loops)
- ✅ How to use a computer (file management)
- ✅ Basic electronics (voltage, current, ground)
- ✅ How to search Google for answers

### You Don't Need to Know

- ❌ Advanced programming
- ❌ Web development
- ❌ PCB design
- ❌ Calculus or advanced math

**This project teaches you these skills!**

---

## ⏱️ Time Investment

### First Time Setup

- **Hardware shopping**: 1-3 hours (research + ordering)
- **Waiting for delivery**: 1-7 days (depends on seller)
- **Software installation**: 1-2 hours
- **Reading documentation**: 2-4 hours
- **Building project**: 4-8 hours
- **Debugging**: 1-4 hours (varies widely!)
- **Total**: Plan for 2-3 days of work

### Subsequent Projects

Once you know the tools:
- **Setup**: 30 minutes
- **Coding**: 1-2 hours
- **Testing**: 30 minutes
- **Total**: 2-3 hours

---

## 💡 Money-Saving Tips

### Buy in Bulk
- Get starter kits with multiple boards
- Buy component sets (resistors, LEDs, sensors)
- Share orders with friends (split shipping)

### Use What You Have
- Got an Arduino? Use instead of STM32!
- Old smartphone? Use as display instead of web dashboard
- Spare Raspberry Pi? Can do everything in one device!

### Free Alternatives
- Use online simulators (Wokwi.com for ESP32)
- Use Tinkercad for Arduino simulation
- Join maker spaces for free tools and help

### Student Discounts
- Many distributors offer student pricing
- University labs often have free components
- Join IEEE for member discounts

---

## 🎁 Starter Kit Recommendations

### Complete IoT Starter Kit (~$50-80)

Should include:
- [ ] ESP32 board
- [ ] Arduino or STM32 board
- [ ] Breadboard
- [ ] Jumper wires (variety)
- [ ] USB cables
- [ ] Basic sensors (DHT22, LED, buttons)
- [ ] Resistors and capacitors

**Where to buy:**
- Amazon: Search "ESP32 starter kit"
- Elegoo: Popular Arduino kits
- Freenove: ESP32 kits with tutorials
- Keyestudio: Good value kits

### What to Avoid

- ❌ Kits with only Arduino Uno (no WiFi)
- ❌ Very cheap kits (<$20 - poor quality)
- ❌ Kits without documentation
- ❌ Kits with ESP8266 only (get ESP32!)

---

## 📦 Recommended Bundle

**Perfect for This Project ($35-45):**

1. **STM32 Nucleo-F446RE** ($20)
   - DigiKey part: NUCLEO-F446RE
   
2. **ESP32 DevKit V1** ($7)
   - Amazon: Search exact name
   
3. **Jumper Wire Kit** ($5)
   - Get 40-piece M-M, F-F, M-F set
   
4. **USB Cable 2-Pack** ($5)
   - Micro-USB (check your boards!)

**Everything else is FREE software!**

---

## ✉️ What to Expect When Ordering

### Packaging
- Most boards come in anti-static bags
- May include USB cable (not always!)
- Usually no documentation (download online)
- Some include headers to solder

### Delivery Time
- **Amazon Prime**: 1-2 days
- **Local distributor**: 3-5 days
- **China (AliExpress)**: 2-6 weeks
- **International**: 1-4 weeks

### Common Issues
- Wrong item shipped (contact seller)
- Damaged in shipping (take photos!)
- DOA (dead on arrival) - test immediately
- Missing items - check packing list

### Testing New Parts
1. Visual inspection (no damage)
2. Connect to computer
3. Check if recognized (Device Manager/lsusb)
4. Upload simple blink program
5. If works, you're good!

---

## 🌟 Nice-to-Have Additions

### For This Project
- Breadboard ($5) - Neater connections
- Power supply ($8) - Independent of computer
- Case ($5-15) - Protect your boards
- Multimeter ($12) - Essential for debugging

### For Future Projects
- Sensor kit ($15-30) - Temperature, motion, etc.
- Servo motors ($8) - For robotics
- LCD display ($5-10) - Local display
- SD card module ($3) - Data logging
- Battery pack ($10) - Portable power

---

## ✅ Pre-Purchase Checklist

- [ ] Budget determined
- [ ] Boards selected (specific models)
- [ ] Seller/retailer chosen
- [ ] Delivery time acceptable
- [ ] Return policy understood
- [ ] Reviews checked
- [ ] Price compared (at least 2 sites)
- [ ] Cart reviewed
- [ ] Shipping cost acceptable
- [ ] Total cost within budget

**Ready to order? Double-check everything!**

---

**Happy shopping! See you in the build! 🚀**
