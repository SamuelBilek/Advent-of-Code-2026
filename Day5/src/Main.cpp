#include "MicrowaveScreen.h"
#include <fstream>
#include <iostream>

int main(int argc, char* argv[])
{

    std::ifstream stream{"assets/input1.txt"};
    if (!stream.is_open())
    {
        std::cerr << "Could not open file." << std::endl;
    }

    std::vector<std::string> buttons{};
    std::string button{};
    while (stream >> button)
    {
        buttons.push_back(button);
    }

    std::cout << "The total with 3 iterations and no threshold is: " << MicrowaveScreen::ProcessButtons(0, buttons, 3)
              << std::endl;

    std::cout << "The total with infinite iterations and threshold of 9999 is: "
              << MicrowaveScreen::ProcessButtons(0, buttons, MicrowaveScreen::DEFAULT_ITERATIONS, 9999) << std::endl;
}
