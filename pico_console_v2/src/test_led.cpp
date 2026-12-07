// headers
#include "common.h"
#include "hw_test.hpp"

#if ENABLE_LED
void menu_led_test(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("LED test");

  Graphic.setCursor(0,16);
  Graphic.print("press START to change mode");

  int now_mode = LED_OFF;
  const char* led_mode_string[] = {
    "LED_OFF             ",
    "LED_ON              ",
    "LED_BLINK_ONCE      ",
    "LED_BLINK_REPEAT    ",
    "LED_BRIGHTER        ",
    "LED_DARKER          ",
    "LED_BREATHING_ONCE  ",
    "LED_BREATHING_REPEAT",
  };

  led_config_t led_config = {.mode = (enum led_ctrl_mode)now_mode, .brightness = 255, .update_interval_ms = 500, .breathing_step = 5};
  LedCtrl.set_config(LED_CTRL_1, led_config);
  LedCtrl.set_config(LED_CTRL_2, led_config);
  LedCtrl.set_config(LED_CTRL_3, led_config);
  LedCtrl.set_config(LED_CTRL_4, led_config);

  while(1) {
    sleep_ms(100);

    if(Gamepad.get_btn_released_duration(BTN_START) && Gamepad.get_btn_released_duration(BTN_START) < 100) {
      now_mode++;

      if(now_mode == LED_BLINK_ONCE || now_mode == LED_BLINK_REPEAT) {
        led_config.update_interval_ms = 500;
      } else if(now_mode == LED_BRIGHTER || now_mode == LED_DARKER ||
          now_mode == LED_BREATHING_ONCE || now_mode == LED_BREATHING_REPEAT) {
        led_config.update_interval_ms = 20;
      } else if(now_mode > LED_BREATHING_REPEAT) {
        now_mode = (int)LED_OFF;
      }
      led_config.mode = (enum led_ctrl_mode)now_mode;

      LedCtrl.set_config(LED_CTRL_1, led_config);
      LedCtrl.set_config(LED_CTRL_2, led_config);
      LedCtrl.set_config(LED_CTRL_3, led_config);
      LedCtrl.set_config(LED_CTRL_4, led_config);
    }
    Graphic.setCursor(0,16*2);
    Graphic.printf("LED mode : %s", led_mode_string[now_mode]);

    if(Gamepad.is_btn_pressed(BTN_SELECT) && Gamepad.is_btn_pressed(BTN_START)) {
      LedCtrl.set_mode(LED_CTRL_1, LED_OFF);
      LedCtrl.set_mode(LED_CTRL_2, LED_OFF);
      LedCtrl.set_mode(LED_CTRL_3, LED_OFF);
      LedCtrl.set_mode(LED_CTRL_4, LED_OFF);
      return;
    }
  }
}
#endif