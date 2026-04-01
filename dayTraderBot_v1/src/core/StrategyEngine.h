#pragma once

#include <vector>
#include "Candle.h"
#include "Signal.h"
#include "PatternDetector.h"

// StrategyEngine combines candles + pattern detection + trend confirmation
// into final buy/sell decisions.
class StrategyEngine
{
public:
    StrategyEngine();

    // Look at candle i and return a signal.
    Signal evaluate(const std::vector<Candle>& candles, int i) const;

private:
    PatternDetector detector;
};
