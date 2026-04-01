#pragma once

#include <string>
#include <vector>

#include "../core/Candle.h"

// CsvLoader reads OHLCV rows from a CSV file into Candle structs.
class CsvLoader
{
public:
    std::vector<Candle> loadCandles(const std::string& filePath) const;
};
