# Quick Start Guide

Schnellanleitung für den WLED Remote Controller

---

## ⚡ 5-Minuten Setup

### 1. Hardware verbinden

```
ESP32-C3  →  Display
GPIO 7    →  MOSI
GPIO 6    →  SCLK
GPIO 10   →  CS
GPIO 2    →  DC
GPIO 3    →  RST
GPIO 8    →  BL
3.3V      →  VCC
GND       →  GND
```

### 2. Software installieren

```bash
# PlatformIO installieren (falls noch nicht vorhanden)
pip install platformio

# Projekt öffnen
cd wled-controller
```

### 3. Konfiguration anpassen

Bearbeite `data/config.json`:

```json
{
  "wifi": {
    "ssid": "Dein-WLAN",
    "password": "Dein-Passwort"
  },
  "devices": [
    {
      "name": "LED Strip 1",
      "ip": "192.168.1.100"
    }
  ]
}
```

### 4. Hochladen

```bash
# Filesystem hochladen
pio run --target uploadfs

# Firmware hochladen
pio run --target upload

# Monitor öffnen
pio device monitor
```

### 5. Fertig! 🎉

Das Display sollte jetzt die Geräteliste anzeigen.

---

## 🔍 WLED IP-Adresse finden

### Methode 1: WLED Web-Interface

1. Öffne WLED im Browser: `http://wled.local`
2. Gehe zu "Config" → "WiFi Setup"
3. IP-Adresse wird angezeigt

### Methode 2: Router

1. Öffne Router-Interface
2. Suche nach verbundenen Geräten
3. Finde Gerät mit Namen "WLED-..."

### Methode 3: IP-Scanner

```bash
# Linux/Mac
nmap -sn 192.168.1.0/24 | grep WLED

# Windows
arp -a | findstr "WLED"
```

### Methode 4: mDNS

```bash
# Alle WLED-Geräte finden
avahi-browse -rt _http._tcp | grep WLED
```

---

## 🎨 Erste Schritte

### Gerät hinzufügen

1. Bearbeite `data/config.json`
2. Füge neues Gerät hinzu:
   ```json
   {
     "name": "Neues Gerät",
     "ip": "192.168.1.101"
   }
   ```
3. Filesystem neu hochladen: `pio run --target uploadfs`
4. ESP32 neu starten

### Gerät steuern

1. **Geräteliste**: Tap auf Gerät-Karte
2. **Power**: Toggle-Switch oben
3. **Helligkeit**: Slider bewegen
4. **Farbe**: Color Wheel drehen
5. **Effekt**: Dropdown-Menü
6. **Preset**: Buttons 1-3
7. **Zurück**: Pfeil-Button oben links

---

## 🐛 Häufige Probleme

### Display bleibt schwarz

```cpp
// Test in main.cpp einfügen:
pinMode(TFT_BL, OUTPUT);
digitalWrite(TFT_BL, HIGH);
```

**Lösung**: Backlight-Pin prüfen (GPIO 8)

### WiFi verbindet nicht

**Checkliste:**
- [ ] SSID korrekt geschrieben?
- [ ] Passwort korrekt?
- [ ] 2.4 GHz WLAN? (ESP32 unterstützt kein 5 GHz)
- [ ] Filesystem hochgeladen?

**Debug:**
```bash
pio device monitor
# Suche nach "Connecting to WiFi"
```

### WLED nicht erreichbar

**Test:**
```bash
# Ping
ping 192.168.1.100

# HTTP-Test
curl http://192.168.1.100/json/info
```

**Lösung**: 
- IP-Adresse prüfen
- WLED läuft?
- Gleiches Netzwerk?

### Compilation Error

**Fehler**: `Arduino.h not found`

**Lösung**: Normal! PlatformIO lädt Bibliotheken beim ersten Build.

```bash
# Einfach kompilieren:
pio run
```

---

## 📱 Touch-Kalibrierung

Falls Touch nicht genau reagiert:

1. Öffne `include/User_Setup.h`
2. Passe Touch-Kalibrierung an:
   ```cpp
   #define TOUCH_CALIBRATION_X 240
   #define TOUCH_CALIBRATION_Y 240
   #define TOUCH_OFFSET_X 0
   #define TOUCH_OFFSET_Y 0
   ```

---

## 🔧 Pin-Anpassung

Falls andere Pins verwendet werden:

1. Bearbeite `include/User_Setup.h`
2. Ändere Pin-Definitionen:
   ```cpp
   #define TFT_MOSI 7   // Dein Pin
   #define TFT_SCLK 6   // Dein Pin
   // etc.
   ```
3. Neu kompilieren

---

## 📊 Serielle Ausgabe verstehen

```
=================================
WLED Remote Controller
ESP32-C3 + LVGL + 1.28" Display
=================================

Initializing storage...          ← Storage OK
LittleFS mounted successfully    ← Filesystem OK
Loaded 3 devices from config     ← Config geladen

Initializing GUI...              ← Display wird initialisiert
GUI initialized                  ← Display OK

Connecting to WiFi: MeinWLAN     ← WiFi-Verbindung
Connected! IP: 192.168.1.50      ← WiFi OK

Checking device status...        ← Geräte werden geprüft
  ✓ LED Strip (192.168.1.100)    ← Gerät online
  ✗ Küche (192.168.1.101)        ← Gerät offline

Setup complete!                  ← Alles bereit
```

---

## 🚀 Nächste Schritte

### Mehr Geräte hinzufügen

```json
{
  "devices": [
    {"name": "Wohnzimmer", "ip": "192.168.1.100"},
    {"name": "Schlafzimmer", "ip": "192.168.1.101"},
    {"name": "Küche", "ip": "192.168.1.102"},
    {"name": "Flur", "ip": "192.168.1.103"}
  ]
}
```

### Helligkeit anpassen

```json
{
  "settings": {
    "brightness": 255,  // 0-255
    "sleep_timeout": 30 // Sekunden
  }
}
```

### OTA-Updates aktivieren

Füge in `platformio.ini` hinzu:

```ini
upload_protocol = espota
upload_port = 192.168.1.50  # IP des ESP32
```

Dann:
```bash
pio run --target upload
```

---

## 📚 Weiterführende Dokumentation

- **README.md**: Vollständige Dokumentation
- **HARDWARE.md**: Hardware-Setup Details
- **API-Referenz**: WLED API Dokumentation

---

## 💡 Tipps & Tricks

### Performance optimieren

```cpp
// In platformio.ini:
build_flags = 
    -O2                    // Optimierung Level 2
    -DCORE_DEBUG_LEVEL=0   // Debug aus
```

### Akku-Laufzeit verlängern

```json
{
  "settings": {
    "brightness": 128,     // Reduzierte Helligkeit
    "sleep_timeout": 10    // Schneller Sleep
  }
}
```

### Display-Rotation ändern

```cpp
// In gui.cpp, begin():
tft.setRotation(1);  // 0, 1, 2, oder 3
```

---

## 🆘 Support

**Probleme?**

1. Prüfe serielle Ausgabe (115200 Baud)
2. Lies Fehlermeldungen
3. Konsultiere README.md
4. Öffne GitHub Issue

**Funktioniert?**

Viel Spaß mit deinem WLED Controller! 🎨💡

---

**Geschätzte Setup-Zeit**: 5-10 Minuten  
**Schwierigkeitsgrad**: Anfänger-freundlich  
**Benötigte Kenntnisse**: Grundlegende Arduino/PlatformIO Erfahrung
