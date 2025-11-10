#include "Arduino_LED_Matrix.h"
#include "welcome.h"

ArduinoLEDMatrix matrix;


void setup() {
  Serial.begin(115200);
  // you can also load frames at runtime, without stopping the refresh
  matrix.loadSequence(animation);
  matrix.begin();
  matrix.play(true);
}

void loop() {
}