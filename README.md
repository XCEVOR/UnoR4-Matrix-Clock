
# 🚀 Uno R4 Matrix Clock (feat. Google Server)

<img width="800" height="599" alt="Uno_R4_Matrix_Clock_COVER" src="https://github.com/user-attachments/assets/a9f74adc-6466-4ef2-82ab-6008fef3ade5" />

A stylish scrolling digital clock built with the onboard LED matrix of the Arduino Uno R4 WiFi.

Without using a separate RTC (Real-Time Clock) module, this project retrieves accurate time from the response header of a 🌐 Google server and displays it on the LED matrix.

---

## ✨ Project Highlights

### 🕒 No RTC Module
Accurate time is obtained using only a Wi-Fi connection, without any external hardware clock module.

### 🌍 Smart Time Sync
Instead of using the heavier NTP protocol, the sketch sends a lightweight HTTP HEAD request to google.com and parses only the Date header.
Zero wasted resources! ⚡

### 🎯 Drift Correction
Although the display loop uses a unique 2.5-second structure consisting of approximately 2.4 seconds of scrolling and 0.1 seconds of waiting,
its internal timer correction logic keeps the clock aligned in one-second units and prevents time drift.

### 🎬 Smooth Scrolling
Smooth text-scrolling animation is implemented using the ArduinoGraphics library.

---

## 🔧 Hardware and Requirements

| Item | Description |
|------|-------------|
| Board | Arduino Uno R4 WiFi |
| Display | Onboard 12x8 LED matrix |
| Network | 2.4 GHz Wi-Fi connection required |

---

## 📚 Libraries Used

- WiFiS3.h
- ArduinoGraphics.h
- Arduino_LED_Matrix.h

---

## 🚀 Getting Started (How to Use)

1. Clone this repository or download the `.ino` file.
2. Open the file in the Arduino IDE.
3. Edit the Wi-Fi credentials at the top of the code.

```cpp
char ssid[] = "ENTER_YOUR_WIFI_NAME_HERE";
char pass[] = "ENTER_YOUR_WIFI_PASSWORD_HERE";
```

4. Connect the board to your PC and upload the sketch.
5. Enjoy the scrolling current time on the LED matrix! 🎉

---

## 🔐 Security Notice (Important)

⚠️ Before committing your code to GitHub, make sure to remove your actual Wi-Fi password or replace it with dummy text.

💡 A safer approach:
- Create an `arduino_secrets.h` file
- Add it to `.gitignore`
- Manage sensitive credentials separately

---

## ⚙️ How It Works (Under the Hood)

This clock does not simply rely on a `delay(1000)` loop.

### 🔄 Main Loop
- Scrolling display: approximately 2.4 seconds
- Waiting time: approximately 0.1 seconds
- Total cycle: approximately 2.5 seconds

### ⏱️ Precise Time Management
- Time calculation based on `millis()`
- Internal accumulated time management
- Accurate timekeeping without skipped seconds

### ☁️ Automatic Time Synchronization
- Connects to a Google server every 60 seconds
- Retrieves the Date header
- Automatically corrects internal timer drift

---

## 📄 License

This project is licensed under the MIT License.

You are free to modify and distribute it.

---

