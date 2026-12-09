//Button, reads a push button with debouncing
//Header guard, makes sure this file is only included once
#ifndef BUTTON_H
#define BUTTON_H

//Everything one button remembers between calls
typedef struct {
  int pin;
  bool stableState;          //last accepted state, HIGH is released
  bool lastReading;          //last raw reading
  unsigned long lastChange;  //time of the last raw change in ms
} Button;

//Sets up the pin with the internal pull up and resets the state
void Button_init(Button *b, int pin);

//Returns true once for each press and never waits
bool Button_wasPressed(Button *b);

#endif
