#include "Distance.h"
#include <iostream>

int main(int argc, char* argv[])
{

    std::ifstream streamA{"assets/input1.txt"};
    if (!streamA.is_open())
    {
        std::cerr << "Could not open file." << std::endl;
    }

    std::ifstream streamB{"assets/input1.txt"};
    if (!streamA.is_open())
    {
        std::cerr << "Could not open file." << std::endl;
    }

    int totalA{Distance::GetTotalTravelledDistance(streamA)};
    if (totalA != -1)
    {
        std::cout << "Total distance traveled by robot: " << totalA << std::endl;
    }

    int totalB{Distance::GetTotalTravelledDistanceRearranged(streamB)};
    if (totalB != -1)
    {
        std::cout << "Total rearranged distance traveled by robot: " << totalB << std::endl;
    }

    return 0;
}
