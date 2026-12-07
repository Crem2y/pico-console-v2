// headers
#include "common.h"
#include "hw_test.hpp"

void menu_touch_test(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("Touch test");

  time_ms_t touch_timer;

  Graphic.setCursor(0,16);
  Graphic.print("x:    0, y:    0");

  touch_point_t point;
  touch_point_t prev_point = {.x = -1, .y = -1};

  while(1) {
    sleep_ms(10);

    if(Touchscreen.is_touched()) {
      point = Touchscreen.get_touch_point();
      if(point.y >= 32 && point.y < (320-8)) {
        Graphic.setCursor(0,16);
        Graphic.printf("x: % 4d, y: % 4d", point.x, point.y);
        if(prev_point.x != -1 && prev_point.y != -1) {
          Graphic.drawLine(prev_point.x, prev_point.y, point.x, point.y, LCD_WHITE);
        } else {
          //Lcd.fillCircle(point.x, point.y, 1, LCD_WHITE);
          Graphic.drawPixel(point.x, point.y, LCD_WHITE);
        }
        prev_point = point;
      }
    } else {
      prev_point = {.x = -1, .y = -1};
    }

    if(Gamepad.is_btn_pressed(BTN_START)) {
      Graphic.fillRect(0,32,480,(320-40),LCD_BLACK);
    }

    if(Gamepad.is_btn_pressed(BTN_SELECT) && Gamepad.is_btn_pressed(BTN_START)) {
      return;
    }
  }
}