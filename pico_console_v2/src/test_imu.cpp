// headers
#include "common.h"
#include "hw_test.hpp"

void menu_imu_test(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("IMU test");

  Imu.set_enable(true, true);

  while(1) {
    sleep_ms(10);

    Graphic.setCursor(0,16);
    Graphic.printf("accel x: %2.4f \n", Imu.get_accel_x());
    Graphic.printf("accel y: %2.4f \n", Imu.get_accel_y());
    Graphic.printf("accel z: %2.4f \n", Imu.get_accel_z());

    Graphic.printf("gyro x: %4.2f \n", Imu.get_gyro_x());
    Graphic.printf("gyro y: %4.2f \n", Imu.get_gyro_y());
    Graphic.printf("gyro z: %4.2f \n", Imu.get_gyro_z());

    if(Gamepad.is_btn_pressed(BTN_SELECT) && Gamepad.is_btn_pressed(BTN_START)) {
      Imu.set_enable(false, false);
      return;
    }
  }
}