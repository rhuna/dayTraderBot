# DayTradingBot

A heavily commented **C++ / Qt** desktop app that demonstrates a **paper-trading candlestick bot** with a GUI.

## What it does

- Loads OHLCV candles from CSV
- Draws candlesticks in a desktop GUI
- Detects basic candlestick patterns
- Generates simple buy/sell signals using candle patterns + EMA confirmation
- Simulates paper trades with stop loss and take profit
- Shows signals, trade history, and realized P&L

## Important warning

This repo is for **education and paper trading only**. It is **not** production-ready and should **not** be used for live trading without major work around:

- data quality
- latency
- slippage
- spread
- commissions
- broker API handling
- risk controls
- session filters
- logging
- error recovery
- market-hours edge cases

## Suggested build environment

- Windows 10/11 or Linux
- CMake 3.16+
- C++17 compiler
- Qt 6 Widgets

## Build steps

### Option 1: Qt Creator

1. Open `CMakeLists.txt` in Qt Creator.
2. Let Qt configure the project.
3. Build.
4. Run.

### Option 2: Command line

```bash
cmake -S . -B build
cmake --build build --config Release
```

Then run the produced executable.

## CSV format

The loader expects this header:

```csv
timestamp,open,high,low,close,volume
```

A sample file is included in `data/sample_ohlcv.csv`.

## Project structure

```text
DayTradingBot/
├── CMakeLists.txt
├── README.md
├── data/
│   └── sample_ohlcv.csv
└── src/
    ├── main.cpp
    ├── app/
    │   ├── MainWindow.h
    │   ├── MainWindow.cpp
    │   ├── CandleChartWidget.h
    │   └── CandleChartWidget.cpp
    ├── core/
    │   ├── Candle.h
    │   ├── Signal.h
    │   ├── Trade.h
    │   ├── PatternDetector.h
    │   ├── PatternDetector.cpp
    │   ├── Indicators.h
    │   ├── Indicators.cpp
    │   ├── StrategyEngine.h
    │   ├── StrategyEngine.cpp
    │   ├── PaperBroker.h
    │   └── PaperBroker.cpp
    └── data/
        ├── CsvLoader.h
        └── CsvLoader.cpp
```

## Next upgrades worth adding

- EMA overlay line drawn on chart
- entry and exit arrows
- volume panel
- replay mode
- strategy parameter controls in GUI
- SQLite save/load for trades
- export screenshot / trade report
- broker adapter for live feeds later
