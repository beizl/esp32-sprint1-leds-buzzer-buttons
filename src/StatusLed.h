//StatusLed, shows the air quality with a green, orange and red LED
//Header guard, makes sure this file is only included once
#ifndef STATUSLED_H
#define STATUSLED_H

//CO2 thresholds in ppm
#define STATUSLED_ORANGE_PPM 1000  //from here orange
#define STATUSLED_RED_PPM    1400  //from here red

//Sets the three LED pins as outputs and turns all LEDs off
void StatusLed_init(int greenPin, int orangePin, int redPin);

//Turns on the LED that matches the CO2 value, the others go off
void StatusLed_update(int co2_ppm);

//Returns the current status as text, GREEN, ORANGE, RED or OFF
const char* StatusLed_getStatus(void);

#endif
