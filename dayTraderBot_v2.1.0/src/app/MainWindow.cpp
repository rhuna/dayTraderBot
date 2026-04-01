#include "MainWindow.h"

#include <QFileDialog>
#include <QFormLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QString>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>
#include <exception>

#include "../data/CsvLoader.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    chartWidget = new CandleChartWidget(this);
    latestSignalLabel = new QLabel("Latest Signal: None", this);
    pnlLabel = new QLabel("Realized P&L: 0.00", this);
    statusLabel = new QLabel("Status: Ready", this);

    loadCsvButton = new QPushButton("Load CSV", this);
    runBacktestButton = new QPushButton("Run Backtest", this);
    loadAlpacaBarsButton = new QPushButton("Load Alpaca Bars", this);
    startLivePollingButton = new QPushButton("Start Live Polling", this);
    stopLivePollingButton = new QPushButton("Stop Live Polling", this);
    paperBuyButton = new QPushButton("Paper Buy", this);
    paperSellButton = new QPushButton("Paper Sell", this);

    apiKeyEdit = new QLineEdit(this);
    apiSecretEdit = new QLineEdit(this);
    symbolEdit = new QLineEdit("AAPL", this);
    timeframeEdit = new QLineEdit("1Min", this);
    quantitySpinBox = new QSpinBox(this);
    pollIntervalSpinBox = new QSpinBox(this);
    historyLimitSpinBox = new QSpinBox(this);
    autoSubmitOrdersCheckBox = new QCheckBox("Auto-submit Alpaca paper orders when the strategy fires", this);

    apiSecretEdit->setEchoMode(QLineEdit::Password);
    quantitySpinBox->setRange(1, 100000);
    quantitySpinBox->setValue(1);
    pollIntervalSpinBox->setRange(1000, 60000);
    pollIntervalSpinBox->setSingleStep(1000);
    pollIntervalSpinBox->setValue(5000);
    historyLimitSpinBox->setRange(20, 1000);
    historyLimitSpinBox->setValue(120);

    tradeTable = new QTableWidget(this);
    tradeTable->setColumnCount(6);
    tradeTable->setHorizontalHeaderLabels({
        "Entry Time", "Exit Time", "Side", "Entry", "Exit", "P&L"
    });
    tradeTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    auto* credentialsGroup = new QGroupBox("Alpaca Connection", this);
    auto* credentialsLayout = new QGridLayout();
    credentialsLayout->addWidget(new QLabel("API Key:"), 0, 0);
    credentialsLayout->addWidget(apiKeyEdit, 0, 1);
    credentialsLayout->addWidget(new QLabel("API Secret:"), 1, 0);
    credentialsLayout->addWidget(apiSecretEdit, 1, 1);
    credentialsLayout->addWidget(new QLabel("Symbol:"), 0, 2);
    credentialsLayout->addWidget(symbolEdit, 0, 3);
    credentialsLayout->addWidget(new QLabel("Timeframe:"), 1, 2);
    credentialsLayout->addWidget(timeframeEdit, 1, 3);
    credentialsLayout->addWidget(new QLabel("Order Qty:"), 0, 4);
    credentialsLayout->addWidget(quantitySpinBox, 0, 5);
    credentialsLayout->addWidget(new QLabel("Poll ms:"), 1, 4);
    credentialsLayout->addWidget(pollIntervalSpinBox, 1, 5);
    credentialsLayout->addWidget(new QLabel("History Bars:"), 0, 6);
    credentialsLayout->addWidget(historyLimitSpinBox, 0, 7);
    credentialsLayout->addWidget(autoSubmitOrdersCheckBox, 1, 6, 1, 2);
    credentialsGroup->setLayout(credentialsLayout);

    auto* topBar = new QHBoxLayout();
    topBar->addWidget(loadCsvButton);
    topBar->addWidget(runBacktestButton);
    topBar->addWidget(loadAlpacaBarsButton);
    topBar->addWidget(startLivePollingButton);
    topBar->addWidget(stopLivePollingButton);
    topBar->addWidget(paperBuyButton);
    topBar->addWidget(paperSellButton);

    auto* summaryBar = new QHBoxLayout();
    summaryBar->addWidget(latestSignalLabel);
    summaryBar->addStretch();
    summaryBar->addWidget(pnlLabel);
    summaryBar->addStretch();
    summaryBar->addWidget(statusLabel);

    auto* mainLayout = new QVBoxLayout();
    mainLayout->addWidget(credentialsGroup);
    mainLayout->addLayout(topBar);
    mainLayout->addLayout(summaryBar);
    mainLayout->addWidget(chartWidget);
    mainLayout->addWidget(tradeTable);
    central->setLayout(mainLayout);

    connect(loadCsvButton, &QPushButton::clicked, this, &MainWindow::onLoadCsvClicked);
    connect(runBacktestButton, &QPushButton::clicked, this, &MainWindow::onRunBacktestClicked);
    connect(loadAlpacaBarsButton, &QPushButton::clicked, this, &MainWindow::onLoadAlpacaBarsClicked);
    connect(startLivePollingButton, &QPushButton::clicked, this, &MainWindow::onStartLivePollingClicked);
    connect(stopLivePollingButton, &QPushButton::clicked, this, &MainWindow::onStopLivePollingClicked);
    connect(paperBuyButton, &QPushButton::clicked, this, &MainWindow::onPaperBuyClicked);
    connect(paperSellButton, &QPushButton::clicked, this, &MainWindow::onPaperSellClicked);
    connect(&livePollTimer, &QTimer::timeout, this, &MainWindow::onLivePollTimerTimeout);

    connect(&alpacaClient, &AlpacaClient::recentBarsLoaded, this, &MainWindow::onRecentBarsLoaded);
    connect(&alpacaClient, &AlpacaClient::latestBarLoaded, this, &MainWindow::onLatestBarLoaded);
    connect(&alpacaClient, &AlpacaClient::orderSubmitted, this, &MainWindow::onOrderSubmitted);
    connect(&alpacaClient, &AlpacaClient::requestFailed, this, &MainWindow::onRequestFailed);

    setWindowTitle("Candlestick Day-Trading Bot (CSV + Alpaca Live Polling)");
    resize(1500, 900);
}

void MainWindow::updateAlpacaCredentials()
{
    alpacaClient.setCredentials(apiKeyEdit->text(), apiSecretEdit->text());
    alpacaClient.setPaperTradingEnabled(true);
}

void MainWindow::onLoadCsvClicked()
{
    const QString filePath = QFileDialog::getOpenFileName(this, "Open OHLCV CSV", "", "CSV Files (*.csv)");
    if (filePath.isEmpty())
    {
        return;
    }

    try
    {
        CsvLoader loader;
        candles = loader.loadCandles(filePath.toStdString());
        signalHistory.clear();
        broker = PaperBroker();

        refreshChartAndLabels();
        latestSignalLabel->setText("Latest Signal: None");
        statusLabel->setText("Status: Loaded CSV data.");
        tradeTable->setRowCount(0);
    }
    catch (const std::exception& ex)
    {
        QMessageBox::critical(this, "Load Error", ex.what());
    }
}

void MainWindow::onRunBacktestClicked()
{
    if (candles.empty())
    {
        QMessageBox::information(this, "No Data", "Load a CSV file or Alpaca bars first.");
        return;
    }

    signalHistory.clear();
    broker = PaperBroker();

    for (int i = 0; i < static_cast<int>(candles.size()); ++i)
    {
        Signal signal = strategy.evaluate(candles, i);
        if (signal.type != SignalType::None)
        {
            signalHistory.push_back(signal);
            broker.onSignal(signal, candles[i]);
            latestSignalLabel->setText(QString::fromStdString("Latest Signal: " + signal.reason));
        }

        broker.updateOpenTrade(candles[i]);
    }

    refreshChartAndLabels();
    statusLabel->setText("Status: Backtest complete.");
}

void MainWindow::onLoadAlpacaBarsClicked()
{
    updateAlpacaCredentials();
    statusLabel->setText("Status: Requesting historical Alpaca bars...");
    alpacaClient.fetchRecentBars(symbolEdit->text(), timeframeEdit->text(), historyLimitSpinBox->value());
}

void MainWindow::onStartLivePollingClicked()
{
    updateAlpacaCredentials();
    livePollTimer.start(pollIntervalSpinBox->value());
    statusLabel->setText("Status: Live Alpaca polling started.");
    onLivePollTimerTimeout();
}

void MainWindow::onStopLivePollingClicked()
{
    livePollTimer.stop();
    statusLabel->setText("Status: Live Alpaca polling stopped.");
}

void MainWindow::onPaperBuyClicked()
{
    updateAlpacaCredentials();
    alpacaClient.submitPaperOrder(symbolEdit->text(), quantitySpinBox->value(), "buy");
}

void MainWindow::onPaperSellClicked()
{
    updateAlpacaCredentials();
    alpacaClient.submitPaperOrder(symbolEdit->text(), quantitySpinBox->value(), "sell");
}

void MainWindow::onLivePollTimerTimeout()
{
    updateAlpacaCredentials();
    alpacaClient.fetchLatestBar(symbolEdit->text(), timeframeEdit->text());
}

void MainWindow::onRecentBarsLoaded(const std::vector<Candle>& bars)
{
    candles = bars;
    signalHistory.clear();
    broker = PaperBroker();
    refreshChartAndLabels();
    latestSignalLabel->setText("Latest Signal: None");
    statusLabel->setText(QString("Status: Loaded %1 Alpaca bars.").arg(static_cast<int>(bars.size())));
    tradeTable->setRowCount(0);
}

void MainWindow::applyStrategyToNewestCandle()
{
    if (candles.empty())
    {
        return;
    }

    const int newestIndex = static_cast<int>(candles.size()) - 1;
    Signal signal = strategy.evaluate(candles, newestIndex);

    if (signal.type != SignalType::None)
    {
        // Avoid pushing the exact same candle-index signal twice when the latest endpoint is polled repeatedly.
        bool alreadySeen = false;
        for (const auto& existing : signalHistory)
        {
            if (existing.candleIndex == signal.candleIndex && existing.type == signal.type)
            {
                alreadySeen = true;
                break;
            }
        }

        if (!alreadySeen)
        {
            signalHistory.push_back(signal);
            broker.onSignal(signal, candles.back());
            latestSignalLabel->setText(QString::fromStdString("Latest Signal: " + signal.reason));

            if (autoSubmitOrdersCheckBox->isChecked())
            {
                const QString side = (signal.type == SignalType::Buy) ? "buy" : "sell";
                alpacaClient.submitPaperOrder(symbolEdit->text(), quantitySpinBox->value(), side);
            }
        }
    }

    broker.updateOpenTrade(candles.back());
}

void MainWindow::onLatestBarLoaded(const Candle& bar)
{
    // The latest bar endpoint may return the same bar multiple times while a minute is still current.
    // If the timestamp matches the last candle we already have, overwrite that bar instead of appending.
    if (!candles.empty() && candles.back().timestamp == bar.timestamp)
    {
        candles.back() = bar;
    }
    else
    {
        candles.push_back(bar);
    }

    applyStrategyToNewestCandle();
    refreshChartAndLabels();
    statusLabel->setText(QString("Status: Live bar updated for %1 at %2")
                         .arg(symbolEdit->text().trimmed().toUpper())
                         .arg(QString::fromStdString(bar.timestamp)));
}

void MainWindow::onOrderSubmitted(const QString& summary)
{
    statusLabel->setText("Status: " + summary);
}

void MainWindow::onRequestFailed(const QString& message)
{
    statusLabel->setText("Status: " + message);
    QMessageBox::warning(this, "Alpaca Request", message);
}

void MainWindow::refreshChartAndLabels()
{
    chartWidget->setCandles(candles);
    chartWidget->setSignals(signalHistory);
    pnlLabel->setText(QString("Realized P&L: %1").arg(broker.getRealizedPnL(), 0, 'f', 2));
    refreshTradeTable();
}

void MainWindow::refreshTradeTable()
{
    const auto& trades = broker.getTrades();
    tradeTable->setRowCount(static_cast<int>(trades.size()));

    for (int row = 0; row < static_cast<int>(trades.size()); ++row)
    {
        const Trade& trade = trades[row];
        tradeTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(trade.entryTime)));
        tradeTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(trade.exitTime)));
        tradeTable->setItem(row, 2, new QTableWidgetItem(trade.isLong ? "Long" : "Short"));
        tradeTable->setItem(row, 3, new QTableWidgetItem(QString::number(trade.entryPrice, 'f', 2)));
        tradeTable->setItem(row, 4, new QTableWidgetItem(QString::number(trade.exitPrice, 'f', 2)));
        tradeTable->setItem(row, 5, new QTableWidgetItem(QString::number(trade.pnl, 'f', 2)));
    }
}
