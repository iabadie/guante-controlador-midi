#ifndef ARDUINO_FAKE_H
#define ARDUINO_FAKE_H

// Minimal Arduino stand-in used ONLY by the native test build, so the
// Capture/Selector classes can be compiled and exercised on the host
// without real hardware. It is not used by the ESP32 firmware build.

#define INPUT 0
#define OUTPUT 1
#define HIGH 1
#define LOW 0

namespace fakearduino {
  int& pinState(int pin);
  void setPin(int pin, int value);
  unsigned long& millisState();
  void setMillis(unsigned long ms);
  void advanceMillis(unsigned long ms);
  void resetAll();
}

inline void pinMode(int, int) {}

inline int digitalRead(int pin) {
  return fakearduino::pinState(pin);
}

inline int analogRead(int pin) {
  return fakearduino::pinState(pin);
}

inline unsigned long millis() {
  return fakearduino::millisState();
}

#define constrain(amt, low, high) ((amt) < (low) ? (low) : ((amt) > (high) ? (high) : (amt)))
#define abs(x) ((x) > 0 ? (x) : -(x))

inline long map(long x, long in_min, long in_max, long out_min, long out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

// Bare-bones String/Serial, only enough to compile the "invalid port" log
// line in HallSensorCapture/TouchSensorCapture. Tests don't inspect output.
class String {
  public:
    String() {}
    String(const char*) {}
    String(int) {}
    String operator+(const String&) const { return String(); }
};

inline String operator+(const char*, const String&) { return String(); }

class FakeSerialStream {
  public:
    template<typename T> void println(const T&) {}
    void println() {}
};

inline FakeSerialStream Serial;

#endif // ARDUINO_FAKE_H
