#include "SetupGestureSelector.hpp"

SetupGestureSelector::SetupGestureSelector(ISensorCapture* newScale1Capture, ISensorCapture* newScale2Capture, ISensorCapture* newScale3Capture) {
  scale1Capture = newScale1Capture;
  scale2Capture = newScale2Capture;
  scale3Capture = newScale3Capture;
}

bool SetupGestureSelector::IsActive() {
  return scale1Capture->GetSensorValue()
      && scale2Capture->GetSensorValue()
      && scale3Capture->GetSensorValue();
}
