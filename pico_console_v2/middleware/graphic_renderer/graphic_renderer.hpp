#pragma once

#include <stdint.h>

#include "common.h"
#include "graphic_system.hpp"

typedef struct {
  g_color_t *buffer;

  int16_t x;
  int16_t y;
  uint16_t width;
  uint16_t height;
  uint32_t stride;
} render_target_t;

typedef struct {
  const uint8_t *data;

  uint16_t width;
  uint16_t height;
} texture_t;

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
    graphicRenderer(graphicSystem *graphic);

    void init(void);

  private:
    graphicSystem *_graphic;
};