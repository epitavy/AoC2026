#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <regex>
#include <cassert>
#include <mdspan>

using Id = uint16_t;

class Graph
{
    public:
        Graph() = default;
        void add_connection(Id a, Id b)
        {
            if (connections.contains(a))
                connections[a].push_back(b);
            else
                connections[a] = {b};
            if (connections.contains(b))
                connections[b].push_back(a);
            else
                connections[b] = {a};
        }

        std::pair<int, int> get_coord(Id id)
        {
            for (int i = 0; i < lattice.extent(0); i++)
            {
                for (int j = 0; j < lattice.extent(1); j++)
                {
                    if (lattice[i,j] == id)
                        return { i, j };
                }
            }

            return {0,0};
        }

        size_t get_size()
        {
            return lattice.extent(0);
        }

        int get_degree(Id id)
        {
            return connections[id].size();
        }

        bool are_neighbors(Id a, Id b)
        {
            const auto& con = connections[a];
            return std::find(con.begin(), con.end(), b) != con.end();
        }

        void compute_corners()
        {
            for (auto [node, con] : connections)
            {
                if (con.size() == 2)
                    corners.push_back(node);
            }

            assert(corners.size() == 4);
        }

        void build_lattice()
        {
            Id start = corners[0];
            Id current = start;
            Id previous = start;
            std::vector<Id> top_line;

            // Build top line
            while(true)
            {
                top_line.push_back(current);
                for (const Id id : connections[current])
                {
                    if (id == previous || get_degree(id) == 4)
                        continue;
                    previous = current;
                    current = id;
                    break;
                }

                if (get_degree(current) == 2) // Terminate edge
                    break;
            }

            top_line.push_back(current);
            size_t size = top_line.size();

            lattice_data = std::vector<Id>(size*size, 0);
            lattice = std::mdspan(lattice_data.data(), size, size);

            for (int i = 0; i < size; i++)
                lattice[0, i] = top_line[i];


            assert(get_degree(lattice[0, size-1]) == 2);

            // Find node at lattice[1, 0]
            for (const Id id : connections[lattice[0, 0]])
            {
                if (lattice[0, 1] != id)
                {
                    lattice[1, 0] = id;
                    break;
                }
            }


            // Build the rest
            for (int i = 1; i < size; i++)
            {
                for (int j = 1; j < size; j++)
                {
                    for (const Id id : connections[lattice[i,j-1]])
                    {
                        if (lattice[i-1,j-1] == id || !are_neighbors(id, lattice[i-1, j]))
                            continue;

                        lattice[i,j] = id;
                        break;
                    }
                }

                if (i+1 < size)
                {
                    // Find node at lattice[i+1, 0]
                    for (const Id id : connections[lattice[i, 0]])
                    {
                        if (lattice[i-1, 0] != id && get_degree(id) == (i == size-2 ? 2 : 3))
                        {
                            lattice[i+1,0] = id;
                            break;
                        }
                    }
                }
            }
        }

        Id get_middle()
        {
            size_t m = lattice.extent(0) / 2;
            return lattice[m, m];
        }

        void display()
        {
            for (int i = 0; i < lattice.extent(0); i++)
            {
                for (int j = 0; j < lattice.extent(0); j++)
                    std::cout << lattice[i,j] << " ";
                std::cout << "\n";
            }
        }

    private:
        std::map<Id, std::vector<Id>> connections;
        std::vector<Id> corners;
        std::mdspan<Id, std::dims<2>> lattice;
        std::vector<Id> lattice_data;
};

template<typename T>
std::ostream& operator<<(std::ostream& out, std::pair<T,T> p)
{
    return out << "(" << p.first << ", " << p.second << ")";
}

int main(int argc, char **argv)
{
    auto input_file = std::ifstream("input");
    const std::regex pattern("(\\d+)-(\\d+)((?:,\\d+)*)");
    Graph grid;

    while (input_file)
    {
        std::string line;
        input_file >> line;
        if (line.empty())
            continue;

        std::smatch matches;
        std::regex_match(line, matches, pattern);
        Id node = std::stoi(matches[1].str());
        grid.add_connection(node, std::stoi(matches[2].str()));
        std::string tail = matches[3].str();
        const std::regex num_re("(\\d+)");
        std::sregex_token_iterator it(tail.begin(), tail.end(), num_re);
        std::sregex_token_iterator end;

        for (; it != end; ++it) {
            grid.add_connection(node, std::stoi(it->str()));
        }
    }

    grid.compute_corners();
    grid.build_lattice();
    // grid.display();

    auto c1 = grid.get_coord(1);
    auto c2 = grid.get_coord(2);
    auto c3 = grid.get_coord(3);
    auto c2026 = grid.get_coord(2026);

    size_t size = grid.get_size();
    c1.second = size - c1.second;
    c2.second = size - c2.second;
    c3.second = size - c3.second;

    std::pair<int, int> d1 = {47 - c1.first, 30 - c1.second};
    std::pair<int, int> d2 = {29 - c2.first, 59 - c2.second};
    std::pair<int, int> d3 = {56 - c3.first, 35 - c3.second};

    std::cout << "Coord 1: " << c1 << " - " << d1 << "\n";
    std::cout << "Coord 2: " << c2 << " - " << d2 << "\n";
    std::cout << "Coord 3: " << c3 << " - " << d3 << "\n";
    std::cout << "Coord 2026: " << c2026 << "\n";


    std::pair<int, int> soluce = {c2026.first + d1.first, size - c2026.second + d1.second};
    std::cout << "Answer 1: " << grid.get_middle() << "\n";
    std::cout << "Answer 2: " << soluce << "\n";
}
