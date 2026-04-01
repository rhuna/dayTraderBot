cmake_minimum_required(VERSION 3.16)
project(DayTradingBot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

add_executable(DayTradingBot
    src/main.cpp
    src/app/MainWindow.h
    src/app/MainWindow.cpp
    src/app/CandleChartWidget.h
    src/app/CandleChartWidget.cpp
    src/core/Candle.h
    src/core/Signal.h
    src/core/Trade.h
    src/core/PatternDetector.h
    src/core/PatternDetector.cpp
    src/core/Indicators.h
    src/core/Indicators.cpp
    src/core/StrategyEngine.h
    src/core/StrategyEngine.cpp
    src/core/PaperBroker.h
    src/core/PaperBroker.cpp
    src/core/AlpacaClient.h
    src/core/AlpacaClient.cpp
    src/data/CsvLoader.h
    src/data/CsvLoader.cpp
)

target_link_libraries(DayTradingBot PRIVATE Qt6::Widgets Qt6::Network)
