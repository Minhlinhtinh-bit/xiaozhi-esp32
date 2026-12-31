#include "home_ui.h"
#include <cstdio>

LV_FONT_DECLARE(BUILTIN_TEXT_FONT);
#if LV_FONT_MONTSERRAT_48
#define CLOCK_FONT &lv_font_montserrat_48
#else
#define CLOCK_FONT &BUILTIN_TEXT_FONT
#endif

static HomeUiCallbacks s_cb;
static lv_obj_t *s_time, *s_date, *s_temp, *s_desc, *s_wifi, *s_name, *s_panel;

static lv_obj_t* label(lv_obj_t* p, const char* text, uint32_t color, const lv_font_t* font = &BUILTIN_TEXT_FONT) {
    lv_obj_t* l = lv_label_create(p);
    lv_label_set_text(l, text);
    lv_obj_set_style_text_color(l, lv_color_hex(color), 0);
    lv_obj_set_style_text_font(l, font, 0);
    return l;
}

static lv_obj_t* box(lv_obj_t* p, int x, int y, int w, int h, uint32_t bg, uint32_t bg2) {
    lv_obj_t* o = lv_obj_create(p);
    lv_obj_remove_style_all(o);
    lv_obj_set_pos(o, x, y);
    lv_obj_set_size(o, w, h);
    lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(o, lv_color_hex(bg), 0);
    lv_obj_set_style_bg_grad_color(o, lv_color_hex(bg2), 0);
    lv_obj_set_style_bg_grad_dir(o, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_radius(o, 18, 0);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE);
    return o;
}

static lv_obj_t* button(lv_obj_t* p, int x, int y, int w, int h, uint32_t bg, const char* text, lv_event_cb_t cb, void* data = nullptr) {
    lv_obj_t* b = box(p, x, y, w, h, bg, bg);
    lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_opa(b, LV_OPA_70, LV_STATE_PRESSED);
    lv_obj_center(label(b, text, 0xFFFFFF));
    lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, data);
    return b;
}

static lv_obj_t* slider(lv_obj_t* p, int y, const char* name, int value, int min, lv_event_cb_t cb) {
    lv_obj_set_pos(label(p, name, 0x94A3B8), 24, y);
    lv_obj_t* s = lv_slider_create(p);
    lv_obj_set_pos(s, 32, y + 46);
    lv_obj_set_size(s, 256, 12);
    lv_slider_set_range(s, min, 100);
    lv_slider_set_value(s, value, LV_ANIM_OFF);
    lv_obj_add_event_cb(s, cb, LV_EVENT_RELEASED, nullptr);
    return s;
}

void home_ui_create(lv_obj_t* parent, const HomeUiCallbacks& cb, int volume, int brightness) {
    s_cb = cb;
    lv_obj_t* root = box(parent, 0, 0, 320, 480, 0x0B1224, 0x02040A);
    lv_obj_set_style_radius(root, 0, 0);

    s_name = label(root, "Xiaozhi", 0xFFFFFF);
    lv_obj_set_pos(s_name, 16, 12);
    s_wifi = label(root, "Chưa có Wi-Fi", 0x64748B);
    lv_obj_set_pos(s_wifi, 16, 38);
    lv_obj_set_width(s_wifi, 220);
    lv_label_set_long_mode(s_wifi, LV_LABEL_LONG_DOT);
    lv_obj_set_height(s_wifi, 26);
    button(root, 260, 14, 44, 44, 0x1E293B, LV_SYMBOL_SETTINGS,
           [](lv_event_t*) { lv_obj_remove_flag(s_panel, LV_OBJ_FLAG_HIDDEN); });

    s_time = label(root, "--:--", 0xFFFFFF, CLOCK_FONT);
    lv_obj_align(s_time, LV_ALIGN_TOP_MID, 0, 74);
    s_date = label(root, "--/--/----", 0x94A3B8);
    lv_obj_align(s_date, LV_ALIGN_TOP_MID, 0, 132);

    lv_obj_t* card = box(root, 16, 166, 288, 72, 0x1D4ED8, 0x0E7490);
    s_temp = label(card, "--°C", 0xFFFFFF, CLOCK_FONT);
    lv_obj_align(s_temp, LV_ALIGN_LEFT_MID, 16, 0);
    s_desc = label(card, "Hà Nội", 0xE0F2FE);
    lv_obj_align(s_desc, LV_ALIGN_RIGHT_MID, -16, 0);
    lv_obj_set_style_text_align(s_desc, LV_TEXT_ALIGN_RIGHT, 0);

    static const struct { const char* id; const char* text; uint32_t color; } media[] = {
        {"radio", "VOV", 0xB45309}, {"youtube", "YouTube", 0xB91C1C},
        {"zingmp3", "Zing MP3", 0x7E22CE}, {"spotify", "Spotify", 0x15803D}};
    for (int i = 0; i < 4; i++) {
        button(root, 16 + (i % 2) * 148, 250 + (i / 2) * 60, 140, 50, media[i].color, media[i].text,
               [](lv_event_t* e) { if (s_cb.on_media) s_cb.on_media((const char*)lv_event_get_user_data(e)); },
               (void*)media[i].id);
    }

    lv_obj_t* mic = button(root, 118, 374, 84, 84, 0x0EA5E9, "",
                           [](lv_event_t*) { if (s_cb.on_mic) s_cb.on_mic(); });
    lv_obj_set_style_radius(mic, LV_RADIUS_CIRCLE, 0);
    auto part = [mic](int x, int y, int w, int h) {   // vẽ biểu tượng micro
        lv_obj_t* o = box(mic, x, y, w, h, 0xFFFFFF, 0xFFFFFF);
        lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0);
        lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE);
        return o;
    };
    lv_obj_t* cup = part(25, 25, 34, 34);
    lv_obj_set_style_bg_opa(cup, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(cup, 4, 0);
    lv_obj_set_style_border_color(cup, lv_color_white(), 0);
    lv_obj_set_style_border_side(cup, LV_BORDER_SIDE_BOTTOM, 0);
    part(33, 17, 18, 34);
    part(40, 58, 4, 10);
    part(31, 66, 22, 4);
    lv_obj_set_style_outline_width(mic, 6, 0);
    lv_obj_set_style_outline_color(mic, lv_color_hex(0x0EA5E9), 0);
    lv_obj_set_style_outline_opa(mic, LV_OPA_30, 0);

    s_panel = box(root, 0, 0, 320, 480, 0x0F172A, 0x0F172A);
    lv_obj_set_style_radius(s_panel, 0, 0);
    lv_obj_add_flag(s_panel, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_pos(label(s_panel, "Cài đặt", 0xFFFFFF), 24, 24);
    slider(s_panel, 80, "Âm lượng", volume, 0,
           [](lv_event_t* e) { if (s_cb.on_volume) s_cb.on_volume(lv_slider_get_value((lv_obj_t*)lv_event_get_target(e))); });
    slider(s_panel, 170, "Độ sáng", brightness, 10,
           [](lv_event_t* e) { if (s_cb.on_brightness) s_cb.on_brightness(lv_slider_get_value((lv_obj_t*)lv_event_get_target(e))); });
    button(s_panel, 24, 290, 272, 52, 0x1D4ED8, "Cấu hình Wi-Fi",
           [](lv_event_t*) { lv_obj_add_flag(s_panel, LV_OBJ_FLAG_HIDDEN); if (s_cb.on_wifi) s_cb.on_wifi(); });
    button(s_panel, 24, 360, 272, 52, 0x334155, "Đóng",
           [](lv_event_t*) { lv_obj_add_flag(s_panel, LV_OBJ_FLAG_HIDDEN); });
    lv_obj_add_flag(s_panel, LV_OBJ_FLAG_HIDDEN);
}

void home_ui_update_clock(const char* time, const char* date) {
    if (!s_time) return;
    lv_label_set_text(s_time, time);
    lv_label_set_text(s_date, date);
}

void home_ui_update_weather(const WeatherData& w) {
    if (!s_temp) return;
    char buf[96];
    snprintf(buf, sizeof(buf), "%d°C", (int)(w.temp_c + (w.temp_c < 0 ? -0.5f : 0.5f)));
    lv_label_set_text(s_temp, buf);
    snprintf(buf, sizeof(buf), "%s\nẨm %d%%", w.summary.c_str(), w.humidity);
    lv_label_set_text(s_desc, buf);
}

void home_ui_set_wifi_ssid(const char* ssid) { if (s_wifi) lv_label_set_text(s_wifi, ssid); }
void home_ui_set_device_name(const char* name) { if (s_name) lv_label_set_text(s_name, name); }
