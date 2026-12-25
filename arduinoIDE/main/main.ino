#include "printer.h"
#include "hotend.h"

printer printer;
hotend hotend(13, A4);

void setup() {
  Serial.begin(9600);
  printer.begin();

  // delay(5000);
  // hotend.waitForTemp(30);
}

void loop() {
  printer.selectFunction();
  // hotend.updatePID(190);
  // Serial.println(hotend.getTemp());
  if (false) {
    Serial.print("Limit swithes: ");
    Serial.print(digitalRead(lsx));
    Serial.print(digitalRead(lsy));
    Serial.println(digitalRead(lsz));
  }
  delay(100);
}