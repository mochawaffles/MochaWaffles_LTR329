/*
  MochaWaffles Library for LTR329 Optical Sensor
  Ch0 : Visible + Infrared 
  Ch1 : Infrared Only

  TODO: Have integration time and measurement rate be an input
*/
#include "MochaWaffles_LTR329.h"

MochaWaffles_LTR329 ltr = MochaWaffles_LTR329();

void setup() {
  Serial.begin(9600);
  // Initialize sensor
  ltr.initialize();
  // Set gain to 1x
  ltr.set_gain(1);
  // Set integration time and measurement rate
  ltr.set_int_meas();
}

void loop() {
  // Read Channels 1 and 0 and print to serial monitor
  uint16_t ch1, ch0;

  int status = ltr.read_status();

  // if status = 4, data registers have been refreshed. 
  if (status == 4){
    ltr.get_data(ch1, ch0);
    Serial.print(ch0);
    Serial.print('\t');
    Serial.println(ch1);
  }
}
