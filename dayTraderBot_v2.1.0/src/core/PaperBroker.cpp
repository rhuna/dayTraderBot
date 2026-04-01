#include "PaperBroker.h"

void PaperBroker::onSignal(const Signal& signal, const Candle& candle)
{
    // Ignore non-actions.
    if (signal.type == SignalType::None)
    {
        return;
    }

    // This simple demo allows only one open trade at a time.
    // That keeps the behavior easy to understand for a first version.
    for (const auto& trade : trades)
    {
        if (trade.isOpen)
        {
            return;
        }
    }

    Trade trade;
    trade.entryTime = candle.timestamp;
    trade.entryPrice = signal.price;
    trade.quantity = 100;
    trade.isLong = (signal.type == SignalType::Buy);
    trade.isOpen = true;
    trade.entryReason = signal.reason;

    trades.push_back(trade);
}

void PaperBroker::updateOpenTrade(const Candle& candle)
{
    for (auto& trade : trades)
    {
        if (!trade.isOpen)
        {
            continue;
        }

        if (trade.isLong)
        {
            const double stopPrice = trade.entryPrice - stopLossDistance;
            const double targetPrice = trade.entryPrice + takeProfitDistance;

            // For a long trade:
            // - if candle low reaches stop, we assume the stop was hit
            // - else if candle high reaches target, we assume target was hit
            if (candle.low <= stopPrice)
            {
                trade.exitTime = candle.timestamp;
                trade.exitPrice = stopPrice;
                trade.isOpen = false;
                trade.exitReason = "Stop loss hit";
                trade.pnl = (trade.exitPrice - trade.entryPrice) * trade.quantity;
                realizedPnL += trade.pnl;
            }
            else if (candle.high >= targetPrice)
            {
                trade.exitTime = candle.timestamp;
                trade.exitPrice = targetPrice;
                trade.isOpen = false;
                trade.exitReason = "Take profit hit";
                trade.pnl = (trade.exitPrice - trade.entryPrice) * trade.quantity;
                realizedPnL += trade.pnl;
            }
        }
        else
        {
            const double stopPrice = trade.entryPrice + stopLossDistance;
            const double targetPrice = trade.entryPrice - takeProfitDistance;

            // For a short trade, profit happens when price moves down.
            if (candle.high >= stopPrice)
            {
                trade.exitTime = candle.timestamp;
                trade.exitPrice = stopPrice;
                trade.isOpen = false;
                trade.exitReason = "Stop loss hit";
                trade.pnl = (trade.entryPrice - trade.exitPrice) * trade.quantity;
                realizedPnL += trade.pnl;
            }
            else if (candle.low <= targetPrice)
            {
                trade.exitTime = candle.timestamp;
                trade.exitPrice = targetPrice;
                trade.isOpen = false;
                trade.exitReason = "Take profit hit";
                trade.pnl = (trade.entryPrice - trade.exitPrice) * trade.quantity;
                realizedPnL += trade.pnl;
            }
        }
    }
}

const std::vector<Trade>& PaperBroker::getTrades() const
{
    return trades;
}

double PaperBroker::getRealizedPnL() const
{
    return realizedPnL;
}
