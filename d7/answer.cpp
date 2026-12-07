#include <iostream>
#include <fstream>
#include <memory>
#include <vector>
#include <regex>
#include <unordered_map>

class Point;
using Coord = std::pair<long, long>;
using ShrdPoint = std::shared_ptr<Point>;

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
    Point(std::string name, Coord loc)
        : name(name), loc(loc) { }
    Point(std::string name, Coord offset, std::string from)
        : name(name), offset(offset), dep1(from) { }
    Point(std::string name, std::string a, std::string b)
        : name(name), dep1(a), dep2(b) { }
    Point(std::string name, Coord offset, Point* from)
        : name(name), offset(offset), dep1p(from) { }
    Point(std::string name, Point* a, Point* b)
        : name(name), dep1p(a), dep2p(b) { }

    void build_dependency_graph(const std::unordered_map<std::string, ShrdPoint> &points)
    {
        if (dep1.empty())
            return;

        dep1p = points.at(dep1);
        dep1p->build_dependency_graph(points);

        if (dep2.empty())
            return;

        dep2p = points.at(dep2);
        dep2p->build_dependency_graph(points);
    }

    void solve_dependencies()
    {
        if (dep1p == nullptr)
            return;

        dep1p->solve_dependencies();

        if (dep2p == nullptr) // Offset point
        {
            loc = dep1p->loc;
            loc = loc + offset;
            dep1p = nullptr;
            dep1 = "";
        }
        else // Between
        {
            dep2p->solve_dependencies();

            loc = (dep1p->loc + dep2p->loc) / 2;
            dep1p = nullptr;
            dep2p = nullptr;
            dep1 = "";
            dep2 = "";
        }
    }

    const std::string name;

    private:
    Coord loc;
    ShrdPoint dep1p = nullptr;
    ShrdPoint dep2p = nullptr;
    std::string dep1 = "";
    std::string dep2 = "";
    Coord offset;

    friend std::ostream& operator<<(std::ostream &out, const Point& a);
};


std::ostream& operator<<(std::ostream &out, const Point& a)
{
    out << "Point(" << a.name << ")";
    if (a.dep1.empty() && a.dep2.empty())
        out << " at (" << a.loc.first << ", " << a.loc.second << ")";
    else if (a.dep2.empty())
        out << " is (" << a.offset.first << ", " << a.offset.second << ") from " << a.dep1;
    else
        out << " between " << a.dep1 << " and " << a.dep2;

    return out;
}


int main(int argc, char **argv)
{
    auto input_file = std::ifstream("input");
    const std::regex pattern_between("([A-Z]+) is between ([A-Z]+) and ([A-Z]+)");
    const std::regex pattern_at("([A-Z]+) is at (\\d+),(\\d+)");
    const std::regex pattern_from("([A-Z]+) is ([-\\+]?\\d+),([-\\+]?\\d+) from ([A-Z]+)");

    std::unordered_map<std::string, ShrdPoint> points;
    ShrdPoint shovel = nullptr;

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
            points[p] = std::make_shared<Point>(p, a, b);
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
            points[p] = std::make_shared<Point>(p, loc, from);
        }
        else
        {
            std::cout << line << " DONT MATCH\n";
        }

        if (points.contains("SHOVEL"))
            shovel = points["SHOVEL"];
    }

    std::cout << "count : " << points.size() << "\n";
    std::cout << *shovel << "\n";

    std::cout <<"Graphifying ... \n";

    shovel->build_dependency_graph(points);
    shovel->solve_dependencies();


    std::cout << "Answer 1: " << *shovel << "\n";
    std::cout << "Answer 2: " << "??" << "\n";
}
