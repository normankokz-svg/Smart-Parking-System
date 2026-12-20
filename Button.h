#ifndef BUTTON_H
#define BUTTON_H

#include "pico/stdlib.h"

class Button
{
private:
    uint pin;

public:
    Button(uint buttonPin);
    bool isPressed();
};

#endif