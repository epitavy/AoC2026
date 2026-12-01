#include <iostream>
#include <fstream>
#include <array>
#include <numeric>
#include <algorithm>

int main(int argc, char **argv)
{
    auto input_file = std::ifstream("input");
    std::array<int, 1000> input_count = { 0 };
    std::array<int, 1000> input_idx = { 0 };

    std::iota(input_idx.begin(), input_idx.end(), 0);

    while (input_file)
    {
        int n;
        input_file >> n;
        input_count[n]++;
    }


    std::sort(input_idx.begin(), input_idx.end(),
            [&input_count](int a, int b){
                return input_count[a] > input_count[b];
            });

    std::cout << "Max num :";
    for (int i = 0; i < 10; i++)
        std::cout << " " << input_idx[i] << " : " << input_count[input_idx[i]] << ",";
    std::cout << "\n";

    int min_idx = 999;
    while (input_count[input_idx[min_idx]] == 0) min_idx--;

    std::cout << "Min num :";
    for (int i = min_idx; min_idx - i < 10; i--)
        std::cout << " " << input_idx[i] << " : " << input_count[input_idx[i]] << ",";
    std::cout << "\n";


    int max1, max2, max3, min1, min2, min3;
    max1 = input_idx[0];
    max2 = input_idx[1];
    max3 = input_idx[2];
    min1 = input_idx[min_idx];
    min2 = input_idx[min_idx - 1];
    min3 = input_idx[min_idx - 2];

    std::cout << "Answer 1: " << max1 * max2 * max3 << "\n";
    std::cout << "Answer 2: " << min1 * min2 * min3 << "\n";
}
