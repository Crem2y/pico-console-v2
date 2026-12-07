// headers
#include "common.h"
#include "hw_test.hpp"

void menu_system_info(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("System info");

  Graphic.setCursor(480-(6*2*9),320-(8*2));
  Graphic.print("by Crem2y");

  while(1) {
    sleep_ms(100);

    Graphic.setCursor(0,16*2);
    Graphic.setTextSize(1);
    Graphic.printf("SW version(MAIN): 0x%04X\n", SW_INFO_VERSION);
    Graphic.printf("build date      : %02X%02X%02X %02X%02X%02X\n\n", DATE_YY_BCD, DATE_MM_BCD, DATE_DD_BCD, TIME_HH_BCD, TIME_MM_BCD, TIME_SS_BCD);

    Graphic.printf("HW name         : %s\n", SouthBridge.info.hw_name);
    Graphic.printf("HW version      : 0x%04X\n", SouthBridge.info.hw_ver);
    Graphic.printf("HW support_flag : 0x%08X\n\n", SouthBridge.info.hw_support);

    Graphic.printf("SB Connected    : %s\n", SouthBridge.connected ? "Yes" : "No ");
    Graphic.printf("SW version (SB) : 0x%04X\n", SouthBridge.info.sw_ver);
    Graphic.printf("build date      : %06X %06X\n", SouthBridge.info.build_date, SouthBridge.info.build_time);
    Graphic.printf("SW support_flag : 0x%08X\n\n", SouthBridge.info.sw_support);
#if ENABLE_RFBRIDGE
    Graphic.printf("RF Connected    : %s\n", RfBridge.connected ? "Yes" : "No ");
    Graphic.printf("RF Module name  : %s\n", RfBridge.info.hw_name);
    Graphic.printf("SW version (RF) : 0x%04X\n", RfBridge.info.sw_ver);
    Graphic.printf("build date      : %06X %06X\n", RfBridge.info.build_date, RfBridge.info.build_time);
    Graphic.printf("SW support_flag : 0x%08X\n\n", RfBridge.info.sw_support);
#endif

    SouthBridge.read_hw_info();
    SouthBridge.read_hw_name();
    SouthBridge.read_sw_info();
#if ENABLE_RFBRIDGE
    RfBridge.read_hw_info();
    RfBridge.read_hw_name();
    RfBridge.read_sw_info();
#endif

    if(Gamepad.is_btn_pressed(BTN_SELECT) && Gamepad.is_btn_pressed(BTN_START)) {
      return;
    }
  }
}