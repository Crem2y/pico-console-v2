// headers
#include "common.h"
#include "hw_test.hpp"

#if ENABLE_PSRAM
void menu_psram_test(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("PSRAM test");

  const size_t benchmark_size = 128 * 1024;
  const size_t benchmark_times = 8;

  Graphic.setCursor(0,16);
  Graphic.printf("PSRAM clock : %d MHz, size : %d MB\n", (APSXX04_MAX_HZ / 1000000), (psram_size / (1024*1024)));
  Graphic.printf("press A to benchmark SRAM & PSRAM\n");
  Graphic.printf("(%d kB x %d times)", (benchmark_size / 1024), benchmark_times);

  time_us_t sram_time_r = 0;
  time_us_t sram_time_w = 0;
  time_us_t psram_time_r = 0;
  time_us_t psram_time_w = 0;

  uint8_t* sram_buffer;
  uint8_t* psram_buffer = (uint8_t*)PSRAM_BASE;

  while(1) {
    sleep_ms(100);

    Graphic.setCursor(0,16*4);
    Graphic.printf("SRAM  R : %d us, W : %d us\n", sram_time_r, sram_time_w);
    Graphic.printf("PSRAM R : %d us, W : %d us", psram_time_r, psram_time_w);

    if(Gamepad.is_btn_pressed(BTN_A)) {
      uint8_t test_data = 0xA5;

      sram_buffer = (uint8_t*)malloc(benchmark_size);
      if(sram_buffer == NULL) continue;

      sram_time_w = get_system_time_us();
      for(volatile int i=0; i<benchmark_times; i++) {
        for(uint32_t j=0; j<benchmark_size; j++) {
            sram_buffer[j] = (uint8_t)(test_data + j);
        }
      }
      sram_time_w = system_time_elapsed_us(get_system_time_us(), sram_time_w);
      sram_time_r = get_system_time_us();
      for(volatile int i=0; i<benchmark_times; i++) {
        for(uint32_t j=0; j<benchmark_size; j++) {
          if(sram_buffer[j] != (uint8_t)(test_data + j)) {
            sram_time_r = 0;
            free(sram_buffer);
            continue;
          }
        }
      }
      sram_time_r = system_time_elapsed_us(get_system_time_us(), sram_time_r);
      free(sram_buffer);

      if(psram_size == 0) continue;
      psram_time_w = get_system_time_us();
      for(volatile int i=0; i<benchmark_times; i++) {
        for(uint32_t j=0; j<benchmark_size; j++) {
            psram_buffer[j] = (uint8_t)(test_data + j);
        }
      }
      psram_time_w = system_time_elapsed_us(get_system_time_us(), psram_time_w);
      psram_time_r = get_system_time_us();
      for(volatile int i=0; i<benchmark_times; i++) {
        for(uint32_t j=0; j<benchmark_size; j++) {
          if(psram_buffer[j] != (uint8_t)(test_data + j)) {
            psram_time_r = 0;
            continue;
          }
        }
      }
      psram_time_r = system_time_elapsed_us(get_system_time_us(), psram_time_r);
    }

    if(Gamepad.is_btn_pressed(BTN_SELECT) && Gamepad.is_btn_pressed(BTN_START)) {
      return;
    }
  }
}
#endif