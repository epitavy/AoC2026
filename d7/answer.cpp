#include <iostream>
#include <fstream>
#include <memory>
#include <vector>
#include <regex>

using Coord = std::pair<long, long>;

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

    const std::string name;

    private:
    Coord loc;
    Point* dep1p = nullptr;
    Point* dep2p = nullptr;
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

    std::vector<std::shared_ptr<Point>> points;
    Point* shovel;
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
            points.push_back(std::make_shared<Point>(p, a, b));
        }
        else if (std::regex_match(line, matches, pattern_at))
        {
            std::string p = matches[1].str();
            Coord loc = {std::stol(matches[2].str()), std::stol(matches[3].str())};
            points.push_back(std::make_shared<Point>(p, loc));
        }
        else if (std::regex_match(line, matches, pattern_from))
        {
            std::string p = matches[1].str();
            Coord loc = {std::stol(matches[2].str()), std::stol(matches[3].str())};
            std::string from = matches[4].str();
            points.push_back(std::make_shared<Point>(p, loc, from));
        }
        else
        {
            std::cout << line << " DONT MATCH\n";
        }

        if (points.back()->name == "SHOVEL")
            shovel = points.back().get();
    }

    std::cout << "count : " << points.size() << "\n";
    std::cout << *shovel << "\n";

    std::cout << "Answer 1: " << "??" << "\n";
    std::cout << "Answer 2: " << "??" << "\n";
}
