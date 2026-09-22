#ifndef EXPRESSION_SELECTOR_HPP
#define EXPRESSION_SELECTOR_HPP

#include "Modules/Capture/MotionCapture.hpp"

// Turns the raw gyroscope roll angle (MotionCapture) into a 0-127
// expression value.
class ExpressionSelector {
  private:
    MotionCapture* motionCapture;
    float filteredPitch = 0.0f;
    int lastExpression = -1;

  public:
    ExpressionSelector(MotionCapture& motionCapture);
    int GetExpression();
};

#endif // EXPRESSION_SELECTOR_HPP
