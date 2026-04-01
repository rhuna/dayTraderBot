# DayTradingBot (CSV + Alpaca Live Polling)

This repo extends the original Qt C++ candlestick demo with:

- CSV backtesting
- Alpaca historical bar loading
- Alpaca latest-bar polling
- optional Alpaca paper-order submission
- candlestick chart GUI
- strategy signals and simulated P&L

## Build (Windows / Qt MinGW example)

```powershell
Remove-Item -Recurse -Force build
cmake -S . -B build -G "MinGW Makefiles" `
  -DCMAKE_PREFIX_PATH="C:\Qt.11.0\mingw_64" `
  -DCMAKE_CXX_COMPILER="C:\Qt\Tools\mingw1310_64in\g++.exe"
cmake --build build
.uild\DayTradingBot.exe
```

If Windows says Qt DLLs are missing:

```powershell
C:\Qt.11.0\mingw_64in\windeployqt.exe .uild\DayTradingBot.exe
.uild\DayTradingBot.exe
```

## How to use the Alpaca features

1. Enter your Alpaca paper API key and secret.
2. Enter a symbol such as `AAPL`.
3. Leave timeframe as `1Min` to start.
4. Click **Load Alpaca Bars** to pull recent bars into the chart.
5. Click **Start Live Polling** to keep refreshing the newest bar.
6. Use **Paper Buy** / **Paper Sell** to manually verify order submission.
7. Leave **Auto-submit Alpaca paper orders...** unchecked until you trust the logic.

## Important notes

- This repo uses HTTP polling rather than Alpaca WebSocket streaming because polling is easier to understand in a small educational Qt/C++ project.
- The strategy is still simple and is meant for paper trading and experimentation first.
- Depending on your local Qt toolchain, you may still need small compile fixes on Windows.
