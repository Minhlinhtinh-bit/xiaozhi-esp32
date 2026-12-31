#include "home_ui.h"
#include <cstring>
#include <cstdio>

namespace {
lv_obj_t* s_lbl_time = nullptr;
lv_obj_t* s_lbl_date = nullptr;
lv_obj_t* s_lbl_weather = nullptr;
lv_obj_t* s_lbl_wifi = nullptr;
lv_obj_t* s_ta_name = nullptr;
lv_obj_t* s_settings_modal = nullptr;
HomeUiCallbacks s_cb;
char s_device_name[64] = "Xiaozhi-ES3C35P";

void media_btn_cb(lv_event_t* e) {
    const char* action = static_cast<const char*>(lv_event_get_user_data(e));
    if (action && s_cb.on_media_action) {
        s_cb.on_media_action(action);
    }
}

void mic_btn_cb(lv_event_t* e) {
    if (s_cb.on_mic_clicked) s_cb.on_mic_clicked();
}

void face_btn_cb(lv_event_t* e) {
    if (s_cb.on_switch_to_ai_face) s_cb.on_switch_to_ai_face();
}

void vol_slider_cb(lv_event_t* e) {
    lv_obj_t* slider = lv_event_get_target(e);
    if (s_cb.on_volume_changed) {
        s_cb.on_volume_changed(lv_slider_get_value(slider));
    }
}

void bright_slider_cb(lv_event_t* e) {
    lv_obj_t* slider = lv_event_get_target(e);
    if (s_cb.on_brightness_changed) {
        s_cb.on_brightness_changed(lv_slider_get_value(slider));
    }
}

void wifi_btn_cb(lv_event_t* e) {
    if (s_cb.on_wifi_reconfig) s_cb.on_wifi_reconfig();
}

void save_name_cb(lv_event_t* e) {
    if (!s_ta_name) return;
    const char* txt = lv_textarea_get_text(s_ta_name);
    snprintf(s_device_name, sizeof(s_device_name), "%s", txt ? txt : "");
    if (s_cb.on_device_name_saved) {
        s_cb.on_device_name_saved(s_device_name);
    }
}

void close_settings_cb(lv_event_t* e) {
    if (s_settings_modal) lv_obj_add_flag(s_settings_modal, LV_OBJ_FLAG_HIDDEN);
}

void open_settings_cb(lv_event_t* e) {
    if (s_settings_modal) lv_obj_clear_flag(s_settings_modal, LV_OBJ_FLAG_HIDDEN);
}

lv_obj_t* make_tile_btn(lv_obj_t* parent, const char* title, lv_color_t bg, lv_event_cb_t cb, void* user_data) {
    lv_obj_t* btn = lv_btn_create(parent);
    lv_obj_set_size(btn, 86, 92);
    lv_obj_set_style_bg_color(btn, bg, 0);
    lv_obj_set_style_radius(btn, 14, 0);

    lv_obj_t* lbl = lv_label_create(btn);
    lv_label_set_text(lbl, title);
    lv_obj_center(lbl);

    if (cb) lv_obj_add_event_cb(btn, cb, LV_EVENT_CLICKED, user_data);
    return btn;
}
} // namespace

void home_ui_create(lv_obj_t* parent, const HomeUiCallbacks& callbacks) {
    s_cb = callbacks;
    lv_obj_set_style_bg_color(parent, lv_color_hex(0x10141D), 0);

    // Thanh top: tên thiết bị + nút chuyển về màn hình mắt AI
    lv_obj_t* top_bar = lv_obj_create(parent);
    lv_obj_set_size(top_bar, 464, 34);
    lv_obj_align(top_bar, LV_ALIGN_TOP_MID, 0, 6);
    lv_obj_set_style_bg_opa(top_bar, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(top_bar, 0, 0);

    s_lbl_wifi = lv_label_create(top_bar);
    lv_label_set_text(s_lbl_wifi, "Wi-Fi: --");
    lv_obj_align(s_lbl_wifi, LV_ALIGN_LEFT_MID, 0, 0);

    lv_obj_t* btn_face = lv_btn_create(top_bar);
    lv_obj_set_size(btn_face, 96, 28);
    lv_obj_align(btn_face, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_add_event_cb(btn_face, face_btn_cb, LV_EVENT_CLICKED, nullptr);
    lv_label_set_text(lv_label_create(btn_face), "Mặt AI");

    // Hàng giữa: Đồng hồ | Thời tiết/Nhiệt độ/Độ ẩm | Nút Mic
    lv_obj_t* card_clock = lv_obj_create(parent);
    lv_obj_set_size(card_clock, 152, 136);
    lv_obj_set_pos(card_clock, 8, 48);
    lv_obj_set_style_bg_color(card_clock, lv_color_hex(0x1B2230), 0);
    lv_obj_set_style_radius(card_clock, 14, 0);

    s_lbl_time = lv_label_create(card_clock);
    lv_label_set_text(s_lbl_time, "00:00");
    lv_obj_align(s_lbl_time, LV_ALIGN_TOP_MID, 0, 18);

    s_lbl_date = lv_label_create(card_clock);
    lv_label_set_text(s_lbl_date, "01/01/2026");
    lv_obj_align(s_lbl_date, LV_ALIGN_BOTTOM_MID, 0, -18);

    lv_obj_t* card_weather = lv_obj_create(parent);
    lv_obj_set_size(card_weather, 174, 136);
    lv_obj_set_pos(card_weather, 168, 48);
    lv_obj_set_style_bg_color(card_weather, lv_color_hex(0x1B2230), 0);
    lv_obj_set_style_radius(card_weather, 14, 0);

    s_lbl_weather = lv_label_create(card_weather);
    lv_label_set_text(s_lbl_weather, "Hà Nội\n--°C | --%\nĐang tải");
    lv_obj_center(s_lbl_weather);

    lv_obj_t* btn_mic = lv_btn_create(parent);
    lv_obj_set_size(btn_mic, 114, 136);
    lv_obj_set_pos(btn_mic, 350, 48);
    lv_obj_set_style_bg_color(btn_mic, lv_color_hex(0x2563EB), 0);
    lv_obj_set_style_radius(btn_mic, 14, 0);
    lv_obj_add_event_cb(btn_mic, mic_btn_cb, LV_EVENT_CLICKED, nullptr);
    lv_label_set_text(lv_label_create(btn_mic), "MIC AI");

    // Hàng dưới: 5 nút (Radio, YouTube, Zing MP3, Spotify, Cài đặt)
    lv_obj_t* row = lv_obj_create(parent);
    lv_obj_set_size(row, 464, 108);
    lv_obj_align(row, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_bg_opa(row, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(row, 0, 0);

    make_tile_btn(row, "Radio",    lv_color_hex(0x0F766E), media_btn_cb, (void*)"radio");
    make_tile_btn(row, "YouTube",  lv_color_hex(0xB91C1C), media_btn_cb, (void*)"youtube");
    make_tile_btn(row, "Zing MP3", lv_color_hex(0x6D28D9), media_btn_cb, (void*)"zingmp3");
    make_tile_btn(row, "Spotify",  lv_color_hex(0x15803D), media_btn_cb, (void*)"spotify");
    make_tile_btn(row, "Cài đặt",  lv_color_hex(0x374151), open_settings_cb, nullptr);

    // Modal Cài đặt: Âm lượng, Độ sáng, Wi-Fi, Đổi tên thiết bị
    s_settings_modal = lv_obj_create(parent);
    lv_obj_set_size(s_settings_modal, 448, 296);
    lv_obj_center(s_settings_modal);
    lv_obj_set_style_bg_color(s_settings_modal, lv_color_hex(0x1F2937), 0);
    lv_obj_add_flag(s_settings_modal, LV_OBJ_FLAG_HIDDEN);

    lv_obj_t* lbl_vol = lv_label_create(s_settings_modal);
    lv_label_set_text(lbl_vol, "Âm lượng");
    lv_obj_set_pos(lbl_vol, 12, 12);

    lv_obj_t* slider_vol = lv_slider_create(s_settings_modal);
    lv_obj_set_size(slider_vol, 260, 12);
    lv_obj_set_pos(slider_vol, 120, 16);
    lv_slider_set_range(slider_vol, 0, 100);
    lv_slider_set_value(slider_vol, 70, LV_ANIM_OFF);
    lv_obj_add_event_cb(slider_vol, vol_slider_cb, LV_EVENT_VALUE_CHANGED, nullptr);

    lv_obj_t* lbl_br = lv_label_create(s_settings_modal);
    lv_label_set_text(lbl_br, "Độ sáng");
    lv_obj_set_pos(lbl_br, 12, 56);

    lv_obj_t* slider_br = lv_slider_create(s_settings_modal);
    lv_obj_set_size(slider_br, 260, 12);
    lv_obj_set_pos(slider_br, 120, 60);
    lv_slider_set_range(slider_br, 5, 100);
    lv_slider_set_value(slider_br, 80, LV_ANIM_OFF);
    lv_obj_add_event_cb(slider_br, bright_slider_cb, LV_EVENT_VALUE_CHANGED, nullptr);

    lv_obj_t* btn_wifi = lv_btn_create(s_settings_modal);
    lv_obj_set_pos(btn_wifi, 12, 102);
    lv_obj_add_event_cb(btn_wifi, wifi_btn_cb, LV_EVENT_CLICKED, nullptr);
    lv_label_set_text(lv_label_create(btn_wifi), "Đổi Wi-Fi");

    s_ta_name = lv_textarea_create(s_settings_modal);
    lv_obj_set_size(s_ta_name, 260, 42);
    lv_obj_set_pos(s_ta_name, 12, 154);
    lv_textarea_set_one_line(s_ta_name, true);
    lv_textarea_set_text(s_ta_name, s_device_name);

    lv_obj_t* btn_save = lv_btn_create(s_settings_modal);
    lv_obj_set_pos(btn_save, 286, 154);
    lv_obj_add_event_cb(btn_save, save_name_cb, LV_EVENT_CLICKED, nullptr);
    lv_label_set_text(lv_label_create(btn_save), "Lưu tên");

    lv_obj_t* btn_close = lv_btn_create(s_settings_modal);
    lv_obj_set_pos(btn_close, 330, 232);
    lv_obj_add_event_cb(btn_close, close_settings_cb, LV_EVENT_CLICKED, nullptr);
    lv_label_set_text(lv_label_create(btn_close), "Đóng");
}

void home_ui_update_clock(const char* time_str, const char* date_str) {
    if (s_lbl_time && time_str) lv_label_set_text(s_lbl_time, time_str);
    if (s_lbl_date && date_str) lv_label_set_text(s_lbl_date, date_str);
}

void home_ui_update_weather(const WeatherData& data) {
    if (!s_lbl_weather) return;
    char buf[128];
    snprintf(buf, sizeof(buf), "Hà Nội\n%.1f°C | %d%%\n%s",
             data.temp_c, data.humidity, data.summary ? data.summary : "");
    lv_label_set_text(s_lbl_weather, buf);
}

void home_ui_set_device_name(const char* name) {
    if (!name) return;
    snprintf(s_device_name, sizeof(s_device_name), "%s", name);
    if (s_ta_name) lv_textarea_set_text(s_ta_name, s_device_name);
}

void home_ui_set_wifi_ssid(const char* ssid) {
    if (!s_lbl_wifi) return;
    char buf[64];
    snprintf(buf, sizeof(buf), "Wi-Fi: %s", (ssid && ssid[0]) ? ssid : "Chưa kết nối");
    lv_label_set_text(s_lbl_wifi, buf);
}
