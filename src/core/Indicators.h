#pragma once

#include <vector>
#include "Candle.h"

namespace Indicators
{
    // Simple moving average ending at candle index i.
    double sma(const std::vector<Candle>& candles, int i, int period);

    // Exponential moving average ending at candle index i.
    double ema(const std::vector<Candle>& candles, int i, int period);
}
