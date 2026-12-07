// headers
#include "common.h"
#include "hw_test.hpp"

void menu_temp_test(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("Temperature test");

  while(1) {
    sleep_ms(100);

    Graphic.setCursor(0,16);
    Graphic.printf("TEMP_BUILTIN     : %.1f'C\n", Temperature.get_temp(TEMP_BUILTIN));
    Graphic.printf("TEMP_SOUTHBRIDGE : %.1f'C\n", Temperature.get_temp(TEMP_SOUTHBRIDGE));
    Graphic.printf("TEMP_NTC         : %.1f'C\n", Temperature.get_temp(TEMP_NTC));

    if(Gamepad.is_btn_pressed(BTN_SELECT) && Gamepad.is_btn_pressed(BTN_START)) {
      return;
    }
  }
}