#pragma once

#include <string>

// Trade stores one simulated trade.
//
// Why store this separately from Signal?
// A signal is just an idea from the strategy.
// A trade is the actual simulated position created from that idea.
// One signal may become a trade, be ignored, or be filtered out.
struct Trade
{
    std::string entryTime;
    std::string exitTime;

    double entryPrice = 0.0;
    double exitPrice = 0.0;

    int quantity = 0;

    bool isLong = true;
    bool isOpen = false;

    double pnl = 0.0;

    std::string entryReason;
    std::string exitReason;
};
