#pragma once

#include <string>
#include <vector>

namespace MicrowaveScreen
{
constexpr int DEFAULT_THRESHOLD{-1};
constexpr int DEFAULT_ITERATIONS{-1};

int ProcessButtons(int input, const std::vector<std::string>& buttons, int iterations = DEFAULT_ITERATIONS,
                   int threshold = DEFAULT_THRESHOLD, bool printCombinations = false);
int ProcessInstruction(int input, const std::string& instruction, int threshold = DEFAULT_THRESHOLD);
int Append(int input, int number, int threshold = DEFAULT_THRESHOLD);
int Multiply(int input, int number, int threshold = DEFAULT_THRESHOLD);
int Divide(int input, int number, int threshold = DEFAULT_THRESHOLD);
int Replace(int input, int prevNum, int newNum, int threshold = DEFAULT_THRESHOLD);
int Octal(int input, int threshold = DEFAULT_THRESHOLD);
int Backspace(int input, int threshold = DEFAULT_THRESHOLD);
} // namespace MicrowaveScreen