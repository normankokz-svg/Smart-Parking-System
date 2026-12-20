#ifndef LED_H
#define LED_H

#include "pico/stdlib.h"

class LED
{
private:
    uint pin;

public:
    LED(uint ledPin);
    void turnOn();
    void turnOff();
    void toggle();
};

#endif