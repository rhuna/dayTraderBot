#pragma once

#include <vector>

#include "Candle.h"
#include "Signal.h"
#include "Trade.h"

// PaperBroker simulates entries/exits without sending real orders anywhere.
class PaperBroker
{
public:
    void onSignal(const Signal& signal, const Candle& candle);
    void updateOpenTrade(const Candle& candle);

    const std::vector<Trade>& getTrades() const;
    double getRealizedPnL() const;

private:
    std::vector<Trade> trades;
    double realizedPnL = 0.0;

    // Fixed demo risk model.
    // In a real system these should be configurable and probably volatility-based.
    double stopLossDistance = 0.50;
    double takeProfitDistance = 1.00;
};
