#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

// LED pins
#define RED_LED 5
#define YELLOW_LED 10
#define GREEN_LED 15

// Button pins
#define BUTTON1 16
#define BUTTON2 17

// Potentiometer
#define POT_PIN 26

#include <stdio.h>
#include "pico/stdlib.h"

#include "Button.h"
#include "LED.h"
#include "ParkingController.h"

int main()
{
    stdio_init_all();

    // Create button objects
    Button button1(16);
    Button button2(17);

    // Create LED objects
    LED red(5);
    LED yellow(10);
    LED green(15);

    // Create parking controller
    ParkingController parking(
        button1,
        button2,
        red,
        yellow,
        green,
        26
    );

    printf("Smart Parking System Started\n");
    printf("Parking Available\n");

    while (true)
    {
        parking.update();

        sleep_ms(10);
    }

    return 0;
}