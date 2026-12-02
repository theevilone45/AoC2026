#include "aoc/utils.hpp"

#include <cassert>
#include <cstdint>
#include <print>
#include <string>
#include <unordered_map>
#include <vector>

namespace
{
    
static const std::string PATTERN = "roygbv";
static const std::string WEIGHT_PATTERN = "rvbgyo";

auto getColorAtIndex(uint64_t idx) -> char
{
    return PATTERN[idx % PATTERN.size()];
}

auto travel(const std::string& program) -> uint64_t
{
    uint64_t traveled = 0; // this is also current position
    for (const char &instruction : program)
    {
        char currentColor = getColorAtIndex(traveled);
        do
        {
            currentColor = getColorAtIndex(++traveled);
        } while (instruction != currentColor);
    }
    return traveled;
}

auto part1(const std::vector<std::string> &lines) -> uint64_t
{
    assert(lines.size() == 1);
    return travel(lines[0]);
}

auto part2(const std::vector<std::string> &lines) -> uint64_t
{
    assert(lines.size() == 1);
    std::unordered_map<char, uint64_t> counters;
    for(const char &instruction : lines[0])
    {
        counters[instruction]++;
    }
    
    std::string newProgram = "";
    
    for(const char color : WEIGHT_PATTERN)
    {
        newProgram.append(counters[color], color);
    }
    std::println("{}", newProgram);
    
    return travel(newProgram);
}

} // namespace

auto main(int argc, char **argv) -> int
{
    const std::string suffix = argc > 1 ? argv[1] : "";
    const auto lines = aoc::read_lines(AOC_DAY, suffix);

    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(lines));
}
