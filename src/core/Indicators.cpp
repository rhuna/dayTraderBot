#include "Indicators.h"

#include <stdexcept>

namespace Indicators
{
    double sma(const std::vector<Candle>& candles, int i, int period)
    {
        // Basic argument validation.
        if (period <= 0)
        {
            throw std::runtime_error("SMA period must be > 0");
        }

        if (i < period - 1)
        {
            throw std::runtime_error("Not enough candles for SMA");
        }

        double sum = 0.0;

        // Sum the last N closes, including index i.
        for (int j = i - period + 1; j <= i; ++j)
        {
            sum += candles[j].close;
        }

        return sum / static_cast<double>(period);
    }

    double ema(const std::vector<Candle>& candles, int i, int period)
    {
        if (period <= 0)
        {
            throw std::runtime_error("EMA period must be > 0");
        }

        if (i < period - 1)
        {
            throw std::runtime_error("Not enough candles for EMA");
        }

        // Standard EMA smoothing multiplier.
        const double k = 2.0 / (period + 1.0);

        // Seed the EMA using SMA of the first period.
        double currentEma = sma(candles, period - 1, period);

        // Then roll forward one candle at a time.
        for (int j = period; j <= i; ++j)
        {
            currentEma = (candles[j].close * k) + (currentEma * (1.0 - k));
        }

        return currentEma;
    }
}
