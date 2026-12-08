#include <iostream>
#include <fstream>
#include <vector>
#include <cassert>
#include <cmath>
#include <locale>

std::string build_next_step(std::string s, int step)
{
    std::string append = s.substr(step-1, step);
    std::reverse(append.begin(), append.end());
    return s + append;
}

int main(int argc, char **argv)
{
    auto input_file = std::ifstream("input");
    std::string line;

    std::getline(input_file, line);
    std::string seed = line.substr(6);
    std::string seed2 = seed;

    std::getline(input_file, line);
    int pwd_start = std::stol(line.substr(15));
    long pwd_start2 = pwd_start;

    std::getline(input_file, line);
    int pwd_length = std::stol(line.substr(16));

    long step = 1;
    while (seed.size() < pwd_start + pwd_length)
    {
        seed = build_next_step(seed, step);
        step++;
    }

    std::cout << "Answer 1: " << seed.substr(pwd_start-1, pwd_length) << "\n";

    // Now reduce the problem size by finding invariant
    std::cout.imbue(std::locale(""));

    pwd_start2 += 100000000000000;
    long k = seed2.size();
    step = (1 + std::sqrt(1 + 8 * (pwd_start2 - k - 1))) / 2;

    long l = k + 1 + step*(step+1) / 2 - step;
    long r = l + step - 1;
    std::cout << "Str from: " << l << " to " << r << " is the reversed of str from " << step << " to " << 2*step - 1 << "\n";
    pwd_start2 = 2*step - 1 - (pwd_start2 - l) - pwd_length;
    std::cout << "We are looking for str from " << pwd_start2 << " to " << pwd_start2 + pwd_length << "\n";

    step = (1 + std::sqrt(1 + 8 * (pwd_start2 - k - 1))) / 2;
    l = k + 1 + step*(step+1) / 2 - step;
    r = l + step - 1;
    std::cout << "Str from: " << l << " to " << r << " is the reversed of str from " << step << " to " << 2*step - 1 << "\n";
    pwd_start2 = 2*step - 1 - (pwd_start2 - l) - pwd_length;
    std::cout << "We are looking for str from " << pwd_start2 << " to " << pwd_start2 + pwd_length << "\n";

    // The problem has been reduced and reversed twice and is now much smaller
    step = 1;
    while (seed2.size() < pwd_start2 + pwd_length)
    {
        seed2 = build_next_step(seed2, step);
        step++;
    }

    std::cout << "Answer 2: " << seed2.substr(pwd_start2-1, pwd_length) << "\n";
}
