#include <iostream>
#include <fstream>
#include <vector>
#include <mdspan>

enum class Cell
{
    PATH,
    ROBOT,
    SHELTER,
    CRYSTAL
};

Cell from_char(char c)
{
    switch(c)
    {
        case '.':
            return Cell::PATH;
        case '#':
            return Cell::CRYSTAL;
        case '@':
            return Cell::ROBOT;
        case 'S':
            return Cell::SHELTER;
        default:
            return Cell::CRYSTAL;
    }
}
char to_char(Cell c)
{
    switch(c)
    {
        case Cell::PATH:
            return '.';
        case Cell::CRYSTAL:
            return '#';
        case Cell::ROBOT:
            return '@';
        case Cell::SHELTER:
            return 'S';
        default:
            return ' ';
    }
}

template<typename... Args>
void print_grid(std::mdspan<Args...> grid)
{
    std::cout << "\n";
    for (int i = 0; i < grid.extent(0); i++)
    {
        for (int j = 0; j < grid.extent(1); j++)
            std::cout << to_char(grid[i,j]);

        std::cout << "\n";
    }
}

template<typename T, size_t S>
bool is_in(T e, std::array<T, S> &&collection)
{
    return std::find(collection.begin(), collection.end(), e) != collection.end();
}

int main(int argc, char **argv)
{
    auto input_file = std::ifstream("input");
    std::vector<std::vector<Cell>> data;
    std::vector<std::mdspan<Cell, std::dims<2>>> grids;

    int i = 0;
    data.push_back({});
    int size;
    while (input_file)
    {
        std::string line;
        std::getline(input_file, line);
        if (line.empty())
        {
            data.push_back({});
            grids.push_back(std::mdspan(data[i].data(), data[i].size() / size, size));
            i++;
            continue;
        }

        size = line.size();
        for (int k = 0; k < size; k++)
            data[i].push_back(from_char(line[k]));
    }


    for (int i = 0; i < grids.size(); i++)
        print_grid(grids[i]);

    std::cout << "Answer 1: " << "??" << "\n";
    std::cout << "Answer 2: " << "??" << "\n";
}
