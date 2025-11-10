# Hardware Setup Guide

## 🔌 Komponenten-Liste

### Hauptkomponenten

| Komponente | Spezifikation | Beispiel-Link | Preis (ca.) |
|------------|---------------|---------------|-------------|
| ESP32-C3 DevKit | ESP32-C3-DevKitM-1 | AliExpress/Amazon | 5-8€ |
| 1.28" Round Display | 240x240 IPS, GC9A01 | Waveshare/AliExpress | 10-15€ |
| LiPo Akku (optional) | 3.7V, 500-1000mAh | Amazon | 5-10€ |
| TP4056 Lademodul | USB-C Lader | AliExpress | 1-2€ |
| Gehäuse | 3D-Druck oder Acryl | - | 5-10€ |

**Gesamtkosten**: ~30-50€

---

## 📐 Display-Varianten

### Option 1: Waveshare 1.28" Round LCD

- **Auflösung**: 240×240 Pixel
- **Driver**: GC9A01
- **Interface**: SPI
- **Touch**: Kapazitiv (CST816S)
- **Vorteile**: Fertig montiert, Touch integriert
- **Link**: [Waveshare Wiki](https://www.waveshare.com/wiki/1.28inch_Touch_LCD)

### Option 2: Generic 1.28" GC9A01

- **Auflösung**: 240×240 Pixel
- **Driver**: GC9A01
- **Interface**: SPI
- **Touch**: Separat (optional)
- **Vorteile**: Günstiger
- **Nachteile**: Touch muss separat verdrahtet werden

---

## 🔧 Verdrahtung

### Display (SPI)

```
ESP32-C3          GC9A01 Display
---------------------------------
GPIO 7 (MOSI)  →  SDA
GPIO 6 (SCLK)  →  SCL
GPIO 10 (CS)   →  CS
GPIO 2 (DC)    →  DC
GPIO 3 (RST)   →  RST
GPIO 8 (PWM)   →  BL (Backlight)
3.3V           →  VCC
GND            →  GND
```

### Touch Controller (I2C) - CST816S

```
ESP32-C3          CST816S Touch
---------------------------------
GPIO 4 (SDA)   →  SDA
GPIO 5 (SCL)   →  SCL
GPIO 1 (INT)   →  INT
GPIO 0 (RST)   →  RST
3.3V           →  VCC
GND            →  GND
```

### Stromversorgung (optional)

```
LiPo Akku  →  TP4056 IN+
           →  TP4056 IN-

TP4056 OUT+ → ESP32 5V (oder 3.3V je nach Modul)
TP4056 OUT- → ESP32 GND

USB-C      →  TP4056 USB
```

---

## ⚡ Stromverbrauch

| Modus | Verbrauch | Laufzeit (500mAh) |
|-------|-----------|-------------------|
| Aktiv (Display an, WiFi) | ~150mA | ~3-4h |
| Idle (Display gedimmt) | ~80mA | ~6h |
| Sleep (Display aus) | ~20mA | ~25h |
| Deep Sleep | ~10µA | Monate |

---

## 🛠️ Montage-Anleitung

### Schritt 1: ESP32-C3 vorbereiten

1. ESP32-C3 DevKit auspacken
2. Pin-Header anlöten (falls nicht vorhanden)
3. USB-C Kabel anschließen und testen

### Schritt 2: Display anschließen

1. Verbindungen gemäß Verdrahtungsplan herstellen
2. Kurze Kabel verwenden (< 10cm) für stabile SPI-Kommunikation
3. Dupont-Kabel oder direkt löten

### Schritt 3: Touch-Controller (optional)

1. I2C-Verbindungen herstellen
2. Pull-Up Widerstände (4.7kΩ) für SDA/SCL (meist schon auf Modul)
3. Interrupt-Pin verbinden

### Schritt 4: Stromversorgung

**Option A: USB-Powered**
- Direkt über USB-C am ESP32-C3
- Einfachste Lösung für Desktop-Nutzung

**Option B: LiPo mit Lader**
- TP4056 Modul zwischen Akku und ESP32
- Ermöglicht mobilen Betrieb
- Laden während Betrieb möglich

### Schritt 5: Gehäuse

**3D-Druck Empfehlung:**
- Runde Gehäuse für 1.28" Display
- Aussparungen für USB-C und Reset-Button
- Befestigungspunkte für ESP32 und Display
- Thingiverse/Printables nach "ESP32 round display case" suchen

---

## 🧪 Hardware-Test

### 1. Display-Test

```cpp
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

void setup() {
    tft.init();
    tft.setRotation(0);
    tft.fillScreen(TFT_RED);
    delay(1000);
    tft.fillScreen(TFT_GREEN);
    delay(1000);
    tft.fillScreen(TFT_BLUE);
}

void loop() {}
```

### 2. Touch-Test

```cpp
#include <Wire.h>

void setup() {
    Serial.begin(115200);
    Wire.begin(4, 5); // SDA, SCL
    
    Serial.println("I2C Scanner");
}

void loop() {
    byte error, address;
    int devices = 0;
    
    for(address = 1; address < 127; address++) {
        Wire.beginTransmission(address);
        error = Wire.endTransmission();
        
        if (error == 0) {
            Serial.printf("Device found at 0x%02X\n", address);
            devices++;
        }
    }
    
    Serial.printf("Found %d devices\n", devices);
    delay(5000);
}
```

CST816S sollte bei Adresse `0x15` erscheinen.

### 3. WiFi-Test

```cpp
#include <WiFi.h>

void setup() {
    Serial.begin(115200);
    WiFi.begin("SSID", "PASSWORD");
    
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    
    Serial.println("\nConnected!");
    Serial.println(WiFi.localIP());
}

void loop() {}
```

---

## 🔍 Troubleshooting Hardware

### Display zeigt nichts

**Mögliche Ursachen:**
- Falsche Pin-Konfiguration → Prüfen Sie `User_Setup.h`
- Lose Verbindungen → Kabel überprüfen
- Backlight nicht angeschlossen → GPIO 8 prüfen
- Falsche Spannung → 3.3V verwenden, nicht 5V!

**Test:**
```cpp
pinMode(TFT_BL, OUTPUT);
digitalWrite(TFT_BL, HIGH); // Backlight an
```

### Display flackert

**Ursachen:**
- Zu lange Kabel → Kürzer als 10cm
- Schlechte Stromversorgung → Kondensator (100µF) zwischen VCC/GND
- SPI-Frequenz zu hoch → In `User_Setup.h` reduzieren:
  ```cpp
  #define SPI_FREQUENCY 20000000 // Statt 40MHz
  ```

### Touch reagiert nicht

**Prüfungen:**
1. I2C-Scan durchführen (siehe oben)
2. INT-Pin verbunden?
3. Touch-Library installiert?
4. Kalibrierung notwendig?

### ESP32 startet nicht

**Checkliste:**
- USB-Kabel funktioniert? (Daten, nicht nur Laden)
- Boot-Button beim Upload gedrückt?
- Treiber installiert? (CP210x oder CH340)
- Andere USB-Ports probieren

---

## 📊 Pin-Übersicht ESP32-C3

```
ESP32-C3 DevKitM-1
                    ┌─────┐
                    │ USB │
                    └─────┘
    3V3  ●─────────────────────●  GND
    RST  ●─────────────────────●  GPIO 0  (Touch RST)
  GPIO 1 ●─────────────────────●  GPIO 2  (TFT DC)
  GPIO 2 ●─────────────────────●  GPIO 3  (TFT RST)
  GPIO 3 ●─────────────────────●  GPIO 4  (Touch SDA)
  GPIO 4 ●─────────────────────●  GPIO 5  (Touch SCL)
  GPIO 5 ●─────────────────────●  GPIO 6  (TFT SCLK)
  GPIO 6 ●─────────────────────●  GPIO 7  (TFT MOSI)
  GPIO 7 ●─────────────────────●  GPIO 8  (TFT BL)
  GPIO 8 ●─────────────────────●  GPIO 9
  GPIO 9 ●─────────────────────●  GPIO 10 (TFT CS)
    GND  ●─────────────────────●  5V
```

---

## 🎨 Gehäuse-Design Tipps

### Maße (Beispiel)

- **Durchmesser**: 50mm (für 1.28" Display)
- **Höhe**: 25mm
- **Wandstärke**: 2mm
- **Display-Aussparung**: 32mm Durchmesser

### Features

- [ ] Magnethalterung für Wand-Montage
- [ ] Standfuß für Schreibtisch
- [ ] Kabelkanal für USB-C
- [ ] Zugang zu Reset-Button
- [ ] Belüftungsschlitze

### 3D-Druck Einstellungen

- **Material**: PLA oder PETG
- **Layer Height**: 0.2mm
- **Infill**: 20%
- **Supports**: Ja (für Überhänge)
- **Druckzeit**: ~2-3 Stunden

---

## 🔋 Akku-Betrieb

### Akku-Auswahl

**Empfohlene Größen:**
- 500mAh: Kompakt, ~3-4h Laufzeit
- 1000mAh: Standard, ~6-8h Laufzeit
- 2000mAh: Lang, ~12-16h Laufzeit

**Wichtig:**
- Mit Schutzschaltung (PCB)
- JST-Stecker oder Lötpads
- 3.7V Nennspannung

### Ladezeit

| Akku | Ladestrom | Ladezeit |
|------|-----------|----------|
| 500mAh | 500mA | ~1.5h |
| 1000mAh | 1000mA | ~1.5h |
| 2000mAh | 1000mA | ~3h |

### Sicherheit

⚠️ **Wichtig:**
- Niemals LiPo-Akkus kurzschließen
- Nicht über 4.2V laden
- Nicht unter 3.0V entladen
- Nicht mechanisch beschädigen
- Bei Aufblähen sofort entsorgen

---

## 📦 Einkaufsliste

### Minimal-Setup (USB-Powered)

```
[ ] ESP32-C3 DevKit
[ ] 1.28" GC9A01 Display mit Touch
[ ] Dupont-Kabel (Female-Female)
[ ] USB-C Kabel
```

### Vollständiges Setup (Akku)

```
[ ] ESP32-C3 DevKit
[ ] 1.28" GC9A01 Display mit Touch
[ ] LiPo Akku (1000mAh)
[ ] TP4056 Lademodul mit Schutz
[ ] Dupont-Kabel
[ ] Lötkolben + Lötzinn
[ ] Schrumpfschlauch
[ ] Gehäuse (3D-Druck oder Acryl)
[ ] M2 Schrauben + Muttern
```

---

**Viel Erfolg beim Aufbau! 🔧**
