// headers
#include "common.h"
#include "hw_test.hpp"

enum cursor_audio {
  CURSOR_AUDIO_MASTER_VOL = 0,
  CURSOR_AUDIO_VOL_L,
  CURSOR_AUDIO_VOL_R,
  CURSOR_AUDIO_WAVE,
  CURSOR_AUDIO_WAVE_FREQ,
  CURSOR_AUDIO_WAVE_VOL,
  CURSOR_AUDIO_ENV_TICK,
  CURSOR_AUDIO_ENV_STEP,
  CURSOR_AUDIO_PIT_TICK,
  CURSOR_AUDIO_PIT_STEP,
  CURSOR_AUDIO_PIT_TARGET,
  CURSOR_AUDIO_NUM
};

#define JOY_LOW 10
#define JOY_HIGH 64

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
  Graphic.print("UP/DOWN: Select, LEFT/RIGHT: Adjust");
  Graphic.setCursor(0,16*2);
  Graphic.print("A: play music, B: play sound");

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

  bool enable_piano = true;
  bool enable_piano_prev = false;

  uint8_t cursor = CURSOR_AUDIO_MASTER_VOL;

  while(1) {
    sleep_ms(10);

    // volume config
    Graphic.setCursor(0,16*3);
    Graphic.printf("master_vol: ");
    Graphic.setTextColor(
      cursor == CURSOR_AUDIO_MASTER_VOL ? GC_BLACK : GC_WHITE,
      cursor == CURSOR_AUDIO_MASTER_VOL ? GC_WHITE : GC_BLACK
    );
    Graphic.printf("%d", master_vol);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);
    Graphic.printf(" , L: ");
    Graphic.setTextColor(
      cursor == CURSOR_AUDIO_VOL_L ? GC_BLACK : GC_WHITE,
      cursor == CURSOR_AUDIO_VOL_L ? GC_WHITE : GC_BLACK
    );
    Graphic.printf("%d", vol_mix_l);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);
    Graphic.printf(" , R: ");
    Graphic.setTextColor(
      cursor == CURSOR_AUDIO_VOL_R ? GC_BLACK : GC_WHITE,
      cursor == CURSOR_AUDIO_VOL_R ? GC_WHITE : GC_BLACK
    );
    Graphic.printf("%d\n", vol_mix_r);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);

    // wave config
    Graphic.printf("wave: ");
    Graphic.setTextColor(
      cursor == CURSOR_AUDIO_WAVE ? GC_BLACK : GC_WHITE,
      cursor == CURSOR_AUDIO_WAVE ? GC_WHITE : GC_BLACK
    );
    Graphic.printf("%d", wave_num);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);
    Graphic.printf(", freq: ");
    Graphic.setTextColor(
      cursor == CURSOR_AUDIO_WAVE_FREQ ? GC_BLACK : GC_WHITE,
      cursor == CURSOR_AUDIO_WAVE_FREQ ? GC_WHITE : GC_BLACK
    );
    Graphic.printf("%.3f", wave_freq);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);
    Graphic.printf(", vol: ");
    Graphic.setTextColor(
      cursor == CURSOR_AUDIO_WAVE_VOL ? GC_BLACK : GC_WHITE,
      cursor == CURSOR_AUDIO_WAVE_VOL ? GC_WHITE : GC_BLACK
    );
    Graphic.printf("%d\n", wave_vol);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);

    // volume envelope config
    Graphic.printf("env_tick: ");
    Graphic.setTextColor(
      cursor == CURSOR_AUDIO_ENV_TICK ? GC_BLACK : GC_WHITE,
      cursor == CURSOR_AUDIO_ENV_TICK ? GC_WHITE : GC_BLACK
    );
    Graphic.printf("%d", env_tick);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);
    Graphic.printf(", env_step: ");
    Graphic.setTextColor(
      cursor == CURSOR_AUDIO_ENV_STEP ? GC_BLACK : GC_WHITE,
      cursor == CURSOR_AUDIO_ENV_STEP ? GC_WHITE : GC_BLACK
    );
    Graphic.printf("%d\n", env_step);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);

    // pitch envelope config
    Graphic.printf("pit_tick: ");
    Graphic.setTextColor(
      cursor == CURSOR_AUDIO_PIT_TICK ? GC_BLACK : GC_WHITE,
      cursor == CURSOR_AUDIO_PIT_TICK ? GC_WHITE : GC_BLACK
    );
    Graphic.printf("%d", pit_tick);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);
    Graphic.printf(", pit_step: ");
    Graphic.setTextColor(
      cursor == CURSOR_AUDIO_PIT_STEP ? GC_BLACK : GC_WHITE,
      cursor == CURSOR_AUDIO_PIT_STEP ? GC_WHITE : GC_BLACK
    );
    Graphic.printf("%d\n", pit_step);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);
    Graphic.printf("pit_target: ");
    Graphic.setTextColor(
      cursor == CURSOR_AUDIO_PIT_TARGET ? GC_BLACK : GC_WHITE,
      cursor == CURSOR_AUDIO_PIT_TARGET ? GC_WHITE : GC_BLACK
    );
    Graphic.printf("%d\n", pit_target);
    Graphic.setTextColor(GC_WHITE, GC_BLACK);

    int8_t joy1_x = Gamepad.get_joystick_data(JOY1_X);

    if(Gamepad.is_btn_pressed(BTN_S1_UP) || Gamepad.is_btn_pressed(BTN_UP)) {
      if(cursor > 0) cursor--;
      sleep_ms(100);
    }
    if(Gamepad.is_btn_pressed(BTN_S1_DOWN) || Gamepad.is_btn_pressed(BTN_DOWN)) {
      if(cursor < CURSOR_AUDIO_NUM-1) cursor++;
      sleep_ms(100);
    }

    // adjust values
    if(joy1_x < -JOY_LOW) {
      switch(cursor) {
        case CURSOR_AUDIO_MASTER_VOL:
          if(joy1_x < -JOY_HIGH) {
            if(master_vol > 10) master_vol -= 10;
            else master_vol = 0;
          } else {
            if(master_vol > 0) master_vol--;
          }
          Audio.set_master_config(master_vol);
          break;
        case CURSOR_AUDIO_VOL_L:
          if(vol_mix_l > 0) vol_mix_l--;
          vol_mix_r = 254 - vol_mix_l;
          Audio.set_mix(test_ch, vol_mix_l, vol_mix_r);
          break;
        case CURSOR_AUDIO_VOL_R:
          if(vol_mix_r > 0) vol_mix_r--;
          vol_mix_l = 254 - vol_mix_r;
          Audio.set_mix(test_ch, vol_mix_l, vol_mix_r);
          break;
        case CURSOR_AUDIO_WAVE:
          if(wave_num > WAVE_SQUARE_12) wave_num--;
          Audio.set_wave(test_ch, (wave_t)wave_num);
          break;
        case CURSOR_AUDIO_WAVE_FREQ:
          if(joy1_x < -JOY_HIGH) {
            if(wave_freq > 5) wave_freq = pow(wave_freq, 0.995);
          } else {
            if(wave_freq > 5) wave_freq = pow(wave_freq, 0.999);
          }
          break;
        case CURSOR_AUDIO_WAVE_VOL:
          if(joy1_x < -JOY_HIGH) {
            if(wave_vol > 10) wave_vol -= 10;
            else wave_vol = 0;
          } else {
            if(wave_vol > 0) wave_vol--;
          }
          break;
        case CURSOR_AUDIO_ENV_TICK:
          if(env_tick > 10) env_tick = pow(env_tick, 0.99);
          Audio.set_vol_env(test_ch, env_tick, env_step);
          break;
        case CURSOR_AUDIO_ENV_STEP:
          if(env_step > 1) env_step--;
          Audio.set_vol_env(test_ch, env_tick, env_step);
          break;
        case CURSOR_AUDIO_PIT_TICK:
          if(pit_tick > -100000) pit_tick -= 1000;
          Audio.set_pitch_env(test_ch, pit_tick, pit_target, pit_step);
          break;
        case CURSOR_AUDIO_PIT_STEP:
          if(pit_step > 1) pit_step--;
          Audio.set_pitch_env(test_ch, pit_tick, pit_target, pit_step);
          break;
        case CURSOR_AUDIO_PIT_TARGET:
          pit_target--;
          Audio.set_pitch_env(test_ch, pit_tick, pit_target, pit_step);
          break;
      }
      sleep_ms(100);
    } else if(joy1_x > JOY_LOW) {
      switch(cursor) {
        case CURSOR_AUDIO_MASTER_VOL:
          if(joy1_x > JOY_HIGH) {
            if(master_vol < 245) master_vol += 10;
            else master_vol = 255;
          } else {
            if(master_vol < 255) master_vol++;
          }
          Audio.set_master_config(master_vol);
          break;
        case CURSOR_AUDIO_VOL_L:
          if(vol_mix_l < 254) vol_mix_l++;
          vol_mix_r = 254 - vol_mix_l;
          Audio.set_mix(test_ch, vol_mix_l, vol_mix_r);
          break;
        case CURSOR_AUDIO_VOL_R:
          if(vol_mix_r < 254) vol_mix_r++;
          vol_mix_l = 254 - vol_mix_r;
          Audio.set_mix(test_ch, vol_mix_l, vol_mix_r);
          break;
        case CURSOR_AUDIO_WAVE:
          if(wave_num < WAVE_SINE) wave_num++;
          Audio.set_wave(test_ch, (wave_t)wave_num);
          break;
        case CURSOR_AUDIO_WAVE_FREQ:
          if(joy1_x > JOY_HIGH) {
            if(wave_freq < 10000) wave_freq = pow(wave_freq, 1.005);
          } else {
            if(wave_freq < 10000) wave_freq = pow(wave_freq, 1.001);
          }
          break;
        case CURSOR_AUDIO_WAVE_VOL:
          if(joy1_x > JOY_HIGH) {
            if(wave_vol < 245) wave_vol += 10;
            else wave_vol = 255;
          } else {
            if(wave_vol < 255) wave_vol++;
          }
          break;
        case CURSOR_AUDIO_ENV_TICK:
          if(env_tick < 10000000) env_tick = pow(env_tick, 1.01);
          Audio.set_vol_env(test_ch, env_tick, env_step);
          break;
        case CURSOR_AUDIO_ENV_STEP:
          if(env_step < 255) env_step++;
          Audio.set_vol_env(test_ch, env_tick, env_step);
          break;
        case CURSOR_AUDIO_PIT_TICK:
          if(pit_tick < 100000) pit_tick += 1000;
          Audio.set_pitch_env(test_ch, pit_tick, pit_target, pit_step);
          break;
        case CURSOR_AUDIO_PIT_STEP:
          if(pit_step < 255) pit_step++;
          Audio.set_pitch_env(test_ch, pit_tick, pit_target, pit_step);
          break;
        case CURSOR_AUDIO_PIT_TARGET:
          pit_target++;
          Audio.set_pitch_env(test_ch, pit_tick, pit_target, pit_step);
          break;
      }
      sleep_ms(100);
    }

    if(Gamepad.is_btn_pressed(BTN_A)) {
      Audio.play_music(&test_music, false);
    }
    if(Gamepad.is_btn_pressed(BTN_X)) {
      Audio.stop_music();
    }
    if(Gamepad.is_btn_pressed(BTN_B)) {
      Audio.play_wave(test_ch, wave_freq, wave_vol);
    }
    if(Gamepad.is_btn_pressed(BTN_Y)) {
      Audio.play_wave(test_ch, wave_freq, 0);
    }

    if(Gamepad.is_btn_pressed(BTN_SELECT)) {
      enable_piano = !enable_piano;
      sleep_ms(100);
    }

    if(enable_piano != enable_piano_prev) {
      if(!enable_piano) {
        Graphic.fill_rect(0, 180, 480, 130, GC_BLACK);
      } else {
        // draw piano keyboard
        for(int i=0; i<16; i++) {
          Graphic.fill_rect((480/16)*i, 180, (480/16), 130, GC_WHITE);
          Graphic.draw_rect((480/16)*i, 180, (480/16), 130, GC_BLACK);
        }
        for(int i=0; i<16; i++) {
          if(i == 2 || i == 6 || i == 9 || i == 13 || i == 15) continue;
          Graphic.fill_rect((480/16)*i+16, 181, 26, 80, GC_BLACK);
          Graphic.draw_rect((480/16)*i+16, 181, 26, 80, GC_WHITE);
        }
      }
      enable_piano_prev = enable_piano;
    }

    // play piano keyboard
    if(enable_piano && Touchscreen.is_touched()) {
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