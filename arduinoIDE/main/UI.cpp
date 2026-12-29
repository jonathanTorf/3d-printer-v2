#include "WString.h"
#include "UI.h"
#include "joystick.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Arduino.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
UI::UI() {}

const String functions[] = {"Print: [,]slt", "Home: [,]slt", "Move axis:[,]slt", "Hotend: [,]slt", "Unload: [,]slt", "Test EX: [,]slt"};

UI::begin() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("3D printer-V2");
  lcd.setCursor(0, 1);
  lcd.print("By Jonathan Torf");

  delay(1000);
  lcd.clear();
  lcd.print("3D printer-V2");
  lcd.setCursor(0, 1);
  // lcd.print("[>]select func");
}

UI::printFunction(int func) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(functions[func]);
}

int UI::selectFrom(String *options, int totalOptions, bool verticalSelect = true) { 
    int opt = 0; 
    
    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);
    lcd.print(options[opt]);

    while (true) {
        int move = jStick.reletiveDir(verticalSelect); 

        if (move != 0) {
            opt -= move;            
            if (opt < 0) opt = 0;
            if (opt >= totalOptions) opt = totalOptions - 1;
            Serial.println(opt);

            lcd.setCursor(0, 1);
            lcd.print("                ");
            lcd.setCursor(0, 1);
            lcd.print(options[opt]);

            while (jStick.reletiveDir(verticalSelect) != 0) { delay(50); }
        }

        if (jStick.reletiveDir(!verticalSelect) == 1) {
            while (jStick.reletiveDir(!verticalSelect) == 1) { delay(50); }
            return opt;
        }
        delay(50);
    }
}

int UI::selectInt(int start, int min, int max, int m, char* msg) {
  int val = start;
  while (jStick.getDirX() != 1) {
        val += jStick.getDirY() * 10;
        if (val < 0) val = 0;
        printB(msg);
        lcd.print(val);
        while (jStick.getDirY() != 0) delay(50);
        while (jStick.getDirY() == 0) {
          if (jStick.getDirX() == 1) break;
          if (jStick.getDirX() == -1) {
            Serial.println("Exiting selectInt function");
            return NULL;
          }
          delay(50);
        }
      }
  return val;
}

UI::printB(char* text) {
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print(text);
}
