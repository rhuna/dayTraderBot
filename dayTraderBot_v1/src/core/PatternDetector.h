#pragma once

#include <string>
#include <vector>
#include "Candle.h"

// PatternDetector looks at one candle or a small sequence of candles and tries
// to name a classic candlestick pattern.
class PatternDetector
{
public:
    // Returns the strongest supported pattern at index i.
    // Returns "None" when nothing matches.
    std::string detectPattern(const std::vector<Candle>& candles, int i) const;

private:
    bool isBullishEngulfing(const std::vector<Candle>& candles, int i) const;
    bool isBearishEngulfing(const std::vector<Candle>& candles, int i) const;
    bool isHammer(const Candle& candle) const;
    bool isShootingStar(const Candle& candle) const;
    bool isDoji(const Candle& candle) const;
};
