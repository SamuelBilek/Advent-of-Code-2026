#include "Distance.h"
#include <array>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

namespace
{
static constexpr int colorCount{6};
static constexpr std::array<char, colorCount> colors{'r', 'o', 'y', 'g', 'b', 'v'};

static constexpr std::array<char, colorCount> rearrangedColors{'r', 'v', 'b', 'g', 'y', 'o'};

using Index = int;
using Distance = int;

std::optional<std::pair<Distance, Index>> GetTravelledDistance(Index index, char color)
{
    int distance{1};
    while (true)
    {
        if (distance > colorCount)
        {
            std::cerr << "Invalid color found: " << color << std::endl;
            return {};
        }
        if (color == colors.at(index % colorCount))
        {
            index = (index + 1) % colorCount;
            return std::make_pair(distance, index);
        }
        index = (index + 1) % colorCount;
        ++distance;
    }
}

std::vector<char> GetRearrangedColors(std::ifstream& instructions)
{
    std::unordered_map<char, int> map{};

    char c{};
    while (instructions.get(c))
    {
        if (map.contains(c))
        {
            map[c] += 1;
        }
        else
        {
            map.insert({c, 1});
        }
    }

    std::vector<char> result{};
    for (auto color : rearrangedColors)
    {
        if (map.contains(color))
        {
            for (int i{0}; i < map.at(color); ++i)
            {
                result.push_back(color);
            }
        }
    }

    return result;
}
} // namespace

namespace Distance
{
int GetTotalTravelledDistance(std::ifstream& instructions)
{
    int total{0};
    int index{1};
    char c{};
    while (instructions.get(c))
    {
        auto pair{GetTravelledDistance(index, c)};
        if (pair.has_value())
        {
            auto [distance, newIndex]{*pair};
            total += distance;
            index = newIndex;
        }
        else
        {
            return -1;
        }
    }

    return total;
}

int GetTotalTravelledDistanceRearranged(std::ifstream& instructions)
{
    int total{0};
    int index{1};
    auto rearranged{GetRearrangedColors(instructions)};
    for (auto c : rearranged)
    {
        auto pair{GetTravelledDistance(index, c)};
        if (pair.has_value())
        {
            auto [distance, newIndex]{*pair};
            total += distance;
            index = newIndex;
        }
        else
        {
            return -1;
        }
    }

    return total;
}
} // namespace Distance