// headers
#include "common.h"
#include "hw_test.hpp"

enum cursor_led {
  CURSOR_LED_BUILTIN = 0,
  CURSOR_LED_1,
  CURSOR_LED_2,
  CURSOR_LED_3,
  CURSOR_LED_4,
  CURSOR_LED_NUM
};

#if ENABLE_LED
void menu_led_test(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("LED test");

  Graphic.setCursor(0,16);
  Graphic.print("Press X to change mode");

  uint8_t now_mode[CURSOR_LED_NUM] = {
    LED_BLINK_REPEAT,
    LED_OFF,
    LED_OFF,
    LED_OFF,
    LED_OFF
  };

  const char* led_mode_string[] = {
    "OFF             ",
    "ON              ",
    "BLINK_ONCE      ",
    "BLINK_REPEAT    ",
    "BRIGHTER        ",
    "DARKER          ",
    "BREATHING_ONCE  ",
    "BREATHING_REPEAT",
  };

  led_config_t led_config = {.mode = (enum led_ctrl_mode)now_mode[1], .brightness = 255, .update_interval_ms = 500, .breathing_step = 5};
  LedCtrl.set_config(LED_CTRL_1, led_config);
  LedCtrl.set_config(LED_CTRL_2, led_config);
  LedCtrl.set_config(LED_CTRL_3, led_config);
  LedCtrl.set_config(LED_CTRL_4, led_config);

  Graphic.setCursor(0,16*2);
  Graphic.print("LED_BUILTIN :\n");
  Graphic.print("LED_1       :\n");
  Graphic.print("LED_2       :\n");
  Graphic.print("LED_3       :\n");
  Graphic.print("LED_4       :\n");

  uint8_t cursor = CURSOR_LED_BUILTIN;
  uint8_t prev_cursor = CURSOR_LED_BUILTIN;

  while(1) {
    sleep_ms(100);


    if(Gamepad.is_btn_pressed(BTN_S1_UP) || Gamepad.is_btn_pressed(BTN_UP)) {
      if(cursor > 0) cursor--;
    }
    if(Gamepad.is_btn_pressed(BTN_S1_DOWN) || Gamepad.is_btn_pressed(BTN_DOWN)) {
      if(cursor < CURSOR_LED_NUM-1) cursor++;
    }

    if(Gamepad.is_btn_pressed(BTN_X)) {
      now_mode[cursor]++;
      if(cursor == CURSOR_LED_BUILTIN && now_mode[cursor] > LED_BLINK_REPEAT) {
        now_mode[cursor] = (uint8_t)LED_OFF;
      }
      if(now_mode[cursor] > LED_BREATHING_REPEAT) {
        now_mode[cursor] = (uint8_t)LED_OFF;
      }

      if(now_mode[cursor] == LED_BLINK_ONCE || now_mode[cursor] == LED_BLINK_REPEAT) {
        led_config.update_interval_ms = 500;
      } else if(now_mode[cursor] == LED_BRIGHTER || now_mode[cursor] == LED_DARKER ||
          now_mode[cursor] == LED_BREATHING_ONCE || now_mode[cursor] == LED_BREATHING_REPEAT) {
        led_config.update_interval_ms = 20;
      } else if(now_mode[cursor] > LED_BREATHING_REPEAT) {
        now_mode[cursor] = (uint8_t)LED_OFF;
      }
      led_config.mode = (enum led_ctrl_mode)now_mode[cursor];

      LedCtrl.set_config((led_ctrl_name)cursor, led_config);
    }

    for(int i=0; i<CURSOR_LED_NUM; i++) {
      if(i == cursor) {
        Graphic.setCursor(12*14, 16*(2 + i));
        Graphic.setTextColor(GC_BLACK, GC_WHITE);
        Graphic.printf("%s", led_mode_string[now_mode[i]]);
      } else {
        Graphic.setCursor(12*14, 16*(2 + i));
        Graphic.setTextColor(GC_WHITE, GC_BLACK);
        Graphic.printf("%s", led_mode_string[now_mode[i]]);
      }
    }

    if(Gamepad.is_btn_pressed(BTN_SELECT) && Gamepad.is_btn_pressed(BTN_START)) {
      Graphic.setTextColor(GC_WHITE, GC_BLACK);
      LedCtrl.set_mode(LED_CTRL_BUILT_IN, LED_BLINK_REPEAT);
      LedCtrl.set_mode(LED_CTRL_1, LED_OFF);
      LedCtrl.set_mode(LED_CTRL_2, LED_OFF);
      LedCtrl.set_mode(LED_CTRL_3, LED_OFF);
      LedCtrl.set_mode(LED_CTRL_4, LED_OFF);
      return;
    }
  }
}
#endif