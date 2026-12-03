#pragma once

#include <vector>

namespace SquareCount
{
using Grid = std::vector<std::vector<char>>;
using Coords = std::pair<int, int>;

int GetSquareCount(const Grid& grid, bool countRotated = false, char symbol = '#');

Coords operator+(const Coords& A, const Coords& B);
Coords operator-(const Coords& A, const Coords& B);
} // namespace SquareCount