// headers
#include "common.h"
#include "hw_test.hpp"

void menu_joystick_test(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("Joystick test");

  uint16_t prev_pos1_x, prev_pos1_y;
  uint16_t prev_pos2_x, prev_pos2_y;

  Graphic.drawRect(160-72, 160-72, 128+15, 128+15, LCD_WHITE);
  Graphic.drawRect(320-72, 160-72, 128+15, 128+15, LCD_WHITE);

  Gamepad.set_enable(true, true);

  while(1) {
    sleep_ms(10);

    int8_t joy1_x = Gamepad.get_joystick_data(JOY1_X);
    int8_t joy1_y = Gamepad.get_joystick_data(JOY1_Y);

    uint16_t pos1_x = 160 + (joy1_x >> 1);
    uint16_t pos1_y = 160 + (joy1_y >> 1);

    if(pos1_x != prev_pos1_x || pos1_y != prev_pos1_y) {
      Graphic.fillRect(prev_pos1_x-7,prev_pos1_y-7,14,14,LCD_BLACK);
      Graphic.drawCircle(159,159,71,LCD_WHITE);
      Graphic.drawLine(88,160,88+128+15,160,LCD_WHITE);
      Graphic.drawLine(160,88,160,88+128+15,LCD_WHITE);
      Graphic.fillRect(pos1_x-7,pos1_y-7,14,14,LCD_WHITE);
      prev_pos1_x = pos1_x;
      prev_pos1_y = pos1_y;

      Graphic.setCursor(0,16);
      Graphic.printf("L stick : % 4d, % 4d\n", joy1_x, joy1_y);
      Graphic.printf("L raw   :% 5d,% 5d\n", Gamepad.get_joystick_raw(JOY1_X), Gamepad.get_joystick_raw(JOY1_Y));
    }

    int8_t joy2_x = Gamepad.get_joystick_data(JOY2_X);
    int8_t joy2_y = Gamepad.get_joystick_data(JOY2_Y);

    uint16_t pos2_x = 320 + (joy2_x >> 1);
    uint16_t pos2_y = 160 + (joy2_y >> 1);

    if(pos2_x != prev_pos2_x || pos2_y != prev_pos2_y) {
      Graphic.fillRect(prev_pos2_x-7,prev_pos2_y-7,14,14,LCD_BLACK);
      Graphic.drawCircle(319,159,71,LCD_WHITE);
      Graphic.drawLine(248,160,248+128+15,160,LCD_WHITE);
      Graphic.drawLine(320,88,320,88+128+15,LCD_WHITE);
      Graphic.fillRect(pos2_x-7,pos2_y-7,14,14,LCD_WHITE);
      prev_pos2_x = pos2_x;
      prev_pos2_y = pos2_y;

      Graphic.setCursor(0,16*3);
      Graphic.printf("R stick : % 4d, % 4d\n", joy2_x, joy2_y);
      Graphic.printf("R raw   :% 5d,% 5d\n", Gamepad.get_joystick_raw(JOY2_X), Gamepad.get_joystick_raw(JOY2_Y));
    }

    if(Gamepad.is_btn_pressed(BTN_SELECT) && Gamepad.is_btn_pressed(BTN_START)) {
      Gamepad.set_enable(true, false);
      return;
    }
  }
}