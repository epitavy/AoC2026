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

            // std::cout << "Add " << a << " - " << b << "\n";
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

            std::cout << "Corners: ";
            for (auto c : corners)
                std::cout << c << " ";
            std::cout << "\n";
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
                        std::cout << "Testing " << id << " for ("<< i << ", " << j << "), neighbors with " << lattice[i-1, j] ;
                        if (lattice[i-1,j-1] == id || !are_neighbors(id, lattice[i-1, j]))
                        {
                            std::cout << "... not neighbors\n";
                            continue;
                        }
                        lattice[i,j] = id;
                        std::cout << "...ok\n";
                        break;
                    }
                }

                if (i+1 < size)
                {
                    // Find node at lattice[i+1, 0]
                    for (const Id id : connections[lattice[i, 0]])
                    {
                        std::cout << "Looking for lattice[" << i << ", 0] " << id << " ";
                        if (lattice[i-1, 0] != id && get_degree(id) == (i == size-2 ? 2 : 3))
                        {
                            lattice[i+1,0] = id;
                            std::cout << "... good\n";
                            break;
                        }
                        std::cout << " ...not good\n";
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
    grid.display();


    int total_sum = 0;
    int total_sumd1 = 0;

    std::cout << "Answer 1: " << grid.get_middle() << "\n";
    std::cout << "Answer 2: " << total_sumd1 << "\n";
}
