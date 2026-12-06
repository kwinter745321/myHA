// listitems.h
//
// Created: 03 December 2026
//
// Author: KW Services
// License: MIT
//
// ESPHome 2026.11.2
//
// Custom LVGL List Items for ESPHome.
#pragma once
#include <lvgl.h>
#include <vector>
#include <string>

struct ActivityEntry {
  std::string desc;
  std::string category;
  std::string status;
  std::string date;
  std::string time1;
  std::string time2;
  time_t mytimestamp;
  bool ack = false;
  bool done = false;
  bool warn = false;
};

static std::vector<ActivityEntry> item2;

lv_obj_t * build_label(lv_obj_t * parent, auto content) {
      lv_obj_t * lbl = lv_label_create(parent);
      lv_obj_set_width(lbl, LV_SIZE_CONTENT);
      lv_obj_set_style_text_color(lbl, lv_color_hex(0x000000), LV_PART_MAIN);
      lv_label_set_text(lbl, content);
      return lbl;
}

lv_obj_t * build_checkbox(lv_obj_t * parent, bool state) {
     lv_obj_t * chk = lv_checkbox_create(parent);
     if (state) {
       lv_obj_add_state(chk, LV_STATE_CHECKED);
     } else {
       lv_obj_clear_state(chk, LV_STATE_CHECKED);
     }
     lv_obj_set_width(chk, LV_SIZE_CONTENT);
     return chk;
}

/////////////////////////////////////////////////////////////////////
// this external C++ file needs a way to reach globals in the YAML
// so
// link to the global variable in the YAML for an int
int *my_index_ptr = nullptr;

void setup_callback(int *index_var) {
  my_index_ptr = index_var;
}
/////////////////////////////////////////////////////////////////////

static void btn_cb(lv_event_t * e)  {
  int my_index = (int)(intptr_t)lv_event_get_user_data(e);
  ESP_LOGI("btn_cb", "Button pressed: %d", my_index);
  if (my_index_ptr != nullptr) {
    *my_index_ptr = my_index;
  }
}

lv_obj_t * build_scr_listitem(lv_obj_t * parent, auto desc, auto cat, 
        auto status, auto date, auto time1, auto time2, time_t dt, int index) {

      std::tm* time_info = std::localtime(&dt);
      char dow_buf[16];
      char day_buf[8];
      // Format %A (e.g., "Saturday") and %d (e.g., "04") into separate buffers
      std::strftime(dow_buf, sizeof(dow_buf), "%A", time_info);
      std::strftime(day_buf, sizeof(day_buf), "%d", time_info);

      //ESP_LOGI("build_scr_listitem", "dow: %s day: %s", dow_buf, day_buf );
      lv_obj_t * btn = lv_btn_create(parent);
      lv_obj_set_size(btn, 420, 65);
      lv_obj_set_style_bg_opa(btn, 69, LV_PART_MAIN);  // 27% opacity
      lv_obj_set_style_border_width(btn, 1, LV_PART_MAIN);
      lv_obj_set_style_pad_top(btn, 0, LV_PART_MAIN);
      lv_obj_set_style_pad_bottom(btn, 0, LV_PART_MAIN);
      lv_obj_set_style_pad_left(btn, 0, LV_PART_MAIN);
      lv_obj_set_style_pad_right(btn, 0, LV_PART_MAIN);
      lv_obj_set_style_pad_column(btn, 0, LV_PART_MAIN);
      lv_obj_set_flex_flow(btn, LV_FLEX_FLOW_ROW);

      lv_obj_t * date_container = lv_obj_create(btn);
      lv_obj_set_size(date_container, 100, 60);
      lv_obj_clear_flag(date_container, LV_OBJ_FLAG_CLICKABLE);
      lv_obj_set_style_bg_opa(date_container, LV_OPA_TRANSP, LV_PART_MAIN);
      lv_obj_set_style_border_width(date_container, 0, LV_PART_MAIN);
      lv_obj_set_style_pad_all(date_container, 0, LV_PART_MAIN);
      lv_obj_set_flex_flow(date_container, LV_FLEX_FLOW_COLUMN);
      lv_obj_set_flex_align(date_container, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

      lv_obj_t * day_of_week = lv_label_create(date_container);
      lv_label_set_long_mode(day_of_week, LV_LABEL_LONG_WRAP);
      lv_label_set_text(day_of_week, dow_buf);
      lv_obj_set_size(day_of_week, 80, 24);
      lv_obj_set_style_text_font(day_of_week, &lv_font_montserrat_16, LV_PART_MAIN);
      lv_obj_set_style_text_color(day_of_week, lv_color_hex(0x000000), LV_PART_MAIN);
      lv_obj_set_style_text_align(day_of_week, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

      lv_obj_t * day = lv_label_create(date_container);
      lv_label_set_long_mode(day, LV_LABEL_LONG_WRAP);
      lv_label_set_text(day, day_buf);
      lv_obj_set_size(day, 80, 24);
      lv_obj_set_style_text_font(day, &lv_font_montserrat_16, LV_PART_MAIN);
      lv_obj_set_style_text_color(day, lv_color_hex(0x000000), LV_PART_MAIN);
      lv_obj_set_style_text_align(day, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

      lv_obj_t * separator = lv_obj_create(btn);
      lv_obj_set_size(separator, 6, 60);
      lv_obj_set_style_bg_opa(separator, LV_OPA_TRANSP, LV_PART_MAIN);
      lv_obj_set_style_border_width(separator, 2, LV_PART_MAIN);
      lv_obj_set_style_border_color(separator, lv_color_hex(0x2196F3), LV_PART_MAIN);
      lv_obj_set_style_pad_all(separator, 0, LV_PART_MAIN);

      lv_obj_t * info_container = lv_obj_create(btn);
      lv_obj_set_size(info_container, 350, 60);
      lv_obj_clear_flag(info_container, LV_OBJ_FLAG_CLICKABLE);
      lv_obj_set_style_bg_opa(info_container, LV_OPA_TRANSP, LV_PART_MAIN);
      lv_obj_set_style_border_width(info_container, 0, LV_PART_MAIN);
      lv_obj_set_style_pad_all(info_container, 5, LV_PART_MAIN);
      lv_obj_set_style_pad_left(info_container, 10, LV_PART_MAIN);
      lv_obj_set_flex_flow(info_container, LV_FLEX_FLOW_ROW_WRAP);

      lv_obj_t * my_symbol = lv_label_create(info_container);
      lv_label_set_long_mode(my_symbol, LV_LABEL_LONG_WRAP);
      lv_label_set_text(my_symbol, LV_SYMBOL_BELL);
      lv_obj_set_size(my_symbol, 10, 24);
      lv_obj_set_style_text_font(my_symbol, &lv_font_montserrat_16, LV_PART_MAIN);
      lv_obj_set_style_text_color(my_symbol, lv_color_hex(0x000000), LV_PART_MAIN);
      lv_obj_set_style_text_align(my_symbol, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

      lv_obj_t * time_start = lv_label_create(info_container);
      lv_label_set_long_mode(time_start, LV_LABEL_LONG_WRAP);
      lv_label_set_text(time_start, time1);
      lv_obj_set_size(time_start, 60, 24);
      lv_obj_set_style_text_font(time_start, &lv_font_montserrat_16, LV_PART_MAIN);
      lv_obj_set_style_text_color(time_start, lv_color_hex(0x000000), LV_PART_MAIN);
      lv_obj_set_style_text_align(time_start, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

      lv_obj_t * time_end = lv_label_create(info_container);
      lv_label_set_long_mode(time_end, LV_LABEL_LONG_WRAP);
      lv_label_set_text(time_end, time2);
      lv_obj_set_size(time_end, 60, 24);
      lv_obj_set_style_text_font(time_end, &lv_font_montserrat_16, LV_PART_MAIN);
      lv_obj_set_style_text_color(time_end, lv_color_hex(0x000000), LV_PART_MAIN);
      lv_obj_set_style_text_align(time_end, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

      lv_obj_t * category = lv_label_create(info_container);
      lv_label_set_long_mode(category, LV_LABEL_LONG_WRAP);
      lv_label_set_text(category, cat);
      lv_obj_set_size(category, 170, 21);
      lv_obj_set_style_text_font(category, &lv_font_montserrat_16, LV_PART_MAIN);
      lv_obj_set_style_text_color(category, lv_color_hex(0x000000), LV_PART_MAIN);
      lv_obj_set_style_text_align(category, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

      lv_obj_t * description = lv_label_create(info_container);
      lv_label_set_long_mode(description, LV_LABEL_LONG_WRAP);
      lv_label_set_text(description, desc);
      lv_obj_set_size(description, 310, 24);
      lv_obj_set_style_text_font(description, &lv_font_montserrat_16, LV_PART_MAIN);
      lv_obj_set_style_text_color(description, lv_color_hex(0x210179), LV_PART_MAIN);
      lv_obj_set_style_text_align(description, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);

      // set button's color
      std::string st(status);
      st.erase(0, st.find_first_not_of(" \t\r\n"));
      st.erase(st.find_last_not_of(" \t\r\n") + 1);
      int code = 3;
      if (st == "Red") {
        code = 1;
      } else if (st == "Yellow") {
        code = 2;
      }
      lv_obj_add_event_cb(btn, btn_cb, LV_EVENT_CLICKED, (void*)(uintptr_t)index );

      switch( code) {
         case 1:
           lv_obj_set_style_bg_color(btn, lv_color_hex(0xFF9999), LV_PART_MAIN);
           break;
         case 2:
           lv_obj_set_style_bg_color(btn, lv_color_hex(0xFFFF00), LV_PART_MAIN);
           break;
         case 3:
           lv_obj_set_style_bg_color(btn, lv_color_hex(0x00FF00), LV_PART_MAIN);
           break;
      }
      return btn;
}

lv_obj_t * build_scr3_listitem(lv_obj_t * parent, auto desc, auto cat, 
        auto status, auto date, auto time1, int index) {

      lv_obj_t * btn = lv_button_create(parent);
      lv_obj_set_width(btn, 420 );
      lv_obj_set_height(btn, 40 );
      lv_obj_set_style_bg_opa(btn, LV_OPA_30, LV_PART_MAIN);
      lv_obj_set_style_border_width(btn, 1, LV_PART_MAIN);
      lv_obj_set_flex_flow(btn, LV_FLEX_FLOW_ROW_WRAP);
      lv_obj_t * chk1 = build_checkbox(btn, item2[index].ack);
      lv_obj_remove_flag(chk1, LV_OBJ_FLAG_CLICKABLE);
      lv_obj_t * lbl1 = build_label(btn, date );
      lv_obj_t * lbl2 = build_label(btn, time1 );
      lv_obj_t * lbl3 = build_label(btn, cat );
      lv_obj_t * lbl4 = build_label(btn, desc );

      // set button's color
      std::string st(status);
      st.erase(0, st.find_first_not_of(" \t\r\n"));
      st.erase(st.find_last_not_of(" \t\r\n") + 1);
      int code = 3;
      if (st == "Red") {
        code = 1;
      } else if (st == "Yellow") {
        code = 2;
      }
      lv_obj_add_event_cb(btn, btn_cb, LV_EVENT_CLICKED, (void*)(uintptr_t)index );

      switch( code) {
         case 1:
           lv_obj_set_style_bg_color(btn, lv_color_hex(0xFF9999), LV_PART_MAIN);
           break;
         case 2:
           lv_obj_set_style_bg_color(btn, lv_color_hex(0xFFFF00), LV_PART_MAIN);
           break;
         case 3:
           lv_obj_set_style_bg_color(btn, lv_color_hex(0x00FF00), LV_PART_MAIN);
           break;
      }
      return btn;
}

std::string get_color_str(auto status) {
      std::string st(status);
      st.erase(0, st.find_first_not_of(" \t\r\n"));
      st.erase(st.find_last_not_of(" \t\r\n") + 1);
      int code = 3;
      if (st == "Red") {
        code = 1;
      } else if (st == "Yellow") {
        code = 2;
      }

      std::string color = "#00FF00";

      switch( code) {
         case 1:
           color = "#FF9999";
           break;
         case 2:
           color = "#FFFF00";
           break;
         case 3:
           color = "#00FF00";
           break;
      }
        return color;
}
