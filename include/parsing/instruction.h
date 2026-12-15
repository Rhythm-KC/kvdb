#ifndef PARSING__INSTRUCTION
#define PARSING__INSTRUCTION
#include <vector>

namespace parsing{
enum class type{
    CREATE,
    WIRTE,
    VIEW,
    EXIT
};

struct Instruction{
    type instruction;
    std::vector<std::string> data;
    std::vector<std::string> optional;
};
}

#endif
