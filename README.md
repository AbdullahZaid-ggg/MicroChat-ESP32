
# 🌐 ESP32 Local Network Chatroom

A lightweight, real-time web-based text chat application hosted entirely on an **ESP32** microcontroller. Devices connected to the same local Wi-Fi network can join the chatroom simply by opening the ESP32's local IP address in any modern web browser. 

Every user can set their own username, and the application automatically tracks and displays the **device name/username** and the **local IP address** of the sender for every message. All chat history is saved directly inside the browser using `localStorage`.

---

## ✨ Features

- **Real-Time Communication:** Uses high-performance WebSockets via `ESPAsyncWebServer` for instant message delivery.
- **Device & IP Tracking:** Dynamically appends the sender's custom username and network IP address (`[Name (192.168.1.X)]: Message`) to every broadcasted text.
- **Local Browser Storage:** Chat history is retained locally in the client's browser; clearing or refreshing the page won't wipe your history.
- **Clean Responsive UI:** Features a modern, dark-mode chatting interface optimized for both desktop and mobile screens.
- **Zero Internet Required:** Works completely offline on your local Wi-Fi router network.

---

## 📂 Project Structure (PlatformIO)

```text
ESP32_Voice_Chat/
├── include/
│   └── README              # PlatformIO default folder
├── src/
│   ├── main.cpp            # Core C++ application (Wi-Fi, HTTP, & WebSocket routing)
│   └── webpage.h           # Embedded HTML/CSS/JavaScript source code
└── platformio.ini          # Project configuration and automated library dependencies

```

---

## 🛠️ Installation & Setup

### 1. Prerequisites

* **VS Code** with the **PlatformIO IDE** extension installed.
* An **ESP32** development board (e.g., ESP32 Dev Module) and a data-capable Micro-USB / Type-C cable.

### 2. Configure Libraries & Board

Your `platformio.ini` file should look like this to automatically pull the highly compatible `esphome` versions of the asynchronous server wrappers:

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200

lib_deps =
    esphome/ESPAsyncWebServer-esphome @ ^3.2.2
    esphome/AsyncTCP-esphome @ ^2.1.3

```

### 3. Update Wi-Fi Credentials

Open `src/main.cpp` and replace the placeholder credentials with your home or local Wi-Fi network details:

```cpp
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

```

### 4. Build and Flash

1. Connect your ESP32 to your computer.
2. Click the **Build** button (Checkmark icon ✅) on the PlatformIO bottom status bar to compile.
3. Click the **Upload** button (Right Arrow icon ➡️) to flash the firmware into the ESP32.
4. Click the **Serial Monitor** button (Plug icon 🔌) and set the baud rate to `115200`.

---

## 🚀 How to Use

1. Once the ESP32 connects to your Wi-Fi, look at the **Serial Monitor** log. It will output a URL similar to:
```text
WiFi Connected.
Chat link: [http://192.168.1.50](http://192.168.1.50)

```


2. Copy that IP link (`http://192.168.1.XX`) and share it with anyone in your house or office **connected to that exact same Wi-Fi network**.
3. Open the link on any desktop browser or mobile phone.
4. Enter your name in the **"Enter your name..."** field at the top (defaults to *Anonymous* if left empty).
5. Start typing! Your message will instantly appear on everyone else's screen labeled with your chosen name and local IP.

---

## ⚠️ Important Notes

* **Local Scope Only:** This application operates within the local subnet of your router. It **will not work** if you try to open it using mobile cellular data (4G/5G) or from a different network/house.
* **Resource Constraints:** The ESP32 is a microcontroller with limited RAM. The code includes a `ws.cleanupClients()` call in the main loop to drop inactive connections and preserve stability, but it is built for small groups (typically up to 5-10 concurrent clients).

```

```