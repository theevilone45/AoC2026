#include "aoc/utils.hpp"

#include <cassert>
#include <cstdint>
#include <print>
#include <string>
#include <vector>

namespace
{

auto part1(const std::vector<std::string> &lines) -> uint64_t
{
    assert(lines.size() > 0);
    uint64_t width = lines[0].size();
    uint64_t height = lines.size();
    uint64_t minDim = (width < height) ? width : height;
    uint64_t result = 0;
    while (minDim >= 2)
    {
        for (uint64_t h = 0; h <= height - minDim; h++)
        {
            for (uint64_t w = 0; w <= width - minDim; w++)
            {
                if (lines[h][w] == '#' && lines[h + minDim - 1][w] == '#' && lines[h][w + minDim - 1] == '#' &&
                    lines[h + minDim - 1][w + minDim - 1] == '#')
                {
                    result++;
                }
            }
        }
        minDim--;
    }
    return result;
}

auto part2(const std::vector<std::string> &lines) -> uint64_t
{
    std::vector<std::pair<int, int>> points;
    uint64_t result = 0;
    
    for(int y = 0; y<static_cast<int>(lines.size()); y++)
    {
        for(int x = 0; x<static_cast<int>(lines[0].size()); x++)
        {
            if(lines[y][x]=='#')
            {
                points.emplace_back(x,y);
            }
        }
    }
    
    auto isTree = [&](int x, int y) -> bool {
        return y >= 0 && y < static_cast<int>(lines.size()) &&
            x >= 0 && x < static_cast<int>(lines[y].size()) &&
               lines[y][x] == '#';
    };
    
    for (const auto &[ax, ay] : points)
    {
        for (const auto &[bx, by] : points)
        {
            if (ax == bx && ay == by)
            {
                continue;
            }
            int dx = bx - ax;
            int dy = by - ay;
            if (isTree(bx - dy, by + dx) && isTree(ax - dy, ay + dx))
            {
                result++;
            }
        }
    }
    
    assert(result%4==0);
    return result/4;
}

} // namespace

auto main(int argc, char **argv) -> int
{
    const std::string suffix = argc > 1 ? argv[1] : "";
    const auto lines = aoc::read_lines(AOC_DAY, suffix);

    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(lines));
}
