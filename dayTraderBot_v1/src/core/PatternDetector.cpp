#include "PatternDetector.h"

#include <algorithm>
#include <cmath>

std::string PatternDetector::detectPattern(const std::vector<Candle>& candles, int i) const
{
    // Defensive check.
    // If the caller gives us an invalid index, we refuse to read invalid memory.
    if (i < 0 || i >= static_cast<int>(candles.size()))
    {
        return "None";
    }

    // Check two-candle patterns first because they usually carry more meaning
    // than a single-candle indecision shape.
    if (isBullishEngulfing(candles, i))
    {
        return "Bullish Engulfing";
    }

    if (isBearishEngulfing(candles, i))
    {
        return "Bearish Engulfing";
    }

    // Single-candle checks only need the current candle.
    const Candle& c = candles[i];

    if (isHammer(c))
    {
        return "Hammer";
    }

    if (isShootingStar(c))
    {
        return "Shooting Star";
    }

    if (isDoji(c))
    {
        return "Doji";
    }

    return "None";
}

bool PatternDetector::isBullishEngulfing(const std::vector<Candle>& candles, int i) const
{
    // Need one candle before the current candle.
    if (i <= 0)
    {
        return false;
    }

    const Candle& prev = candles[i - 1];
    const Candle& curr = candles[i];

    // Previous candle should close below its open.
    const bool previousWasBearish = prev.close < prev.open;

    // Current candle should close above its open.
    const bool currentIsBullish = curr.close > curr.open;

    // A simple engulfing-body rule:
    // - current open below previous close
    // - current close above previous open
    // This focuses on the real body rather than the entire high/low range.
    const bool currentBodyEngulfsPreviousBody =
        (curr.open < prev.close) && (curr.close > prev.open);

    return previousWasBearish && currentIsBullish && currentBodyEngulfsPreviousBody;
}

bool PatternDetector::isBearishEngulfing(const std::vector<Candle>& candles, int i) const
{
    if (i <= 0)
    {
        return false;
    }

    const Candle& prev = candles[i - 1];
    const Candle& curr = candles[i];

    const bool previousWasBullish = prev.close > prev.open;
    const bool currentIsBearish = curr.close < curr.open;
    const bool currentBodyEngulfsPreviousBody =
        (curr.open > prev.close) && (curr.close < prev.open);

    return previousWasBullish && currentIsBearish && currentBodyEngulfsPreviousBody;
}

bool PatternDetector::isHammer(const Candle& candle) const
{
    // Body size is the distance between open and close.
    const double body = std::fabs(candle.close - candle.open);

    // Upper wick goes from the top of the body to the candle high.
    const double upperWick = candle.high - std::max(candle.open, candle.close);

    // Lower wick goes from the candle low to the bottom of the body.
    const double lowerWick = std::min(candle.open, candle.close) - candle.low;

    // A hammer is usually described as:
    // - small body
    // - long lower wick
    // - little upper wick
    // We use ratios instead of absolute numbers so the logic scales better
    // across instruments with different prices.
    return (body > 0.0) && (lowerWick >= body * 2.0) && (upperWick <= body * 0.5);
}

bool PatternDetector::isShootingStar(const Candle& candle) const
{
    const double body = std::fabs(candle.close - candle.open);
    const double upperWick = candle.high - std::max(candle.open, candle.close);
    const double lowerWick = std::min(candle.open, candle.close) - candle.low;

    // Rough mirror image of the hammer.
    return (body > 0.0) && (upperWick >= body * 2.0) && (lowerWick <= body * 0.5);
}

bool PatternDetector::isDoji(const Candle& candle) const
{
    const double range = candle.high - candle.low;

    // Reject impossible or flat candles.
    if (range <= 0.0)
    {
        return false;
    }

    const double body = std::fabs(candle.close - candle.open);

    // If the body is 10% or less of the full candle range, we treat it as doji-like.
    return (body / range) <= 0.10;
}
