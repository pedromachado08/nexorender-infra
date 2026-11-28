#pragma once
#include "Arduino.h"
struct LiquidCrystal {
  std::string l[2]; int row = 0;
  LiquidCrystal(int, int, int, int, int, int) {}
  void begin(int, int) {}
  void clear() { l[0] = l[1] = ""; row = 0; }
  void setCursor(int, int r) { row = r; }
  void print(const char* s) { l[row] += s; }
  void print(float v, int d) { char b[32]; snprintf(b, 32, "%.*f", d, v); l[row] += b; }
};
