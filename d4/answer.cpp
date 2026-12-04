#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <array>

std::map<char, int> colors =
{
    {'r', 0 },
    {'o', 1 },
    {'y', 2 },
    {'g', 3 },
    {'b', 4 },
    {'v', 5 },
};

bool match(auto pattern, auto str)
{
    if (pattern.size() != str.size())
        return false;

    for (int i = 0; i < pattern.size(); i++)
    {
        if (pattern[i] == '?' || str[i] == '?')
            continue;
        else if (pattern[i] != str[i])
            return false;
    }

    return true;
}

bool can_repeat(std::string pattern, const std::string &barcode)
{
    int idx = 0;
    int psize = pattern.size();

    while (idx < barcode.size())
    {
        if (idx + psize > barcode.size())
        {
            int rem = barcode.size() - idx;
            if (!match(pattern.subview(0, rem), barcode.subview(idx, rem)))
                return false;
            break;
        }

        if (!match(pattern, barcode.subview(idx, psize)))
        {
            //std::cout << "Pattern " << pattern << " doesn't match " << barcode.subview(idx, psize) << "\n";
            return false;
        }
        else if (idx > 0)
        {
            for (int i = 0; i < psize; i++)
            {
                if (pattern[i] == '?')
                    pattern[i] = barcode[idx+i];
            }
        }
        idx += psize;
    }

    return true;
}

std::string find_minimal_pattern(std::string barcode)
{
    std::array<int, 6> colors_count = {0};
    for (int i = 0; i < barcode.size(); i++)
    {
        if (barcode[i] == '?')
            continue;
        colors_count[colors[barcode[i]]]++;
    }

    int unique_colors = 0;
    for (int i = 0; i < 6; i++)
    {
        if (colors_count[i])
            unique_colors++;
    }

    if (unique_colors <= 1)
        return "?";

    int pattern_size = 1;

    std::string test_pattern = barcode.substr(0, pattern_size);
    while (!can_repeat(test_pattern, barcode))
    {
        pattern_size++;
        test_pattern = barcode.substr(0, pattern_size);
    }

    return test_pattern;
}

int main(int argc, char **argv)
{
    auto input_file = std::ifstream("input");
    std::vector<std::string> barcodes;
    std::string line;
    while (input_file)
    {
        std::getline(input_file, line);
        if (!line.empty()) barcodes.push_back(line);
    }

    int total_inst = 0;
    int total_giant_inst = 0;

    for (const std::string& barcode : barcodes)
    {
        std::string pattern = find_minimal_pattern(barcode);
        total_inst += pattern.size();
        //std::cout << barcode << " - min pattern: " << pattern << "\n";
    }

    std::string giant_barcode;
    for (auto barcode : barcodes)
        giant_barcode += barcode;

    std::string giant_pattern = find_minimal_pattern(giant_barcode);
    total_giant_inst = giant_pattern.size();
    //std::cout << "\n" << giant_barcode << "\n";
    //std::cout << giant_pattern << "\n";

    std::cout << "Answer 1: " << total_inst << "\n";
    std::cout << "Answer 2: " << total_giant_inst << "\n";
}
