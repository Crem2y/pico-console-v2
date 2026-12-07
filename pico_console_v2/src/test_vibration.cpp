// headers
#include "common.h"
#include "hw_test.hpp"

enum cursor_vibration {
  CURSOR_VIBRATION_LRA_L_FREQ = 0,
  CURSOR_VIBRATION_LRA_L_POWER,
  CURSOR_VIBRATION_LRA_R_FREQ,
  CURSOR_VIBRATION_LRA_R_POWER,
  CURSOR_VIBRATION_NUM
};

void menu_vibration_test(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("Vibration test");

  Graphic.setCursor(0,16);
  Graphic.print("UP/DOWN: Select, LEFT/RIGHT: Adjust");
  Graphic.setCursor(0,16*2);
  Graphic.print("SL/SR: Enable vibration");

  uint16_t freq_l = 200, freq_r = 200;
  uint8_t power_l = 20, power_r = 20;

  uint8_t cursor = CURSOR_VIBRATION_LRA_L_FREQ;
  uint8_t prev_cursor = CURSOR_VIBRATION_LRA_L_FREQ;

  while(1) {
    sleep_ms(100);

    Graphic.setCursor(0,16*3);
    Graphic.printf("LRA(L) : freq: ");
    if(cursor == CURSOR_VIBRATION_LRA_L_FREQ) {
      Graphic.setTextColor(GC_BLACK, GC_WHITE);
    } else {
      Graphic.setTextColor(GC_WHITE, GC_BLACK);
    }
    Graphic.printf("% 5d", freq_l);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);
    Graphic.printf(", power: ");
    if(cursor == CURSOR_VIBRATION_LRA_L_POWER) {
      Graphic.setTextColor(GC_BLACK, GC_WHITE);
    } else {
      Graphic.setTextColor(GC_WHITE, GC_BLACK);
    }
    Graphic.printf("% 4d\n", power_l);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);

    Graphic.printf("LRA(R) : freq: ");
    if(cursor == CURSOR_VIBRATION_LRA_R_FREQ) {
      Graphic.setTextColor(GC_BLACK, GC_WHITE);
    } else {
      Graphic.setTextColor(GC_WHITE, GC_BLACK);
    }
    Graphic.printf("% 5d", freq_r);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);
    Graphic.printf(", power: ");
    if(cursor == CURSOR_VIBRATION_LRA_R_POWER) {
      Graphic.setTextColor(GC_BLACK, GC_WHITE);
    } else {
      Graphic.setTextColor(GC_WHITE, GC_BLACK);
    }
    Graphic.printf("% 4d\n", power_r);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);

    if(Gamepad.is_btn_pressed(BTN_S1_UP) || Gamepad.is_btn_pressed(BTN_UP)) {
      if(cursor > 0) cursor--;
    }
    if(Gamepad.is_btn_pressed(BTN_S1_DOWN) || Gamepad.is_btn_pressed(BTN_DOWN)) {
      if(cursor < CURSOR_VIBRATION_NUM-1) cursor++;
    }

    if(Gamepad.is_btn_pressed(BTN_S1_LEFT) || Gamepad.is_btn_pressed(BTN_LEFT)) {
      switch(cursor) {
        case CURSOR_VIBRATION_LRA_L_FREQ:
          if(freq_l > 10) freq_l -= 10;
          break;
        case CURSOR_VIBRATION_LRA_L_POWER:
          if(power_l > 0) power_l -= 1;
          break;
        case CURSOR_VIBRATION_LRA_R_FREQ:
          if(freq_r > 10) freq_r -= 10;
          break;
        case CURSOR_VIBRATION_LRA_R_POWER:
          if(power_r > 0) power_r -= 1;
          break;
      }
    }
    if(Gamepad.is_btn_pressed(BTN_S1_RIGHT) || Gamepad.is_btn_pressed(BTN_RIGHT)) {
      switch(cursor) {
        case CURSOR_VIBRATION_LRA_L_FREQ:
          if(freq_l < 4000) freq_l += 10;
          break;
        case CURSOR_VIBRATION_LRA_L_POWER:
          if(power_l < 100) power_l += 1;
          break;
        case CURSOR_VIBRATION_LRA_R_FREQ:
          if(freq_r < 4000) freq_r += 10;
          break;
        case CURSOR_VIBRATION_LRA_R_POWER:
          if(power_r < 100) power_r += 1;
          break;
      }
    }

    if(Gamepad.is_btn_pressed(BTN_SL)) {
      Vibration.set_vibration(VIB_L, freq_l, power_l);
    } else {
      Vibration.set_vibration(VIB_L, 0, 0);
    }

    if(Gamepad.is_btn_pressed(BTN_SR)) {
      Vibration.set_vibration(VIB_R, freq_r, power_r);
    } else {
      Vibration.set_vibration(VIB_R, 0, 0);
    }

    if(Gamepad.is_btn_pressed(BTN_SELECT) && Gamepad.is_btn_pressed(BTN_START)) {
      Vibration.set_vibration(VIB_L, 0, 0);
      Vibration.set_vibration(VIB_R, 0, 0);
      return;
    }
  }
}