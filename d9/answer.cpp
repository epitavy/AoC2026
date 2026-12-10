#include <iostream>
#include <fstream>
#include <vector>
#include <mdspan>

enum class Trace
{
    VERTICAL,
    HORIZONTAL,
    BLOCK,
    DAMAGED,
    ABOVELEFT,
    ABOVERIGHT,
    BELOWLEFT,
    BELOWRIGHT
};

Trace from_char(char c)
{
    switch(c)
    {
        case '|':
            return Trace::VERTICAL;
        case '-':
            return Trace::HORIZONTAL;
        case '#':
            return Trace::BLOCK;
        case '.':
            return Trace::DAMAGED;
        case 'J':
            return Trace::ABOVELEFT;
        case 'L':
            return Trace::ABOVERIGHT;
        case '7':
            return Trace::BELOWLEFT;
        case 'F':
            return Trace::BELOWRIGHT;
        default:
            return Trace::DAMAGED;
    }
}
char to_char(Trace t)
{
    switch(t)
    {
        case Trace::VERTICAL:
            return '|';
        case Trace::HORIZONTAL:
            return '-';
        case Trace::BLOCK:
            return '#';
        case Trace::DAMAGED:
            return '.';
        case Trace::ABOVELEFT:
            return 'J';
        case Trace::ABOVERIGHT:
            return 'L';
        case Trace::BELOWLEFT:
            return '7';
        case Trace::BELOWRIGHT:
            return 'F';
        default:
            return '?';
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

template<typename... Args>
void find_obvious_trace(std::mdspan<Args...> &grid)
{
    for (int i = 0; i < grid.extent(0); i++)
    {
        for (int j = 0; j < grid.extent(1); j++)
        {
            if (grid[i,j] != Trace::DAMAGED) continue;

            bool noleft = (j == 0 || is_in(grid[i,j-1], std::array{Trace::BLOCK, Trace::ABOVELEFT, Trace::BELOWLEFT, Trace::VERTICAL}));
            bool noright = (j == grid.extent(1) - 1 || is_in(grid[i,j+1], std::array{Trace::BLOCK, Trace::ABOVERIGHT, Trace::BELOWRIGHT, Trace::VERTICAL}));
            bool nobelow = (i == grid.extent(0) - 1 || is_in(grid[i+1,j], std::array{Trace::BLOCK, Trace::BELOWRIGHT, Trace::BELOWLEFT, Trace::HORIZONTAL}));
            bool noabove = (i == 0 || is_in(grid[i-1,j], std::array{Trace::BLOCK, Trace::ABOVERIGHT, Trace::ABOVELEFT, Trace::HORIZONTAL}));

            bool left = (j > 0 && is_in(grid[i, j-1], std::array{Trace::HORIZONTAL, Trace::BELOWRIGHT, Trace::ABOVERIGHT}));
            bool right = (j < grid.extent(1) - 1 && is_in(grid[i, j+1], std::array{Trace::HORIZONTAL, Trace::BELOWLEFT, Trace::ABOVELEFT}));
            bool above = (i > 0 && is_in(grid[i-1, j], std::array{Trace::VERTICAL, Trace::BELOWRIGHT, Trace::BELOWLEFT}));
            bool below = (i < grid.extent(1) - 1 && is_in(grid[i+1, j], std::array{Trace::VERTICAL, Trace::ABOVERIGHT, Trace::ABOVELEFT}));

            if (noleft && noright)
                grid[i,j] = Trace::VERTICAL;
            else if (noabove && nobelow)
                grid[i,j] = Trace::HORIZONTAL;
            else if (noleft && nobelow)
                grid[i,j] = Trace::ABOVERIGHT;
            else if (noleft && noabove)
                grid[i,j] = Trace::BELOWRIGHT;
            else if (noright && nobelow)
                grid[i,j] = Trace::ABOVELEFT;
            else if (noright && noabove)
                grid[i,j] = Trace::BELOWLEFT;
            else if (left && right)
                grid[i,j] = Trace::HORIZONTAL;
            else if (above && below)
                grid[i,j] = Trace::VERTICAL;
            else if (left && below)
                grid[i,j] = Trace::BELOWLEFT;
            else if (left && above)
                grid[i,j] = Trace::ABOVELEFT;
            else if (right && below)
                grid[i,j] = Trace::BELOWRIGHT;
            else if (right && above)
                grid[i,j] = Trace::ABOVERIGHT;
        }
    }
}

template<typename... Args>
int is_eulerian(const std::mdspan<Args...> &grid)
{
    auto handle = grid.data_handle();
    size_t gsize = grid.extent(0) * grid.extent(1);
    if (std::count(handle, handle + gsize, Trace::DAMAGED) > 0)
        return -1;

    size_t block_count = std::count(handle, handle + gsize, Trace::BLOCK);
    size_t expected = gsize - block_count;
    size_t count = 1;
    size_t i = 0, j = 1;
    size_t ib = 0, jb = 0;
    size_t isave = i, jsave = j;

    while ((i != 0 || j != 0) && count < expected)
    {
        isave = i;
        jsave = j;
        count++;
        std::cout << "Count: " << count << ", (" << i << ", " << j << ") " << to_char(grid[i,j]) << "\n";
        switch(grid[i,j])
        {
            case Trace::VERTICAL:
                if (ib == i-1)
                    i++;
                else
                    i--;
                break;
            case Trace::HORIZONTAL:
                if (jb == j-1)
                    j++;
                else
                    j--;
                break;
            case Trace::ABOVELEFT:
                if (jb == j-1)
                    i--;
                else
                    j--;
                break;
            case Trace::ABOVERIGHT:
                if (jb == j+1)
                    i--;
                else
                    j++;
                break;
            case Trace::BELOWLEFT:
                if (jb == j-1)
                    i++;
                else
                    j--;
                break;
            case Trace::BELOWRIGHT:
                if (jb == j+1)
                    i++;
                else
                    j++;
                break;
            case Trace::DAMAGED:
            case Trace::BLOCK:
                break;
        }
        ib = isave;
        jb = jsave;
    }

    std::cout << i << ", " << j << ", " << count << ", " << expected << "\n";
    return (i == 0 && j == 0 && count == expected);
}

template<typename... Args>
bool backtrack(std::mdspan<Args...> &grid)
{
    int res = is_eulerian(grid);
    if (res == 1)
        return true;
    if (res == 0)
        return false;

    if (grid[0, 4] == Trace::BELOWLEFT)
    {
        print_grid(grid);
        std::string line;
        std::getline(std::cin, line);
    }

    for (int i = 0; i < grid.extent(0); i++)
    {
        for (int j = 0; j < grid.extent(1); j++)
        {
            if (grid[i,j] != Trace::DAMAGED) continue;

            bool noleft = (j == 0 || is_in(grid[i,j-1], std::array{Trace::BLOCK, Trace::ABOVELEFT, Trace::BELOWLEFT, Trace::VERTICAL}));
            bool noright = (j == grid.extent(1) - 1 || is_in(grid[i,j+1], std::array{Trace::BLOCK, Trace::ABOVERIGHT, Trace::BELOWRIGHT, Trace::VERTICAL}));
            bool nobelow = (i == grid.extent(0) - 1 || is_in(grid[i+1,j], std::array{Trace::BLOCK, Trace::BELOWRIGHT, Trace::BELOWLEFT, Trace::HORIZONTAL}));
            bool noabove = (i == 0 || is_in(grid[i-1,j], std::array{Trace::BLOCK, Trace::ABOVERIGHT, Trace::ABOVELEFT, Trace::HORIZONTAL}));

            bool left = (j > 0 && is_in(grid[i, j-1], std::array{Trace::HORIZONTAL, Trace::BELOWRIGHT, Trace::ABOVERIGHT}));
            bool right = (j < grid.extent(1) - 1 && is_in(grid[i, j+1], std::array{Trace::HORIZONTAL, Trace::BELOWLEFT, Trace::ABOVELEFT}));
            bool above = (i > 0 && is_in(grid[i-1, j], std::array{Trace::VERTICAL, Trace::BELOWRIGHT, Trace::BELOWLEFT}));
            bool below = (i < grid.extent(1) - 1 && is_in(grid[i+1, j], std::array{Trace::VERTICAL, Trace::ABOVERIGHT, Trace::ABOVELEFT}));

            if (!(above || below) && !noleft && !noright)
            {
                grid[i,j] = Trace::HORIZONTAL;
                if (backtrack(grid)) return true;
            }
            if (!(left || right) && !noabove && !nobelow)
            {
                grid[i,j] = Trace::VERTICAL;
                if (backtrack(grid)) return true;
            }
            if (!(left || below) && !noabove && !noright)
            {
                grid[i,j] = Trace::ABOVERIGHT;
                if (backtrack(grid)) return true;
            }
            if (!(right || below) && !noabove && !noleft)
            {
                grid[i,j] = Trace::ABOVELEFT;
                if (backtrack(grid)) return true;
            }
            if (!(left || above) && !nobelow && !noright)
            {
                grid[i,j] = Trace::BELOWRIGHT;
                if (backtrack(grid)) return true;
            }
            if (!(right || above) && !nobelow && !noleft)
            {
                grid[i,j] = Trace::BELOWLEFT;
                if (backtrack(grid)) return true;
            }
            /*
            if (!(above || below) && ((left && !noright) || (right && !noleft)))
            {
                grid[i,j] = Trace::HORIZONTAL;
                if (backtrack(grid)) return true;
            }
            if (!(left || right) && ((above && !nobelow) || (below && !noabove)))
            {
                grid[i,j] = Trace::VERTICAL;
                if (backtrack(grid)) return true;
            }
            if (!(left || below) && ((above && !noright) || (right && !noright)))
            {
                grid[i,j] = Trace::ABOVERIGHT;
                if (backtrack(grid)) return true;
            }
            if (!(right || below) && ((above && !noleft) || (left && !noabove)))
            {
                grid[i,j] = Trace::ABOVELEFT;
                if (backtrack(grid)) return true;
            }
            if (!(left || above) && ((below && !noright) || (right && !nobelow)))
            {
                grid[i,j] = Trace::BELOWRIGHT;
                if (backtrack(grid)) return true;
            }
            if (!(right || above) && ((below && !noleft) || (left && !nobelow)))
            {
                grid[i,j] = Trace::BELOWLEFT;
                if (backtrack(grid)) return true;
            }
            */

            grid[i,j] = Trace::DAMAGED;

            return false;
        }
    }

    return false;
}

template<typename... Args>
long grid_cost(std::mdspan<Args...> grid)
{
    long cost = 0;
    for (int i = 0; i < grid.extent(0); i++)
    {
        for (int j = 0; j < grid.extent(1); j++)
        {
            long coordcost = 1000*j + i + 1;
            switch (grid[i,j])
            {
                case Trace::VERTICAL:
                    cost += coordcost * 2;
                    break;
                case Trace::HORIZONTAL:
                    cost += coordcost * 3;
                    break;
                case Trace::ABOVELEFT:
                    cost += coordcost * 13;
                    break;
                case Trace::ABOVERIGHT:
                    cost += coordcost * 11;
                    break;
                case Trace::BELOWLEFT:
                    cost += coordcost * 7;
                    break;
                case Trace::BELOWRIGHT:
                    cost += coordcost * 5;
                    break;
                case Trace::BLOCK:
                case Trace::DAMAGED:
                default:
                    break;
            }
        }
    }
    return cost;
}

std::string build_next_step(std::string s, int step)
{
    std::string append = s.substr(step-1, step);
    std::reverse(append.begin(), append.end());
    return s + append;
}

int main(int argc, char **argv)
{
    auto input_file = std::ifstream("input");
    std::vector<Trace> data;
    size_t size;

    while (input_file)
    {
        std::string line;
        std::getline(input_file, line);
        if (line.empty()) continue;

        size = line.size();
        for (int i = 0; i < size; i++)
            data.push_back(from_char(line[i]));
    }

    auto grid = std::mdspan(data.data(), size, size);

    std::cout << "Size: " << size << "\n";
    print_grid(grid);
    std::cout << "\n";

    long cost = 0;
    while (grid_cost(grid) != cost)
    {
        cost = grid_cost(grid);
        find_obvious_trace(grid);
        std::cout << "Running once\n";
    }
    print_grid(grid);

    if (!backtrack(grid))
        std::cout << "This is a big fail\n";
    else
        std::cout << "Success !\n";
    print_grid(grid);

    std::cout << "Answer 1: " << cost << "\n";
    std::cout << "Answer 2: " << grid_cost(grid) << "\n";
}
