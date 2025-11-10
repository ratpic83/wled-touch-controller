#include "gui.h"
#include <Arduino.h>
#include <Wire.h>

GUI* GUI::instance = nullptr;

GUI::GUI(Storage* storage, WLED* wled) 
    : storage(storage), wled(wled), currentScreen(SCREEN_SPLASH), currentDeviceIndex(0) {
    instance = this;
}

bool GUI::begin() {
    // Initialize TFT
    tft.init();
    tft.setRotation(0);
    tft.fillScreen(TFT_BLACK);
    
    // Set backlight
    pinMode(TFT_BL, OUTPUT);
    setBrightness(200);
    
    // Initialize I2C for touch
    Wire.begin(TOUCH_SDA, TOUCH_SCL);
    Serial.println("Touch I2C initialized");
    
    // Initialize LVGL
    lv_init();
    
    // Initialize display buffer
    lv_disp_draw_buf_init(&draw_buf, buf1, buf2, BUFFER_SIZE);
    
    // Initialize display driver
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = 240;
    disp_drv.ver_res = 240;
    disp_drv.flush_cb = displayFlush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);
    
    // Initialize input driver (touch)
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = touchpadRead;
    lv_indev_drv_register(&indev_drv);
    
    // Build screens
    buildSplashScreen();
    buildDeviceListScreen();
    buildDeviceControlScreen();
    
    // Show splash
    showSplash();
    
    Serial.println("GUI initialized");
    return true;
}

void GUI::update() {
    lv_timer_handler();
}

void GUI::setBrightness(uint8_t brightness) {
    analogWrite(TFT_BL, brightness);
}

void GUI::showSplash() {
    lv_scr_load(screenSplash);
    currentScreen = SCREEN_SPLASH;
}

void GUI::showDeviceList() {
    lv_scr_load(screenDeviceList);
    currentScreen = SCREEN_DEVICE_LIST;
}

void GUI::showDeviceControl(size_t deviceIndex) {
    currentDeviceIndex = deviceIndex;
    
    // Update device name
    if (deviceIndex < storage->getDevices().size()) {
        lv_label_set_text(labelDeviceName, storage->getDevices()[deviceIndex].name.c_str());
    }
    
    lv_scr_load(screenDeviceControl);
    currentScreen = SCREEN_DEVICE_CONTROL;
}

void GUI::goBack() {
    if (currentScreen == SCREEN_DEVICE_CONTROL) {
        showDeviceList();
    }
}

void GUI::buildSplashScreen() {
    screenSplash = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screenSplash, COLOR_DARK, 0);
    
    // Title
    lv_obj_t* label = lv_label_create(screenSplash);
    lv_label_set_text(label, "WLED Remote");
    lv_obj_set_style_text_font(label, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(label, COLOR_PRIMARY, 0);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, -20);
    
    // Subtitle
    lv_obj_t* subtitle = lv_label_create(screenSplash);
    lv_label_set_text(subtitle, "ESP32-C3 Controller");
    lv_obj_set_style_text_color(subtitle, lv_color_hex(0x888888), 0);
    lv_obj_align(subtitle, LV_ALIGN_CENTER, 0, 10);
    
    // Spinner
    lv_obj_t* spinner = lv_spinner_create(screenSplash, 1000, 60);
    lv_obj_set_size(spinner, 40, 40);
    lv_obj_align(spinner, LV_ALIGN_CENTER, 0, 50);
    lv_obj_set_style_arc_color(spinner, COLOR_PRIMARY, LV_PART_INDICATOR);
}

void GUI::buildDeviceListScreen() {
    screenDeviceList = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screenDeviceList, COLOR_DARK, 0);
    lv_obj_set_style_pad_all(screenDeviceList, 0, 0);
    
    // Fullscreen horizontal scroll container
    deviceListContainer = lv_obj_create(screenDeviceList);
    lv_obj_set_size(deviceListContainer, 240, 240);
    lv_obj_align(deviceListContainer, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_bg_color(deviceListContainer, COLOR_DARK, 0);
    lv_obj_set_style_border_width(deviceListContainer, 0, 0);
    lv_obj_set_style_pad_all(deviceListContainer, 0, 0);
    lv_obj_set_flex_flow(deviceListContainer, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(deviceListContainer, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_scroll_dir(deviceListContainer, LV_DIR_HOR);
    lv_obj_set_scroll_snap_x(deviceListContainer, LV_SCROLL_SNAP_CENTER);
    lv_obj_set_style_pad_column(deviceListContainer, 0, 0);
    
    // Create fullscreen device cards
    deviceCards.clear();
    auto& devices = storage->getDevices();
    
    for (size_t i = 0; i < devices.size(); i++) {
        // Fullscreen card
        lv_obj_t* card = lv_obj_create(deviceListContainer);
        lv_obj_set_size(card, 240, 240);
        lv_obj_set_style_bg_color(card, COLOR_DARK, 0);
        lv_obj_set_style_border_width(card, 0, 0);
        lv_obj_set_style_radius(card, 0, 0);
        lv_obj_set_style_pad_all(card, 0, 0);
        lv_obj_clear_flag(card, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_add_flag(card, LV_OBJ_FLAG_CLICKABLE);
        
        // Device name (centered, large, WHITE text)
        lv_obj_t* nameLabel = lv_label_create(card);
        lv_label_set_text(nameLabel, devices[i].name.c_str());
        lv_obj_set_style_text_font(nameLabel, &lv_font_montserrat_20, 0);
        lv_obj_set_style_text_color(nameLabel, lv_color_white(), 0);  // WHITE!
        lv_obj_align(nameLabel, LV_ALIGN_CENTER, 0, -10);  // Slightly above center
        
        // Status indicator (centered, below name)
        lv_obj_t* statusLed = lv_led_create(card);
        lv_obj_set_size(statusLed, 24, 24);
        lv_obj_align(statusLed, LV_ALIGN_CENTER, 0, 25);  // Below name
        lv_led_set_color(statusLed, COLOR_DANGER);
        lv_led_off(statusLed);
        
        // LED count label (small, bottom, WHITE text)
        lv_obj_t* ledLabel = lv_label_create(card);
        lv_label_set_text(ledLabel, "---");
        lv_obj_set_style_text_font(ledLabel, &lv_font_montserrat_12, 0);
        lv_obj_set_style_text_color(ledLabel, lv_color_white(), 0);  // WHITE!
        lv_obj_align(ledLabel, LV_ALIGN_CENTER, 0, 55);  // Below LED
        
        // Store device index in user data
        lv_obj_set_user_data(card, (void*)i);
        lv_obj_add_event_cb(card, eventDeviceCardClicked, LV_EVENT_CLICKED, NULL);
        
        deviceCards.push_back(card);
    }
}

void GUI::buildDeviceControlScreen() {
    screenDeviceControl = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screenDeviceControl, COLOR_DARK, 0);
    lv_obj_set_style_pad_all(screenDeviceControl, 0, 0);
    
    // Add swipe-right gesture for back navigation
    lv_obj_add_event_cb(screenDeviceControl, eventSwipeRight, LV_EVENT_GESTURE, NULL);
    lv_obj_clear_flag(screenDeviceControl, LV_OBJ_FLAG_GESTURE_BUBBLE);
    
    // Device name (top center, small)
    labelDeviceName = lv_label_create(screenDeviceControl);
    lv_label_set_text(labelDeviceName, "Device");
    lv_obj_set_style_text_font(labelDeviceName, &lv_font_montserrat_14, 0);
    lv_obj_align(labelDeviceName, LV_ALIGN_TOP_MID, 0, 15);
    
    // Color wheel at outer edge (fullscreen, ring style)
    colorWheel = lv_colorwheel_create(screenDeviceControl, true);
    lv_obj_set_size(colorWheel, 220, 220);
    lv_obj_center(colorWheel);
    lv_obj_add_event_cb(colorWheel, eventColorWheelChanged, LV_EVENT_VALUE_CHANGED, NULL);
    
    // Center circle for brightness control
    lv_obj_t* centerCircle = lv_obj_create(screenDeviceControl);
    lv_obj_set_size(centerCircle, 140, 140);
    lv_obj_center(centerCircle);
    lv_obj_set_style_bg_color(centerCircle, COLOR_DARK, 0);
    lv_obj_set_style_border_width(centerCircle, 2, 0);
    lv_obj_set_style_border_color(centerCircle, lv_color_hex(0x444444), 0);
    lv_obj_set_style_radius(centerCircle, LV_RADIUS_CIRCLE, 0);
    lv_obj_clear_flag(centerCircle, LV_OBJ_FLAG_SCROLLABLE);
    
    // Power switch (center top)
    switchPower = lv_switch_create(centerCircle);
    lv_obj_set_size(switchPower, 50, 25);
    lv_obj_align(switchPower, LV_ALIGN_TOP_MID, 0, 15);
    lv_obj_add_event_cb(switchPower, eventPowerSwitchChanged, LV_EVENT_VALUE_CHANGED, NULL);
    
    // Brightness value (center)
    labelBrightness = lv_label_create(centerCircle);
    lv_label_set_text(labelBrightness, "50%");
    lv_obj_set_style_text_font(labelBrightness, &lv_font_montserrat_20, 0);
    lv_obj_center(labelBrightness);
    
    // Brightness slider (center bottom, vertical or arc)
    sliderBrightness = lv_slider_create(centerCircle);
    lv_obj_set_size(sliderBrightness, 100, 10);
    lv_obj_align(sliderBrightness, LV_ALIGN_BOTTOM_MID, 0, -15);
    lv_slider_set_range(sliderBrightness, 0, 255);
    lv_slider_set_value(sliderBrightness, 128, LV_ANIM_OFF);
    lv_obj_add_event_cb(sliderBrightness, eventBrightnessChanged, LV_EVENT_VALUE_CHANGED, NULL);
}

// Event handlers
void GUI::eventDeviceCardClicked(lv_event_t* e) {
    lv_obj_t* card = lv_event_get_target(e);
    size_t index = (size_t)lv_obj_get_user_data(card);
    
    if (instance) {
        instance->showDeviceControl(index);
    }
}

void GUI::eventPowerSwitchChanged(lv_event_t* e) {
    if (!instance) return;
    
    bool state = lv_obj_has_state(instance->switchPower, LV_STATE_CHECKED);
    auto& devices = instance->storage->getDevices();
    
    if (instance->currentDeviceIndex < devices.size()) {
        instance->wled->setPower(devices[instance->currentDeviceIndex].ip, state);
    }
}

void GUI::eventBrightnessChanged(lv_event_t* e) {
    if (!instance) return;
    
    int32_t value = lv_slider_get_value(instance->sliderBrightness);
    lv_label_set_text_fmt(instance->labelBrightness, "%d", (int)value);
    
    auto& devices = instance->storage->getDevices();
    if (instance->currentDeviceIndex < devices.size()) {
        instance->wled->setBrightness(devices[instance->currentDeviceIndex].ip, (uint8_t)value);
    }
}

void GUI::eventColorWheelChanged(lv_event_t* e) {
    if (!instance) return;
    
    lv_color_t color = lv_colorwheel_get_rgb(instance->colorWheel);
    uint8_t r = LV_COLOR_GET_R(color) * 255 / 31;
    uint8_t g = LV_COLOR_GET_G(color) * 255 / 63;
    uint8_t b = LV_COLOR_GET_B(color) * 255 / 31;
    
    auto& devices = instance->storage->getDevices();
    if (instance->currentDeviceIndex < devices.size()) {
        instance->wled->setColor(devices[instance->currentDeviceIndex].ip, r, g, b);
    }
}

void GUI::eventEffectChanged(lv_event_t* e) {
    // Effects removed in new UI design
}

void GUI::eventPresetClicked(lv_event_t* e) {
    // Presets removed in new UI design
}

void GUI::eventBackClicked(lv_event_t* e) {
    if (instance) {
        instance->goBack();
    }
}

void GUI::eventSwipeRight(lv_event_t* e) {
    lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
    
    if (dir == LV_DIR_RIGHT) {
        Serial.println("Swipe right detected - going back");
        if (instance) {
            instance->goBack();
        }
    }
}

void GUI::updateDeviceStatus(size_t index, bool online, uint8_t r, uint8_t g, uint8_t b) {
    if (index >= deviceCards.size()) return;
    
    // Find LED in card (second child after name label)
    lv_obj_t* card = deviceCards[index];
    uint32_t childCount = lv_obj_get_child_cnt(card);
    if (childCount < 2) return;
    
    lv_obj_t* led = lv_obj_get_child(card, 1); // Second child is the status LED
    
    if (online) {
        // Show current device color if provided
        if (r > 0 || g > 0 || b > 0) {
            lv_color_t deviceColor = lv_color_make(r, g, b);
            lv_led_set_color(led, deviceColor);
        } else {
            lv_led_set_color(led, COLOR_SUCCESS);
        }
        lv_led_on(led);
    } else {
        lv_led_set_color(led, COLOR_DANGER);
        lv_led_off(led);
    }
}

void GUI::updateCurrentState(const WLEDState& state) {
    if (!state.valid) return;
    
    // Update power switch
    if (state.on) {
        lv_obj_add_state(switchPower, LV_STATE_CHECKED);
    } else {
        lv_obj_clear_state(switchPower, LV_STATE_CHECKED);
    }
    
    // Update brightness
    lv_slider_set_value(sliderBrightness, state.brightness, LV_ANIM_OFF);
    lv_label_set_text_fmt(labelBrightness, "%d", state.brightness);
    
    // Update color wheel
    lv_color_t color = lv_color_make(state.r, state.g, state.b);
    lv_colorwheel_set_rgb(colorWheel, color);
}

// Display driver callbacks
void GUI::displayFlush(lv_disp_drv_t* disp, const lv_area_t* area, lv_color_t* color_p) {
    if (!instance) return;
    
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);
    
    instance->tft.startWrite();
    instance->tft.setAddrWindow(area->x1, area->y1, w, h);
    instance->tft.pushColors((uint16_t*)&color_p->full, w * h, true);
    instance->tft.endWrite();
    
    lv_disp_flush_ready(disp);
}

void GUI::touchpadRead(lv_indev_drv_t* indev_driver, lv_indev_data_t* data) {
    // CST816S Touch Controller (I2C address 0x15)
    const uint8_t CST816S_ADDR = 0x15;
    
    Wire.beginTransmission(CST816S_ADDR);
    Wire.write(0x02); // Touch data register
    if (Wire.endTransmission() == 0) {
        Wire.requestFrom(CST816S_ADDR, (uint8_t)6);
        
        if (Wire.available() >= 6) {
            uint8_t touchPoints = Wire.read() & 0x0F;
            uint8_t eventFlag = Wire.read() >> 6;
            uint16_t touchX = ((Wire.read() & 0x0F) << 8) | Wire.read();
            uint16_t touchY = ((Wire.read() & 0x0F) << 8) | Wire.read();
            
            if (touchPoints > 0 && eventFlag != 0x01) { // 0x01 = lift up
                data->state = LV_INDEV_STATE_PR;
                
                // Scale from 12-bit (0-4095) to display resolution (0-239)
                // CST816S reports coordinates that need to be swapped and mirrored
                int16_t scaledX = (touchX * 240) / 4096;
                int16_t scaledY = (touchY * 240) / 4096;
                
                // Use factory demo mapping: direct coordinates (no transformation)
                data->point.x = scaledX;
                data->point.y = scaledY;
                
                // Debug output with all values
                static unsigned long lastPrint = 0;
                if (millis() - lastPrint > 200) {
                    Serial.printf("RAW: x=%4d y=%4d | SCALED: x=%3d y=%3d | MAPPED: x=%3d y=%3d\n", 
                                  touchX, touchY, scaledX, scaledY, data->point.x, data->point.y);
                    lastPrint = millis();
                }
            } else {
                data->state = LV_INDEV_STATE_REL;
            }
            return;
        }
    }
    
    // No touch detected
    data->state = LV_INDEV_STATE_REL;
}
