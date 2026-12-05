#include <iostream>
#include <fstream>
#include <set>

int main(int argc, char **argv)
{
    auto input_file = std::ifstream("input");
    std::vector<std::string> buttons;

    while (input_file)
    {
        std::string button;
        input_file >> button;
        buttons.push_back(button);
    }

    for (auto button : buttons)
        std::cout << button << "\n";

    int total_sum = 0;
    int total_sum2 = 0;

    std::cout << "Answer 1: " << total_sum << "\n";
    std::cout << "Answer 2: " << total_sum2 << "\n";
}
