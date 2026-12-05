#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>

enum class Action
{
    BKSP,
    OCTAL,
    REPLACE,
    APPEND,
    MULTIPLY,
    DIVIDE
};


std::ostream& operator << (std::ostream& os, const Action& obj)
{
   os << static_cast<std::underlying_type<Action>::type>(obj);
   return os;
}


class Button
{
    public:
    Button(std::string s)
    {
        s = s.substr(1, s.size() - 2);
        if (s == "bksp")
            action = Action::BKSP;
        else if (s == "oct")
            action = Action::OCTAL;
        else if (s[0] == '*')
        {
            action = Action::MULTIPLY;
            digit1 = s[1] - '0';
        }
        else if (s[0] == '/')
        {
            action = Action::DIVIDE;
            digit1 = s[1] - '0';
        }
        else if (s[1] == '-')
        {
            action = Action::REPLACE;
            digit1 = s[0] - '0';
            digit2 = s[3] - '0';
        }
        else
        {
            action = Action::APPEND;
            digit1 = s[0] - '0';
        }
    }

    unsigned long apply(unsigned long input)
    {
        std::stringstream sstr;
        std::string str;
        char* end = nullptr;
        unsigned long out;

        switch (action)
        {
            case Action::BKSP:
                return input / 10;
            case Action::OCTAL:
                sstr << std::oct << input;
                str = sstr.str();
                out = std::strtoul(str.c_str(), &end, 10);
                break;
            case Action::REPLACE:
                str = std::to_string(input);
                std::replace(str.begin(), str.end(), digit1 + '0', digit2 + '0');
                out = std::strtoul(str.c_str(), &end, 10);
                break;
            case Action::APPEND:
                if (input == 0)
                    return digit1;
                out = 10 * input + digit1;
                break;
            case Action::MULTIPLY:
                out = input * digit1;
                break;
            case Action::DIVIDE:
                return input / digit1;
            default:
                return 0;
        }

        if (out > 9999)
            return input;
        return out;
    }


    private:
        Action action;
        unsigned int digit1;
        unsigned int digit2;

    friend std::ostream& operator<< (std::ostream& out, const Button& b);

};

std::ostream& operator<< (std::ostream& out, const Button& b)
{
    switch (b.action)
    {
        case Action::BKSP:
            return out << "[bksp]";
        case Action::OCTAL:
            return out << "[oct]";
        case Action::REPLACE:
            return out << "["<<b.digit1<<"->"<<b.digit2<<"]";
        case Action::APPEND:
            return out << "["<<b.digit1<<"]";
        case Action::MULTIPLY:
            return out << "[*"<<b.digit1<<"]";
        case Action::DIVIDE:
            return out << "[/"<<b.digit1<<"]";
        default:
            return out;
    }
}

void walk_tree(const std::vector<Button>& buttons, std::map<unsigned long, int> &reached, int depth)
{
    if (depth == 0)
        return;

    bool new_reached = false;
    for (auto button : buttons)
    {
        for (auto [current, d] : reached)
        {
            if (d != depth + 1) continue;

            auto n = button.apply(current);
            if (reached.contains(n) && reached[n] >= depth)
                continue;

            reached[n] = depth;
            new_reached = true;
        }
    }
    if (new_reached)
        walk_tree(buttons, reached, depth - 1);
}

int main(int argc, char **argv)
{
    auto input_file = std::ifstream("input");
    std::vector<Button> buttons;

    while (input_file)
    {
        std::string button;
        input_file >> button;
        if (button.empty()) continue;
        buttons.push_back(Button(button));
    }


    int total_sum = 0;
    int total_sumd1 = 0;
    int total_sumd2 = 0;

    std::map<unsigned long, int> reached = {{0, 4}};
    walk_tree(buttons, reached, 3);
    for (auto [n, d] : reached)
        total_sum += n;


    reached = std::map<unsigned long, int>{{0, 999}};
    for (int depth = 1; ; depth++)
    {
        total_sumd1 = 0;
        reached[0] = depth + 1;
        walk_tree(buttons, reached, depth);
        for (auto [n, d] : reached)
            total_sumd1 += n;

        std::cout << "Depth " << depth << ", sum = " << total_sumd1 << "\n";
        if (total_sumd1 == total_sumd2)
            break;
        total_sumd2 = total_sumd1;
    }

    std::cout << "Answer 1: " << total_sum << "\n";
    std::cout << "Answer 2: " << total_sumd1 << "\n";
}
