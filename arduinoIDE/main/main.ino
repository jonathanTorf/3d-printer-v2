#include "printer.h"
#include "hotend.h"

printer printer;
hotend hotend(13, A4);

void setup() {
  Serial.begin(9600);
  printer.begin();
  // printer.selectFunction();

  // delay(5000);
  // hotend.waitForTemp(30);
}

void loop() {
  // hotend.updatePID(45);
  // Serial.println(hotend.getTemp());
  delay(100);
}