#include "CandleChartWidget.h"

#include <QPainter>
#include <algorithm>
#include <cmath>

CandleChartWidget::CandleChartWidget(QWidget* parent)
    : QWidget(parent)
{
    // Give the chart a sensible minimum size so the candlesticks are visible.
    setMinimumSize(900, 450);
}

void CandleChartWidget::setCandles(const std::vector<Candle>& candles)
{
    m_candles = candles;

    // update() tells Qt to schedule a repaint.
    update();
}

void CandleChartWidget::setSignals(const std::vector<Signal> &signalList)
{
    m_signals = signalList;
    update();
}

void CandleChartWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // Dark background makes the chart easier to read.
    painter.fillRect(rect(), QColor(20, 20, 20));

    if (m_candles.empty())
    {
        painter.setPen(Qt::white);
        painter.drawText(rect(), Qt::AlignCenter, "Load a CSV file to display candlesticks");
        return;
    }

    // Find the min and max prices so we can map prices to screen positions.
    double minPrice = m_candles.front().low;
    double maxPrice = m_candles.front().high;

    for (const auto& candle : m_candles)
    {
        minPrice = std::min(minPrice, candle.low);
        maxPrice = std::max(maxPrice, candle.high);
    }

    const int leftPadding = 50;
    const int rightPadding = 20;
    const int topPadding = 20;
    const int bottomPadding = 30;

    const double drawableWidth = width() - leftPadding - rightPadding;
    const double drawableHeight = height() - topPadding - bottomPadding;
    const int candleCount = static_cast<int>(m_candles.size());

    // Give each candle a slice of horizontal space.
    const double candleSlotWidth = drawableWidth / std::max(1, candleCount);

    auto priceToY = [&](double price)
    {
        // Convert a market price to a vertical pixel.
        // Higher prices should be nearer the top of the chart.
        const double normalized = (price - minPrice) / ((maxPrice - minPrice) + 1e-9);
        return topPadding + (1.0 - normalized) * drawableHeight;
    };

    // Draw a border around the plotting area.
    painter.setPen(QColor(80, 80, 80));
    painter.drawRect(leftPadding, topPadding, static_cast<int>(drawableWidth), static_cast<int>(drawableHeight));

    for (int i = 0; i < candleCount; ++i)
    {
        const Candle& candle = m_candles[i];

        const double xCenter = leftPadding + i * candleSlotWidth + candleSlotWidth / 2.0;
        const double yHigh = priceToY(candle.high);
        const double yLow = priceToY(candle.low);
        const double yOpen = priceToY(candle.open);
        const double yClose = priceToY(candle.close);

        const bool bullish = candle.close >= candle.open;
        const QColor candleColor = bullish ? QColor(0, 200, 0) : QColor(200, 0, 0);

        painter.setPen(candleColor);

        // Wick line.
        painter.drawLine(QPointF(xCenter, yHigh), QPointF(xCenter, yLow));

        // Candle body.
        const double bodyLeft = xCenter - candleSlotWidth * 0.30;
        const double bodyTop = std::min(yOpen, yClose);
        const double bodyHeight = std::max(2.0, std::fabs(yClose - yOpen));
        const double bodyWidth = candleSlotWidth * 0.60;

        QRectF bodyRect(bodyLeft, bodyTop, bodyWidth, bodyHeight);
        painter.fillRect(bodyRect, candleColor);
        painter.drawRect(bodyRect);
    }

    // Signal markers are drawn last so they appear on top of candles.
    painter.setPen(Qt::yellow);
    painter.setBrush(Qt::yellow);

    for (const auto& signal : m_signals)
    {
        if (signal.candleIndex < 0 || signal.candleIndex >= candleCount)
        {
            continue;
        }

        const double xCenter = leftPadding + signal.candleIndex * candleSlotWidth + candleSlotWidth / 2.0;
        const double y = priceToY(signal.price);

        painter.drawEllipse(QPointF(xCenter, y), 4.0, 4.0);
    }
}
