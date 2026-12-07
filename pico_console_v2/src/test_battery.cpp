// headers
#include "common.h"
#include "hw_test.hpp"

enum cursor_battery {
  CURSOR_BATTERY_CHARGE_ENABLE = 0,
  CURSOR_BATTERY_MAX_CURRENT,
  CURSOR_BATTERY_NUM
};

void menu_bat_test(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("Battery & Power test");

  Graphic.setCursor(0,16);
  Graphic.print("UP/DOWN: Select, LEFT/RIGHT: Adjust");
  Graphic.setCursor(0,16*2);
  Graphic.print("START: Set max charge current");

  uint16_t max_charge_current = Charger.get_max_charge_current();

  uint8_t cursor = CURSOR_BATTERY_CHARGE_ENABLE;
  uint8_t prev_cursor = CURSOR_BATTERY_CHARGE_ENABLE;

  while(1) {
    sleep_ms(100);

    Graphic.setCursor(0,16*3);
    Graphic.printf("Vin : %01.3fV\n", Power.get_input_voltage());
    Graphic.printf("Battery : %s, Power : %s\n", Charger.get_battery_present() ? "Yes" : "No ", Charger.get_external_power_status() ? "Yes" : "No ");
    Graphic.printf("Level : % 3.1f%% (%01.3fV)\n", Charger.get_bat_level(), Charger.get_bat_voltage());
    Graphic.printf("Charging : %s | Fault : 0x%02X\n", Charger.get_charging_status() ? "Yes" : "No ", Charger.get_fault_status());
  
    Graphic.printf("Charge enabled : ");
    if(cursor == CURSOR_BATTERY_CHARGE_ENABLE) {
      Graphic.setTextColor(GC_BLACK, GC_WHITE);
    } else {
      Graphic.setTextColor(GC_WHITE, GC_BLACK);
    }
    Graphic.printf("%s\n", Charger.get_charge_enable() ? "Yes" : "No ");
    Graphic.setTextColor(GC_WHITE, GC_BLACK);

    Graphic.printf("Max current : ");
    if(cursor == CURSOR_BATTERY_MAX_CURRENT) {
      Graphic.setTextColor(GC_BLACK, GC_WHITE);
    } else {
      Graphic.setTextColor(GC_WHITE, GC_BLACK);
    }
    Graphic.printf("%d", max_charge_current);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);
    Graphic.printf("mA (set by %d mA) \n", Charger.get_max_charge_current());

    if(Gamepad.is_btn_pressed(BTN_S1_UP) || Gamepad.is_btn_pressed(BTN_UP)) {
      if(cursor > 0) cursor--;
    }
    if(Gamepad.is_btn_pressed(BTN_S1_DOWN) || Gamepad.is_btn_pressed(BTN_DOWN)) {
      if(cursor < CURSOR_BATTERY_NUM-1) cursor++;
    }

    if(Gamepad.is_btn_pressed(BTN_S1_LEFT) || Gamepad.is_btn_pressed(BTN_LEFT)) {
      if(cursor == CURSOR_BATTERY_CHARGE_ENABLE) {
        Charger.enable_charge(!Charger.get_charge_enable());
        sleep_ms(500);
      } else if(cursor == CURSOR_BATTERY_MAX_CURRENT) {
        if(max_charge_current > 0) max_charge_current -= 10;
      }
    }
    if(Gamepad.is_btn_pressed(BTN_S1_RIGHT) || Gamepad.is_btn_pressed(BTN_RIGHT)) {
      if(cursor == CURSOR_BATTERY_CHARGE_ENABLE) {
        Charger.enable_charge(!Charger.get_charge_enable());
        sleep_ms(500);
      } else if(cursor == CURSOR_BATTERY_MAX_CURRENT) {
        if(max_charge_current < 1500) max_charge_current += 10;
      }
    }

    if(Gamepad.is_btn_pressed(BTN_START) && cursor == CURSOR_BATTERY_MAX_CURRENT) {
      Charger.set_max_charge_current(max_charge_current);
    }

    if(Gamepad.is_btn_pressed(BTN_SELECT) && Gamepad.is_btn_pressed(BTN_START)) {
      return;
    }
  }
}
