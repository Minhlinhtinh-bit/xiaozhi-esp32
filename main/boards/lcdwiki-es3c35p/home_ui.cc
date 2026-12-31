#include "home_ui.h"
#include <cstdio>
#include <cstring>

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

void mic_btn_cb(lv_event_t*) {
    if (s_cb.on_mic_clicked) s_cb.on_mic_clicked();
}

void face_btn_cb(lv_event_t*) {
    if (s_cb.on_switch_to_ai_face) s_cb.on_switch_to_ai_face();
}

void vol_slider_cb(lv_event_t* e) {
    lv_obj_t* slider = lv_event_get_target_obj(e);
    if (slider && s_cb.on_volume_changed) {
        s_cb.on_volume_changed(lv_slider_get_value(slider));
    }
}

void bright_slider_cb(lv_event_t* e) {
    lv_obj_t* slider = lv_event_get_target_obj(e);
    if (slider && s_cb.on_brightness_changed) {
        s_cb.on_brightness_changed(lv_slider_get_value(slider));
    }
}

void wifi_btn_cb(lv_event_t*) {
    if (s_cb.on_wifi_reconfig) s_cb.on_wifi_reconfig();
}

void save_name_cb(lv_event_t*) {
    if (!s_ta_name) return;
    const char* txt = lv_textarea_get_text(s_ta_name);
    snprintf(s_device_name, sizeof(s_device_name), "%s", txt ? txt : "");
    if (s_cb.on_device_name_saved) {
        s_cb.on_device_name_saved(s_device_name);
    }
}

void close_settings_cb(lv_event_t*) {
    if (s_settings_modal) lv_obj_add_flag(s_settings_modal, LV_OBJ_FLAG_HIDDEN);
}

void open_settings_cb(lv_event_t*) {
    if (s_settings_modal) lv_obj_clear_flag(s_settings_modal, LV_OBJ_FLAG_HIDDEN);
}

lv_obj_t* make_tile_btn(lv_obj_t* parent, const char* title, lv_color_t bg, lv_event_cb_t cb,
                        void* user_data, int w, int h) {
    lv_obj_t* btn = lv_button_create(parent);
    lv_obj_set_size(btn, w, h);
    lv_obj_set_style_bg_color(btn, bg, 0);
    lv_obj_set_style_radius(btn, 14, 0);

    lv_obj_t* lbl = lv_label_create(btn);
    lv_label_set_text(lbl, title);
    lv_obj_center(lbl);

    if (cb) lv_obj_add_event_cb(btn, cb, LV_EVENT_CLICKED, user_data);
    return btn;
}
}  // namespace

void home_ui_create(lv_obj_t* parent, const HomeUiCallbacks& callbacks) {
    s_cb = callbacks;
    lv_obj_set_style_bg_color(parent, lv_color_hex(0x10141D), 0);
    lv_obj_remove_flag(parent, LV_OBJ_FLAG_SCROLLABLE);

    int scr_w = lv_obj_get_width(parent);
    if (scr_w <= 0) scr_w = 320;

    // Thanh top: Wi-Fi + nút chuyển về màn hình mắt AI
    lv_obj_t* top_bar = lv_obj_create(parent);
    lv_obj_set_size(top_bar, scr_w - 16, 36);
    lv_obj_align(top_bar, LV_ALIGN_TOP_MID, 0, 6);
    lv_obj_set_style_bg_opa(top_bar, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(top_bar, 0, 0);
    lv_obj_set_style_pad_all(top_bar, 0, 0);
    lv_obj_remove_flag(top_bar, LV_OBJ_FLAG_SCROLLABLE);

    s_lbl_wifi = lv_label_create(top_bar);
    lv_label_set_text(s_lbl_wifi, "Wi-Fi: --");
    lv_obj_set_style_text_color(s_lbl_wifi, lv_color_hex(0xCBD5E1), 0);
    lv_obj_align(s_lbl_wifi, LV_ALIGN_LEFT_MID, 4, 0);

    lv_obj_t* btn_face = lv_button_create(top_bar);
    lv_obj_set_size(btn_face, 88, 30);
    lv_obj_align(btn_face, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_add_event_cb(btn_face, face_btn_cb, LV_EVENT_CLICKED, nullptr);
    lv_obj_t* lbl_face = lv_label_create(btn_face);
    lv_label_set_text(lbl_face, "AI Eye");
    lv_obj_center(lbl_face);

    // Thẻ Đồng hồ & Thời tiết Hà Nội
    lv_obj_t* card_info = lv_obj_create(parent);
    lv_obj_set_size(card_info, scr_w - 16, 128);
    lv_obj_align(card_info, LV_ALIGN_TOP_MID, 0, 48);
    lv_obj_set_style_bg_color(card_info, lv_color_hex(0x1B2230), 0);
    lv_obj_set_style_border_width(card_info, 0, 0);
    lv_obj_set_style_radius(card_info, 14, 0);
    lv_obj_remove_flag(card_info, LV_OBJ_FLAG_SCROLLABLE);

    s_lbl_time = lv_label_create(card_info);
    lv_label_set_text(s_lbl_time, "00:00");
    lv_obj_set_style_text_color(s_lbl_time, lv_color_hex(0xFFFFFF), 0);
    lv_obj_align(s_lbl_time, LV_ALIGN_TOP_LEFT, 6, 8);

    s_lbl_date = lv_label_create(card_info);
    lv_label_set_text(s_lbl_date, "01/01/2026");
    lv_obj_set_style_text_color(s_lbl_date, lv_color_hex(0x94A3B8), 0);
    lv_obj_align(s_lbl_date, LV_ALIGN_BOTTOM_LEFT, 6, -8);

    s_lbl_weather = lv_label_create(card_info);
    lv_label_set_text(s_lbl_weather, "Ha Noi\n--.- C | --%\nLoading...");
    lv_obj_set_style_text_color(s_lbl_weather, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_style_text_align(s_lbl_weather, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_align(s_lbl_weather, LV_ALIGN_RIGHT_MID, -6, 0);

    // Nút MIC AI lớn ở giữa
    lv_obj_t* btn_mic = lv_button_create(parent);
    lv_obj_set_size(btn_mic, scr_w - 16, 74);
    lv_obj_align(btn_mic, LV_ALIGN_TOP_MID, 0, 186);
    lv_obj_set_style_bg_color(btn_mic, lv_color_hex(0x2563EB), 0);
    lv_obj_set_style_radius(btn_mic, 16, 0);
    lv_obj_add_event_cb(btn_mic, mic_btn_cb, LV_EVENT_CLICKED, nullptr);
    lv_obj_t* lbl_mic = lv_label_create(btn_mic);
    lv_label_set_text(lbl_mic, "MIC AI - TAP TO TALK");
    lv_obj_center(lbl_mic);

    // Lưới 5 nút Media & Cài đặt phía dưới
    int btn_w = (scr_w - 32) / 3;
    lv_obj_t* grid = lv_obj_create(parent);
    lv_obj_set_size(grid, scr_w - 16, 200);
    lv_obj_align(grid, LV_ALIGN_BOTTOM_MID, 0, -8);
    lv_obj_set_flex_flow(grid, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_flex_align(grid, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_SPACE_EVENLY);
    lv_obj_set_style_bg_opa(grid, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(grid, 0, 0);
    lv_obj_set_style_pad_all(grid, 0, 0);
    lv_obj_remove_flag(grid, LV_OBJ_FLAG_SCROLLABLE);

    make_tile_btn(grid, "Radio", lv_color_hex(0x0F766E), media_btn_cb, (void*)"radio", btn_w, 84);
    make_tile_btn(grid, "YouTube", lv_color_hex(0xB91C1C), media_btn_cb, (void*)"youtube", btn_w, 84);
    make_tile_btn(grid, "Zing MP3", lv_color_hex(0x6D28D9), media_btn_cb, (void*)"zingmp3", btn_w, 84);
    make_tile_btn(grid, "Spotify", lv_color_hex(0x15803D), media_btn_cb, (void*)"spotify",
                  (scr_w - 24) / 2, 84);
    make_tile_btn(grid, "Settings", lv_color_hex(0x374151), open_settings_cb, nullptr,
                  (scr_w - 24) / 2, 84);

    // Modal Cài đặt: Âm lượng, Độ sáng, Wi-Fi, Đổi tên thiết bị
    s_settings_modal = lv_obj_create(parent);
    lv_obj_set_size(s_settings_modal, scr_w - 20, 340);
    lv_obj_center(s_settings_modal);
    lv_obj_set_style_bg_color(s_settings_modal, lv_color_hex(0x1F2937), 0);
    lv_obj_set_style_border_color(s_settings_modal, lv_color_hex(0x4B5563), 0);
    lv_obj_add_flag(s_settings_modal, LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(s_settings_modal, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t* lbl_vol = lv_label_create(s_settings_modal);
    lv_label_set_text(lbl_vol, "Volume");
    lv_obj_set_style_text_color(lbl_vol, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_pos(lbl_vol, 8, 8);

    lv_obj_t* slider_vol = lv_slider_create(s_settings_modal);
    lv_obj_set_size(slider_vol, scr_w - 56, 14);
    lv_obj_set_pos(slider_vol, 8, 34);
    lv_slider_set_range(slider_vol, 0, 100);
    lv_slider_set_value(slider_vol, 70, LV_ANIM_OFF);
    lv_obj_add_event_cb(slider_vol, vol_slider_cb, LV_EVENT_VALUE_CHANGED, nullptr);

    lv_obj_t* lbl_br = lv_label_create(s_settings_modal);
    lv_label_set_text(lbl_br, "Brightness");
    lv_obj_set_style_text_color(lbl_br, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_pos(lbl_br, 8, 66);

    lv_obj_t* slider_br = lv_slider_create(s_settings_modal);
    lv_obj_set_size(slider_br, scr_w - 56, 14);
    lv_obj_set_pos(slider_br, 8, 92);
    lv_slider_set_range(slider_br, 5, 100);
    lv_slider_set_value(slider_br, 80, LV_ANIM_OFF);
    lv_obj_add_event_cb(slider_br, bright_slider_cb, LV_EVENT_VALUE_CHANGED, nullptr);

    lv_obj_t* btn_wifi = lv_button_create(s_settings_modal);
    lv_obj_set_size(btn_wifi, scr_w - 56, 38);
    lv_obj_set_pos(btn_wifi, 8, 126);
    lv_obj_add_event_cb(btn_wifi, wifi_btn_cb, LV_EVENT_CLICKED, nullptr);
    lv_obj_t* lbl_wifi_btn = lv_label_create(btn_wifi);
    lv_label_set_text(lbl_wifi_btn, "Reconfigure Wi-Fi");
    lv_obj_center(lbl_wifi_btn);

    s_ta_name = lv_textarea_create(s_settings_modal);
    lv_obj_set_size(s_ta_name, scr_w - 136, 40);
    lv_obj_set_pos(s_ta_name, 8, 178);
    lv_textarea_set_one_line(s_ta_name, true);
    lv_textarea_set_text(s_ta_name, s_device_name);

    lv_obj_t* btn_save = lv_button_create(s_settings_modal);
    lv_obj_set_size(btn_save, 72, 40);
    lv_obj_set_pos(btn_save, scr_w - 120, 178);
    lv_obj_add_event_cb(btn_save, save_name_cb, LV_EVENT_CLICKED, nullptr);
    lv_obj_t* lbl_save = lv_label_create(btn_save);
    lv_label_set_text(lbl_save, "Save");
    lv_obj_center(lbl_save);

    lv_obj_t* btn_close = lv_button_create(s_settings_modal);
    lv_obj_set_size(btn_close, scr_w - 56, 40);
    lv_obj_set_pos(btn_close, 8, 256);
    lv_obj_set_style_bg_color(btn_close, lv_color_hex(0xDC2626), 0);
    lv_obj_add_event_cb(btn_close, close_settings_cb, LV_EVENT_CLICKED, nullptr);
    lv_obj_t* lbl_close = lv_label_create(btn_close);
    lv_label_set_text(lbl_close, "Close");
    lv_obj_center(lbl_close);
}

void home_ui_update_clock(const char* time_str, const char* date_str) {
    if (s_lbl_time && time_str) lv_label_set_text(s_lbl_time, time_str);
    if (s_lbl_date && date_str) lv_label_set_text(s_lbl_date, date_str);
}

void home_ui_update_weather(const WeatherData& data) {
    if (!s_lbl_weather) return;
    char buf[160];
    snprintf(buf, sizeof(buf), "Ha Noi\n%.1f C | %d%%\n%s", static_cast<double>(data.temp_c),
             data.humidity, data.summary ? data.summary : "");
    lv_label_set_text(s_lbl_weather, buf);
}

void home_ui_set_device_name(const char* name) {
    if (!name) return;
    snprintf(s_device_name, sizeof(s_device_name), "%s", name);
    if (s_ta_name) lv_textarea_set_text(s_ta_name, s_device_name);
}

void home_ui_set_wifi_ssid(const char* ssid) {
    if (!s_lbl_wifi) return;
    char buf[128];
    snprintf(buf, sizeof(buf), "Wi-Fi: %s", (ssid && ssid[0]) ? ssid : "Disconnected");
    lv_label_set_text(s_lbl_wifi, buf);
}
