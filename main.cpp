#include "pico/stdlib.h"

void init_led(uint pin)
{
    gpio_init(pin);
    gpio_set_dir(pin, GPIO_OUT);
}

void second_led_blinking(uint led_number, uint later_time) {
    static uint count = 0;
    if (later_time == count) {
        gpio_put(led_number, 0);
        count = 0;
    }
    else
        gpio_put(led_number, 1);
    ++count;
}

int main()
{
    constexpr uint BlinkMs = 500;
    constexpr uint laterTime = 3;
    constexpr uint OnboardLed = PICO_DEFAULT_LED_PIN;
    constexpr uint ExternalLed_1 = 15;
    constexpr uint ExternalLed_2 = 14;

    init_led(OnboardLed);
    init_led(ExternalLed_1);
    init_led(ExternalLed_2);

    while (true)
    {
        gpio_put(OnboardLed, 1);
        gpio_put(ExternalLed_1, 1);
        sleep_ms(BlinkMs);

        gpio_put(OnboardLed, 0);
        gpio_put(ExternalLed_1, 0);
        sleep_ms(BlinkMs);
        second_led_blinking(ExternalLed_2, laterTime);
    }
}
