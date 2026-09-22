#include "ScaleSelector.hpp"

ScaleSelector::ScaleSelector(ISensorCapture* newScale1Capture, ISensorCapture* newScale2Capture, ISensorCapture* newScale3Capture) {
  scale1Capture = newScale1Capture;
  scale2Capture = newScale2Capture;
  scale3Capture = newScale3Capture;
}

int ScaleSelector::GetCurrentScale() {
  int scale1Active = scale1Capture->GetSensorValue();
  int scale2Active = scale2Capture->GetSensorValue();
  int scale3Active = scale3Capture->GetSensorValue();

  if (scale1Active + scale2Active + scale3Active == 0) {
    return -1;
  }
  if (scale1Active == 1) {
    currentSelectedScale = 0;
  }
  if (scale2Active == 1) {
    currentSelectedScale = 1;
  }
  if (scale3Active == 1) {
    currentSelectedScale = 2;
  }

  return currentSelectedScale;
}
