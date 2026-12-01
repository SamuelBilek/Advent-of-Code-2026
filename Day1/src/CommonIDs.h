#pragma once

namespace CommonIDs
{
inline constexpr int INVALID{-1};

int GetSumOfMostCommon(const char* const filename, int numIDs);
int GetSumOfLeastCommon(const char* const filename, int numIDs);
} // namespace CommonIDs