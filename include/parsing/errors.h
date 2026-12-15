#ifndef PARSING__ERRORS
#define PARSING__ERRORS

#include <string>

namespace parsing
{
enum class error_type{
    UNEXPECTED_TOKEN,
    INCORRECT_ARGUMENTS,
    NO_CMD_FOUND

};

struct parser_error
{
    error_type type;
    std::string message;
};

}

#endif
