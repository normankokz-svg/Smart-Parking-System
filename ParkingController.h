#ifndef PARKINGCONTROLLER_H
#define PARKINGCONTROLLER_H

#include "button.h"
#include "LED.h"
#include "pico/stdlib.h"

enum class ParkingState
{
    AVAILABLE,
    OCCUPIED,
    RESERVED
};

class ParkingController
{
private:
    Button& vehicleButton;
    Button& reserveButton;

    LED& redLED;
    LED& yellowLED;
    LED& greenLED;

    uint potPin;

    ParkingState currentState;

    absolute_time_t reservationEnd;

    bool lastVehicleButton;
    bool lastReserveButton;

    void updateLEDs();
    void changeState(ParkingState newState);

public:
    ParkingController(
        Button& btn1,
        Button& btn2,
        LED& red,
        LED& yellow,
        LED& green,
        uint pot
    );

    void update();
};

#endif