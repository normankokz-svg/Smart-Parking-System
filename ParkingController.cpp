#include "parkingcontroller.h"
#include "hardware/adc.h"
#include <stdio.h>

ParkingController::ParkingController(
    Button& btn1,
    Button& btn2,
    LED& red,
    LED& yellow,
    LED& green,
    uint pot
)
    : vehicleButton(btn1),
      reserveButton(btn2),
      redLED(red),
      yellowLED(yellow),
      greenLED(green)
{
    potPin = pot;

    currentState = ParkingState::AVAILABLE;

    lastVehicleButton = false;
    lastReserveButton = false;

    adc_init();
    adc_gpio_init(potPin);
    adc_select_input(potPin - 26);

    updateLEDs();
}
void ParkingController::updateLEDs()
{
    redLED.turnOff();
    yellowLED.turnOff();
    greenLED.turnOff();

    switch (currentState)
    {
        case ParkingState::AVAILABLE:
            greenLED.turnOn();
            break;

        case ParkingState::OCCUPIED:
            redLED.turnOn();
            break;

        case ParkingState::RESERVED:
            yellowLED.turnOn();
            break;
    }
}
void ParkingController::changeState(ParkingState newState)
{
    currentState = newState;

    updateLEDs();

    switch (currentState)
    {
        case ParkingState::AVAILABLE:
            printf("Parking Available\n");
            break;

        case ParkingState::OCCUPIED:
            printf("Parking Occupied\n");
            break;

        case ParkingState::RESERVED:
            printf("Parking Reserved\n");
            break;
    }
}
void ParkingController::update()
{
    bool vehiclePressed = vehicleButton.isPressed();
    bool reservePressed = reserveButton.isPressed();

    // Vehicle entering or leaving
    if (vehiclePressed && !lastVehicleButton)
    {
        if (currentState == ParkingState::OCCUPIED)
        {
            changeState(ParkingState::AVAILABLE);
        }
        else
        {
            changeState(ParkingState::OCCUPIED);
        }
    }

    // Reserve parking space
    if (reservePressed && !lastReserveButton)
    {
        if (currentState == ParkingState::AVAILABLE)
        {
            uint16_t value = adc_read();

            int duration = 5 + (value * 25 / 4095);

            reservationEnd = make_timeout_time_ms(
                duration * 1000
            );

            changeState(ParkingState::RESERVED);

            printf("Reserved for %d seconds\n", duration);
        }
    }

    // Check reservation timer
    if (currentState == ParkingState::RESERVED)
    {
        if (time_reached(reservationEnd))
        {
            changeState(ParkingState::AVAILABLE);
        }
    }

    lastVehicleButton = vehiclePressed;
    lastReserveButton = reservePressed;
}