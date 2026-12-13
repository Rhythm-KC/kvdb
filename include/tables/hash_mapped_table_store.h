#ifndef TABLES__HASH_MAPPED_TABEL_STORE
#define TABLES__HASH_MAPPED_TABEL_STORE

#include "tables/table.h"
#include "tables/table_store.h"

#include <memory>
#include <string>
#include <unordered_map>

namespace tables{
class hash_mapped_table_store : public table_store{

    public:
        hash_mapped_table_store() = default;
        ~hash_mapped_table_store() = default ;
        hash_mapped_table_store(const hash_mapped_table_store& self) = delete;
        hash_mapped_table_store& operator=(const hash_mapped_table_store& self) = delete;
        auto create(const std::string &table_name) -> table_store_result  override;
        auto get(const std::string &key) -> table_store_result  override;
    private:
        std::unordered_map<std::string, std::unique_ptr<table>> m_tables;
};
}
#endif
