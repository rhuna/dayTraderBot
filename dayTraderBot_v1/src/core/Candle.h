#pragma once

#include <string>

// Candle represents one OHLCV bar.
//
// Why this struct exists:
// A candlestick chart is built from repeated time buckets.
// Each bucket stores:
// - the first traded price in that interval (open)
// - the highest traded price (high)
// - the lowest traded price (low)
// - the last traded price (close)
// - the amount traded (volume)
//
// Example:
// If this is a 1-minute candle, then these values summarize exactly one minute
// of market activity.
struct Candle
{
    // Human-readable timestamp for the candle.
    // Example: "2026-04-01 09:30:00"
    std::string timestamp;

    // First traded price in the candle interval.
    double open = 0.0;

    // Highest traded price seen during the interval.
    double high = 0.0;

    // Lowest traded price seen during the interval.
    double low = 0.0;

    // Final traded price in the interval.
    double close = 0.0;

    // Total traded volume in the interval.
    double volume = 0.0;
};
