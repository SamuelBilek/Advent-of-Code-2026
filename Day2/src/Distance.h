#pragma once

#include <fstream>

namespace Distance
{
int GetTotalTravelledDistance(std::ifstream& instructions);
int GetTotalTravelledDistanceRearranged(std::ifstream& instructions);
} // namespace Distance