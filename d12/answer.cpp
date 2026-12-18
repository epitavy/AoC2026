#include <iostream>
#include <fstream>
#include <vector>
#include <mdspan>
#include <cassert>
#include <cmath>
#include <queue>
#include <map>

#include <compare>

struct Room;
std::map<char, Room> rooms;

struct Coord
{
    size_t x;
    size_t y;

    auto operator<=>(const Coord&) const = default;
};

struct Path
{
    Coord start;
    Coord end;
    int length;
};

std::ostream& operator<<(std::ostream& out, const Path& p)
{
    return out << "(" << p.start.x << ", " << p.start.y << ") -> ("
            << p.end.x << ", " << p.end.y << ") " << p.length;
}



struct Room {
    public:
        Room() = default;
        Room(char name,
            std::vector<char> &&template_vec_,
            std::vector<char> &&mundane_vec_): name(name)
        {
            template_vec = std::move(template_vec_);
            mundane_vec = std::move(mundane_vec_);

            size = std::sqrt(template_vec.size());
            template_map = std::mdspan(template_vec.data(), size, size);
            mundane_map = std::mdspan(mundane_vec.data(), size, size);
        }


        void display_template() const
        {
            for (int i = 0; i < size; i++)
            {
                for (int j = 0; j < size; j++)
                {
                    std::cout << template_map[i,j];
                }
                std::cout << "\n";
            }
        }

        void display_mundane() const
        {
            for (int i = 0; i < size; i++)
            {
                for (int j = 0; j < size; j++)
                {
                    std::cout << mundane_map[i,j];
                }
                std::cout << "\n";
            }
        }

        int bfs(Coord start, Coord end)
        {
            std::vector<int> distances_(size*size, -1);
            auto distances = std::mdspan(distances_.data(), size, size);

            distances[start.x, start.y] = 0;

            int dist;
            std::queue<Coord> queue;
            queue.push(start);

            while (!queue.empty())
            {
                Coord current = queue.front();
                auto [x, y] = current;
                queue.pop();

                if (current == end)
                    return distances[x, y];

                if (x > 0 && distances[x-1, y] == -1 && mundane_map[x-1,y] == '.')
                {
                    distances[x-1, y] = distances[x,y] + 1;
                    queue.push({x-1, y});
                }
                if (x < size-1 && distances[x+1, y] == -1 && mundane_map[x+1,y] == '.')
                {
                    distances[x+1, y] = distances[x,y] + 1;
                    queue.push({x+1, y});
                }
                if (y > 0 && distances[x, y-1] == -1 && mundane_map[x,y-1] == '.')
                {
                    distances[x, y-1] = distances[x,y] + 1;
                    queue.push({x, y-1});
                }
                if (y < size-1 && distances[x, y+1] == -1 && mundane_map[x,y+1] == '.')
                {
                    distances[x, y+1] = distances[x,y] + 1;
                    queue.push({x, y+1});
                }
            }

            return -1;
        }

        void compute_fastest_paths(int rec_level)
        {
            assert(paths.size() == rec_level);

            std::array<Path, 6> paths_;
            size_t mid = size / 2;
            Coord north{0, mid}, south{size-1, mid}, east{mid, size-1}, west{mid, 0};
            paths_[0] = Path(north, south, bfs(north, south));
            paths_[1] = Path(north, east, bfs(north, east));
            paths_[2] = Path(north, west, bfs(north, west));
            paths_[3] = Path(north, south, bfs(east, south));
            paths_[4] = Path(north, south, bfs(west, south));
            paths_[5] = Path(north, south, bfs(east, west));
            paths.push_back(paths_);
        }

        Path get_path(std::string path, int rec_level)
        {
            assert(paths.size() > rec_level);
            if (path == "NS")
                return paths[rec_level][0];
            else if (path == "NE")
                return paths[rec_level][1];
            else if (path == "NW")
                return paths[rec_level][2];
            else if (path == "ES")
                return paths[rec_level][3];
            else if (path == "WS")
                return paths[rec_level][4];
            else if (path == "EW")
                return paths[rec_level][5];
            else
                return Path({},{}, -1);
        }


        std::mdspan<char, std::dims<2>> template_map;
        std::mdspan<char, std::dims<2>> mundane_map;
        char name = 0;
    private:
        std::vector<char> template_vec;
        std::vector<char> mundane_vec;
        size_t size;

        // Paths lengths for a given level
        // Order of paths : NS/NE/NW/ES/WS/EW
        std::vector<std::array<Path, 6>> paths;

};

Room parse_map(std::ifstream &file)
{
    std::string line;
    std::getline(file, line);
    while (line.empty()) std::getline(file, line);
    char room_name = line[6];

    std::getline(file, line); // Empty line

    std::vector<char> template_map;
    std::vector<char> mundane_map;

    std::getline(file, line);
    while (!line.empty())
    {
        template_map.insert(template_map.end(), line.c_str(), line.c_str()+line.size());
        std::getline(file, line);
    }

    std::getline(file, line);
    while (!line.empty())
    {
        mundane_map.append_range(line);
        std::getline(file, line);
    }

    return Room(room_name, std::move(template_map), std::move(mundane_map));
}


int main(int argc, char **argv)
{
    auto input_file = std::ifstream("input");


    while (input_file)
    {
        Room room = parse_map(input_file);
        rooms[room.name] = std::move(room);
    }

    for (const auto& [name, room] : rooms)
    {
        std::cout << room.name << "\n";
        room.display_mundane();
        std::cout << "\n";

    }

    for (auto& [name, room] : rooms)
    {
        room.compute_fastest_paths(0);
        std::cout << room.name << " " << room.get_path("NS", 0) << "\n";
    }


    std::cout << "Answer 1: " << "??" << "\n";
    std::cout << "Answer 2: " << "??" << "\n";
}
