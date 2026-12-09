#include <Arduino.h>
#include "StatusLed.h"

//Remembered between function calls
static int greenLed;
static int orangeLed;
static int redLed;
static const char* status = "OFF";

void StatusLed_init(int greenPin, int orangePin, int redPin) {
  greenLed = greenPin;
  orangeLed = orangePin;
  redLed = redPin;

  pinMode(greenLed, OUTPUT);
  pinMode(orangeLed, OUTPUT);
  pinMode(redLed, OUTPUT);

  //Start with all LEDs off
  digitalWrite(greenLed, LOW);
  digitalWrite(orangeLed, LOW);
  digitalWrite(redLed, LOW);
  status = "OFF";
}

void StatusLed_update(int co2_ppm) {
  //Turn all LEDs off, then turn on only the right one
  digitalWrite(greenLed, LOW);
  digitalWrite(orangeLed, LOW);
  digitalWrite(redLed, LOW);

  if (co2_ppm < STATUSLED_ORANGE_PPM) {
    digitalWrite(greenLed, HIGH);
    status = "GREEN";
  } else if (co2_ppm < STATUSLED_RED_PPM) {
    digitalWrite(orangeLed, HIGH);
    status = "ORANGE";
  } else {
    digitalWrite(redLed, HIGH);
    status = "RED";
  }
}

const char* StatusLed_getStatus(void) {
  return status;
}
