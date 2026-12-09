#include <Arduino.h>
#include "Button.h"

#define DEBOUNCE_MS 50  //a change must last 50 ms

//b is a pointer, so the function can update the button's own memory
void Button_init(Button *b, int pin) {
  b->pin = pin;
  pinMode(pin, INPUT_PULLUP);  //pin reads HIGH and LOW while pressed
  b->stableState = HIGH;       //start as not pressed
  b->lastReading = HIGH;
  b->lastChange = 0;
}

bool Button_wasPressed(Button *b) {
  bool reading = digitalRead(b->pin);

  //Reading changed, restarts the debounce timer
  if (reading != b->lastReading) {
    b->lastReading = reading;
    b->lastChange = millis();
  }

  //Reading stayed the same for 50 ms = real
  bool steadyLongEnough = (millis() - b->lastChange > DEBOUNCE_MS);
  if (steadyLongEnough && reading != b->stableState) {
    b->stableState = reading;
    if (reading == LOW) {
      return true;  //the button was pressed
    }
  }
  return false;
}
