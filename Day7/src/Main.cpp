#include <cmath>
#include <deque>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <tuple>
#include <unordered_map>

std::pair<int, int> operator+(const std::pair<int, int>& A, const std::pair<int, int>& B)
{
    return std::make_pair(A.first + B.first, A.second + B.second);
}

std::pair<int, int> operator-(const std::pair<int, int>& A, const std::pair<int, int>& B)
{
    return std::make_pair(A.first - B.first, A.second - B.second);
}

std::pair<int, int> operator*(const std::pair<int, int>& A, int X)
{
    return std::make_pair(A.first * X, A.second * X);
}

std::pair<int, int> operator/(const std::pair<int, int>& A, int X)
{
    return std::make_pair(A.first / X, A.second / X);
}

std::pair<int, int>& operator+=(std::pair<int, int>& A, const std::pair<int, int>& B)
{
    A.first += B.first;
    A.second += B.second;
    return A;
}

std::pair<int, int>& operator-=(std::pair<int, int>& A, const std::pair<int, int>& B)
{
    A.first -= B.first;
    A.second -= B.second;
    return A;
}

std::ostream& operator<<(std::ostream& stream, const std::pair<int, int> pair)
{
    stream << pair.first << "," << pair.second;
    return stream;
}

int main(int argc, char* argv[])
{
    std::ifstream stream{"assets/input1.txt"};
    if (!stream.is_open())
    {
        std::cerr << "Could not open file." << std::endl;
    }

    std::deque<std::string> queue{};
    std::string line{};
    while (std::getline(stream, line))
    {
        queue.emplace_back(std::move(line));
    }

    std::unordered_map<std::string, std::pair<int, int>> coordinates{};
    std::smatch matches{};

    const std::string SHOVEL{"SHOVEL"};
    const std::string X{"X"};

    while (!queue.empty())
    {
        size_t qSize{queue.size()};
        for (size_t i{0}; i < qSize; ++i)
        {
            std::string info{std::move(queue.front())};
            queue.pop_front();
            static const std::regex POSITION{R"((\w+) is at (-?\d+),(-?\d+))"};
            if (std::regex_match(info, matches, POSITION))
            {
                coordinates[matches[1]] = std::make_pair(std::stoi(matches[2]), std::stoi(matches[3]));
                continue;
            }

            static const std::regex OFFSET{R"((\w+) is ([+-]\d+),([+-]\d+) from (\w+))"};
            if (std::regex_match(info, matches, OFFSET))
            {
                if (coordinates.contains(matches[4]) && coordinates.contains(matches[1]))
                {
                    continue;
                }
                if (coordinates.contains(matches[4]) && !coordinates.contains(matches[1]))
                {
                    coordinates[matches[1]] =
                        coordinates[matches[4]] + std::make_pair(std::stoi(matches[2]), std::stoi(matches[3]));
                    continue;
                }
                else if (coordinates.contains(matches[1]) && !coordinates.contains(matches[4]))
                {
                    coordinates[matches[4]] =
                        coordinates[matches[1]] - std::make_pair(std::stoi(matches[2]), std::stoi(matches[3]));
                    continue;
                }
            }

            static const std::regex BETWEEN{R"((\w+) is between (\w+) and (\w+))"};
            if (std::regex_match(info, matches, BETWEEN))
            {
                if (coordinates.contains(matches[1]) && coordinates.contains(matches[2]) &&
                    coordinates.contains(matches[3]))
                {
                    continue;
                }
                if (coordinates.contains(matches[2]) && coordinates.contains(matches[3]))
                {
                    coordinates[matches[1]] = (coordinates[matches[2]] + coordinates[matches[3]]) / 2;
                    continue;
                }
                if (coordinates.contains(matches[1]) && coordinates.contains(matches[2]))
                {
                    coordinates[matches[3]] = coordinates[matches[1]] * 2 - coordinates[matches[2]];
                    continue;
                }
                if (coordinates.contains(matches[1]) && coordinates.contains(matches[3]))
                {
                    coordinates[matches[2]] = coordinates[matches[1]] * 2 - coordinates[matches[3]];
                    continue;
                }
            }

            queue.emplace_back(std::move(info));
        }
        if (coordinates.contains(SHOVEL) /* && coordinates.contains(X)*/)
        {
            break;
        }
    }

    std::cout << "The shovel is located at " << coordinates[SHOVEL] << std::endl;
    // std::cout << "The barrel under X is located at " << coordinates[X] << std::endl;
}
