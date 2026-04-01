#pragma once

#include <string>

// SignalType tells the rest of the program what the strategy wants to do.
enum class SignalType
{
    None,
    Buy,
    Sell
};

// Signal packages a strategy decision.
//
// Why not just return a string like "BUY"?
// Because a structured type is easier to display in the GUI, log to disk,
// inspect in a debugger, and extend later.
struct Signal
{
    // Buy, Sell, or no action.
    SignalType type = SignalType::None;

    // Human-readable explanation.
    // Example: "Bullish Engulfing above EMA20"
    std::string reason;

    // Index of the candle where the signal occurred.
    int candleIndex = -1;

    // Suggested execution price.
    // In this demo we simply use the candle close.
    double price = 0.0;
};
