#include "ExpressionSelector.hpp"
#include "Arduino.h"

ExpressionSelector::ExpressionSelector(IMotionCapture& newMotionCapture) {
  motionCapture = &newMotionCapture;
}

void ExpressionSelector::SetRange(float min, float max) {
  minRange = min;
  maxRange = max;
}

int ExpressionSelector::GetExpression()
{
    float pitch = motionCapture->getAngleY();

    filteredPitch =
        filteredPitch * 0.95f +
        pitch * 0.05f;
    int expression = map(
        (int)filteredPitch,
        (int)minRange,
          (int)maxRange,
          0,
          127
    );

    expression = constrain(
        expression,
        0,
        127
    );

    if(expression < 5)
        expression = 0;

    if(abs(expression - lastExpression) < 2)
        return lastExpression;

    lastExpression = expression;
    return expression;
}
