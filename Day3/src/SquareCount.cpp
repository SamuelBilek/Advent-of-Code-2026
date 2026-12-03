#include "SquareCount.h"
#include <assert.h>
#include <cmath>
#include <tuple>
#include <vector>

namespace
{
std::vector<SquareCount::Coords> GetNextCorners(const SquareCount::Grid& grid, SquareCount::Coords coords,
                                                bool countRotated, char symbol)
{
    std::vector<SquareCount::Coords> result{};
    // +1 to avoid finding duplicates from two 90 degree angles
    for (int y{coords.second + 1}; y < static_cast<int>(grid[0].size()); ++y)
    {
        int x{coords.first};
        do
        {
            SquareCount::Coords corner{std::make_pair(x, y)};
            if (corner != coords && grid[x][y] == symbol)
            {
                result.push_back(corner);
            }
            ++x;
        } while (countRotated && x < static_cast<int>(grid.size()));
    }
    return result;
}
} // namespace

namespace SquareCount
{
int GetSquareCount(const Grid& grid, bool countRotated, char symbol)
{
    int squareCount{0};
    int gridSize{static_cast<int>(grid.size())};

    for (int x{0}; x < gridSize - 1; ++x)
    {
        auto& row{grid[x]};
        int rowSize{static_cast<int>(row.size())};
        for (int y{0}; y < rowSize; ++y)
        {
            char elemA{row[y]};
            if (elemA != symbol)
            {
                continue;
            }
            Coords coordsA{std::make_pair(x, y)};
            for (const auto& coordsB : GetNextCorners(grid, coordsA, countRotated, symbol))
            {
                Coords diff{coordsB - coordsA};

                Coords coordsC{coordsA};
                coordsC.first += diff.second;
                coordsC.second -= diff.first;
                Coords coordsD{coordsC + diff};

                if (!(coordsC.first >= 0 && coordsC.first < gridSize && coordsC.second >= 0 &&
                      coordsC.second < rowSize && coordsD.first >= 0 && coordsD.first < gridSize &&
                      coordsD.second >= 0 && coordsD.second < rowSize))
                {
                    continue;
                }
                if (grid[coordsC.first][coordsC.second] == symbol && grid[coordsD.first][coordsD.second] == symbol)
                {
                    ++squareCount;
                }
            }
        }
    }
    return squareCount;
}

Coords operator+(const Coords& A, const Coords& B)
{
    return std::make_pair(A.first + B.first, A.second + B.second);
}

Coords operator-(const Coords& A, const Coords& B)
{
    return std::make_pair(A.first - B.first, A.second - B.second);
}
} // namespace SquareCount