#include "aoc/utils.hpp"

#include <format>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace aoc
{

std::string read_input(std::string_view day, std::string_view suffix)
{
    const auto path = suffix.empty() ? std::format("{}/{}.txt", AOC_INPUT_DIR, day)
                                     : std::format("{}/{}_{}.txt", AOC_INPUT_DIR, day, suffix);
    std::ifstream file(path);
    if (!file)
    {
        throw std::runtime_error(std::format("Cannot open input file: {}", path));
    }
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

std::vector<std::string> read_lines(std::string_view day, std::string_view suffix)
{
    std::vector<std::string> lines;
    std::istringstream stream(read_input(day, suffix));
    for (std::string line; std::getline(stream, line);)
    {
        lines.push_back(std::move(line));
    }
    return lines;
}

std::vector<std::string_view> split(std::string_view text, std::string_view delim)
{
    std::vector<std::string_view> parts;
    std::size_t start = 0;
    while (true)
    {
        const auto pos = text.find(delim, start);
        if (pos == std::string_view::npos)
        {
            parts.push_back(text.substr(start));
            break;
        }
        parts.push_back(text.substr(start, pos - start));
        start = pos + delim.size();
    }
    return parts;
}

} // namespace aoc
