#pragma once

#include <lvgl.h>
#include <functional>

struct WeatherData {
    float temp_c = 0.0f;
    int humidity = 0;
    const char* summary = "Đang cập nhật";
};

struct HomeUiCallbacks {
    std::function<void()> on_mic_clicked;
    std::function<void(const char* action)> on_media_action; // "radio", "youtube", "zingmp3", "spotify"
    std::function<void(int volume)> on_volume_changed;
    std::function<void(int brightness)> on_brightness_changed;
    std::function<void()> on_wifi_reconfig;
    std::function<void(const char* device_name)> on_device_name_saved;
    std::function<void()> on_switch_to_ai_face;
};

void home_ui_create(lv_obj_t* parent, const HomeUiCallbacks& callbacks);
void home_ui_update_clock(const char* time_str, const char* date_str);
void home_ui_update_weather(const WeatherData& data);
void home_ui_set_device_name(const char* name);
void home_ui_set_wifi_ssid(const char* ssid);
