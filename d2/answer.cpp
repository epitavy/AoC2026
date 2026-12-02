#include <iostream>
#include <fstream>
#include <map>

const int PROGRAM_SIZE = 1083;
std::map<char, int> char_pos =
{
    {'r', 0 },
    {'o', 1 },
    {'y', 2 },
    {'g', 3 },
    {'b', 4 },
    {'v', 5 },
};


// Size of a jump to go from state to next
// in the pattern roygbv repeated indefinitly
int jump_length(char state, char next)
{
    if (state == next)
        return 6;

    return (char_pos[next] - char_pos[state] + 6) % 6;

}

int main(int argc, char **argv)
{
    auto input_file = std::ifstream("input");
    std::string program;
    program.reserve(PROGRAM_SIZE + 1);
    std::getline(input_file, program);

    int total_length = jump_length('r', program[0]);
    int inst_count[6] = { 0 };
    inst_count[char_pos[program[0]]]++;

    for (int i = 1; i < program.size(); i++)
    {
        total_length += jump_length(program[i-1], program[i]);
        inst_count[char_pos[program[i]]]++;
    }

    int max_length = 0;
    int i = 0;
    int last_i = 0;
    do
    {
        if (inst_count[i] != 0)
        {
            max_length += inst_count[i] * 6;
            max_length -= (6 - i + last_i) % 6;

            last_i = i;
        }

        i = (6 + i - 1) % 6;

    } while(i != 0);

    std::cout << "Answer 1: " << total_length << "\n";
    std::cout << "Answer 2: " << max_length << "\n";
}
