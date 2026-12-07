// headers
#include "common.h"
#include "hw_test.hpp"

music_note_t test_notes[4] = {
  {0, 4, 0, 32},   // C4
  {1, 4, 4, 32},   // E4
  {2, 4, 7, 32},   // G4
  {3, 5, 0, 32}    // C5
};

music_table_t test_music = {
  .len = 4,
  .note_duration_ms = 100,
  .notes = test_notes
};

void menu_audio_test(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("Audio test");

  Graphic.setCursor(0,16);
  Graphic.print("A : play music, B : play sound");

  for(int i=0; i<4; i++) {
    Audio.set_vol_env(i, 25000, 1);
  }

  const uint8_t test_ch = 4;

  // volume config
  uint8_t master_vol = 127;
  uint8_t vol_mix_l = 127;
  uint8_t vol_mix_r = 127;

  // wave config
  uint8_t wave_vol = 32;
  float wave_freq = 100.0f;
  uint8_t wave_num = WAVE_SQUARE_12;
  // volume envelope config
  uint32_t env_tick = 25000;
  uint8_t env_step = 1;
  // pitch envelope config
  int32_t pit_tick = 25000;
  int8_t pit_target = 0;
  uint8_t pit_step = 1;

  Audio.set_master_config(master_vol);
  Audio.set_mix(test_ch, vol_mix_l, vol_mix_r);
  Audio.set_wave(test_ch, (wave_t)wave_num);
  Audio.set_vol_env(test_ch, env_tick, env_step);
  Audio.set_pitch_env(test_ch, pit_tick, pit_target, pit_step);

  Audio.set_wave(0, WAVE_SQUARE_50);
  Audio.set_vol_env(0, 25000, 1);

  touch_point_t point;
  uint8_t note_octave = 4;

  // draw piano keyboard
  for(int i=0; i<16; i++) {
    Graphic.fill_rect((480/16)*i, 180, (480/16), 130, LCD_WHITE);
    Graphic.draw_rect((480/16)*i, 180, (480/16), 130, LCD_BLACK);
  }
  for(int i=0; i<16; i++) {
    if(i == 2 || i == 6 || i == 9 || i == 13 || i == 15) continue;
    Graphic.fill_rect((480/16)*i+16, 181, 26, 80, LCD_BLACK);
    Graphic.draw_rect((480/16)*i+16, 181, 26, 80, LCD_WHITE);
  }

  while(1) {
    sleep_ms(10);

    Graphic.setCursor(0,16*3);
    Graphic.printf("master_vol: %d  \n", master_vol);
    Graphic.printf("L: %d, R: %d  \n", vol_mix_l, vol_mix_r);
    Graphic.printf("wave: %d, freq: %.3f, vol: %d \n", wave_num, wave_freq, wave_vol);
    Graphic.printf("env_tick: %d, env_step: %d  \n", env_tick, env_step);
    Graphic.printf("pit_tick: %d, pit_step: %d  \n", pit_tick, pit_step);
    Graphic.printf("pit_target: %d  \n", pit_target);

    int8_t joy1_x = Gamepad.get_joystick_data(JOY1_X);

    // set note freq
    if(joy1_x < -10) {
      if(joy1_x < -64) {
        if(wave_freq > 5) wave_freq = pow(wave_freq, 0.995);
      } else {
        if(wave_freq > 5) wave_freq = pow(wave_freq, 0.999);
      }
    } else if(joy1_x > 10) {
      if(joy1_x > 64) {
        if(wave_freq < 10000) wave_freq = pow(wave_freq, 1.005);
      } else {
        if(wave_freq < 10000) wave_freq = pow(wave_freq, 1.001);
      }
    }
    // set note vol
    if(Gamepad.is_btn_pressed(BTN_S1_UP)) {
      if(wave_vol != 255) wave_vol++;
      sleep_ms(100);
    }
    if(Gamepad.is_btn_pressed(BTN_S1_DOWN)) {
      if(wave_vol != 0) wave_vol--;
      sleep_ms(100);
    }

    if(Gamepad.is_btn_pressed(BTN_UP) || Gamepad.is_btn_pressed(BTN_DOWN) || Gamepad.is_btn_pressed(BTN_LEFT) || Gamepad.is_btn_pressed(BTN_RIGHT))
    {
      // set vol env
      if(Gamepad.is_btn_pressed(BTN_UP)) {
        env_step++;
      }
      if(Gamepad.is_btn_pressed(BTN_DOWN)) {
        env_step--;
      }
      // set vol env step
      if(Gamepad.is_btn_pressed(BTN_LEFT)) {
        if(env_tick > 10) env_tick = pow(env_tick, 0.99);
      }
      if(Gamepad.is_btn_pressed(BTN_RIGHT)) {
        if(env_tick < 10000000) env_tick = pow(env_tick, 1.01);
      }
      Audio.set_vol_env(test_ch, env_tick, env_step);
      sleep_ms(100);
    }

    if(Gamepad.is_btn_pressed(BTN_S2_UP) || Gamepad.is_btn_pressed(BTN_S2_DOWN) || Gamepad.is_btn_pressed(BTN_S2_LEFT) || Gamepad.is_btn_pressed(BTN_S2_RIGHT)
      || Gamepad.is_btn_pressed(BTN_SUB1) || Gamepad.is_btn_pressed(BTN_SUB2))
    {
      // set pitch env
      if(Gamepad.is_btn_pressed(BTN_S2_UP)) {
        pit_step++;
      }
      if(Gamepad.is_btn_pressed(BTN_S2_DOWN)) {
        pit_step--;
      }
      // set pitch env step
      if(Gamepad.is_btn_pressed(BTN_S2_LEFT)) {
        pit_tick -= 1000;
      }
      if(Gamepad.is_btn_pressed(BTN_S2_RIGHT)) {
        pit_tick += 1000;
      }
      // set pitch env target
      if(Gamepad.is_btn_pressed(BTN_SUB1)) {
        pit_target--;
      }
      if(Gamepad.is_btn_pressed(BTN_SUB2)) {
        pit_target++;
      }
      Audio.set_pitch_env(test_ch, pit_tick, pit_target, pit_step);
      sleep_ms(100);
    }

    // set wave
    if(Gamepad.is_btn_pressed(BTN_SL) || Gamepad.is_btn_pressed(BTN_SR)) {
      if(Gamepad.is_btn_pressed(BTN_SL)) {
        if(wave_num == WAVE_SQUARE_12) wave_num = WAVE_SINE;
        else wave_num--;
      }
      if(Gamepad.is_btn_pressed(BTN_SR)) {
        if(wave_num == WAVE_SINE) wave_num = WAVE_SQUARE_12;
        else wave_num++;
      }
      Audio.set_wave(test_ch, (wave_t)wave_num);
      sleep_ms(100);
    }

    // set master volume
    if(Gamepad.is_btn_pressed(BTN_SELECT) || Gamepad.is_btn_pressed(BTN_START)) {
      if(Gamepad.is_btn_pressed(BTN_START)) {
        if(master_vol < 255) master_vol += 5;
      }
      if(Gamepad.is_btn_pressed(BTN_SELECT)) {
        if(master_vol > 5) master_vol -= 5;
      }
      Audio.set_master_config(master_vol);
      sleep_ms(100);
    }

    // set LR volume
    if(Gamepad.is_btn_pressed(BTN_ZL) || Gamepad.is_btn_pressed(BTN_ZR)) {
      if(Gamepad.is_btn_pressed(BTN_ZL)) {
        if(vol_mix_l < 254) vol_mix_l += 1;
        vol_mix_r = 254 - vol_mix_l;
      }
      if(Gamepad.is_btn_pressed(BTN_ZR)) {
        if(vol_mix_l > 1) vol_mix_l -= 1;
        vol_mix_r = 254 - vol_mix_l;
      }
      Audio.set_mix(test_ch, vol_mix_l, vol_mix_r);
      sleep_ms(100);
    }

    if(Gamepad.is_btn_pressed(BTN_A)) {
      Audio.play_music(&test_music, false);
    }
    if(Gamepad.is_btn_pressed(BTN_X)) {
      Audio.stop_music();
    }
    if(Gamepad.is_btn_pressed(BTN_B)) {
      if(wave_num == WAVE_NOISE) {
        Audio.play_wave(test_ch, wave_freq/1000, wave_vol);
      } else {
        Audio.play_wave(test_ch, wave_freq, wave_vol);
      }
    }
    if(Gamepad.is_btn_pressed(BTN_Y)) {
      Audio.play_wave(test_ch, wave_freq, 0);
    }

    // play piano keyboard
    if(Touchscreen.is_touched()) {
      point = Touchscreen.get_touch_point();

      // black keys
      if(point.y >= 180 && point.y < 260) {
        int key = (point.x - (480/32));
        key = key > 0 ? key / (480/16) : 0;
        uint8_t note_offset = key / 7 * 12 + (key % 7 == 0 ? 1 : key % 7 == 1 ? 3 : key % 7 == 3 ? 6 : key % 7 == 4 ? 8 : key % 7 == 5 ? 10 : -1);
        if(note_offset != -1) {
          float freq = sound_freq_table[note_offset + (note_octave+1)*12];
          Audio.play_wave(test_ch, freq, wave_vol);
        }
      }
      // white keys
      if(point.y >= 260 && point.y < 320) {
        int key = point.x / (480/16);
        uint8_t note_offset = key / 7 * 12 + (key % 7 == 0 ? 0 : key % 7 == 1 ? 2 : key % 7 == 2 ? 4 : key % 7 == 3 ? 5 : key % 7 == 4 ? 7 : key % 7 == 5 ? 9 : 11);
        if(note_offset != -1) {
          float freq = sound_freq_table[note_offset + (note_octave+1)*12];
          Audio.play_wave(test_ch, freq, wave_vol);
        }
      }
    }

    if(Gamepad.is_btn_pressed(BTN_SELECT) && Gamepad.is_btn_pressed(BTN_START)) {
      return;
    }
  }
}