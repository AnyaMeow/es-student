#include "platform/platform.h"

#include "pico/stdlib.h"

#define LED_PIN PICO_DEFAULT_LED_PIN
#define BUTTON_1_PIN 15
#define BUTTON_2_PIN 14

static const uint button_pins[PLATFORM_BUTTON_COUNT] = {
    [PLATFORM_BUTTON_1] = BUTTON_1_PIN,
    [PLATFORM_BUTTON_2] = BUTTON_2_PIN,
};

void platform_init(void) {
    stdio_init_all();

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    for (uint button = 0; button < PLATFORM_BUTTON_COUNT; ++button) {
        uint pin = button_pins[button];
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_IN);
        gpio_pull_up(pin);
    }
}

void platform_led_set(bool on) {
    gpio_put(LED_PIN, on);
}

bool platform_button_read(platform_button_t button) {
    return !gpio_get(button_pins[button]);
}
