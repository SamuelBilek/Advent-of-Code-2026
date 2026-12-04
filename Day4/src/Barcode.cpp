#include "Barcode.h"

#include <string>

namespace Barcode
{
size_t GetMinInstructionSize(const std::string& barcode)
{
    size_t instructionSize{1};
    for (/* instructionSize */; instructionSize <= barcode.size(); ++instructionSize)
    {
        std::string instruction(barcode.size(), '?');
        bool noConflict{true};
        for (size_t i{0}; i < barcode.size(); ++i)
        {
            char element{barcode[i]};
            if (element != '?')
            {
                size_t position{i % instructionSize};
                char& instructionElement{instruction[position]};
                if (instructionElement == '?')
                {
                    instructionElement = element;
                }
                else if (instructionElement != element)
                {
                    noConflict = false;
                    break;
                }
            }
        }
        if (noConflict)
        {
            break;
        }
    }
    return instructionSize;
}
} // namespace Barcode