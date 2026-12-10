#include "graphic_renderer.hpp"

graphicRenderer::graphicRenderer(void) {

}

void graphicRenderer::init(void) {

}

void graphicRenderer::clear(g_color_t *buffer, int buffer_width, int buffer_height, g_color_t fill_color) {
  if (buffer == NULL ||
    buffer_width <= 0 ||
    buffer_height <= 0)
  return;

  size_t count = (size_t)buffer_width * buffer_height;

  for (size_t i = 0; i < count; i++) {
    buffer[i] = fill_color;
  }
}

void graphicRenderer::draw_affine(const uint8_t *image, int src_width, int src_height, 
  g_color_t *buffer, int buffer_width, int buffer_height,
  affine_matrix_t matrix) {

  draw_affine(
    image, src_width, src_height,
    buffer, buffer_width, buffer_height,
    buffer_width, buffer_height, 0, 0,
    matrix
  );
}

void graphicRenderer::draw_affine(const uint8_t *image, int src_width, int src_height,
  g_color_t *buffer, int buffer_width, int buffer_height,
  int canvas_width, int canvas_height, int offset_x, int offset_y,
  affine_matrix_t matrix) {

  if (image == NULL || 
    src_width <= 0 || src_height <= 0 ||
    buffer == NULL ||
    buffer_width <= 0 || buffer_height <= 0)
  return;

  // Setup INTERP
  interp_config cfg = interp_default_config();

  interp_config_set_shift(&cfg, 16);
  interp_config_set_mask(&cfg, 0, 15);
  interp_config_set_signed(&cfg, true);
  interp_config_set_add_raw(&cfg, true);

  interp_set_config(interp0, 0, &cfg);
  interp_set_config(interp0, 1, &cfg);

  // Affine matrix
  int32_t a = matrix.a;
  int32_t b = matrix.b;
  int32_t c = matrix.c;
  int32_t d = matrix.d;

  interp0->base[0] = a;
  interp0->base[1] = c;
  interp0->base[2] = 0;

  // Source image center
  int32_t cx = src_width  * 32768;
  int32_t cy = src_height * 32768;

  int buffer_y = 0;

  // Render
  for (int y = 0; y < buffer_height; y++) {
    int dx = offset_x - canvas_width / 2;
    int dy = offset_y + y - canvas_height / 2;

    interp0->accum[0] = cx + dx * a + dy * b - matrix.tx;
    interp0->accum[1] = cy + dx * c + dy * d - matrix.ty;

    for (int x = 0; x < buffer_width; x++) {
      int32_t src_x = (int32_t)interp_get_raw(interp0, 0);
      int32_t src_y = (int32_t)interp_get_raw(interp0, 1);

      (void)interp0->pop[2];

      if (src_x >= 0 && src_x < src_width &&
          src_y >= 0 && src_y < src_height) {

        const uint8_t *p = &image[(src_y * src_width + src_x) * 2];

        buffer[y * buffer_width + x] = ((uint16_t)p[0] << 8) | p[1];
      }
    }
  }
}