# MochaWaffles LTR329
Arduino library for the LTR329-ALS optical sensor from Lite-On Inc. <br>
Easy to startup:
```
#include "MochaWaffles_LTR329.h"
MochaWaffles_LTR329 ltr = MochaWaffles_LTR329();

void setup() {
Serial.begin(9600);
ltr.initialize();
ltr.set_gain(1);
}
```


## Examples
- `read_ltr329.ino`: quick sketch to read ambient and infrared light data
