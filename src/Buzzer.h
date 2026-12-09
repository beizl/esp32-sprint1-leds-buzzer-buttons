//Buzzer, controls an active buzzer that can only be on or off
//Header guard, makes sure this file is only included once
#ifndef BUZZER_H
#define BUZZER_H

//Sets the buzzer pin as output and turns the buzzer off
void Buzzer_init(int pin);

//Turns the buzzer on with a continuous sound
void Buzzer_on(void);

//Turns the buzzer off and stops any beeping
void Buzzer_off(void);

//Starts beeping, on and off for interval_ms each
void Buzzer_startBeeping(unsigned long interval_ms);

//Call every loop, switches the buzzer while beeping and never waits
void Buzzer_update(void);

#endif
