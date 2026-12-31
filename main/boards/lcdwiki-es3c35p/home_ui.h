#pragma once
#include <lvgl.h>
#include <string>

struct WeatherData {
    float temp_c = 0;
    int humidity = 0;
    std::string summary;
};

struct HomeUiCallbacks {
    void (*on_mic)() = nullptr;
    void (*on_media)(const char* id) = nullptr;
    void (*on_volume)(int) = nullptr;
    void (*on_brightness)(int) = nullptr;
    void (*on_wifi)() = nullptr;
};

// Mọi hàm dưới đây phải gọi khi đang giữ khóa LVGL
void home_ui_create(lv_obj_t* parent, const HomeUiCallbacks& cb, int volume, int brightness);
void home_ui_update_clock(const char* time, const char* date);
void home_ui_update_weather(const WeatherData& w);
void home_ui_set_wifi_ssid(const char* ssid);
void home_ui_set_device_name(const char* name);
