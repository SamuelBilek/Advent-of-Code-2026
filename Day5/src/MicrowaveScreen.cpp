#include "MicrowaveScreen.h"
#include <algorithm>
#include <deque>
#include <format>
#include <iostream>
#include <map>
#include <regex>
#include <tuple>

namespace
{
int Threshold(int input, int output, int threshold)
{
    if (threshold <= MicrowaveScreen::DEFAULT_THRESHOLD)
    {
        return output;
    }
    return output > threshold ? input : output;
}
} // namespace

namespace MicrowaveScreen
{
int ProcessButtons(int input, const std::vector<std::string>& buttons, int iterations, int threshold,
                   bool printCombinations)
{
    std::map<int, std::vector<std::string>> combinations{{input, {{"No combinations"}}}};
    std::deque<std::pair<int, std::vector<std::string>>> queue{};
    for (const auto& button : buttons)
    {
        queue.emplace_back(std::make_pair(input, std::vector{{button}}));
    }

    long long total{};
    int steps{1};
    while (!queue.empty())
    {
        size_t qSize{queue.size()};
        for (size_t i{0}; i < qSize; ++i)
        {
            auto [number, instructions]{std::move(queue.front())};
            queue.pop_front();
            std::string& instruction{instructions[instructions.size() - 1]};
            int result{MicrowaveScreen::ProcessInstruction(number, instruction, threshold)};
            if (combinations.contains(result))
            {
                continue;
            }
            total += result;
            combinations.emplace(result, instructions);
            for (const auto& button : buttons)
            {
                auto newInstructions{instructions};
                newInstructions.push_back(button);
                queue.emplace_back(std::make_pair(result, std::move(newInstructions)));
            }
        }
        ++steps;
        if (iterations > DEFAULT_ITERATIONS && steps > iterations)
        {
            break;
        }
    }

    if (printCombinations)
    {
        for (const auto& [number, instructions] : combinations)
        {
            std::cout << number << ": ";
            for (const auto& instruction : instructions)
            {
                std::cout << instruction;
            }
            std::cout << std::endl;
        }
    }
    return total;
}

int ProcessInstruction(int input, const std::string& instruction, int threshold)
{
    std::smatch matches{};

    static const std::regex APPEND{R"(\[(\d)\])"};
    if (std::regex_match(instruction, matches, APPEND))
    {
        int match{std::stoi(matches[1])};
        return MicrowaveScreen::Append(input, match, threshold);
    }

    static const std::regex MULTIPLY{R"(\[\*(\d)\])"};
    if (std::regex_match(instruction, matches, MULTIPLY))
    {
        int match{std::stoi(matches[1])};
        return MicrowaveScreen::Multiply(input, match, threshold);
    }

    static const std::regex DIVIDE{R"(\[/(\d)\])"};
    if (std::regex_match(instruction, matches, DIVIDE))
    {
        int match{std::stoi(matches[1])};
        return MicrowaveScreen::Divide(input, match, threshold);
    }

    static const std::regex REPLACE{R"(\[(\d)->(\d)\])"};
    if (std::regex_match(instruction, matches, REPLACE))
    {
        int matchA{std::stoi(matches[1])};
        int matchB{std::stoi(matches[2])};
        return MicrowaveScreen::Replace(input, matchA, matchB, threshold);
    }

    static const std::regex OCTAL{R"(\[(oct)\])"};
    if (std::regex_match(instruction, matches, OCTAL))
    {
        return MicrowaveScreen::Octal(input, threshold);
    }

    static const std::regex BACKSPACE{R"(\[(bksp)\])"};
    if (std::regex_match(instruction, matches, BACKSPACE))
    {
        return MicrowaveScreen::Backspace(input, threshold);
    }

    return -1;
}

int Append(int input, int number, int threshold)
{
    if (input == 0)
    {
        return number;
    }
    return Threshold(input, input * 10 + number, threshold);
}

int Multiply(int input, int number, int threshold)
{
    return Threshold(input, input * number, threshold);
}

int Divide(int input, int number, int threshold)
{
    return Threshold(input, input / number, threshold);
}

int Replace(int input, int prevNum, int newNum, int threshold)
{
    std::string converted{std::to_string(input)};
    std::replace(converted.begin(), converted.end(), std::to_string(prevNum)[0], std::to_string(newNum)[0]);
    return Threshold(input, std::stoi(converted), threshold);
}

int Octal(int input, int threshold)
{
    std::string converted{std::format("{:o}", input)};
    return Threshold(input, std::stoi(converted), threshold);
}

int Backspace(int input, int threshold)
{
    if (input < 10)
    {
        return 0;
    }
    return Threshold(input, input / 10, threshold);
}
} // namespace MicrowaveScreen