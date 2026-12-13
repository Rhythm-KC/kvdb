#include "tables/hash_mapped_table_store.h"
#include "tables/hash_mapped_table.h"
#include "tables/table_error.h"
#include "tables/table_store.h"
#include <memory>

namespace tables{

auto hash_mapped_table_store::create(const std::string &table_name) -> table_store_result{
    if (m_tables.contains(table_name)) return std::unexpected{table_error::TABEL_EXISTS};

    m_tables[table_name] = std::make_unique<hash_mapped_table>(table_name);
    return *(m_tables[table_name].get());
}
auto hash_mapped_table_store::get(const std::string &table_name) -> table_store_result{
    if (not m_tables.contains(table_name)) return std::unexpected{table_error::TABLE_NOT_FOUND};
    return *(m_tables[table_name].get());
}


}
