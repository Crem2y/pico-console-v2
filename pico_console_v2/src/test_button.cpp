// headers
#include "common.h"
#include "hw_test.hpp"

void menu_btn_test(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("Button test");
  
  Graphic.drawRect(20,64,280,156,LCD_WHITE);
  Graphic.drawRect(152,200,16,16,LCD_RED);

  while(1) {
    sleep_ms(10);
    
    if(Gamepad.is_btn_pressed(BTN_SL)) {
      if(Gamepad.get_btn_pressed_duration(BTN_SL) > 1000) {
        Graphic.fillRect(20,46,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(20,46,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(21,47,14,14,LCD_BLACK);
      Graphic.drawRect(20,46,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_SR)) {
      if(Gamepad.get_btn_pressed_duration(BTN_SR) > 1000) {
        Graphic.fillRect(284,46,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(284,46,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(285,47,14,14,LCD_BLACK);
      Graphic.drawRect(284,46,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_ZL)) {
      if(Gamepad.get_btn_pressed_duration(BTN_ZL) > 1000) {
        Graphic.fillRect(60,46,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(60,46,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(61,47,14,14,LCD_BLACK);
      Graphic.drawRect(60,46,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_ZR)) {
      if(Gamepad.get_btn_pressed_duration(BTN_ZR) > 1000) {
        Graphic.fillRect(244,46,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(244,46,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(245,47,14,14,LCD_BLACK);
      Graphic.drawRect(244,46,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_SELECT)) {
      if(Gamepad.get_btn_pressed_duration(BTN_SELECT) > 1000) {
        Graphic.fillRect(100,74,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(100,74,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(101,75,14,14,LCD_BLACK);
      Graphic.drawRect(100,74,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_START)) {
      if(Gamepad.get_btn_pressed_duration(BTN_START) > 1000) {
        Graphic.fillRect(205,74,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(205,74,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(206,75,14,14,LCD_BLACK);
      Graphic.drawRect(205,74,16,16,LCD_WHITE);
    }

    if(Gamepad.is_btn_pressed(BTN_S1_CENTER)) {
      if(Gamepad.get_btn_pressed_duration(BTN_S1_CENTER) > 1000) {
        Graphic.fillRect(50,94,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(50,94,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(51,95,14,14,LCD_BLACK);
      Graphic.drawRect(50,94,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_S1_UP)) {
      if(Gamepad.get_btn_pressed_duration(BTN_S1_UP) > 1000) {
        Graphic.fillRect(50,74,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(50,74,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(51,75,14,14,LCD_BLACK);
      Graphic.drawRect(50,74,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_S1_DOWN)) {
      if(Gamepad.get_btn_pressed_duration(BTN_S1_DOWN) > 1000) {
        Graphic.fillRect(50,114,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(50,114,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(51,115,14,14,LCD_BLACK);
      Graphic.drawRect(50,114,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_S1_LEFT)) {
      if(Gamepad.get_btn_pressed_duration(BTN_S1_LEFT) > 1000) {
        Graphic.fillRect(30,94,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(30,94,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(31,95,14,14,LCD_BLACK);
      Graphic.drawRect(30,94,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_S1_RIGHT)) {
      if(Gamepad.get_btn_pressed_duration(BTN_S1_RIGHT) > 1000) {
        Graphic.fillRect(70,94,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(70,94,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(71,95,14,14,LCD_BLACK);
      Graphic.drawRect(70,94,16,16,LCD_WHITE);
    }

    if(Gamepad.is_btn_pressed(BTN_UP)) {
      if(Gamepad.get_btn_pressed_duration(BTN_UP) > 1000) {
        Graphic.fillRect(50,154,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(50,154,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(51,155,14,14,LCD_BLACK);
      Graphic.drawRect(50,154,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_DOWN)) {
      if(Gamepad.get_btn_pressed_duration(BTN_DOWN) > 1000) {
        Graphic.fillRect(50,194,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(50,194,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(51,195,14,14,LCD_BLACK);
      Graphic.drawRect(50,194,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_LEFT)) {
      if(Gamepad.get_btn_pressed_duration(BTN_LEFT) > 1000) {
        Graphic.fillRect(30,174,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(30,174,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(31,175,14,14,LCD_BLACK);
      Graphic.drawRect(30,174,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_RIGHT)) {
      if(Gamepad.get_btn_pressed_duration(BTN_RIGHT) > 1000) {
        Graphic.fillRect(70,174,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(70,174,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(71,175,14,14,LCD_BLACK);
      Graphic.drawRect(70,174,16,16,LCD_WHITE);
    }

    if(Gamepad.is_btn_pressed(BTN_S2_CENTER)) {
      if(Gamepad.get_btn_pressed_duration(BTN_S2_CENTER) > 1000) {
        Graphic.fillRect(255,174,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(255,174,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(256,175,14,14,LCD_BLACK);
      Graphic.drawRect(255,174,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_X)) {
      if(Gamepad.get_btn_pressed_duration(BTN_X) > 1000) {
        Graphic.fillRect(255,74,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(255,74,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(256,75,14,14,LCD_BLACK);
      Graphic.drawRect(255,74,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_B)) {
      if(Gamepad.get_btn_pressed_duration(BTN_B) > 1000) {
        Graphic.fillRect(255,114,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(255,114,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(256,115,14,14,LCD_BLACK);
      Graphic.drawRect(255,114,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_Y)) {
      if(Gamepad.get_btn_pressed_duration(BTN_Y) > 1000) {
        Graphic.fillRect(235,94,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(235,94,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(236,95,14,14,LCD_BLACK);
      Graphic.drawRect(235,94,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_A)) {
      if(Gamepad.get_btn_pressed_duration(BTN_A) > 1000) {
        Graphic.fillRect(274,94,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(274,94,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(275,95,14,14,LCD_BLACK);
      Graphic.drawRect(274,94,16,16,LCD_WHITE);
    }
        if(Gamepad.is_btn_pressed(BTN_SUB1)) {
      if(Gamepad.get_btn_pressed_duration(BTN_SUB1) > 1000) {
        Graphic.fillRect(100,194,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(100,194,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(101,195,14,14,LCD_BLACK);
      Graphic.drawRect(100,194,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_SUB2)) {
      if(Gamepad.get_btn_pressed_duration(BTN_SUB2) > 1000) {
        Graphic.fillRect(205,194,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(205,194,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(206,195,14,14,LCD_BLACK);
      Graphic.drawRect(205,194,16,16,LCD_WHITE);
    }

    if(Gamepad.is_btn_pressed(BTN_S2_UP)) {
      if(Gamepad.get_btn_pressed_duration(BTN_S2_UP) > 1000) {
        Graphic.fillRect(255,154,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(255,154,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(256,155,14,14,LCD_BLACK);
      Graphic.drawRect(255,154,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_S2_DOWN)) {
      if(Gamepad.get_btn_pressed_duration(BTN_S2_DOWN) > 1000) {
        Graphic.fillRect(255,194,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(255,194,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(256,195,14,14,LCD_BLACK);
      Graphic.drawRect(255,194,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_S2_LEFT)) {
      if(Gamepad.get_btn_pressed_duration(BTN_S2_LEFT) > 1000) {
        Graphic.fillRect(235,174,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(235,174,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(236,175,14,14,LCD_BLACK);
      Graphic.drawRect(235,174,16,16,LCD_WHITE);
    }
    if(Gamepad.is_btn_pressed(BTN_S2_RIGHT)) {
      if(Gamepad.get_btn_pressed_duration(BTN_S2_RIGHT) > 1000) {
        Graphic.fillRect(274,174,16,16,LCD_YELLOW);
      } else {
        Graphic.fillRect(274,174,16,16,LCD_WHITE);
      }
    } else {
      Graphic.fillRect(275,175,14,14,LCD_BLACK);
      Graphic.drawRect(274,174,16,16,LCD_WHITE);
    }


    if(Gamepad.is_btn_pressed(BTN_SELECT) && Gamepad.is_btn_pressed(BTN_START)) {
      return;
    }
  }
}
