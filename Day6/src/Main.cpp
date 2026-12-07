#include <cmath>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_map>
#include <unordered_set>

int main(int argc, char* argv[])
{
    std::ifstream stream{"assets/input1.txt"};
    if (!stream.is_open())
    {
        std::cerr << "Could not open file." << std::endl;
    }

    // A-B(,C)?(,D)?(,E)?
    const std::regex REGEX{R"((\d+)-(\d+)(?:,(\d+))?(?:,(\d+))?(?:,(\d+))?)"};
    std::smatch match{};
    std::unordered_map<int, std::unordered_set<int>> map{};

    std::string line{};
    int size{};
    while (std::getline(stream, line))
    {
        ++size;
        if (std::regex_match(line, match, REGEX))
        {
            int id{std::stoi(match[1])};
            auto& neighbours{map[id]};
            for (int i{2}; i <= 5; ++i)
            {
                if (match[i].matched)
                {
                    int neighbour{std::stoi(match[i])};
                    neighbours.insert(neighbour);
                    map[neighbour].insert(id);
                }
            }
        }
        else
        {
            std::cerr << "Could not match regex!" << std::endl;
            return 1;
        }
    }

    int nodeId{-1};
    for (const auto& [key, set] : map)
    {
        // Find a corner as the first node
        if (set.size() == 2 && nodeId == -1)
        {
            nodeId = key;
        }
        // std::cout << key << " - ";
        // for (const auto& number : set)
        // {
        //     std::cout << number << ", ";
        // }
        // std::cout << '\n';
    }

    auto& node{map[nodeId]};
    std::vector<int> nodeV{node.begin(), node.end()};
    int neighbourA{nodeV[0]};
    int neighbourB{nodeV[1]};

    int side{static_cast<int>(std::sqrt(map.size()))};
    int middle{side / 2 + side % 2};
    int count{1};

    while (count != middle)
    {
        auto& neighbourNodeA{map[neighbourA]};
        auto& neighbourNodeB{map[neighbourB]};
        int newNodeId{};
        for (int numA : neighbourNodeA)
        {
            bool found{false};
            for (int numB : neighbourNodeB)
            {
                if (numA == nodeId && numB == nodeId)
                {
                    continue;
                }
                if (numA == numB)
                {
                    newNodeId = numA;
                    auto& newNode{map[newNodeId]};
                    std::vector<int> newNeighbours{};
                    for (int num : newNode)
                    {
                        if (num != neighbourA && num != neighbourB)
                        {
                            newNeighbours.push_back(num);
                        }
                    }
                    neighbourA = newNeighbours[0];
                    neighbourB = newNeighbours[1];
                    found = true;
                    break;
                }
                if (found)
                {
                    break;
                }
            }
        }
        ++count;
        nodeId = newNodeId;
    }

    std::cout << "Size: " << map.size() << " Id of the middle: " << nodeId << std::endl;
}
