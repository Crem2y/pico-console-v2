// headers
#include "common.h"
#include "hw_test.hpp"

void menu_vibration_test(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("Vibration test");

  uint16_t freq_l = 200, freq_r = 200;
  uint8_t power_l = 20, power_r = 20;

  while(1) {
    sleep_ms(100);

    Graphic.setCursor(0,16);
    Graphic.printf("LRA(L) : freq: % 5d, power: % 4d\n", freq_l, power_l);
    Graphic.printf("LRA(R) : freq: % 5d, power: % 4d\n", freq_r, power_r);

    if(Gamepad.is_btn_pressed(BTN_S1_UP)) {
      if(freq_l < 4000) freq_l += 10;
    }
    if(Gamepad.is_btn_pressed(BTN_S1_DOWN)) {
      if(freq_l > 10) freq_l -= 10;
    }
    if(Gamepad.is_btn_pressed(BTN_S1_LEFT)) {
      if(power_l > 0) power_l -= 1;
    }
    if(Gamepad.is_btn_pressed(BTN_S1_RIGHT)) {
      if(power_l < 100) power_l += 1;
    }

    if(Gamepad.is_btn_pressed(BTN_S2_UP)) {
      if(freq_r < 4000) freq_r += 10;
    }
    if(Gamepad.is_btn_pressed(BTN_S2_DOWN)) {
      if(freq_r > 10) freq_r -= 10;
    }
    if(Gamepad.is_btn_pressed(BTN_S2_LEFT)) {
      if(power_r > 0) power_r -= 1;
    }
    if(Gamepad.is_btn_pressed(BTN_S2_RIGHT)) {
      if(power_r < 100) power_r += 1;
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