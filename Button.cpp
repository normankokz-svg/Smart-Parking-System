#include "Button.h"

Button::Button(uint buttonPin)
{
    pin = buttonPin;

    gpio_init(pin);
    gpio_set_dir(pin, GPIO_IN);
    gpio_pull_up(pin);
}

bool Button::isPressed()
{
    return gpio_get(pin) == 0;
}