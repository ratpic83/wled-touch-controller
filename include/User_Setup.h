// TFT_eSPI User Setup for 1.28" 240x240 IPS Display with ESP32-C3

#define USER_SETUP_INFO "ESP32_C3_GC9A01"

// Display driver
#define GC9A01_DRIVER

// Display resolution
#define TFT_WIDTH  240
#define TFT_HEIGHT 240

// ESP32-C3 Pin Configuration
#define TFT_MOSI 7   // SDA
#define TFT_SCLK 6   // SCL
#define TFT_CS   10  // Chip select
#define TFT_DC   2   // Data Command
#define TFT_RST  3   // Reset
#define TFT_BL   8   // Backlight (PWM capable)

// Touch pins (if using CST816S or similar)
#define TOUCH_SDA 4
#define TOUCH_SCL 5
#define TOUCH_INT 1
#define TOUCH_RST 0

// Fonts
#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
#define LOAD_GFXFF

#define SMOOTH_FONT

// SPI frequency
#define SPI_FREQUENCY  40000000
#define SPI_READ_FREQUENCY  20000000
#define SPI_TOUCH_FREQUENCY  2500000
