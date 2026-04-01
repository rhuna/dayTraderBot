#include "StrategyEngine.h"

#include <string>

#include "Indicators.h"

StrategyEngine::StrategyEngine()
{
    // No special setup needed right now.
}

Signal StrategyEngine::evaluate(const std::vector<Candle>& candles, int i) const
{
    // Start with the default signal, which means "do nothing".
    Signal signal;

    // Need enough candles to compute EMA20 safely.
    if (i < 20 || i >= static_cast<int>(candles.size()))
    {
        return signal;
    }

    const std::string pattern = detector.detectPattern(candles, i);
    const double ema20 = Indicators::ema(candles, i, 20);
    const double closePrice = candles[i].close;

    // Simple bullish rule:
    // - bullish reversal-ish pattern
    // - close above the 20 EMA, meaning we want some trend confirmation
    if ((pattern == "Bullish Engulfing" || pattern == "Hammer") && closePrice > ema20)
    {
        signal.type = SignalType::Buy;
        signal.reason = pattern + " above EMA20";
        signal.candleIndex = i;
        signal.price = closePrice;
        return signal;
    }

    // Simple bearish rule:
    // - bearish reversal-ish pattern
    // - close below the 20 EMA
    if ((pattern == "Bearish Engulfing" || pattern == "Shooting Star") && closePrice < ema20)
    {
        signal.type = SignalType::Sell;
        signal.reason = pattern + " below EMA20";
        signal.candleIndex = i;
        signal.price = closePrice;
        return signal;
    }

    return signal;
}
