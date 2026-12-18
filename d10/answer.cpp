#include <iostream>
#include <fstream>
#include <vector>
#include <mdspan>
#include <stack>

using Coord = std::pair<size_t, size_t>;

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

template<typename... Args>
int min_distance_to_shelter(std::mdspan<Args...> grid, Coord robot)
{
    size_t height = grid.extent(0);
    size_t width = grid.extent(1);

    std::vector<int> distdata(height * width, -1);
    std::stack<Coord> coord_stack;

    auto distance = std::mdspan(distdata.data(), height, width);

    size_t ri, rj;
    std::tie(ri, rj) = robot;
    distance[ri,rj] = 0;
    coord_stack.push({ri, rj});

    while (true)
    {
        if (coord_stack.empty())
            break;

        std::tie(ri, rj) = coord_stack.top();
        coord_stack.pop();

        if (grid[ri,rj] == Cell::SHELTER)
            break;

        // Update condition to update disance when shorter path is found

        if (ri > 0 && (grid[ri-1,rj] == Cell::PATH || grid[ri-1,rj] == Cell::SHELTER) && distance[ri-1,rj] == -1)
        {
            distance[ri-1,rj] = distance[ri,rj] + 1;
            coord_stack.push({ri-1, rj});
        }
        if (ri < height - 1 && (grid[ri+1,rj] == Cell::PATH || grid[ri+1,rj] == Cell::SHELTER) && distance[ri+1,rj] == -1)
        {
            distance[ri+1,rj] = distance[ri,rj] + 1;
            coord_stack.push({ri+1, rj});
        }
        if (rj > 0 && (grid[ri,rj-1] == Cell::PATH || grid[ri,rj-1] == Cell::SHELTER) && distance[ri,rj-1] == -1)
        {
            distance[ri,rj-1] = distance[ri,rj] + 1;
            coord_stack.push({ri, rj-1});
        }
        if (rj < width - 1 && (grid[ri,rj+1] == Cell::PATH || grid[ri,rj+1] == Cell::SHELTER) && distance[ri,rj+1] == -1)
        {
            distance[ri,rj+1] = distance[ri,rj] + 1;
            coord_stack.push({ri, rj+1});
        }
    }

    return distance[ri,rj];
}

template<typename... Args>
std::vector<Coord> get_robots_pos(std::mdspan<Args...> grid)
{
    std::vector<Coord> pos;

    for (int i = 0; i < grid.extent(0); i++)
    {
        for (int j = 0; j < grid.extent(1); j++)
        {
            if (grid[i,j] == Cell::ROBOT)
                pos.push_back({i,j});
        }
    }

    return pos;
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


    long product = 1;
    for (auto grid : grids)
    {
        long sum = 0;
        for (auto robot : get_robots_pos(grid))
            sum += min_distance_to_shelter(grid, robot);
        product *= sum;
    }

    std::cout << "Answer 1: " << product << "\n";
    std::cout << "Answer 2: " << "??" << "\n";
}
