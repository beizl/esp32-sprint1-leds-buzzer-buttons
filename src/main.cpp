//Sprint 1 demo, fake CO2 drives the LEDs and SET and STOP control a test alarm

#include <Arduino.h>
#include "StatusLed.h"
#include "Buzzer.h"
#include "Button.h"

//Pins
const int GREEN_LED  = 25;
const int ORANGE_LED = 26;
const int RED_LED    = 27;
const int BUZZER     = 13;
const int SET_BTN    = 32;
const int STOP_BTN   = 33;

//Demo settings
const unsigned long CO2_INTERVAL  = 5000;   //new fake reading every 5 s
const unsigned long ALARM_DELAY   = 10000;  //alarm rings 10 s after SET
const unsigned long BEEP_INTERVAL = 500;    //beep on and off every 500 ms

//Fake CO2 values, replaced by the sensor in Sprint 2
const int fakeCo2[] = {600, 900, 1200, 1600, 1100, 700};
const int FAKE_COUNT = 6;  //number of values in the list above

//State
Button setButton;
Button stopButton;

int fakeIndex = 0;
unsigned long lastCo2Time = 0;

bool alarmSet = false;
bool alarmRinging = false;
unsigned long alarmSetAt = 0;  //time in ms when SET was pressed

void showCo2(int co2) {
  StatusLed_update(co2);
  Serial.printf("CO2 = %d ppm -> %s\n", co2, StatusLed_getStatus());
}

void setup() {
  Serial.begin(115200);

  StatusLed_init(GREEN_LED, ORANGE_LED, RED_LED);
  Buzzer_init(BUZZER);
  Button_init(&setButton, SET_BTN);
  Button_init(&stopButton, STOP_BTN);

  Serial.println();
  Serial.println("=== Sprint 1 demo: LEDs, buzzer and buttons ===");
  Serial.println("Press SET to start a 10 s alarm, press STOP to silence it.");

  showCo2(fakeCo2[0]);
  lastCo2Time = millis();
}

void loop() {
  unsigned long now = millis();

  //Part 1, next fake CO2 reading
  if (now - lastCo2Time >= CO2_INTERVAL) {
    lastCo2Time = now;
    fakeIndex = (fakeIndex + 1) % FAKE_COUNT;
    showCo2(fakeCo2[fakeIndex]);
  }

  //Part 2, SET starts the alarm timer
  if (Button_wasPressed(&setButton)) {
    if (alarmRinging) {
      Serial.println("Alarm is ringing - press STOP first.");
    } else {
      alarmSet = true;
      alarmSetAt = now;
      Serial.println("Alarm set: rings in 10 seconds.");
    }
  }

  //Alarm time reached, start beeping
  if (alarmSet && now - alarmSetAt >= ALARM_DELAY) {
    alarmSet = false;
    alarmRinging = true;
    Buzzer_startBeeping(BEEP_INTERVAL);
    Serial.println("ALARM! Press STOP.");
  }

  //STOP silences the alarm or cancels one that is set
  if (Button_wasPressed(&stopButton)) {
    if (alarmRinging) {
      alarmRinging = false;
      Buzzer_off();
      Serial.println("Alarm stopped.");
    } else if (alarmSet) {
      alarmSet = false;
      Serial.println("Alarm cancelled.");
    } else {
      Serial.println("STOP pressed (no alarm active).");
    }
  }

  Buzzer_update();  //keeps the beeping going
}
