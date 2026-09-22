#ifndef SCALE_SELECTOR_HPP
#define SCALE_SELECTOR_HPP

#include "Modules/Capture/ISensorCapture.hpp"

// Decides which of the 3 scales is active based on 3 finger sensors, one
// per scale. Each finger sensor is received as an ISensorCapture, so any
// combination of Touch/Hall/etc. captures can be used interchangeably.
class ScaleSelector {
  private:
    ISensorCapture* scale1Capture;
    ISensorCapture* scale2Capture;
    ISensorCapture* scale3Capture;
    int currentSelectedScale = 0;

  public:
    ScaleSelector(ISensorCapture* scale1Capture, ISensorCapture* scale2Capture, ISensorCapture* scale3Capture);

    /**
     * @brief Returns the scale index (0-2) selected by whichever finger is
     * currently active. Returns -1 when no finger is active, meaning the
     * gate is closed and no note should be sent.
     */
    int GetCurrentScale();
};

#endif // SCALE_SELECTOR_HPP
