#include "parsing/parser.h"
#include "parsing/errors.h"
#include "parsing/instruction.h"

#include <cctype>
#include <charconv>
#include <expected>
#include <format>
#include <print>
#include <ranges>
#include <string_view>

namespace parsing
{
auto parser::parse(const std::string &cmd) -> std::expected<Instruction, parser_error>
{
    auto delim = std::string_view(" ");
    auto tokens = cmd
                | std::views::split(delim)
                | std::views::filter([](auto t) {return !std::ranges::empty(t);})
                | std::views::transform([](auto t) { return std::string_view(t); })
                | std::ranges::to<std::vector>();

    if (tokens.empty()){
        return std::unexpected{parser_error{error_type::NO_CMD_FOUND, "NO VALID COMMAND FOUND"}};
    }
    auto inst = tokens.front()
        | std::views::transform([](unsigned char c){return static_cast<char>(std::tolower(c));})
        | std::ranges::to<std::string>();

    if (inst == "write")
    {
        return parse_write(tokens);
    }
    else if (inst == "view")
    {
        std::println("parsing view");
        return parse_view(tokens);
    }
    else if (inst == "create")
    {
        return parse_create(tokens);
    }
    else if (inst == "exit"){
        return parse_exit(tokens);
    }
    else {
        return std::unexpected{parser_error{error_type::UNEXPECTED_TOKEN,
                                            std::format("Unknown instruction {}", inst)}};
    }
    return {};
}

auto parser::parse_create(std::vector<std::string_view> &tokens) -> std::expected<Instruction, parser_error>
{
    auto table_data = tokens | std::views::drop(1) | std::views::take(1) | std::ranges::to<std::vector<std::string>>();
    auto optional = tokens | std::views::drop(2) | std::views::take(1) | std::ranges::to<std::vector<std::string>>();

    if (table_data.size() != 1 or optional.size() != 0)
    {
        return std::unexpected{parser_error{error_type::INCORRECT_ARGUMENTS, "Create only takes one argument for tablename"}};
    }
    return Instruction{type::CREATE, std::move(table_data), std::move(optional)};
}

auto parser::parse_write(std::vector<std::string_view> &tokens) -> std::expected<Instruction, parser_error>
{
    auto table_data = tokens | std::views::drop(1) | std::views::take(3) | std::ranges::to<std::vector<std::string>>();
    auto optional = tokens | std::views::drop(4) | std::views::take(1) | std::ranges::to<std::vector<std::string>>();

    if (table_data.size() != 3)
    {
        return std::unexpected{parser_error{error_type::INCORRECT_ARGUMENTS, "Write only accepts table_name, key, value"}};
    }
    if (optional.size()>= 1 and optional.front() != "-o")
    {
        return std::unexpected{parser_error{error_type::UNEXPECTED_TOKEN, "Write only accepts one optional argument -o"}};
    }
    return Instruction{type::WIRTE, std::move(table_data), std::move(optional)};
}
auto parser::parse_view(std::vector<std::string_view> &tokens) -> std::expected<Instruction, parser_error>
{
    auto table_data = tokens | std::views::drop(1) | std::views::take(1) | std::ranges::to<std::vector<std::string>>();
    auto optional = tokens | std::views::drop(2) | std::views::take(1) | std::ranges::to<std::vector<std::string>>();

    if (table_data.size() != 1)
    {
        return std::unexpected{parser_error{error_type::INCORRECT_ARGUMENTS, "View only accepts table_name as argument"}};
    }
    if (optional.size() > 1)
    {
        return std::unexpected{parser_error{error_type::INCORRECT_ARGUMENTS, "View only accepts count as optional argument"}};
    }
    if (optional.size() == 1)
    {
        int a;
        auto [ptr, ec] = std::from_chars(optional[0].data(), optional[0].data() + optional[0].size(), a);
        if (ec != std::errc{} || ptr != optional[0].data() + optional[0].size()) {
            return std::unexpected{parser_error{error_type::UNEXPECTED_TOKEN, "View only accepts count as numbers"}};
        }
    }
    return Instruction{type::VIEW, std::move(table_data), std::move(optional)};
}
auto parser::parse_exit(std::vector<std::string_view> &tokens) -> std::expected<Instruction, parser_error>
{
    auto table_data = tokens | std::views::drop(1) | std::ranges::to<std::vector<std::string>>();

    if (table_data.size() != 0)
    {
        return std::unexpected{parser_error{error_type::INCORRECT_ARGUMENTS, "Exit does not take any arguments"}};
    }
    return Instruction{type::EXIT, {}, {}};

}
}
