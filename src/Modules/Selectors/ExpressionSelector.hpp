#ifndef EXPRESSION_SELECTOR_HPP
#define EXPRESSION_SELECTOR_HPP

#include "Modules/Capture/IMotionCapture.hpp"

// Turns the raw gyroscope roll angle (IMotionCapture) into a 0-127
// expression value.
class ExpressionSelector {
  private:
    IMotionCapture* motionCapture;
    float minRange = -15;
    float maxRange = 20;
    float filteredPitch = 0.0f;
    // Starts far outside the valid 0-127 range (not just -1) so the very
    // first reading always clears the "< 2 = ignore" quiet zone below,
    // even when it computes to 0.
    int lastExpression = -1000;

  public:
    ExpressionSelector(IMotionCapture& motionCapture);
    void SetRange(float min, float max);
    int GetExpression();
};

#endif // EXPRESSION_SELECTOR_HPP
