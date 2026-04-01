#pragma once

#include <QCheckBox>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QTimer>
#include <vector>

#include "../core/AlpacaClient.h"
#include "../core/Candle.h"
#include "../core/PaperBroker.h"
#include "../core/Signal.h"
#include "../core/StrategyEngine.h"
#include "CandleChartWidget.h"

// MainWindow ties the GUI to the trading logic.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onLoadCsvClicked();
    void onRunBacktestClicked();
    void onLoadAlpacaBarsClicked();
    void onStartLivePollingClicked();
    void onStopLivePollingClicked();
    void onPaperBuyClicked();
    void onPaperSellClicked();
    void onLivePollTimerTimeout();
    void onRecentBarsLoaded(const std::vector<Candle>& bars);
    void onLatestBarLoaded(const Candle& bar);
    void onOrderSubmitted(const QString& summary);
    void onRequestFailed(const QString& message);

private:
    void refreshTradeTable();
    void refreshChartAndLabels();
    void applyStrategyToNewestCandle();
    void updateAlpacaCredentials();

    CandleChartWidget* chartWidget = nullptr;
    QLabel* latestSignalLabel = nullptr;
    QLabel* pnlLabel = nullptr;
    QLabel* statusLabel = nullptr;
    QPushButton* loadCsvButton = nullptr;
    QPushButton* runBacktestButton = nullptr;
    QPushButton* loadAlpacaBarsButton = nullptr;
    QPushButton* startLivePollingButton = nullptr;
    QPushButton* stopLivePollingButton = nullptr;
    QPushButton* paperBuyButton = nullptr;
    QPushButton* paperSellButton = nullptr;
    QTableWidget* tradeTable = nullptr;

    QLineEdit* apiKeyEdit = nullptr;
    QLineEdit* apiSecretEdit = nullptr;
    QLineEdit* symbolEdit = nullptr;
    QLineEdit* timeframeEdit = nullptr;
    QSpinBox* quantitySpinBox = nullptr;
    QSpinBox* pollIntervalSpinBox = nullptr;
    QSpinBox* historyLimitSpinBox = nullptr;
    QCheckBox* autoSubmitOrdersCheckBox = nullptr;

    QTimer livePollTimer;
    AlpacaClient alpacaClient;

    std::vector<Candle> candles;
    std::vector<Signal> signalHistory;

    StrategyEngine strategy;
    PaperBroker broker;
};
