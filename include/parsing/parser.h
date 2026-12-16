#ifndef PARSING__PARSER
#define PARSING__PARSER

#include "core/instruction.h"
#include "parsing/errors.h"

#include <expected>
#include <string>
#include <vector>

namespace parsing{
using parsing_result = std::expected<core::Instruction, parser_error>;
class parser
{
    public:
       auto parse(const std::string &cmd) -> parsing_result;
    private:
        auto parse_create(std::vector<std::string_view> &tokens) -> parsing_result;
        auto parse_write(std::vector<std::string_view> &tokens) -> parsing_result;
        auto parse_view(std::vector<std::string_view> &tokens) -> parsing_result;
        auto parse_exit(std::vector<std::string_view> &tokens) -> parsing_result;

};
}
#endif
