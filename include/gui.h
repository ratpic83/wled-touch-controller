#ifndef GUI_H
#define GUI_H

#include <Arduino.h>
#include <lvgl.h>
#include <TFT_eSPI.h>
#include "storage.h"
#include "wled.h"

// Screen IDs
enum Screen {
    SCREEN_SPLASH,
    SCREEN_DEVICE_LIST,
    SCREEN_DEVICE_CONTROL
};

// Color definitions
#define COLOR_PRIMARY lv_color_hex(0x2196F3)
#define COLOR_SECONDARY lv_color_hex(0xFF9800)
#define COLOR_SUCCESS lv_color_hex(0x4CAF50)
#define COLOR_DANGER lv_color_hex(0xF44336)
#define COLOR_DARK lv_color_hex(0x212121)
#define COLOR_LIGHT lv_color_hex(0xF5F5F5)

class GUI {
public:
    GUI(Storage* storage, WLED* wled);
    bool begin();
    void update();
    void setBrightness(uint8_t brightness);
    
    // Screen management
    void showSplash();
    void showDeviceList();
    void showDeviceControl(size_t deviceIndex);
    void goBack();
    
    // Update device status
    void updateDeviceStatus(size_t index, bool online, uint8_t r = 0, uint8_t g = 0, uint8_t b = 0);
    void updateCurrentState(const WLEDState& state);
    
    // Screen builders (public for rebuild after discovery)
    void buildDeviceListScreen();
    void buildDeviceControlScreen();
    
private:
    Storage* storage;
    WLED* wled;
    TFT_eSPI tft;
    
    Screen currentScreen;
    size_t currentDeviceIndex;
    
    // LVGL objects
    lv_obj_t* screenSplash;
    lv_obj_t* screenDeviceList;
    lv_obj_t* screenDeviceControl;
    
    // Device list screen objects
    lv_obj_t* deviceListContainer;
    std::vector<lv_obj_t*> deviceCards;
    
    // Control screen objects
    lv_obj_t* labelDeviceName;
    lv_obj_t* switchPower;
    lv_obj_t* sliderBrightness;
    lv_obj_t* labelBrightness;
    lv_obj_t* colorWheel;
    
    // Display buffer (increased for better performance)
    static const size_t BUFFER_SIZE = 240 * 40;
    lv_color_t buf1[BUFFER_SIZE];
    lv_color_t buf2[BUFFER_SIZE];
    
    // LVGL display and input
    lv_disp_drv_t disp_drv;
    lv_disp_draw_buf_t draw_buf;
    lv_indev_drv_t indev_drv;
    
    // Screen builders
    void buildSplashScreen();
    
    // Event handlers (static for LVGL callbacks)
    static void eventDeviceCardClicked(lv_event_t* e);
    static void eventPowerSwitchChanged(lv_event_t* e);
    static void eventBrightnessChanged(lv_event_t* e);
    static void eventColorWheelChanged(lv_event_t* e);
    static void eventEffectChanged(lv_event_t* e);
    static void eventPresetClicked(lv_event_t* e);
    static void eventBackClicked(lv_event_t* e);
    static void eventSwipeRight(lv_event_t* e);
    
    // Display driver callbacks
    static void displayFlush(lv_disp_drv_t* disp, const lv_area_t* area, lv_color_t* color_p);
    static void touchpadRead(lv_indev_drv_t* indev_driver, lv_indev_data_t* data);
    
    // Singleton for callbacks
    static GUI* instance;
};

#endif
