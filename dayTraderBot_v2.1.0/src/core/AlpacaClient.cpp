#include "AlpacaClient.h"

#include <QDateTime>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QUrlQuery>

AlpacaClient::AlpacaClient(QObject* parent)
    : QObject(parent)
{
}

void AlpacaClient::setCredentials(const QString& apiKey, const QString& apiSecret)
{
    m_apiKey = apiKey.trimmed();
    m_apiSecret = apiSecret.trimmed();
}

void AlpacaClient::setPaperTradingEnabled(bool enabled)
{
    m_paperTradingEnabled = enabled;
}

QString AlpacaClient::timeframeToAlpacaString(const QString& timeframe) const
{
    // Alpaca expects values like 1Min, 5Min, 15Min, 1Hour, 1Day.
    // We keep this helper tiny so the rest of the code can stay readable.
    return timeframe.trimmed().isEmpty() ? QString("1Min") : timeframe.trimmed();
}

QNetworkRequest AlpacaClient::makeDataRequest(const QUrl& url) const
{
    QNetworkRequest request(url);
    request.setRawHeader("APCA-API-KEY-ID", m_apiKey.toUtf8());
    request.setRawHeader("APCA-API-SECRET-KEY", m_apiSecret.toUtf8());
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    return request;
}

QNetworkRequest AlpacaClient::makeTradingRequest(const QUrl& url) const
{
    QNetworkRequest request(url);
    request.setRawHeader("APCA-API-KEY-ID", m_apiKey.toUtf8());
    request.setRawHeader("APCA-API-SECRET-KEY", m_apiSecret.toUtf8());
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    return request;
}

Candle AlpacaClient::parseBarObject(const QJsonObject& obj) const
{
    Candle candle;

    // Alpaca stock bar fields use short names:
    // t = timestamp, o = open, h = high, l = low, c = close, v = volume.
    candle.timestamp = obj.value("t").toString().toStdString();
    candle.open = obj.value("o").toDouble();
    candle.high = obj.value("h").toDouble();
    candle.low = obj.value("l").toDouble();
    candle.close = obj.value("c").toDouble();
    candle.volume = obj.value("v").toDouble();

    return candle;
}

void AlpacaClient::fetchRecentBars(const QString& symbol, const QString& timeframe, int limit)
{
    if (m_apiKey.isEmpty() || m_apiSecret.isEmpty())
    {
        emit requestFailed("Enter your Alpaca API key and secret first.");
        return;
    }

    QUrl url("https://data.alpaca.markets/v2/stocks/bars");
    QUrlQuery query;
    query.addQueryItem("symbols", symbol.trimmed().toUpper());
    query.addQueryItem("timeframe", timeframeToAlpacaString(timeframe));
    query.addQueryItem("limit", QString::number(limit));
    query.addQueryItem("feed", "iex");
    url.setQuery(query);

    QNetworkReply* reply = m_network.get(makeDataRequest(url));

    connect(reply, &QNetworkReply::finished, this, [this, reply, symbol]()
    {
        const QByteArray body = reply->readAll();

        if (reply->error() != QNetworkReply::NoError)
        {
            emit requestFailed("Failed to load Alpaca bars: " + reply->errorString());
            reply->deleteLater();
            return;
        }

        const QJsonDocument doc = QJsonDocument::fromJson(body);
        if (!doc.isObject())
        {
            emit requestFailed("Alpaca returned an unexpected historical-bars response.");
            reply->deleteLater();
            return;
        }

        const QJsonObject root = doc.object();
        const QJsonObject barsBySymbol = root.value("bars").toObject();
        const QJsonArray barsArray = barsBySymbol.value(symbol.trimmed().toUpper()).toArray();

        std::vector<Candle> bars;
        bars.reserve(static_cast<size_t>(barsArray.size()));

        for (const QJsonValue& value : barsArray)
        {
            if (value.isObject())
            {
                bars.push_back(parseBarObject(value.toObject()));
            }
        }

        emit recentBarsLoaded(bars);
        reply->deleteLater();
    });
}

void AlpacaClient::fetchLatestBar(const QString& symbol, const QString& timeframe)
{
    if (m_apiKey.isEmpty() || m_apiSecret.isEmpty())
    {
        emit requestFailed("Enter your Alpaca API key and secret first.");
        return;
    }

    QUrl url(QString("https://data.alpaca.markets/v2/stocks/%1/bars/latest").arg(symbol.trimmed().toUpper()));
    QUrlQuery query;
    query.addQueryItem("feed", "iex");
    // The latest endpoint does not require timeframe, but we keep the parameter on this function
    // because the rest of the GUI treats polling as tied to a chosen candle interval.
    Q_UNUSED(timeframe);
    url.setQuery(query);

    QNetworkReply* reply = m_network.get(makeDataRequest(url));

    connect(reply, &QNetworkReply::finished, this, [this, reply]()
    {
        const QByteArray body = reply->readAll();

        if (reply->error() != QNetworkReply::NoError)
        {
            emit requestFailed("Failed to poll latest Alpaca bar: " + reply->errorString());
            reply->deleteLater();
            return;
        }

        const QJsonDocument doc = QJsonDocument::fromJson(body);
        if (!doc.isObject())
        {
            emit requestFailed("Alpaca returned an unexpected latest-bar response.");
            reply->deleteLater();
            return;
        }

        const QJsonObject root = doc.object();
        const QJsonObject barObj = root.value("bar").toObject();

        if (barObj.isEmpty())
        {
            emit requestFailed("No latest bar was returned. Check the symbol and market session.");
            reply->deleteLater();
            return;
        }

        emit latestBarLoaded(parseBarObject(barObj));
        reply->deleteLater();
    });
}

void AlpacaClient::submitPaperOrder(const QString& symbol, int qty, const QString& side)
{
    if (!m_paperTradingEnabled)
    {
        emit requestFailed("Paper-trading submission is disabled in the GUI.");
        return;
    }

    if (m_apiKey.isEmpty() || m_apiSecret.isEmpty())
    {
        emit requestFailed("Enter your Alpaca API key and secret first.");
        return;
    }

    if (qty <= 0)
    {
        emit requestFailed("Quantity must be greater than zero.");
        return;
    }

    QUrl url("https://paper-api.alpaca.markets/v2/orders");
    QNetworkRequest request = makeTradingRequest(url);

    QJsonObject payload;
    payload.insert("symbol", symbol.trimmed().toUpper());
    payload.insert("qty", qty);
    payload.insert("side", side.toLower());
    payload.insert("type", "market");
    payload.insert("time_in_force", "day");

    QNetworkReply* reply = m_network.post(request, QJsonDocument(payload).toJson(QJsonDocument::Compact));

    connect(reply, &QNetworkReply::finished, this, [this, reply, symbol, qty, side]()
    {
        const QByteArray body = reply->readAll();

        if (reply->error() != QNetworkReply::NoError)
        {
            emit requestFailed("Order request failed: " + reply->errorString() + " | " + QString::fromUtf8(body));
            reply->deleteLater();
            return;
        }

        emit orderSubmitted(QString("Submitted %1 %2 share(s) of %3 to Alpaca paper trading.")
                            .arg(side.toUpper())
                            .arg(qty)
                            .arg(symbol.trimmed().toUpper()));
        reply->deleteLater();
    });
}
