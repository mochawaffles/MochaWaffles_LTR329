#ifndef MochaWaffles_LTR329_h
#define MochaWaffles_LTR329_h
#include <Arduino.h>
#include <Wire.h>

#define LTR329_ADDR 0x29
#define ALS_CONTR 0x80
#define ALS_MEAS_RATE 0x85
#define PART_ID 0x86
#define MANUFAC_ID 0x87
#define ALS_DATA_CH1_0 0x88
#define ALS_DATA_CH1_1 0x89
#define ALS_DATA_CH0_0 0x8A
#define ALS_DATA_CH0_1 0x8B
#define ALS_STATUS 0x8C

class MochaWaffles_LTR329{
 public:
  MochaWaffles_LTR329();
  void initialize();
  void set_gain(int gainx);
  uint8_t read_control();
  uint8_t read_part_id();
  uint8_t read_manufac_id();
  uint8_t read_status();
  uint8_t read_meas_rate();
  void get_data(uint16_t& ch1, uint16_t& ch0);
  void set_int_meas();
  
 private:
  uint8_t read_byte(uint8_t reg_addr);
};

#endif
