#include "Arduino.h"
#include "hotend.h"
#include "UI.h"

extern const bool disableHotEnd;

const float ADC_REFERENCE_VOLTAGE = 5.0;
const float ADC_MAX_VALUE = 1023.0;

const float FIXED_RESISTOR = 4700.0;
const float THERMISTOR_NOMINAL = 100000.0;
const float THERMISTOR_BETA = 3950.0;
const float NOMINAL_TEMPERATURE = 298.15;

const int minTemp = 10;
const int maxTemp = 200;

UI heui;

hotend::hotend(int hep, int tp) {
  hotendPin = hep;
  thermistorPin = tp;
  pinMode(hotendPin, OUTPUT);
  analogWrite(hotendPin, 0);
}

float hotend::getTemp() {
    int adc = analogRead(thermistorPin);
    float voltage = adc * ADC_REFERENCE_VOLTAGE / ADC_MAX_VALUE;
    float resistance = FIXED_RESISTOR * voltage / (ADC_REFERENCE_VOLTAGE - voltage);
    float temperatureK = 1.0 / (1.0 / NOMINAL_TEMPERATURE + log(resistance / THERMISTOR_NOMINAL) / THERMISTOR_BETA);
    float temperatureC = temperatureK - 273.15;
    return temperatureC;
}

void hotend::updatePID(int sp = -1) {
  if (disableHotEnd) return;
  if (sp == -1) sp = targetTemp;
  float currantTime = millis() / 1000.0;
  float currantTemp = getTemp();
  float error = sp - currantTemp;
  float elapsedTime = currantTime - lastTime;
  int out = 0;
  float rateError = 0;

  if (currantTemp < 0 || currantTemp > 350) {
    Serial.print("currantTemp is outside valid range, skipping PID itiration: ");
    Serial.println(currantTemp);
    delay(100);
    return;
  }

  if (error * lastError < 0) cumError = 0;
  else cumError += error * elapsedTime;
    
  if (elapsedTime > 0) {
      rateError = (error - lastError) / elapsedTime;
      out = error * kp + cumError * ki + rateError * kd;

      out = constrain(out, 0, 255);
      // analogWrite(hotendPin, out);
      int time = out * 5;
      if (time > 0) {
        digitalWrite(hotendPin, HIGH);
        delay(time);
      }
      digitalWrite(hotendPin, LOW);
      delay(255 * 5 - time);
  }

  lastError = error;
  lastTime = currantTime;

  Serial.print("Time: ");
  Serial.print(currantTime);
  Serial.print(", Currant temp: ");
  Serial.print(currantTemp);
  Serial.print(" / ");
  Serial.print(sp);
  Serial.print(", out: ");
  Serial.print(out);
  Serial.print(", p: ");
  Serial.print(error * kp);
  Serial.print(", i: ");
  Serial.print(cumError * ki);
  Serial.print(", d: ");
  Serial.println(rateError * kd);
}

void hotend::waitForTemp(int temp) {
  targetTemp = temp;
  if (disableHotEnd) {
    Serial.println("Hotend disabled");
    return;
  }
  float currantTemp = getTemp();
  int lastTemp = 0;

  Serial.print("Waiting for temp: ");
  Serial.println(temp);
  for (int i = 0; i < 1; i++) { //repeat twise to account for the overshoot and end on a more stable state
    while (true) {
      currantTemp = getTemp();
      if (temp <= 0 && currantTemp <= 50) break;
      if ((int)currantTemp == (int)lastTemp && ((int)currantTemp == (int)temp - 1 || (int)currantTemp == (int)temp)) break;
      updatePID(temp);
      lastTemp = currantTemp;

      char tempStr[7];
      char P[17];
      dtostrf(currantTemp, 1, 1, tempStr);
      snprintf(P, sizeof(P), "HE: %s/%d", tempStr, temp);
      heui.printB(P);
    }
  }
  heui.printB("");
  Serial.print("Target temp acheaved, target: ");
  Serial.print(temp);
  Serial.print(", currant: ");
  Serial.println(currantTemp);
}

void hotend::checkDif(int dif) {
  if (getTemp() < targetTemp - dif) waitForTemp(targetTemp);
}