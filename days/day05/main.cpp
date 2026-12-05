#include "aoc/utils.hpp"

#include <array>
#include <charconv>
#include <cstdint>
#include <functional>
#include <istream>
#include <print>
#include <set>
#include <spanstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace
{

auto generateCombinations(const std::vector<std::string_view> &set) -> std::vector<std::vector<std::string_view>>
{
    std::vector<std::vector<std::string_view>> out;
    const size_t n = set.size();
    out.reserve(n + n * n + n * n * n);
    for (auto a : set)
        out.push_back({a});
    for (auto a : set)
        for (auto b : set)
            out.push_back({a, b});
    for (auto a : set)
        for (auto b : set)
            for (auto c : set)
                out.push_back({a, b, c});
    return out;
}

enum struct CommandType : uint8_t
{
    APPEND,
    MUL,
    DIV,
    REPLACE,
    OCT,
    TRIM
};

struct Command
{
    CommandType type;
    int operandA, operandB;

    friend auto operator>>(std::istream &is, Command &obj) -> std::istream &
    {
        std::string token;
        if (!(is >> token))
        {
            return is;
        }
        if (token.size() < 3 || token.front() != '[' || token.back() != ']')
        {
            is.setstate(std::ios::failbit);
            return is;
        }

        const std::string_view body = std::string_view{token}.substr(1, token.size() - 2);
        const auto toInt = [&is](std::string_view sv) -> int {
            int value{};
            const auto [ptr, ec] = std::from_chars(sv.data(), sv.data() + sv.size(), value);
            if (ec != std::errc{} || ptr != sv.data() + sv.size())
            {
                is.setstate(std::ios::failbit);
            }
            return value;
        };

        Command cmd{};
        if (body == "oct")
        {
            cmd.type = CommandType::OCT;
        }
        else if (body == "bksp")
        {
            cmd.type = CommandType::TRIM;
        }
        else if (body.front() == '*')
        {
            cmd.type = CommandType::MUL;
            cmd.operandA = toInt(body.substr(1));
        }
        else if (body.front() == '/')
        {
            cmd.type = CommandType::DIV;
            cmd.operandA = toInt(body.substr(1));
        }
        else if (const auto arrow = body.find("->"); arrow != std::string_view::npos)
        {
            cmd.type = CommandType::REPLACE;
            cmd.operandA = toInt(body.substr(0, arrow));
            cmd.operandB = toInt(body.substr(arrow + 2));
        }
        else
        {
            cmd.type = CommandType::APPEND;
            cmd.operandA = toInt(body);
        }

        if (is)
        {
            obj = cmd;
        }
        return is;
    }
};

auto runAppend(uint64_t result, const Command &cmd) -> uint64_t
{
    return result * 10 + cmd.operandA;
}
auto runMul(uint64_t result, const Command &cmd) -> uint64_t
{
    return result * cmd.operandA;
}
auto runDiv(uint64_t result, const Command &cmd) -> uint64_t
{
    return result / cmd.operandA;
}
auto runReplace(uint64_t result, const Command &cmd) -> uint64_t
{
    std::string buf = std::to_string(result);
    for (char &digit : buf)
    {
        if (digit - '0' == cmd.operandA)
        {
            digit = static_cast<char>(cmd.operandB + '0');
        }
    }
    return std::stoull(buf);
}
auto runOct(uint64_t result, const Command &) -> uint64_t
{
    std::array<char, 22> buf{};
    const auto [end, ec] = std::to_chars(buf.data(), buf.data() + buf.size(), result, 8);
    uint64_t value{};
    std::from_chars(buf.data(), end, value);
    return value;
}
auto runTrim(uint64_t result, const Command &) -> uint64_t
{
    return result / 10;
}

auto runCmd(uint64_t result, const Command &cmd) -> uint64_t
{
    static const std::unordered_map<CommandType, std::function<uint64_t(uint64_t, const Command &)>> cFuncMap = {
        {CommandType::APPEND, runAppend},   {CommandType::MUL, runMul}, {CommandType::DIV, runDiv},
        {CommandType::REPLACE, runReplace}, {CommandType::OCT, runOct}, {CommandType::TRIM, runTrim},
    };

    return cFuncMap.at(cmd.type)(result, cmd);
}

auto parseInput(const std::vector<std::string_view> &input) -> uint64_t
{
    uint64_t result = 0;
    for (const auto &element : input)
    {
        std::ispanstream ss{element};
        Command cmd{};
        if (!(ss >> cmd))
        {
            std::println("bad token: {}", element);
            continue;
        }
        result = runCmd(result, cmd);
    }
    return result;
}

auto part1(const std::vector<std::string> &lines) -> uint64_t
{
    const auto set = aoc::split(lines[0], " ");
    const auto combinations = generateCombinations(set);
    uint64_t sum = 0;
    std::set<uint64_t> partialResults;
    for (const auto &element : combinations)
    {
        const auto r = partialResults.insert(parseInput(element));
        if (r.second)
        {
            std::println("{}: {}", *r.first, element);
        }
    }

    for (const auto &element : partialResults)
    {
        sum += element;
    }
    return sum;
}

constexpr uint64_t cMax = 9999;

auto part2(const std::vector<std::string> &lines) -> uint64_t
{
    std::vector<Command> commands;
    for (const auto &token : aoc::split(lines[0], " "))
    {
        std::ispanstream ss{token};
        Command cmd{};
        if (ss >> cmd)
        {
            commands.push_back(cmd);
        }
    }

    std::vector<bool> seen(cMax + 1, false);
    std::vector<uint64_t> queue{0};
    seen[0] = true;
    for (size_t head = 0; head < queue.size(); head++)
    {
        const uint64_t current = queue[head];
        for (const auto &cmd : commands)
        {
            const uint64_t next = runCmd(current, cmd);
            if (next <= cMax && !seen[next])
            {
                seen[next] = true;
                queue.push_back(next);
            }
        }
    }

    uint64_t sum = 0;
    for (const uint64_t value : queue)
    {
        sum += value;
    }
    return sum;
}

} // namespace

auto main(int argc, char **argv) -> int
{
    const std::string suffix = argc > 1 ? argv[1] : "";
    const auto lines = aoc::read_lines(AOC_DAY, suffix);

    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(lines));
}
