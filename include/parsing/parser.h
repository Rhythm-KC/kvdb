#ifndef PARSING__PARSER
#define PARSING__PARSER

#include "parsing/instruction.h"
#include "parsing/errors.h"

#include <expected>
#include <string>

namespace parsing{
class parser
{
    public:
       auto parse(const std::string &cmd) -> std::expected<Instruction, parser_error>;
    private:
        auto parse_create(std::vector<std::string_view> &tokens) -> std::expected<Instruction, parser_error>;
        auto parse_write(std::vector<std::string_view> &tokens) -> std::expected<Instruction, parser_error>;
        auto parse_view(std::vector<std::string_view> &tokens) -> std::expected<Instruction, parser_error>;
        auto parse_exit(std::vector<std::string_view> &tokens) -> std::expected<Instruction, parser_error>;

};
}
#endif
