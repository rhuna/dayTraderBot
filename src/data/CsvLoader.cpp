#include "CsvLoader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

std::vector<Candle> CsvLoader::loadCandles(const std::string& filePath) const
{
    std::vector<Candle> candles;

    std::ifstream file(filePath);
    if (!file.is_open())
    {
        throw std::runtime_error("Failed to open CSV file: " + filePath);
    }

    std::string line;

    // Skip the header row.
    std::getline(file, line);

    while (std::getline(file, line))
    {
        // Skip blank lines so a trailing newline does not break parsing.
        if (line.empty())
        {
            continue;
        }

        std::stringstream ss(line);
        std::string token;
        Candle candle;

        // Expected format:
        // timestamp,open,high,low,close,volume
        std::getline(ss, candle.timestamp, ',');

        std::getline(ss, token, ',');
        candle.open = std::stod(token);

        std::getline(ss, token, ',');
        candle.high = std::stod(token);

        std::getline(ss, token, ',');
        candle.low = std::stod(token);

        std::getline(ss, token, ',');
        candle.close = std::stod(token);

        std::getline(ss, token, ',');
        candle.volume = std::stod(token);

        candles.push_back(candle);
    }

    return candles;
}
