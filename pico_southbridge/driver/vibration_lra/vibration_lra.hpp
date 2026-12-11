#pragma once

#include "pico/stdlib.h"
#include "pico/critical_section.h"
#include "hardware/gpio.h"
#include "hardware/pwm.h"
#include "hardware/sync.h"

#define LRA_PWM_FREQ_HZ 65000
#define LRA_PWM_TOP 255
#define LRA_PWM_MAX 255
#define LRA_PWM_MIN 0

#define LRA_NUM 2
#define LRA_FREQ_MAX 4000

#define LRA_WAVE_SAMPLES      32
#define LRA_MAX_SAMPLE_RATE   8000
#define LRA_IDLE_PERIOD_US    1000

enum lra_waveform {
  LRA_WAVE_SQUARE,
  LRA_WAVE_TRIANGLE,
  LRA_WAVE_SINE,
  LRA_WAVE_SAWTOOTH,
  LRA_WAVE_NUM
};

typedef struct _lra_channel_t {
  uint32_t freq;
  uint8_t power;

  enum lra_waveform waveform;
  const uint8_t *wave_data;

  uint8_t sample_index;
  uint8_t sample_step;
  uint8_t sample_count;

  uint32_t sample_rate;
  uint32_t sample_period_us;

  uint32_t period_remainder;
  uint32_t period_error;

} lra_channel_t;

class vibrationLRA {
  public:
    vibrationLRA(int lra_l_pin, int lra_r_pin);

    void init(void);
    void set_power(uint32_t num, uint8_t power);
    void set_freq(uint32_t num, uint32_t freq);
    void set_waveform(uint32_t num, enum lra_waveform waveform);

    void enable(void);
    void disable(void);

  private:
    static int64_t timer_callback(
      alarm_id_t id, void *user_data
    );

    int64_t update_channel(uint32_t num);
    void update_sample_rate(uint32_t num);

    int lra_pin[LRA_NUM];
    uint slice_num[LRA_NUM];
    int lra_pwm_ch[LRA_NUM];

    alarm_id_t alarm_id[LRA_NUM];

    bool lra_enabled;
    critical_section_t lock;

    lra_channel_t channel[LRA_NUM];
};