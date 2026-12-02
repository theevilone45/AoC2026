#include "aoc/utils.hpp"

#include <algorithm>
#include <cstdint>
#include <print>
#include <string>
#include <vector>
#include <map>

namespace
{
    
auto part1(const std::vector<std::string> &lines) -> uint64_t
{
    std::map<std::string, uint64_t> occurences{};
    for(const auto& element: lines)
    {
        occurences[element]++;
    }
    
    std::vector<std::pair<std::string, uint64_t>> flat_map;
    flat_map.reserve(occurences.size());
    for(auto&& occ_element : occurences)
    {
        flat_map.emplace_back(occ_element);
    }
    
    std::ranges::sort(flat_map, [](auto& a, auto& b){
        return a.second > b.second;
    });
    
    std::println("{} {} {}", flat_map[0].first,  flat_map[1].first,  flat_map[2].first);
    return std::stoull(flat_map[0].first) * std::stoull(flat_map[1].first) * std::stoull(flat_map[2].first);
}

auto part2(const std::vector<std::string> &lines) -> uint64_t
{
    std::map<std::string, uint64_t> occurences{};
    for(const auto& element: lines)
    {
        occurences[element]++;
    }
    
    std::vector<std::pair<std::string, uint64_t>> flat_map;
    flat_map.reserve(occurences.size());
    for(auto occ_element : occurences)
    {
        flat_map.emplace_back(occ_element);
    }
    
    std::ranges::sort(flat_map, [](auto& a, auto& b){
        return a.second < b.second;
    });
    
    std::println("{} {} {}", flat_map[0].first,  flat_map[1].first,  flat_map[2].first);
    return std::stoull(flat_map[0].first) * std::stoull(flat_map[1].first) * std::stoull(flat_map[2].first);
}

} // namespace

auto main(int argc, char **argv) -> int
{
    const std::string suffix = argc > 1 ? argv[1] : "";
    const auto lines = aoc::read_lines(AOC_DAY, suffix);

    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(lines));
}
