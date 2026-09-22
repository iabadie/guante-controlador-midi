#include "Arduino.h"

namespace fakearduino {

int& pinState(int pin) {
  static int values[64] = {0};
  if (pin < 0 || pin >= 64) pin = 0;
  return values[pin];
}

void setPin(int pin, int value) {
  pinState(pin) = value;
}

unsigned long& millisState() {
  static unsigned long value = 0;
  return value;
}

void setMillis(unsigned long ms) {
  millisState() = ms;
}

void advanceMillis(unsigned long ms) {
  millisState() += ms;
}

void resetAll() {
  for (int i = 0; i < 64; i++) {
    pinState(i) = 0;
  }
  millisState() = 0;
}

} // namespace fakearduino
