#ifndef TABLES__HASH_MAPPED_TABEL
#define TABLES__HASH_MAPPED_TABEL

#include "tables/table.h"
#include "tables/table_error.h"

#include <optional>
#include <string>
#include <unordered_map>

namespace tables{
class hash_mapped_table : public table{
    public:
        explicit hash_mapped_table(std::string name);
        ~hash_mapped_table() = default;
        auto add(std::string key, std::string value) -> std::optional<table_error> override;
        auto override(std::string key, std::string value) -> void override;
        auto view(std::size_t count) -> table_view override;
        auto get_name() -> std::string_view override;
    private:
        std::string m_name;
        std::unordered_map<std::string, std::string> m_data;
};
}
#endif
