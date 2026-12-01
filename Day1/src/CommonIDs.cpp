#include "CommonIDs.h"
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>

namespace
{
template <typename TComparator>
int GetSumOfCommon(const char* const filename, int numIDs)
{
    std::fstream stream{"assets/input1.txt"};
    if (!stream.is_open())
    {
        std::cout << "Could not open file." << std::endl;
        return CommonIDs::INVALID;
    }

    std::unordered_map<int, int> map{};

    std::string str{};
    while (std::getline(stream, str))
    {
        int num{std::stoi(str)};
        if (!map.contains(num))
        {
            map.insert({num, 0});
        }
        map[num] += 1;
    }

    std::multimap<int, int, TComparator> sortedMap{};
    for (const auto& pair : map)
    {
        sortedMap.insert({pair.second, pair.first});
    }

    int result{1};
    int count{0};
    for (auto it{sortedMap.begin()}; it != sortedMap.end() && count < numIDs; ++it, ++count)
    {
        result *= it->second;
    }

    return result;
}
} // namespace

namespace CommonIDs
{

int GetSumOfMostCommon(const char* const filename, int numIDs)
{
    return GetSumOfCommon<std::greater<int>>(filename, numIDs);
}
int GetSumOfLeastCommon(const char* const filename, int numIDs)
{
    return GetSumOfCommon<std::less<int>>(filename, numIDs);
}
} // namespace CommonIDs