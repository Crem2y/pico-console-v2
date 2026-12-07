// headers
#include "common.h"
#include "hw_test.hpp"

typedef struct _btn_map_t {
  enum btn_code btn;
  uint32_t key;
} btn_map_t;

btn_map_t btn_keyboard[22] = { // map button code to keyboard key
  {BTN_UP, HID_KEY_ARROW_UP},
  {BTN_DOWN, HID_KEY_ARROW_DOWN},
  {BTN_LEFT, HID_KEY_ARROW_LEFT},
  {BTN_RIGHT, HID_KEY_ARROW_RIGHT},
  {BTN_A, HID_KEY_Z},
  {BTN_B, HID_KEY_X},
  {BTN_X, HID_KEY_C},
  {BTN_Y, HID_KEY_V},
  {BTN_SL, HID_KEY_Q},
  {BTN_SR, HID_KEY_E},
  {BTN_ZL, HID_KEY_R},
  {BTN_ZR, HID_KEY_T},
  {BTN_START, HID_KEY_F},
  {BTN_SELECT, HID_KEY_G},
  {BTN_SUB1, HID_KEY_CONTROL_LEFT},
  {BTN_SUB2, HID_KEY_ALT_LEFT},
  {BTN_S1_CENTER, HID_KEY_SPACE},
  {BTN_S2_CENTER, HID_KEY_SHIFT_LEFT},

  {BTN_S1_UP, HID_KEY_W},
  {BTN_S1_DOWN, HID_KEY_S},
  {BTN_S1_LEFT, HID_KEY_A},
  {BTN_S1_RIGHT, HID_KEY_D},
};

btn_map_t btn_gamepad[18] = { // map button code to gamepad button
  {BTN_B, 0x00000001},
  {BTN_A, 0x00000002},
  {BTN_Y, 0x00000004},
  {BTN_X, 0x00000008},
  {BTN_SL, 0x00000010},
  {BTN_SR, 0x00000020},
  {BTN_ZL, 0x00000040},
  {BTN_ZR, 0x00000080},
  {BTN_SELECT, 0x00000100},
  {BTN_START, 0x00000200},
  {BTN_S1_CENTER, 0x00000400},
  {BTN_S2_CENTER, 0x00000800},
  {BTN_UP, 0x00001000},
  {BTN_DOWN, 0x00002000},
  {BTN_LEFT, 0x00004000},
  {BTN_RIGHT, 0x00008000},
  {BTN_SUB2, 0x00010000},
  {BTN_SUB1, 0x00020000},
};

void menu_usb_test(void) {
  Graphic.setTextSize(1);
  Graphic.setCursor(0,320-8);
  Graphic.print("press SELECT & START to exit menu");
  Graphic.setTextSize(2);
  Graphic.setCursor(0,0);
  Graphic.print("USB test");

  uint8_t hid_mode = 0; // 0: keyboard & mouse, 1: gamepad
  uint8_t key_codes[6] = {0,}; // max 6 key presses

  touch_point_t touch_data = {.x = 0, .y = 0};
  touch_point_t prev_touch_data = {.x = 0, .y = 0};
  usb_device_mouse_t mouse_data = {0,};

  usb_device_gamepad_t gamepad_data = {0,};

  Graphic.setCursor(0,16);
  Graphic.print("HID mode: Keyboard & Mouse\n");

  while(1) {
    sleep_ms(10);

    if(Gamepad.is_btn_pressed(BTN_UP) && Gamepad.is_btn_pressed(BTN_DOWN)) {
      // reset hid data
      if(hid_mode == HID_MODE_KEYBOARD_MOUSE) {
        usbDevice_update_keyboard(false, NULL);
        memset(&mouse_data, 0, sizeof(mouse_data));
        usbDevice_update_mouse(&mouse_data);
      } else if(hid_mode == HID_MODE_GAMEPAD) {
        memset(&gamepad_data, 0, sizeof(gamepad_data));
        usbDevice_update_gamepad(&gamepad_data);
      }

      hid_mode++;
      if(hid_mode > HID_MODE_GAMEPAD) hid_mode = HID_MODE_KEYBOARD_MOUSE;

      if(hid_mode == HID_MODE_KEYBOARD_MOUSE) {
        Graphic.setCursor(0,16);
        Graphic.print("HID mode: Keyboard & Mouse\n");
      } else if(hid_mode == HID_MODE_GAMEPAD) {
        Graphic.setCursor(0,16);
        Graphic.print("HID mode: Gamepad         \n");
      }
      usbDevice_set_hid_mode((enum hid_mode_t)hid_mode);
      sleep_ms(500);
    }

    if(hid_mode == HID_MODE_KEYBOARD_MOUSE) { // keyboard & mouse
      bool changed = false;
      for (size_t i = 0; i < 6; i++)
      {
        key_codes[i] = 0;
      }

      uint8_t index = 0;
      for(int i=0; i<22; i++) {
        if(Gamepad.is_btn_pressed(btn_keyboard[i].btn)) {
          key_codes[index] = btn_keyboard[i].key; // set keycode
          changed = true;
          index++;
          if (index >= 6) // max is 6 key presses
          {
            break;
          }
        }
      }
      usbDevice_update_keyboard(changed, key_codes);

      mouse_data.buttons = Gamepad.is_btn_pressed(BTN_A) ? 0x01 : 0; 
      touch_data = Touchscreen.get_touch_point();
      if(touch_data.x > 0 && touch_data.y > 0) {
        mouse_data.x = (touch_data.x - prev_touch_data.x) * 5.0f;
        mouse_data.y = (touch_data.y - prev_touch_data.y) * 5.0f;
      } else {
        mouse_data.x = 0;
        mouse_data.y = 0;
      }
      prev_touch_data = touch_data;
      usbDevice_update_mouse(&mouse_data);
    } else if(hid_mode == HID_MODE_GAMEPAD) { // gamepad
      gamepad_data.buttons = 0;
      for(int i=0; i<18; i++) {
        if(Gamepad.is_btn_pressed(btn_gamepad[i].btn)) {
          gamepad_data.buttons |= btn_gamepad[i].key; // set button
        }
      }
      gamepad_data.hat = 0;
      gamepad_data.s1_x = Gamepad.get_joystick_data(JOY1_X);
      gamepad_data.s1_y = Gamepad.get_joystick_data(JOY1_Y);
      gamepad_data.s2_x = Gamepad.get_joystick_data(JOY2_X);
      gamepad_data.s2_y = Gamepad.get_joystick_data(JOY2_Y);

      usbDevice_update_gamepad(&gamepad_data);
    }

    if(Gamepad.is_btn_pressed(BTN_SELECT) && Gamepad.is_btn_pressed(BTN_START)) {
      sleep_ms(10);
      usbDevice_update_keyboard(false, NULL);
      memset(&mouse_data, 0, sizeof(mouse_data));
      usbDevice_update_mouse(&mouse_data);
      memset(&gamepad_data, 0, sizeof(gamepad_data));
      usbDevice_update_gamepad(&gamepad_data);
      return;
    }
  }
}