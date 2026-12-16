#ifndef CORE__INSTRUCTION
#define CORE__INSTRUCTION

#include <cstdint>
#include <optional>
#include <string>
#include <variant>


namespace core{
struct create_instruction
{
    std::string table_name;

    bool operator==(const create_instruction &other) const{
        return table_name == other.table_name;
    }
};

struct view_instruction
{
    std::optional<std::uint64_t> count;
    std::string table_name;

    bool operator==(const view_instruction &other) const{
        return table_name == other.table_name && count == other.count;
    }
};

struct write_instruction{
    std::string table_name;
    std::string key;
    std::string value;
    bool override;

    bool operator==(const write_instruction &other) const{
        return table_name == other.table_name &&
                key == other.key &&
                value == other.value &&
                override == other.override;
    }
};

struct exit_instruction{

    bool operator==(const exit_instruction&) const{
        return true;
    }
};

using all_instructions = std::variant<create_instruction,
                                      view_instruction,
                                      write_instruction,
                                      exit_instruction>;

struct Instruction{
     all_instructions instruction;
};
}

#endif
