#pragma once

#include <QWidget>
#include <vector>

#include "../core/Candle.h"
#include "../core/Signal.h"

// CandleChartWidget is a custom Qt widget that draws candlesticks and signal markers.
class CandleChartWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CandleChartWidget(QWidget* parent = nullptr);

    void setCandles(const std::vector<Candle>& candles);
    void setSignals(const std::vector<Signal>& signalList);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    std::vector<Candle> m_candles;
    std::vector<Signal> m_signals;
};
