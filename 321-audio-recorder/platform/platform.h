#pragma once

#include <stdbool.h>
#include <stdint.h>

void platform_init(void);
void platform_led_set(bool on);
// Период между переключениями светодиода, от 10 до 60000 мс.
bool platform_blink_start(uint32_t period_ms);
// Гасит светодиод и возвращает число переключений с запуска.
uint32_t platform_blink_stop(void);
bool platform_button_read(void);
void platform_charge_set(bool on);
float platform_voltage_read(void);
float platform_temp_read(void);

#define PLATFORM_CAPTURE_MAX 2000
#define PLATFORM_CAPTURE_MIN_PERIOD_US 10

typedef struct {
    const uint16_t *samples;
    uint32_t count;
    uint32_t period_us;
    uint32_t min_interval_us;
    uint32_t max_interval_us;
    float handler_percent;
} platform_capture_t;

bool platform_adc_busy(void);
bool platform_capture_start(uint32_t count, uint32_t period_us);
bool platform_capture_done(void);
// Вызывать после завершения захвата. Отсчёты действительны до следующего запуска.
void platform_capture_get(platform_capture_t *capture);

#define PLATFORM_SAMPLE_RATE_HZ 44100
#define PLATFORM_BLOCK_MAX 8192

bool platform_block_start(uint32_t count);
bool platform_block_done(void);
// Результат доступен после завершения и до следующего запуска блока.
const uint16_t *platform_block_samples(void);
uint32_t platform_block_time_us(void);

#define PLATFORM_STREAM_BYTES 1024

bool platform_stream_start(uint8_t bits);
void platform_stream_stop(void);
const uint8_t *platform_stream_next(uint32_t *samples);
void platform_stream_release(void);
uint32_t platform_stream_overruns(void);
void platform_write(const void *data, uint32_t bytes);

// 0 гасит выход GP20, остальные частоты допустимы от 20 до 20000 Гц.
bool platform_tone_set(uint32_t freq_hz);
float platform_adc_volts(float code);

bool platform_watchdog_enable(uint32_t timeout_ms);
void platform_watchdog_feed(void);
bool platform_watchdog_caused_reset(uint32_t *restarts);
