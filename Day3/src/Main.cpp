#include "SquareCount.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[])
{

    std::ifstream stream{"assets/input1.txt"};
    if (!stream.is_open())
    {
        std::cerr << "Could not open file." << std::endl;
    }

    std::vector<std::vector<char>> forrest{};

    std::string line{};
    while (std::getline(stream, line))
    {
        forrest.push_back({line.begin(), line.end()});
    }

    std::cout << "Total tree squares in the forrest: " << SquareCount::GetSquareCount(forrest) << std::endl;
    std::cout << "Total tree rotated squares in the forrest: " << SquareCount::GetSquareCount(forrest, true)
              << std::endl;
}
