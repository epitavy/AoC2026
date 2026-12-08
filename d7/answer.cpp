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

    void reverse_unsolvable_dependencies(std::unordered_map<std::string, ShrdPoint> &points)
    {
        for (int i = 0; i < dep1.size(); i++)
        {
            if (!dep1[i].empty() && !dep2[i].empty()) // In between
            {
                std::string a = dep1[i];
                std::string b = dep2[i];
                if (!points.contains(a)) points[a] = std::make_shared<Point>(a);
                if (!points.contains(b)) points[b] = std::make_shared<Point>(b);


                if (!points[a]->solve_dependencies())
                    points[a]->add_dependency(this->name, b, false);
                if (!points[b]->solve_dependencies())
                    points[b]->add_dependency(this->name, a, false); //, 2*loc - points[b]->loc);
            }
            else if (!dep1[i].empty())
            {
                std::string a = dep1[i];
                if (!points.contains(a)) points[a] = std::make_shared<Point>(a);
                if (!points[a]->solve_dependencies())
                    points[a]->add_dependency(Coord({0,0}) - offsets[i], name);
            }
        }
    }
    void build_dependency_graph(const std::unordered_map<std::string, ShrdPoint> &points)
    {
        building = true;
        for (int i = dep1p.size(); i < dep1.size(); i++)
        {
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
    friend ShrdPoint get_depends_on(std::string name, const std::unordered_map<std::string, ShrdPoint> &points);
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

ShrdPoint get_depends_on(std::string name, const std::unordered_map<std::string, ShrdPoint> &points)
{
    for (const auto [n, p] : points)
    {
        for (auto d : p->dep1)
            if (name == d)
                return p;
        for (auto d : p->dep2)
            if (name == d)
                return p;
    }

    return nullptr;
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

    std::unordered_map<std::string, ShrdPoint> pcopy{points.begin(), points.end()};
    for (auto [n, p] : pcopy)
        p->reverse_unsolvable_dependencies(points);

    std::cout << "=========================================\n";

    xpoint = points["X"];
    //xpoint->build_dependency_graph(points);
    //xpoint->solve_dependencies();

    /*
    std::cout << *points["X"] << "\n";
    std::cout << *points["C"] << "\n";
    std::cout << *points["WR"] << "\n";
    std::cout << *points["KC"] << "\n";
    std::cout << *points["GWV"] << "\n";
    std::cout << *points["TPQQ"] << "\n";
    */

    std::ofstream dot_file("graph.dot");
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
