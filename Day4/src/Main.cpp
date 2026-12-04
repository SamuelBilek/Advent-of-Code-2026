#include "Barcode.h"
#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char* argv[])
{

    std::ifstream stream{"assets/input1.txt"};
    if (!stream.is_open())
    {
        std::cerr << "Could not open file." << std::endl;
    }

    size_t totalSizeStandalone{};
    std::string unifiedBarcode{};
    std::string barcode{};
    while (std::getline(stream, barcode))
    {
        totalSizeStandalone += Barcode::GetMinInstructionSize(barcode);
        unifiedBarcode += barcode;
    }

    std::cout << "Total cost of all instructions for standalone barcodes: " << totalSizeStandalone << std::endl;
    std::cout << "Total cost of a single unified barcode: " << Barcode::GetMinInstructionSize(unifiedBarcode)
              << std::endl;
}
