#ifndef TABLES__TABEL
#define TABLES__TABEL

#include "tables/table_error.h"
#include <optional>
#include <string>
#include <vector>

namespace tables{
using table_view = std::vector<std::tuple<std::string_view, std::string_view>>;
class table{
public:
    virtual ~table();
    virtual auto add(const std::string &key, const std::string &value) -> std::optional<table_error> = 0;
    virtual auto override(const std::string &key, const std::string &value) -> void = 0;
    virtual auto view(std::size_t count) -> table_view = 0;
};
}
#endif
