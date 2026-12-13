#ifndef TABLES__TABEL_STORE
#define TABLES__TABEL_STORE

#include "tables/table_error.h"
#include "tables/table.h"

#include <expected>
#include <string>
#include <functional>

namespace tables{
using table_store_result = std::expected<std::reference_wrapper<table>, table_error>;

class table_store{

public:
    virtual ~table_store() = default;
    virtual auto create(const std::string &table_name) -> table_store_result = 0;
    virtual auto get(const std::string &key) -> table_store_result = 0;
};
}
#endif
