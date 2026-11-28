#pragma once
#include <string>
#include <cstdio>
#include <cmath>
#define A0 14
#define HIGH 1
#define LOW 0
#define OUTPUT 1
#define INPUT 0
#define INPUT_PULLUP 2
extern unsigned long g_ms; extern int g_adc; extern int g_pins[32]; extern int g_btn; extern int g_tone;
inline unsigned long millis() { return g_ms; }
inline void delay(unsigned long d) { g_ms += d; }
inline int analogRead(int) { return g_adc; }
inline void pinMode(int, int) {}
inline void digitalWrite(int p, int v) { g_pins[p] = v; }
inline int digitalRead(int p) { return p == 7 ? g_btn : LOW; }
inline void tone(int, unsigned int, unsigned long = 0) { g_tone = 1; }
inline void noTone(int) { g_tone = 0; }
struct SerialMock {
  std::string buf;
  void begin(long) {}
  void print(const char* s) { buf += s; }
  void print(unsigned long v) { buf += std::to_string(v); }
  void print(float v, int d) { char b[32]; snprintf(b, 32, "%.*f", d, v); buf += b; }
  void println(const char* s) { buf += s; buf += "\n"; }
};
extern SerialMock Serial;
