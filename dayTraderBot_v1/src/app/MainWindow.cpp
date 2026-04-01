#include "MainWindow.h"

#include <QFileDialog>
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
    loadCsvButton = new QPushButton("Load CSV", this);
    runBacktestButton = new QPushButton("Run Backtest", this);
    tradeTable = new QTableWidget(this);

    // Configure the trade history table.
    tradeTable->setColumnCount(6);
    tradeTable->setHorizontalHeaderLabels({
        "Entry Time", "Exit Time", "Side", "Entry", "Exit", "P&L"
    });
    tradeTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // Simple toolbar-like row at the top.
    QHBoxLayout* topBar = new QHBoxLayout();
    topBar->addWidget(loadCsvButton);
    topBar->addWidget(runBacktestButton);
    topBar->addWidget(latestSignalLabel);
    topBar->addWidget(pnlLabel);

    QVBoxLayout* mainLayout = new QVBoxLayout();
    mainLayout->addLayout(topBar);
    mainLayout->addWidget(chartWidget);
    mainLayout->addWidget(tradeTable);

    central->setLayout(mainLayout);

    // Hook button clicks to our slot functions.
    connect(loadCsvButton, &QPushButton::clicked, this, &MainWindow::onLoadCsvClicked);
    connect(runBacktestButton, &QPushButton::clicked, this, &MainWindow::onRunBacktestClicked);

    setWindowTitle("Candlestick Day-Trading Bot (Paper Trading)");
    resize(1280, 820);
}

void MainWindow::onLoadCsvClicked()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        "Open OHLCV CSV",
        "",
        "CSV Files (*.csv)"
    );

    if (filePath.isEmpty())
    {
        return;
    }

    try
    {
        CsvLoader loader;
        candles = loader.loadCandles(filePath.toStdString());

        // Reset derived state whenever new market data is loaded.
        signalHistory.clear();
        broker = PaperBroker();

        chartWidget->setCandles(candles);
        chartWidget->setSignals(signalHistory);
        latestSignalLabel->setText("Latest Signal: None");
        pnlLabel->setText("Realized P&L: 0.00");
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
        QMessageBox::information(this, "No Data", "Load a CSV file first.");
        return;
    }

    signalHistory.clear();
    broker = PaperBroker();

    // Walk forward through the candles one by one.
    // This is important because strategies should process market data in order,
    // not peek into the future.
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
