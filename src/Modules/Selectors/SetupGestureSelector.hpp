#ifndef SETUP_GESTURE_SELECTOR_HPP
#define SETUP_GESTURE_SELECTOR_HPP

#include "Modules/Capture/ISensorCapture.hpp"

// Boot gesture used to enter setup/config mode: the 3 scale-finger touch
// sensors pressed at the same time. Receives the same 3 ISensorCapture
// instances used by ScaleSelector/SustainSelector.
class SetupGestureSelector {
  private:
    ISensorCapture* scale1Capture;
    ISensorCapture* scale2Capture;
    ISensorCapture* scale3Capture;

  public:
    SetupGestureSelector(ISensorCapture* scale1Capture, ISensorCapture* scale2Capture, ISensorCapture* scale3Capture);
    bool IsActive();
};

#endif // SETUP_GESTURE_SELECTOR_HPP
