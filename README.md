# WLED Remote Controller
## ESP32-C3 Touch Remote mit 1,28" Display

Ein Standalone-Controller zur Steuerung mehrerer WLED-Instanzen im lokalen WLAN mit intuitivem Touch-Interface.

![Version](https://img.shields.io/badge/version-1.0.0-blue)
![Platform](https://img.shields.io/badge/platform-ESP32--C3-green)
![Framework](https://img.shields.io/badge/framework-Arduino-orange)

---

## 🎯 Features

- **Multi-Device Support**: Steuerung mehrerer WLED-Instanzen
- **Touch GUI**: Intuitive LVGL-basierte Benutzeroberfläche
- **Echtzeit-Status**: Live-Anzeige des Gerätestatus
- **Vollständige Kontrolle**: 
  - Ein/Aus-Steuerung
  - Helligkeitsregelung
  - Farbauswahl (Color Wheel)
  - Effekt-Auswahl
  - Preset-Verwaltung
- **Persistente Konfiguration**: Speicherung in LittleFS
- **WiFi-Management**: Automatische Verbindung
- **Sleep-Modus**: Energiesparfunktion nach Inaktivität

---

## 🛠️ Hardware

### Komponenten

| Komponente | Beschreibung |
|------------|--------------|
| **MCU** | ESP32-C3 (WiFi + Bluetooth) |
| **Display** | 1,28" IPS LCD, 240×240 Pixel, GC9A01 Driver |
| **Touch** | Kapazitiver Touch (CST816S oder ähnlich) |
| **Stromversorgung** | 5V USB oder 3.7V LiPo mit TP4056 |

### Pin-Konfiguration

```cpp
// Display Pins (SPI)
#define TFT_MOSI 7   // SDA
#define TFT_SCLK 6   // SCL
#define TFT_CS   10  // Chip Select
#define TFT_DC   2   // Data/Command
#define TFT_RST  3   // Reset
#define TFT_BL   8   // Backlight (PWM)

// Touch Pins (I2C)
#define TOUCH_SDA 4
#define TOUCH_SCL 5
#define TOUCH_INT 1
#define TOUCH_RST 0
```

> **Hinweis**: Passen Sie die Pins in `include/User_Setup.h` an Ihre Hardware an.

---

## 📦 Installation

### 1. Voraussetzungen

- [PlatformIO](https://platformio.org/) (empfohlen) oder Arduino IDE
- USB-Kabel für ESP32-C3
- WLED-Instanzen im gleichen Netzwerk

### 2. Projekt klonen/herunterladen

```bash
git clone <repository-url>
cd wled-controller
```

### 3. Konfiguration anpassen

Bearbeiten Sie `data/config.json`:

```json
{
  "wifi": {
    "ssid": "IhrWLAN-Name",
    "password": "IhrWLAN-Passwort"
  },
  "devices": [
    {
      "name": "Wohnzimmer",
      "ip": "192.168.1.100"
    },
    {
      "name": "Küche",
      "ip": "192.168.1.101"
    }
  ],
  "settings": {
    "theme": "dark",
    "brightness": 200,
    "sleep_timeout": 60
  }
}
```

### 4. Filesystem hochladen

```bash
# PlatformIO
pio run --target uploadfs

# Arduino IDE
# Tools > ESP32 Sketch Data Upload
```

### 5. Firmware kompilieren und hochladen

```bash
# PlatformIO
pio run --target upload

# Arduino IDE
# Sketch > Upload
```

---

## 🎨 Benutzeroberfläche

### Screen 1: Geräteübersicht

```
┌─────────────────────────┐
│   WLED Devices          │
├─────────────────────────┤
│ ┌─────────────────────┐ │
│ │ Wohnzimmer      🟢  │ │
│ └─────────────────────┘ │
│ ┌─────────────────────┐ │
│ │ Küche           🔴  │ │
│ └─────────────────────┘ │
│ ┌─────────────────────┐ │
│ │ Schreibtisch    🟢  │ │
│ └─────────────────────┘ │
└─────────────────────────┘
```

- **Grün**: Gerät online
- **Rot**: Gerät offline
- **Tap**: Öffnet Steuerungsansicht

### Screen 2: Gerätesteuerung

```
┌─────────────────────────┐
│ ← Wohnzimmer            │
├─────────────────────────┤
│ Power         [ON/OFF]  │
│                         │
│ Brightness    [128]     │
│ ━━━━━━━━━━━━━━━━━━━━━━ │
│                         │
│ Color                   │
│      ⚪ Color Wheel     │
│                         │
│ Effect  [Rainbow ▼]     │
│                         │
│ Presets                 │
│  [1]  [2]  [3]          │
└─────────────────────────┘
```

---

## 🔌 WLED API Integration

### Unterstützte Endpunkte

| Endpunkt | Methode | Beschreibung |
|----------|---------|--------------|
| `/json/info` | GET | Geräte-Informationen |
| `/json/state` | GET | Aktueller Status |
| `/json/state` | POST | Status setzen |
| `/json/effects` | GET | Verfügbare Effekte |

### Beispiel: Farbe setzen

```cpp
wled.setColor("192.168.1.100", 255, 0, 128);
```

### Beispiel: Effekt setzen

```cpp
wled.setEffect("192.168.1.100", 1); // Blink
```

---

## 📁 Projektstruktur

```
wled-controller/
├── include/
│   ├── lv_conf.h           # LVGL Konfiguration
│   ├── User_Setup.h        # TFT_eSPI Display-Config
│   ├── storage.h           # Persistente Speicherung
│   ├── network.h           # WiFi & HTTP Client
│   ├── wled.h              # WLED API Wrapper
│   └── gui.h               # LVGL GUI Interface
├── src/
│   ├── main.cpp            # Hauptprogramm
│   ├── storage.cpp
│   ├── network.cpp
│   ├── wled.cpp
│   └── gui.cpp
├── data/
│   └── config.json         # Konfigurationsdatei
├── platformio.ini          # PlatformIO Config
└── README.md
```

---

## 🧪 Testing

### Geräte-Ping Test

```cpp
bool online = wled.isOnline("192.168.1.100");
Serial.printf("Device online: %s\n", online ? "YES" : "NO");
```

### Status abrufen

```cpp
WLEDState state;
if (wled.getState("192.168.1.100", state)) {
    Serial.printf("Power: %s\n", state.on ? "ON" : "OFF");
    Serial.printf("Brightness: %d\n", state.brightness);
    Serial.printf("Color: RGB(%d,%d,%d)\n", state.r, state.g, state.b);
}
```

### Serielle Ausgabe

```
=================================
WLED Remote Controller
ESP32-C3 + LVGL + 1.28" Display
=================================

Initializing storage...
LittleFS mounted successfully
Loaded 3 devices from config

Initializing GUI...
GUI initialized

Connecting to WiFi: MeinWLAN
Connected! IP: 192.168.1.50

Checking device status...
  ✓ Wohnzimmer (192.168.1.100) - Online [WLED-Strip, 150 LEDs]
  ✗ Küche (192.168.1.101) - Offline
  ✓ Schreibtisch (192.168.1.102) - Online [Desk-Light, 60 LEDs]

Setup complete!
Ready to control WLED devices
```

---

## 🚀 Erweiterungen

### Geplante Features

- [ ] **mDNS Auto-Discovery**: Automatisches Finden von WLED-Geräten
- [ ] **BLE-Fallback**: Steuerung via Bluetooth wenn kein WLAN
- [ ] **OTA-Updates**: Firmware-Updates über WiFi
- [ ] **Haptisches Feedback**: Vibration bei Touch-Events
- [ ] **Farbanimationen**: Sanfte Übergänge
- [ ] **Theme-Wechsel**: Hell/Dunkel-Modus
- [ ] **Gruppen**: Mehrere Geräte gleichzeitig steuern
- [ ] **Zeitpläne**: Automatische Steuerung nach Zeitplan

### Touch-Controller implementieren

Die aktuelle Implementation hat einen Platzhalter für Touch-Input. Für CST816S:

```cpp
#include <CST816S.h>

CST816S touch(TOUCH_SDA, TOUCH_SCL, TOUCH_RST, TOUCH_INT);

void GUI::touchpadRead(lv_indev_drv_t* indev_driver, lv_indev_data_t* data) {
    if (touch.available()) {
        data->point.x = touch.data.x;
        data->point.y = touch.data.y;
        data->state = LV_INDEV_STATE_PR;
    } else {
        data->state = LV_INDEV_STATE_REL;
    }
}
```

---

## 🐛 Troubleshooting

### Display bleibt schwarz

- Überprüfen Sie die Pin-Konfiguration in `User_Setup.h`
- Testen Sie die Backlight-Verbindung (Pin 8)
- Erhöhen Sie die Helligkeit: `gui.setBrightness(255);`

### WiFi verbindet nicht

- Prüfen Sie SSID/Passwort in `config.json`
- Stellen Sie sicher, dass das Filesystem hochgeladen wurde
- Überprüfen Sie die serielle Ausgabe für Fehlermeldungen

### WLED-Geräte nicht erreichbar

- Prüfen Sie die IP-Adressen in `config.json`
- Stellen Sie sicher, dass ESP32 und WLED im gleichen Netzwerk sind
- Testen Sie die Verbindung: `curl http://192.168.1.100/json/info`

### Compilation Errors

Die Lint-Fehler in der IDE vor dem ersten Build sind normal. PlatformIO lädt die Bibliotheken erst beim Kompilieren herunter.

---

## 📚 Bibliotheken

- **LVGL** v8.3.11 - GUI Framework
- **TFT_eSPI** v2.5.43 - Display Driver
- **ArduinoJson** v6.21.4 - JSON Parsing
- **WiFiManager** - WiFi Configuration (optional)

---

## 📄 Lizenz

MIT License - Siehe LICENSE Datei

---

## 🤝 Beitragen

Contributions sind willkommen! Bitte erstellen Sie einen Pull Request oder öffnen Sie ein Issue.

---

## 📞 Support

Bei Fragen oder Problemen:
- Öffnen Sie ein Issue auf GitHub
- Überprüfen Sie die serielle Ausgabe (115200 Baud)
- Konsultieren Sie die [WLED API Dokumentation](https://kno.wled.ge/interfaces/json-api/)

---

**Viel Spaß mit Ihrem WLED Remote Controller! 🎨💡**
