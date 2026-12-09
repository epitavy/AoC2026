#include <iostream>
#include <fstream>
#include <memory>
#include <vector>
#include <regex>
#include <cassert>
#include <unordered_map>

class Point;
using Coord = std::pair<long, long>;
using ShrdPoint = std::shared_ptr<Point>;

Coord operator*(int a, Coord b)
{
    return {a * b.first, a * b.second};
}

Coord operator+(Coord a, Coord b)
{
    return {a.first + b.first, a.second + b.second};
}

Coord operator-(Coord a, Coord b)
{
    return {a.first - b.first, a.second - b.second};
}

template<typename T>
Coord operator/(Coord a, T d)
{
    return {a.first / d, a.second / d};
}

class Point
{
    public:
    Point(std::string name)
        : name(name) { }
    Point(std::string name, Coord loc)
        : name(name), loc(loc), resolved(true) { }

    void fix_dependency_graph_with_reverse(std::unordered_map<std::string, ShrdPoint> &points, std::ostream& dotfile)
    {
        building = true;
        if (resolved)
            dotfile << name << " [color=\"red\"]\n";

        for (int i = 0; i < dep1.size(); i++)
        {
            std::string a = dep1[i];
            std::string b = dep2[i];
            std::string c = dep3[i];

            if (a.empty())
                continue;

            dotfile << name << " -> " << a << "\n";

            if (!points.contains(a))
            {
                points[a] = std::make_shared<Point>(a);
                std::vector<ShrdPoint> depsa = get_depends_on(a, points);
                for (auto p : depsa)
                {
                    if (p->name == name)
                        continue;

                    reverse_dependency(points[a], p, dotfile);
                    if (std::all_of(p->dep1.begin(), p->dep1.end(), [](auto s) { return s.empty(); }))
                    {
                        std::vector<ShrdPoint> depsp = get_depends_on(p->name, points);
                        for (auto pp : depsp)
                        {
                            if (pp->name == a)
                                continue;

                            reverse_dependency(pp, p, dotfile);
                        }
                    }
                }
            }
            if (!points[a]->building)
                points[a]->fix_dependency_graph_with_reverse(points, dotfile);

            if (!b.empty())
            {
                dotfile << name << " -> " << b << "\n";

                if (!points.contains(b))
                {
                    points[b] = std::make_shared<Point>(b);
                    std::vector<ShrdPoint> depsb = get_depends_on(b, points);
                    for (auto p : depsb)
                    {
                        if (p->name != name)
                            reverse_dependency(points[b], p, dotfile);
                    }
                }
                if (!points[b]->building)
                    points[b]->fix_dependency_graph_with_reverse(points, dotfile);
            }
            if (!c.empty())
            {
                dotfile << name << " -> " << c << "\n";

                if (!points.contains(c))
                {
                    points[c] = std::make_shared<Point>(c);
                    std::vector<ShrdPoint> depsc = get_depends_on(c, points);
                    for (auto p : depsc)
                    {
                        if (p->name != name)
                            reverse_dependency(points[c], p, dotfile);
                    }
                }
                if (!points[c]->building)
                    points[c]->fix_dependency_graph_with_reverse(points, dotfile);
            }
        }
        building = false;
    }

    static void reverse_dependency(ShrdPoint a, ShrdPoint b)
    {
        std::ofstream devnull("/dev/null");
        reverse_dependency(a, b, devnull);
    }

    static void reverse_dependency(ShrdPoint a, ShrdPoint b, std::ostream& dotfile)
    {
        for (int i = 0; i < a->dep1.size(); i++)
        {
            if (a->dep1[i] == b->name)
            {
                if (a->dep2[i].empty()) // Offset
                {
                    b->add_dependency(Coord({0,0}) - a->offsets[i], a->name);
                    //dotfile << b->name << " -> " << a->name << "\n";
                }
                else // In between
                {
                    b->add_dependency(a->name, a->dep2[i], false); //, 2*a->loc - b->loc);
                    //dotfile << b->name << " -> " << a->name << "\n";
                    //dotfile << b->name << " -> " << a->dep2[i] << "\n";
                }

                a->dep1[i] = "";
                a->dep2[i] = "";
                return;
            }
            if (a->dep2[i] == b->name)
            {
                b->add_dependency(a->name, a->dep1[i], false); //, 2*a->loc - b->loc);
                //dotfile << b->name << " -> " << a->name << "\n";
                //dotfile << b->name << " -> " << a->dep1[i] << "\n";

                a->dep1[i] = "";
                a->dep2[i] = "";
                return;
            }
        }

        for (int i = 0; i < b->dep1.size(); i++)
        {
            if (b->dep1[i] == a->name)
            {
                if (b->dep2[i].empty()) // Offset
                {
                    a->add_dependency(Coord({0,0}) - b->offsets[i], b->name);
                    //dotfile << a->name << " -> " << b->name << "\n";
                }
                else // In between
                {
                    a->add_dependency(b->name, b->dep2[i], false); //, 2*a->loc - b->loc);
                    //dotfile << a->name << " -> " << b->name << "\n";
                    //dotfile << a->name << " -> " << b->dep2[i] << "\n";
                }

                b->dep1[i] = "";
                b->dep2[i] = "";
                return;
            }
            if (b->dep2[i] == a->name)
            {
                a->add_dependency(b->name, b->dep1[i], false); //, 2*a->loc - b->loc);
                //dotfile << a->name << " -> " << b->name << "\n";
                //dotfile << a->name << " -> " << b->dep1[i] << "\n";

                b->dep1[i] = "";
                b->dep2[i] = "";
                return;
            }
        }
    }

    void build_dependency_graph(const std::unordered_map<std::string, ShrdPoint> &points)
    {
        building = true;
        for (int i = 0; i < dep1.size(); i++)
        {
            if (dep1[i].empty())
                continue;

            ShrdPoint a = nullptr;
            ShrdPoint b = nullptr;
            ShrdPoint c = nullptr;

            if (!dep1[i].empty() && points.contains(dep1[i]))
            {
                a = points.at(dep1[i]);
                if (!a->building)
                    a->build_dependency_graph(points);

            }
            if (!dep2[i].empty() && points.contains(dep2[i]))
            {
                b = points.at(dep2[i]);
                if (!b->building)
                    b->build_dependency_graph(points);
            }
            if (!dep3[i].empty() && points.contains(dep3[i]))
            {
                c = points.at(dep3[i]);
                if (!c->building)
                    c->build_dependency_graph(points);
            }
            dep1p.push_back(a);
            dep2p.push_back(b);
            dep3p.push_back(c);
        }
        building = false;
    }

    void add_dependency(std::string a, std::string b, bool between)
    {
        if (between)
        {
            dep1.push_back(a);
            dep2.push_back(b);
            dep3.push_back("");
        }
        else
        {
            dep1.push_back(a);
            dep2.push_back("");
            dep3.push_back(b);
        }
        offsets.push_back({});
    }

    void add_dependency(Coord offset, std::string a)
    {
        offsets.push_back(offset);
        dep1.push_back(a);
        dep2.push_back("");
        dep3.push_back("");
    }

    bool solve_dependencies()
    {
        if (resolved)
            return true;
        building = true;

        for (int i = 0; i < dep1p.size(); i++)
        {
            bool success = !dep1p[i]->building && dep1p[i]->solve_dependencies();
            if (!success)
                continue;

            if (dep2p[i] == nullptr && dep3p[i] == nullptr) // Offset point
            {
                loc = dep1p[i]->loc;
                loc = loc + offsets[i];
                resolved = true;
                building = false;
                return true;
            }
            else if (dep2p[i] != nullptr && !dep2p[i]->building &&  dep2p[i]->solve_dependencies()) // Between
            {
                loc = (dep1p[i]->loc + dep2p[i]->loc) / 2;
                resolved = true;
                building = false;
                return true;
            }
            else if (dep3p[i] != nullptr && !dep3p[i]->building && dep3p[i]->solve_dependencies()) // On side
            {
                loc = 2*dep1p[i]->loc - dep3p[i]->loc;
                resolved = true;
                building = false;
                return true;
            }
        }
        building = false;
        // std::cout << "Failed to solve " << *this << "\n";
        return false;
    }

    public:
    const std::string name;

    bool resolved = false;
    bool building = false;
    Coord loc;
    std::vector<ShrdPoint> dep1p;
    std::vector<ShrdPoint> dep2p;
    std::vector<ShrdPoint> dep3p;
    std::vector<Coord> offsets;
    std::vector<std::string> dep1;
    std::vector<std::string> dep2;
    std::vector<std::string> dep3;

    friend std::ostream& operator<<(std::ostream &out, const Point& a);
    friend std::vector<ShrdPoint> get_depends_on(std::string name, const std::unordered_map<std::string, ShrdPoint> &points);
    private:
};


std::ostream& operator<<(std::ostream &out, const Point& a)
{
    out << "Point(" << a.name << ")";
    for (int i = 0; i < a.dep1.size(); i++)
    {
        if (a.resolved)
            out << " at (" << a.loc.first << ", " << a.loc.second << ")";
        else if (a.dep2[i].empty() && a.dep3[i].empty())
            out << " is (" << a.offsets[i].first << ", " << a.offsets[i].second << ") from " << a.dep1[i];
        else if (a.dep2[i].empty())
            out << " side to " << a.dep1[i] << " and " << a.dep3[i];
        else
            out << " between " << a.dep1[i] << " and " << a.dep2[i];
    }

    return out;
}

std::vector<ShrdPoint> get_depends_on(std::string name, const std::unordered_map<std::string, ShrdPoint> &points)
{
    std::vector<ShrdPoint> pts;
    for (const auto [n, p] : points)
    {
        for (auto d : p->dep1)
            if (name == d)
                pts.push_back(p);
        for (auto d : p->dep2)
            if (name == d)
                pts.push_back(p);
    }

    return pts;
}


int main(int argc, char **argv)
{
    auto input_file = std::ifstream("input");
    const std::regex pattern_between("([A-Z]+) is between ([A-Z]+) and ([A-Z]+)");
    const std::regex pattern_at("([A-Z]+) is at (\\d+),(\\d+)");
    const std::regex pattern_from("([A-Z]+) is ([-\\+]?\\d+),([-\\+]?\\d+) from ([A-Z]+)");

    std::unordered_map<std::string, ShrdPoint> points;
    ShrdPoint shovel = nullptr;
    ShrdPoint xpoint = nullptr;

    while (input_file)
    {
        std::string line;
        std::getline(input_file, line);
        if (line.empty())
            continue;

        std::smatch matches;
        if (std::regex_match(line, matches, pattern_between))
        {
            std::string p = matches[1].str();
            std::string a = matches[2].str();
            std::string b = matches[3].str();
            if (!points.contains(p))
                points[p] = std::make_shared<Point>(p);
            points[p]->add_dependency(a, b, true);
        }
        else if (std::regex_match(line, matches, pattern_at))
        {
            std::string p = matches[1].str();
            Coord loc = {std::stol(matches[2].str()), std::stol(matches[3].str())};
            points[p] = std::make_shared<Point>(p, loc);
        }
        else if (std::regex_match(line, matches, pattern_from))
        {
            std::string p = matches[1].str();
            Coord loc = {std::stol(matches[2].str()), std::stol(matches[3].str())};
            std::string from = matches[4].str();
            if (!points.contains(p))
                points[p] = std::make_shared<Point>(p);
            points[p]->add_dependency(loc, from);
        }
        else
        {
            std::cout << line << " DONT MATCH\n";
        }

    }

    shovel = points["SHOVEL"];

    std::cout << "count : " << points.size() << "\n";
    std::cout << *shovel << "\n";

    std::cout <<"Graphifying ... \n";

    shovel->build_dependency_graph(points);
    shovel->solve_dependencies();

    std::cout << "=========================================\n";

    ShrdPoint revX = get_depends_on("X", points)[0];
    points["X"] = std::make_shared<Point>("X");
    xpoint = points["X"];
    Point::reverse_dependency(xpoint, revX);

    std::ofstream dot_file("graph.dot");
    dot_file << "digraph g {\n";
    dot_file << " X [style=\"filled\" fillcolor=\"red\"]\n";
    xpoint->fix_dependency_graph_with_reverse(points, dot_file);
    dot_file << "}";

    xpoint->build_dependency_graph(points);
    xpoint->solve_dependencies();


    dot_file = std::ofstream("graph_solved.dot");
    dot_file << "digraph g {\n";
    dot_file << " X [style=\"filled\" fillcolor=\"red\"]\n";
    for (auto [n, p] : points)
    {
        if (p->resolved)
            dot_file << n << " [color=\"red\"]\n";
        for (auto id : p->dep1)
        {
            if (!id.empty())
                dot_file << n << " -> " << id << ";\n";
        }
        for (auto id : p->dep2)
        {
            if (!id.empty())
                dot_file << n << " -> " << id << ";\n";
        }
        for (auto id : p->dep3)
        {
            if (!id.empty())
                dot_file << n << " -> " << id << ";\n";
        }
    }
    dot_file << "}";

    std::cout << "Answer 1: " << *shovel << "\n";
    std::cout << "Answer 2: " << *xpoint << "\n";
}
