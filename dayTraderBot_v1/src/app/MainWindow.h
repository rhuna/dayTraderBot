#pragma once

#include <QLabel>
#include <QMainWindow>
#include <QPushButton>
#include <QTableWidget>
#include <vector>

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

private:
    void refreshTradeTable();

    CandleChartWidget* chartWidget = nullptr;
    QLabel* latestSignalLabel = nullptr;
    QLabel* pnlLabel = nullptr;
    QPushButton* loadCsvButton = nullptr;
    QPushButton* runBacktestButton = nullptr;
    QTableWidget* tradeTable = nullptr;

    std::vector<Candle> candles;
    std::vector<Signal> signalHistory;

    StrategyEngine strategy;
    PaperBroker broker;
};
