#include "SustainSelector.hpp"

SustainSelector::SustainSelector(ISensorCapture* newScale1Capture, ISensorCapture* newScale2Capture, ISensorCapture* newScale3Capture) {
  scale1Capture = newScale1Capture;
  scale2Capture = newScale2Capture;
  scale3Capture = newScale3Capture;
}

bool SustainSelector::IsSustainActive() {
  int activeCount = scale1Capture->GetSensorValue() + scale2Capture->GetSensorValue() + scale3Capture->GetSensorValue();
  return activeCount >= 2;
}
