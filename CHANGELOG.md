# Changelog

Alle wichtigen Änderungen am WLED Remote Controller werden hier dokumentiert.

---

## [1.0.0] - 2024-11-08

### 🎉 Initial Release

#### ✨ Features
- **Multi-Device Support**: Verwaltung mehrerer WLED-Instanzen
- **Touch GUI**: LVGL-basierte Benutzeroberfläche mit 240x240 Display
- **Device List Screen**: Übersicht aller konfigurierten Geräte mit Online-Status
- **Control Screen**: Vollständige Steuerung einzelner Geräte
  - Power On/Off Toggle
  - Brightness Slider (0-255)
  - Color Wheel für RGB-Auswahl
  - Effect Dropdown
  - Preset Buttons (1-3)
- **WiFi Management**: Automatische Verbindung mit gespeicherten Credentials
- **Persistent Storage**: Konfiguration in LittleFS (JSON)
- **Real-time Status**: Automatische Geräte-Status-Prüfung alle 10s
- **Sleep Mode**: Display-Dimming nach Inaktivität

#### 🏗️ Architektur
- **Modularer Aufbau**: Getrennte Module für Storage, Network, WLED API, GUI
- **WLED API Wrapper**: Vollständige Integration der WLED JSON API
  - `/json/info` - Geräte-Informationen
  - `/json/state` - Status abrufen/setzen
  - `/json/effects` - Effekt-Liste
- **LVGL Integration**: Hardware-beschleunigtes Rendering
- **TFT_eSPI Driver**: Optimiert für GC9A01 Display

#### 📦 Komponenten
- `storage.cpp/h` - Konfigurationsverwaltung
- `network.cpp/h` - WiFi & HTTP Client
- `wled.cpp/h` - WLED API Wrapper
- `gui.cpp/h` - LVGL GUI Implementation
- `main.cpp` - Hauptprogramm & Integration

#### 📚 Dokumentation
- `README.md` - Vollständige Projektdokumentation
- `QUICKSTART.md` - 5-Minuten Setup-Guide
- `HARDWARE.md` - Hardware-Setup & Verdrahtung
- `CHANGELOG.md` - Versionshistorie

#### 🔧 Konfiguration
- `platformio.ini` - PlatformIO Build-Konfiguration
- `lv_conf.h` - LVGL Einstellungen
- `User_Setup.h` - TFT_eSPI Display-Konfiguration
- `config.json` - Geräte & WiFi Konfiguration

#### 🎨 UI/UX
- Dark Theme als Standard
- Farbcodierte Status-Indikatoren (Grün/Rot)
- Smooth Animations
- Touch-optimierte Button-Größen
- Intuitive Navigation

#### ⚡ Performance
- Display Refresh: 30ms
- Device Check: 10s Intervall
- State Update: 2s Intervall
- LVGL Buffer: 240x10 Pixel (Double-buffered)

#### 🔋 Power Management
- Configurable Sleep Timeout
- Backlight PWM Control
- Idle Detection
- Wake-on-Touch (vorbereitet)

---

## [Geplant] - Future Releases

### 🚀 Version 1.1.0 (Q1 2025)
- [ ] mDNS Auto-Discovery für WLED-Geräte
- [ ] Touch Controller Integration (CST816S)
- [ ] Erweiterte Effekt-Kontrolle (Speed, Intensity)
- [ ] Palette-Auswahl
- [ ] Segment-Steuerung

### 🎯 Version 1.2.0 (Q2 2025)
- [ ] WiFi Manager (Captive Portal)
- [ ] OTA Firmware Updates
- [ ] Geräte-Gruppen
- [ ] Szenen-Verwaltung
- [ ] Zeitpläne/Timer

### 💡 Version 1.3.0 (Q3 2025)
- [ ] BLE-Fallback für Offline-Steuerung
- [ ] Haptisches Feedback
- [ ] Farbanimationen
- [ ] Theme-Wechsel (Hell/Dunkel)
- [ ] Multi-Language Support

### 🔮 Version 2.0.0 (Q4 2025)
- [ ] Deep Sleep mit Wake-on-Touch
- [ ] Battery Monitoring
- [ ] Statistiken & Logging
- [ ] Cloud-Sync (optional)
- [ ] Mobile App Integration

---

## 🐛 Known Issues

### Version 1.0.0

#### Display
- Touch-Controller noch nicht implementiert (Platzhalter vorhanden)
- Rotation fest auf 0° eingestellt

#### Network
- Keine automatische Reconnect-Logik bei WiFi-Verlust
- mDNS-Discovery implementiert aber nicht in GUI integriert
- Keine Timeout-Behandlung für langsame WLED-Geräte

#### GUI
- Effekt-Liste ist hardcoded (sollte von WLED geladen werden)
- Keine Fehler-Anzeige bei fehlgeschlagenen Befehlen
- State-Update nur für erstes Gerät (vereinfacht)
- Keine Scroll-Unterstützung bei vielen Geräten

#### Storage
- Keine Validierung der config.json beim Laden
- Keine Backup-Funktion
- Keine Verschlüsselung sensibler Daten

#### Power
- Sleep-Modus nur Display-Dimming (kein echter Sleep)
- Keine Akku-Überwachung
- Keine Low-Power-Optimierung

---

## 🔄 Migration Guide

### Von 0.x zu 1.0.0

Erste öffentliche Version - keine Migration notwendig.

---

## 📝 Notizen

### Entwicklungsumgebung
- **PlatformIO**: v6.1.11
- **Arduino Framework**: espressif32@6.4.0
- **LVGL**: v8.3.11
- **TFT_eSPI**: v2.5.43
- **ArduinoJson**: v6.21.4

### Getestete Hardware
- ✅ ESP32-C3-DevKitM-1
- ✅ Waveshare 1.28" Round LCD (GC9A01)
- ⚠️ Touch-Controller (CST816S) - Code vorhanden, nicht getestet
- ✅ WLED v0.14.x

### Kompatibilität
- **WLED**: v0.13.x - v0.14.x
- **ESP32**: C3, S2, S3 (mit Pin-Anpassung)
- **Display**: Alle GC9A01-basierten 240x240 Displays
- **Arduino**: v2.0.11+

---

## 🙏 Credits

- **WLED**: Aircoookie - https://github.com/Aircoookie/WLED
- **LVGL**: LVGL Team - https://lvgl.io
- **TFT_eSPI**: Bodmer - https://github.com/Bodmer/TFT_eSPI
- **ArduinoJson**: Benoit Blanchon - https://arduinojson.org

---

**Format**: [Semantic Versioning](https://semver.org/)  
**Changelog Format**: [Keep a Changelog](https://keepachangelog.com/)
