#include "CommonIDs.h"
#include <iostream>

int main(int argc, char* argv[])
{
    int resultA{CommonIDs::GetSumOfMostCommon("assets/input1.txt", 3)};
    std::cout << "Result of multiplying the three most common IDs: " << resultA << std::endl;

    int resultB{CommonIDs::GetSumOfLeastCommon("assets/input2.txt", 3)};
    std::cout << "Result of multiplying the three most common IDs: " << resultB << std::endl;

    return 0;
}
