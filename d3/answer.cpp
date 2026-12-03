#include <iostream>
#include <fstream>
#include <vector>
#include <array>
#include <mdspan>


int read_input(std::vector<uint8_t> &data)
{
    auto input_file = std::ifstream("input");
    int grid_size = 0;

    while(input_file)
    {
        std::string line;
        std::getline(input_file, line);
        if (grid_size == 0)
            grid_size = line.size();

        for (char c : line)
        {
            if (c == '#')
                data.push_back(1);
            else if (c == '.')
                data.push_back(0);
        }
    }

    return grid_size;
}

template<typename ...MDArgs>
int count_squares(std::mdspan<uint8_t, MDArgs...> grid, int size)
{
    int gsize = grid.extent(0);
    int count = 0;
    for (int i = 0; i < gsize - size; i++)
    {
        for (int j = 0; j < gsize - size; j++)
        {
            if (grid[i,j] && grid[i+size,j] && grid[i,j+size] && grid[i+size,j+size])
                count++;
        }
    }

    return count;
}

std::ostream& operator<<(std::ostream &out, std::array<int, 2> arr)
{
    return out << "(" << arr[0] << ", " << arr[1] << ")";
}

template<typename ...MDArgs>
int count_rotated_squares(std::mdspan<uint8_t, MDArgs...> grid, int size)
{
    int gsize = grid.extent(0);
    int count = 0;
    for (int i = 0; i < gsize; i++)
    {
        for (int j = 0; j < gsize; j++)
        {
            if (!grid[i,j])
                continue;

            for (int angle = 0; angle < size; angle++)
            {
                std::array<int, 2> ul, ur, bl, br;
                ul = {i, j};
                ur = {i + angle, j + size - angle};
                bl = {i + size - angle, j - angle};
                br = {i + size, j + size - 2*angle};

                if(i + size >= gsize)
                    continue;

                if (j + size - angle >= gsize || i + size - angle >= gsize)
                    continue;

                if (j + size - 2*angle < 0 || j - angle < 0)
                    continue;

                if (grid[ul] && grid[ur] && grid[bl] && grid[br])
                {
                    count++;
                    // std::cout << ul << " " << ur << "\n" << bl << " " << br << "\n";
                    // std::cout << "Counted !\n";
                }
            }
        }
    }

    return count;
}

int main(int argc, char **argv)
{
    std::vector<uint8_t> data;
    int grid_size = read_input(data);
    auto grid = std::mdspan(data.data(), grid_size, grid_size);

    int total_count = 0;
    int total_rotated_count = 0;
    for (int i = 1; i < grid_size; i++)
    {
        total_count += count_squares(grid, i);
        total_rotated_count += count_rotated_squares(grid, i);
    }

    std::cout << "Answer 1: " << total_count << "\n";
    std::cout << "Answer 2: " << total_rotated_count << "\n";
}
