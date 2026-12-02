#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace aoc
{

std::string read_input(std::string_view day, std::string_view suffix = "");

std::vector<std::string> read_lines(std::string_view day, std::string_view suffix = "");

std::vector<std::string_view> split(std::string_view text, std::string_view delim);

} // namespace aoc
