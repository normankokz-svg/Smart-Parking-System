#include "LED.h"

LED::LED(uint ledPin)
{
    pin = ledPin;

    gpio_init(pin);
    gpio_set_dir(pin, GPIO_OUT);
    gpio_put(pin, 0);
}

void LED::turnOn()
{
    gpio_put(pin, 1);
}

void LED::turnOff()
{
    gpio_put(pin, 0);
}

void LED::toggle()
{
    gpio_put(pin, !gpio_get(pin));
}