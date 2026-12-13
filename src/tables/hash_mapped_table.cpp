#include "tables/hash_mapped_table.h"
#include "tables/table.h"
#include "tables/table_error.h"


namespace tables
{
hash_mapped_table::hash_mapped_table(std::string name):
    m_name{std::move(name)}
{

}

auto hash_mapped_table::add(std::string key, std::string value) -> std::optional<table_error>{
    if (m_data.find(key) == m_data.cend())
    {
        m_data[std::move(key)] = std::move(value);
        return std::nullopt;
    }
    else{
        return table_error::KEY_ALREADY_EXISTS;
    }
}
auto hash_mapped_table::override(std::string key, std::string value) -> void{
    m_data[std::move(key)] = std::move(value);
}
auto hash_mapped_table::view(std::size_t count) -> table_view{
    table_view data_view{};
    data_view.reserve(m_data.size());
    for (const auto& [key, value] : m_data)
    {
        data_view.emplace_back(key, value);
    };
    return data_view;
}

auto hash_mapped_table::get_name() -> std::string_view{
    return m_name;
}
}
