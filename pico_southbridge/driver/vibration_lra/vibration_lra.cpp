#include "vibration_lra.hpp"

static vibrationLRA* lra;

// Waveform lookup tables

static const uint8_t wave_square[LRA_WAVE_SAMPLES] = {
  255, 255, 255, 255, 255, 255, 255, 255,
  255, 255, 255, 255, 255, 255, 255, 255,
    0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0
};

static const uint8_t wave_triangle[LRA_WAVE_SAMPLES] = {
    0,  16,  32,  48,  64,  80,  96, 112,
  128, 144, 160, 176, 192, 208, 224, 240,
  255, 240, 224, 208, 192, 176, 160, 144,
  128, 112,  96,  80,  64,  48,  32,  16
};

static const uint8_t wave_sine[LRA_WAVE_SAMPLES] = {
    0,   2,  10,  21,  37,  57,  79, 103,
  128, 152, 176, 198, 218, 234, 245, 253,
  255, 253, 245, 234, 218, 198, 176, 152,
  128, 103,  79,  57,  37,  21,  10,   2
};

static const uint8_t wave_sawtooth[LRA_WAVE_SAMPLES] = {
    0,   8,  16,  24,  32,  40,  48,  56,
   64,  72,  80,  88,  96, 104, 112, 120,
  128, 136, 144, 152, 160, 168, 176, 184,
  192, 200, 208, 216, 224, 232, 240, 248
};

static const uint8_t *const wave_table[LRA_WAVE_NUM] = {
  wave_square,
  wave_triangle,
  wave_sine,
  wave_sawtooth
};

int64_t vibrationLRA::timer_callback(
  alarm_id_t id,
  void *user_data
) {
  uint32_t num = (uint32_t)(uintptr_t)user_data;

  return lra->update_channel(num);
}

vibrationLRA::vibrationLRA(int lra_l_pin, int lra_r_pin) {
  lra_pin[0] = lra_l_pin;
  lra_pin[1] = lra_r_pin;
}

void vibrationLRA::init(void) {
  lra = this;
  lra_enabled = false;

  critical_section_init(&lock);

  for (int i = 0; i < LRA_NUM; i++) {

    slice_num[i] = pwm_gpio_to_slice_num(lra_pin[i]);
    lra_pwm_ch[i] = pwm_gpio_to_channel(lra_pin[i]);

    gpio_set_function(lra_pin[i], GPIO_FUNC_PWM);

    const uint32_t clk_hz = SYS_CLK_KHZ * 1000;

    const float div =
      (float)clk_hz /
      ((float)LRA_PWM_FREQ_HZ * (LRA_PWM_TOP + 1));

    pwm_set_chan_level(slice_num[i], lra_pwm_ch[i], 0);
    pwm_set_clkdiv(slice_num[i], div);
    pwm_set_wrap(slice_num[i], LRA_PWM_TOP);
    pwm_set_enabled(slice_num[i], false);

    channel[i] = {};

    channel[i].waveform = LRA_WAVE_SQUARE;
    channel[i].wave_data = wave_square;

    update_sample_rate(i);
  }

  for (int i = 0; i < LRA_NUM; i++) {
    alarm_id[i] = add_alarm_in_us(
      LRA_IDLE_PERIOD_US,
      timer_callback,
      (void *)(uintptr_t)i,
      true
    );
  }
}

void vibrationLRA::update_sample_rate(uint32_t num) {

  lra_channel_t *ch = &channel[num];

  if (ch->freq == 0) {
    ch->sample_rate = 0;
    ch->sample_period_us = LRA_IDLE_PERIOD_US;
    ch->period_remainder = 0;
    ch->period_error = 0;
    ch->sample_index = 0;
    return;
  }

  uint32_t samples = LRA_WAVE_SAMPLES;

  // Square wave only requires two samples
  if (ch->waveform == LRA_WAVE_SQUARE) {
    samples = 2;
  }

  // Reduce resolution at higher frequencies
  while (samples > 2 &&
         ch->freq * samples > LRA_MAX_SAMPLE_RATE) {
    samples >>= 1;
  }

  ch->sample_count = samples;
  ch->sample_step = LRA_WAVE_SAMPLES / samples;

  ch->sample_rate = ch->freq * samples;

  ch->sample_period_us =
    1000000u / ch->sample_rate;

  ch->period_remainder =
    1000000u % ch->sample_rate;

  ch->period_error = 0;

  // Align phase to the new sampling resolution
  ch->sample_index &= ~(ch->sample_step - 1);
}

int64_t vibrationLRA::update_channel(uint32_t num) {

  critical_section_enter_blocking(&lock);

  lra_channel_t *ch = &channel[num];

  if (!lra_enabled ||
      ch->freq == 0 ||
      ch->power == 0) {

    pwm_set_chan_level(
      slice_num[num],
      lra_pwm_ch[num],
      0
    );

    ch->sample_index = 0;
    ch->period_error = 0;

    critical_section_exit(&lock);

    return -(int64_t)LRA_IDLE_PERIOD_US;
  }

  // Calculate PWM duty
  uint16_t output =
    ((uint16_t)ch->wave_data[ch->sample_index]
      * ch->power) / 255;

  pwm_set_chan_level(
    slice_num[num],
    lra_pwm_ch[num],
    output
  );

  // Advance waveform phase
  ch->sample_index += ch->sample_step;
  ch->sample_index &= LRA_WAVE_SAMPLES - 1;

  // Fractional period compensation
  uint32_t period = ch->sample_period_us;

  ch->period_error += ch->period_remainder;

  if (ch->period_error >= ch->sample_rate) {
    ch->period_error -= ch->sample_rate;
    period++;
  }

  critical_section_exit(&lock);

  return -(int64_t)period;
}

void vibrationLRA::set_power(
  uint32_t num,
  uint8_t power
) {
  if (num >= LRA_NUM) return;

  critical_section_enter_blocking(&lock);

  channel[num].power = power;

  critical_section_exit(&lock);
}


void vibrationLRA::set_freq(
  uint32_t num,
  uint32_t freq
) {
  if (num >= LRA_NUM) return;

  if (freq > LRA_FREQ_MAX)
    freq = LRA_FREQ_MAX;

  critical_section_enter_blocking(&lock);

  if (channel[num].freq != freq) {
    channel[num].freq = freq;
    update_sample_rate(num);
  }

  critical_section_exit(&lock);
}


void vibrationLRA::set_waveform(
  uint32_t num,
  enum lra_waveform waveform
) {
  if (num >= LRA_NUM) return;
  if ((uint32_t)waveform >= LRA_WAVE_NUM) return;

  critical_section_enter_blocking(&lock);

  if (channel[num].waveform != waveform) {

    channel[num].waveform = waveform;
    channel[num].wave_data = wave_table[waveform];

    update_sample_rate(num);
  }

  critical_section_exit(&lock);
}


// Enable / Disable

void vibrationLRA::enable(void) {

  critical_section_enter_blocking(&lock);

  for (int i = 0; i < LRA_NUM; i++) {
    pwm_set_chan_level(
      slice_num[i], lra_pwm_ch[i], 0
    );

    gpio_set_outover(lra_pin[i], GPIO_OVERRIDE_NORMAL);
    pwm_set_enabled(slice_num[i], true);
  }

  lra_enabled = true;

  critical_section_exit(&lock);
}


void vibrationLRA::disable(void) {

  critical_section_enter_blocking(&lock);

  lra_enabled = false;

  for (int i = 0; i < LRA_NUM; i++) {
    pwm_set_chan_level(
      slice_num[i], lra_pwm_ch[i], 0
    );

    pwm_set_enabled(slice_num[i], false);

    gpio_set_outover(lra_pin[i], GPIO_OVERRIDE_LOW);
  }

  critical_section_exit(&lock);
}