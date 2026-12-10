#pragma once

#include <stdint.h>

#include "common.h"
#include "graphic_system.hpp"
#include "hardware/interp.h"

typedef struct {
  int32_t a;
  int32_t b;
  int32_t c;
  int32_t d;

  int32_t tx;
  int32_t ty;
} affine_matrix_t;

typedef struct {
  float x;
  float y;
} vec2_t;

class graphicRenderer {
  public:
    graphicRenderer(void);

    void init(void);
    void clear(g_color_t *buffer, int buffer_width, int buffer_height, g_color_t fill_color = GC_BLACK);

    void draw_affine(const uint8_t *image, int src_width, int src_height, 
      g_color_t *buffer, int buffer_width, int buffer_height,
      affine_matrix_t matrix);

    void draw_affine(const uint8_t *image, int src_width, int src_height,
      g_color_t *buffer, int buffer_width, int buffer_height,
      int canvas_width, int canvas_height, int offset_x, int offset_y,
      affine_matrix_t matrix);

  private:
};