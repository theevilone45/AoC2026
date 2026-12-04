#include "aoc/utils.hpp"

#include <cstdint>
#include <print>
#include <string>
#include <vector>

namespace
{

auto part1(const std::vector<std::string> &lines) -> uint64_t
{
    uint64_t result = 0;
    for (const std::string &element : lines)
    {
        if (element.empty())
        {
            continue;
        }
        for (size_t length = 1; length <= element.size(); length++)
        {
            std::string candidate(length, '?');
            bool valid = true;
            for (size_t idx = 0; idx < element.size() && valid; idx++)
            {
                char &slot = candidate[idx % length];
                if (element[idx] == '?')
                {
                    continue;
                }
                if (slot == '?')
                {
                    slot = element[idx];
                }
                else if (slot != element[idx])
                {
                    valid = false;
                }
            }
            if (valid)
            {
                result += length;
                break;
            }
        }
    }
    return result;
}

auto part2(const std::vector<std::string> &lines) -> uint64_t
{
    std::string longAssBarCode = "";
    for (const std::string &element : lines)
    {
        longAssBarCode.append(element);
    }

    uint64_t result = 0;

    for (size_t length = 1; length <= longAssBarCode.size(); length++)
    {
        std::string candidate(length, '?');
        bool valid = true;
        for (size_t idx = 0; idx < longAssBarCode.size() && valid; idx++)
        {
            char &slot = candidate[idx % length];
            if (longAssBarCode[idx] == '?')
            {
                continue;
            }
            if (slot == '?')
            {
                slot = longAssBarCode[idx];
            }
            else if (slot != longAssBarCode[idx])
            {
                valid = false;
            }
        }
        if (valid)
        {
            result += length;
            break;
        }
    }

    return result;
}

} // namespace

auto main(int argc, char **argv) -> int
{
    const std::string suffix = argc > 1 ? argv[1] : "";
    const auto lines = aoc::read_lines(AOC_DAY, suffix);

    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(lines));
}
