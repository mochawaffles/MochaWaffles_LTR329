#include "MochaWaffles_LTR329.h"

MochaWaffles_LTR329::MochaWaffles_LTR329() {
  Wire.begin();
}


uint8_t MochaWaffles_LTR329::read_byte(uint8_t reg_addr){
  Wire.beginTransmission(LTR329_ADDR);  
  Wire.write(reg_addr);
  Wire.endTransmission(false);
  Wire.requestFrom(LTR329_ADDR, 1);
  return Wire.read();
}

uint8_t MochaWaffles_LTR329::read_part_id() {
  /* Default value: 10100000*/
  return read_byte(PART_ID);
}

uint8_t MochaWaffles_LTR329::read_control() {
  return read_byte(ALS_CONTR);
}

uint8_t MochaWaffles_LTR329::read_manufac_id() {
  /* Default value: 00000101 */
  return read_byte(MANUFAC_ID);
}

uint8_t MochaWaffles_LTR329::read_status() {
  /* check if data registers are populated and ready to read */
  return read_byte(ALS_STATUS) & 0x04;
}

uint8_t MochaWaffles_LTR329::read_meas_rate() {
  /* read integration time and measurement rate */
  return read_byte(ALS_MEAS_RATE);
}
void MochaWaffles_LTR329::initialize() {
  /* Initialize sensor */
  delay(100);
  Wire.beginTransmission(LTR329_ADDR);
  Wire.write(ALS_CONTR);
  Wire.write(0x01); // set gain
  Wire.endTransmission();
  delay(10);
}

void MochaWaffles_LTR329::set_gain(int gainx){
  // Set LTR329 gain value
  Wire.beginTransmission(LTR329_ADDR);
  Wire.write(ALS_CONTR);
  switch (gainx){
    case 1: 
      Wire.write(0x01);
    case 2:
      Wire.write(0x05);
    case 4: 
      Wire.write(0x09);
    case 8:
      Wire.write(0x0D);
    case 48: 
      Wire.write(0x19);
    case 96:
      Wire.write(0x1D);
  }

  Wire.endTransmission();
  delay(10);
}

void MochaWaffles_LTR329::set_int_meas() {
  /* Set integration time and measurement rate */
  Wire.beginTransmission(LTR329_ADDR);
  Wire.write(ALS_MEAS_RATE);
  Wire.write(0x02);
  Wire.endTransmission();
}

void MochaWaffles_LTR329::get_data(uint16_t& ALS_CH1_ADC_Data, uint16_t& ALS_CH0_ADC_Data) {
  /* Read data registers to return Visible + IR and IR data */
  uint16_t ch1_0 = read_byte(ALS_DATA_CH1_0);
  uint16_t ch1_1 = read_byte(ALS_DATA_CH1_1);

  uint16_t ch0_0 = read_byte(ALS_DATA_CH0_0);
  uint16_t ch0_1 = read_byte(ALS_DATA_CH0_1);

  ALS_CH1_ADC_Data = (ch1_1 << 8) | ch1_0;
  ALS_CH0_ADC_Data = (ch0_1 << 8) | ch0_0;
}
