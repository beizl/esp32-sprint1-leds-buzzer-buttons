#include <Arduino.h>
#include "Buzzer.h"

//Remembered between function calls
static int buzzerPin;
static bool isOn = false;             //is the buzzer sounding right now
static bool beeping = false;          //are we in beeping mode
static unsigned long beepInterval = 0;
static unsigned long lastSwitch = 0;  //time of the last on or off switch in ms

void Buzzer_init(int pin) {
  buzzerPin = pin;
  pinMode(buzzerPin, OUTPUT);
  Buzzer_off();
}

void Buzzer_on(void) {
  beeping = false;
  digitalWrite(buzzerPin, HIGH);
  isOn = true;
}

void Buzzer_off(void) {
  beeping = false;
  digitalWrite(buzzerPin, LOW);
  isOn = false;
}

void Buzzer_startBeeping(unsigned long interval_ms) {
  beepInterval = interval_ms;
  digitalWrite(buzzerPin, HIGH);  //start with the buzzer on
  isOn = true;
  beeping = true;
  lastSwitch = millis();
}

void Buzzer_update(void) {
  if (beeping == false) {
    return;  //not beeping, nothing to do
  }

  //Switch again once interval_ms has passed
  if (millis() - lastSwitch >= beepInterval) {
    lastSwitch = millis();
    if (isOn) {
      digitalWrite(buzzerPin, LOW);
      isOn = false;
    } else {
      digitalWrite(buzzerPin, HIGH);
      isOn = true;
    }
  }
}
