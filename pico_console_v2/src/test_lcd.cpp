// headers
#include "common.h"
#include "hw_test.hpp"

void menu_lcd_test(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("LCD test");

  int count = 0;
  uint16_t color = 0x0000;

  while(1) {
    sleep_ms(500);

    time_us_t start_time = get_system_time_us();

    switch(count) {
      case 0:
        Graphic.fillRect(0,16,480,(320-24),LCD_WHITE);
        break;
      case 1:
        Graphic.fillRect(0,16,480,(320-24),LCD_RED);
        break;
      case 2:
        Graphic.fillRect(0,16,480,(320-24),LCD_GREEN);
        break;
      case 3:
        Graphic.fillRect(0,16,480,(320-24),LCD_BLUE);
        break;
      case 4:
        Graphic.fillRect(0,16,480,(320-24),LCD_BLACK);
        for(int i=0; i<30; i++) {
          Graphic.setTextColor(color, LCD_BLACK);
          Graphic.setCursor(0+(rand() % (480-(6*2*8))), 16+(rand() % (320-24-(8*2))));
          Graphic.print("LCD test");
          color = rand();
        }
        break;
    }

    Graphic.setTextColor(LCD_WHITE, LCD_BLACK);
    Graphic.setCursor((480-(6*2*12)), 0);
    Graphic.printf("% 3.3f fps ", (1000000.0f / system_time_elapsed_us(get_system_time_us(), start_time)));

    count++;
    if(count > 4) count = 0;

    if(Gamepad.is_btn_pressed(BTN_SELECT) && Gamepad.is_btn_pressed(BTN_START)) {
      Graphic.setTextColor(LCD_WHITE, LCD_BLACK);
      return;
    }
  }
}