#ifndef SUSTAIN_SELECTOR_HPP
#define SUSTAIN_SELECTOR_HPP

#include "Modules/Capture/ISensorCapture.hpp"

// Sustain gesture: active if and only if 2 or more of the 3 scale-finger
// touch sensors are pressed at the same time. Receives the same 3
// ISensorCapture instances used by ScaleSelector.
class SustainSelector {
  private:
    ISensorCapture* scale1Capture;
    ISensorCapture* scale2Capture;
    ISensorCapture* scale3Capture;

  public:
    SustainSelector(ISensorCapture* scale1Capture, ISensorCapture* scale2Capture, ISensorCapture* scale3Capture);
    bool IsSustainActive();
};

#endif // SUSTAIN_SELECTOR_HPP
