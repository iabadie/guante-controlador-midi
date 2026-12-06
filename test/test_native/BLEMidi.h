#ifndef BLEMIDI_FAKE_H
#define BLEMIDI_FAKE_H

#include <vector>
#include <string>
#include "Arduino.h"

class BLEMidiServerClass {
  public:
    bool connected = false;
    int lastNoteOnVelocity = -1;
    std::vector<std::string> log;

    void begin(const char*) {}
    bool isConnected() { return connected; }
    void noteOn(int, int note, int velocity) { lastNoteOnVelocity = velocity; log.push_back("on" + std::to_string(note)); }
    void noteOff(int, int note, int) { log.push_back("off" + std::to_string(note)); }
    void controlChange(int, int cc, int value) { log.push_back("cc" + std::to_string(cc) + "=" + std::to_string(value)); }

    void reset() { connected = false; log.clear(); lastNoteOnVelocity = -1; }
    int count(const std::string& s) const { int c = 0; for (auto& e : log) if (e == s) c++; return c; }
    int soundingCount() const {
      int on[128] = {0}; int total = 0;
      for (auto& e : log) {
        if (e.rfind("on", 0) == 0) { int n = std::stoi(e.substr(2)); if (!on[n]) { on[n] = 1; total++; } }
        else if (e.rfind("off", 0) == 0) { int n = std::stoi(e.substr(3)); if (on[n]) { on[n] = 0; total--; } }
      }
      return total;
    }
};

inline BLEMidiServerClass BLEMidiServer;

#endif // BLEMIDI_FAKE_H
