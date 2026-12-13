#include <iostream>
#include <fstream>
#include <vector>
#include <mdspan>
#include <regex>
#include <cassert>
#include <algorithm>
#include <array>

enum class OperandType
{
    Immediate,
    Accumulator
};

struct Operand
{
    Operand() = default;
    Operand(long imm): imm(imm), type(OperandType::Immediate) {}
    Operand(long* acc): type(OperandType::Accumulator), acc(acc) {}

    long get_value() const
    {
        if (type == OperandType::Immediate)
            return imm;
        return *acc;
    }

    OperandType type;
    long imm;
    long* acc;
};

struct Instruction
{
    Instruction(Operand a, char op, Operand b, bool cond=false): a(a), b(b), op(op), cond(cond){ }
    Instruction(Operand a, char op, Operand b, Operand acc, char condop, Operand condop2):
        Instruction(a, op, b)
    {
        condition = std::make_unique<Instruction>(acc, condop, condop2, true);
    }
    Operand a;
    Operand b;
    char op;
    std::unique_ptr<Instruction> condition = nullptr;
    bool cond = false;

    bool skip() const
    {
        if (condition != nullptr)
            return !condition->check();
        return false;
    }
    bool check() const
    {
        assert(cond);
        if (op == '<') return a.get_value() < b.get_value();
        return a.get_value() > b.get_value();
    }

    bool rev_check(long v) const
    {
        assert(cond);
        if (op == '<') return v < b.get_value();
        return v > b.get_value();
    }

    long exec() const
    {
        if (op == '+')
            return a.get_value() + b.get_value();
        else
            return a.get_value() - b.get_value();

    }

    std::vector<std::array<long, 2>> reverse_exec(std::vector<std::array<long, 2>> acc) const
    {
        std::vector<std::array<long, 2>> intervals;
        for (auto [low, high] : acc)
        {
            long low_rev = reverse_exec(low);
            long high_rev = reverse_exec(high);
            if (low_rev > high_rev)
                std::swap(low_rev, high_rev);

            if (condition == nullptr)
            {
                intervals.push_back({low_rev, high_rev});
                continue;
            }

            std::array<long, 2> rev_int;
            std::array<long, 2> base_int;
            bool rev_ok = true;
            bool base_ok = true;
            if (condition->op == '<')
            {
                if (high_rev < condition->b.get_value())
                    rev_int = {low_rev, high_rev};
                else if (low_rev < condition->b.get_value())
                    rev_int = {low_rev, condition->b.get_value() - 1};
                else
                    rev_ok = false;

                if (low >= condition->b.get_value())
                    base_int = {low, high};
                else if (high >= condition->b.get_value())
                    base_int = {condition->b.get_value(), high};
                else
                    base_ok = false;
            }
            else
            {
                if (low_rev > condition->b.get_value())
                    rev_int = {low_rev, high_rev};
                else if (high_rev > condition->b.get_value())
                    rev_int = {condition->b.get_value() + 1, high_rev};
                else
                    rev_ok = false;

                if (high <= condition->b.get_value())
                    base_int = {low, high};
                else if (low <= condition->b.get_value())
                    base_int = {low, condition->b.get_value()};
                else
                    base_ok = false;
            }

            if(!base_ok && !rev_ok)
                continue;
            else if (rev_ok && !base_ok)
                intervals.push_back(rev_int);
            else if (base_ok && !rev_ok)
                intervals.push_back(base_int);
            else
            {
                intervals.push_back(base_int);
                intervals.push_back(rev_int);
            }
        }

        return intervals;
    }

    long reverse_exec(long  acc) const
    {
        std::vector<long> res;
        long rev_res;
        if (a.type == OperandType::Accumulator)
        {
            if (op == '+')
                rev_res = acc - b.get_value();
            else
                rev_res = acc + b.get_value();
        }
        else
        {
            if (op == '+')
                rev_res = acc - a.get_value();
            else
                rev_res = a.get_value() - acc;
        }

        return rev_res;
    }
};


int main(int argc, char **argv)
{
    auto input_file = std::ifstream("input");
    const std::regex pattern_inst("(-?\\d+|acc) (\\+|-) (-?\\d+|acc)(?: if acc (<|>) (-?\\d+))?");
    long accumulator = 2026;
    std::vector<Instruction> instructions;

    while (input_file)
    {
        std::string line;
        std::getline(input_file, line);
        if (line.empty()) continue;

        // Remove "acc = "
        line = line.substr(6);

        Operand lhs;
        Operand rhs;
        std::smatch matches;

        if (std::regex_match(line, matches, pattern_inst))
        {
            std::string op1 = matches[1].str();
            std::string op = matches[2].str();
            std::string op2 = matches[3].str();
            std::string condc = matches[4].str();
            std::string condop = matches[5].str();

            if (op1 != "acc")
                 lhs = Operand(std::stol(op1));
            else
                lhs = Operand(&accumulator);

            if (op2 != "acc")
                 rhs = Operand(std::stol(op2));
            else
                rhs = Operand(&accumulator);

            if (!condc.empty())
                instructions.push_back(Instruction(lhs, op[0], rhs, Operand(&accumulator), condc[0], std::stol(condop)));
            else
                instructions.push_back(Instruction(lhs, op[0], rhs));
        }
        else
        {
            std::cout << "Failed to parse\n";
        }
    }

    std::cout << "Accumulator = " << accumulator << "\n";
    for (const auto &inst : instructions)
    {
        if (inst.skip())
            continue;

        accumulator = inst.exec();
    }

    std::ranges::reverse(instructions.begin(), instructions.end());
    std::vector<std::array<long, 2>> intervals = {{ 2026, 2026 }};
    int i = 0;
    for (const auto &inst : instructions)
    {
        i++;
        auto res = inst.reverse_exec(intervals);
        std::sort(res.begin(), res.end(),
            [](std::array<long, 2> a, std::array<long, 2> b){ return a[0] < b[0]; });
        intervals.clear();
        for (int i = 0; i < res.size(); i++)
        {
            auto [low, high] = res[i];
            assert(low <= high);
            long highest = i > 0 ? intervals.back()[1] : low - 2;
            if (low <= highest + 1)
                intervals.back()[1] = std::max(high, highest);
            else
                intervals.push_back({low, high});
        }

    }

    unsigned long count = 0;
    for (int i = 0; i < intervals.size(); i++)
    {
        auto [low, high] = intervals[i];
        count += high - low + 1;
    }

    std::cout << "Answer 1: " << accumulator << "\n";
    std::cout << "Answer 2: " << count << "\n";
}
