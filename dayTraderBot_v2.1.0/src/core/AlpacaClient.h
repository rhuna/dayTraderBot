#pragma once

#include <QObject>
#include <QNetworkAccessManager>
#include <QString>
#include <vector>

#include "Candle.h"

// AlpacaClient is a small wrapper around Alpaca's HTTP APIs.
//
// What this class does:
// 1. Downloads recent bars so the chart can be initialized from live market data.
// 2. Polls for the latest bar so the GUI can keep updating.
// 3. Optionally submits paper orders to Alpaca's paper trading endpoint.
//
// Why this is separate from MainWindow:
// Networking code gets noisy fast. Keeping it in its own class makes the GUI easier
// to read and easier to debug.
class AlpacaClient : public QObject
{
    Q_OBJECT

public:
    explicit AlpacaClient(QObject* parent = nullptr);

    void setCredentials(const QString& apiKey, const QString& apiSecret);
    void setPaperTradingEnabled(bool enabled);

    // Request a small historical bar window so the chart has context.
    // Example symbol: AAPL
    // Example timeframe: 1Min
    void fetchRecentBars(const QString& symbol, const QString& timeframe, int limit);

    // Request the latest completed bar for the symbol.
    void fetchLatestBar(const QString& symbol, const QString& timeframe);

    // Submit a paper order to Alpaca's paper endpoint.
    // side should be "buy" or "sell".
    void submitPaperOrder(const QString& symbol, int qty, const QString& side);

signals:
    void recentBarsLoaded(const std::vector<Candle>& bars);
    void latestBarLoaded(const Candle& bar);
    void orderSubmitted(const QString& summary);
    void requestFailed(const QString& message);

private:
    QNetworkRequest makeDataRequest(const QUrl& url) const;
    QNetworkRequest makeTradingRequest(const QUrl& url) const;
    Candle parseBarObject(const QJsonObject& obj) const;
    QString timeframeToAlpacaString(const QString& timeframe) const;

    QNetworkAccessManager m_network;
    QString m_apiKey;
    QString m_apiSecret;
    bool m_paperTradingEnabled = true;
};
