#ifndef _BOARDS_RP2350A_MAIN_BOARD_H
#define _BOARDS_RP2350A_MAIN_BOARD_H

pico_board_cmake_set(PICO_PLATFORM, rp2350)

#define CREM2Y_RP2350A_MAIN_BOARD
#define PICO_RP2350A 1

pico_board_cmake_set_default(PICO_FLASH_SIZE_BYTES, (2 * 1024 * 1024))

#ifndef PICO_FLASH_SIZE_BYTES
#define PICO_FLASH_SIZE_BYTES (2 * 1024 * 1024)
#endif

#endif