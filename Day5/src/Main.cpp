#include <algorithm>
#include <format>
#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <string>
#include <vector>

int ProcessInstruction(int input, const std::string& instruction)
{
    std::smatch matches{};

    static const std::regex APPEND{R"(\[(\d)\])"};
    if (std::regex_match(instruction, matches, APPEND))
    {
        int match{std::stoi(matches[1])};
        if (input == 0)
        {
            return match;
        }
        return input * 10 + match;
    }

    static const std::regex MULTIPLY{R"(\[\*(\d)\])"};
    if (std::regex_match(instruction, matches, MULTIPLY))
    {
        int match{std::stoi(matches[1])};
        return input * match;
    }

    static const std::regex DIVIDE{R"(\[/(\d)\])"};
    if (std::regex_match(instruction, matches, DIVIDE))
    {
        int match{std::stoi(matches[1])};
        return input / match;
    }

    static const std::regex REPLACE{R"(\[(\d)->(\d)\])"};
    if (std::regex_match(instruction, matches, REPLACE))
    {
        std::string converted{std::to_string(input)};
        std::replace(converted.begin(), converted.end(), matches[1].str()[0], matches[2].str()[0]);
        return std::stoi(converted);
    }

    static const std::regex OCTAL{R"(\[(oct)\])"};
    if (std::regex_match(instruction, matches, OCTAL))
    {
        std::string converted{std::format("{:o}", input)};
        return std::stoi(converted);
    }

    static const std::regex BACKSPACE{R"(\[(bksp)\])"};
    if (std::regex_match(instruction, matches, BACKSPACE))
    {
        if (input < 10)
        {
            return 0;
        }
        return input / 10;
    }

    return -1;
}

int main(int argc, char* argv[])
{

    std::ifstream stream{"assets/input1.txt"};
    if (!stream.is_open())
    {
        std::cerr << "Could not open file." << std::endl;
    }

    std::vector<std::string> buttons{};
    std::map<int, std::string> combinations{{0, "No combinations"}};
    std::string button{};
    while (stream >> button)
    {
        buttons.push_back(std::move(button));
    }

    for (const auto& b0 : buttons)
    {
        int stepA{ProcessInstruction(0, b0)};
        combinations.insert({stepA, b0});
        for (const auto& b1 : buttons)
        {
            int stepB{ProcessInstruction(stepA, b1)};
            combinations.insert({stepB, b0 + b1});
            for (const auto& b2 : buttons)
            {
                int stepC{ProcessInstruction(stepB, b2)};
                combinations.insert({stepC, b0 + b1 + b2});
            }
        }
    }

    int total{};

    for (const auto& [key, value] : combinations)
    {
        total += key;
        std::cout << key << ": " << value << '\n';
    }

    std::cout << "The total is: " << total << std::endl;
}
