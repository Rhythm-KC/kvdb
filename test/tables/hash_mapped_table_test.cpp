#include "tables/hash_mapped_table.h"
#include "tables/table.h"
#include "tables/table_error.h"

#include <gtest/gtest.h>
#include <string>

namespace tables {

class hash_mapped_table_test : public testing::Test
{
    protected:
        hash_mapped_table_test():
            m_uut{"DEFAUTL_NAME"}
        {
        }
        hash_mapped_table m_uut;
        static constexpr std::size_t max_val = 10;

        auto check_value_exists(const std::pair<std::string_view, std::string_view> &data, const table_view &value) -> bool{
            auto [key_expected, value_expected] = data;
            for(const auto &[key, value]: value){
                if (key == key_expected && value == value_expected)
                {
                    return true;
                }
            }
            return false;
        }

        void add_data(const std::string &key, const std::string &value, std::size_t size)
        {
            auto has_error = m_uut.add(key, value);
            EXPECT_TRUE(has_error == std::nullopt);
            auto data_view = m_uut.view(max_val);
            EXPECT_EQ(data_view.size(), size);
            EXPECT_TRUE(check_value_exists({key, value}, data_view));
        }
        void override_data(const std::string &key, const std::string &value, std::size_t size)
        {
            m_uut.override(key, value);
            auto data_view = m_uut.view(max_val);
            EXPECT_EQ(data_view.size(), size);
            EXPECT_TRUE(check_value_exists({key, value}, data_view));
        }
};

TEST_F(hash_mapped_table_test, test_add_one_key_value){
    const auto KEY = "this is a key";
    const auto VALUE = "and the value for the key";
    add_data(KEY, VALUE, 1);
}
TEST_F(hash_mapped_table_test, test_add_already_existing_data){
    const auto KEY = "this is a key";
    const auto VALUE = "and the value for the key";
    add_data(KEY, VALUE, 1);

   auto has_error = m_uut.add(KEY, VALUE);
   EXPECT_TRUE(has_error.has_value());
   EXPECT_EQ(*has_error, table_error::KEY_ALREADY_EXISTS);
   auto data_view = m_uut.view(max_val);
   EXPECT_EQ(data_view.size(), 1);
   auto [key, value] = data_view[0];
   EXPECT_EQ(key, KEY);
   EXPECT_EQ(value, VALUE);
}

TEST_F(hash_mapped_table_test, test_add_multiple_unique_data){

    auto KEY = std::string{"this is a key"};
    auto VALUE = std::string{"and the value for the key"};
    add_data(KEY, VALUE, 1);

    KEY = std::string{"NEW_KEY"};
    VALUE = std::string{"new_value"};
    add_data(KEY, VALUE, 2);
}

TEST_F(hash_mapped_table_test, test_override_unique_data){

    auto KEY = std::string{"this is a key"};
    auto VALUE = std::string{"and the value for the key"};
    add_data(KEY, VALUE, 1);

    KEY = std::string{"NEW_KEY"};
    VALUE = std::string{"new_value"};
    add_data(KEY, VALUE, 2);

    KEY = std::string{"NEW_2"};
    VALUE = std::string{"nevalue"};
    override_data(KEY, VALUE, 3);
}

TEST_F(hash_mapped_table_test, test_override_existing_data){

    auto KEY = std::string{"this is a key"};
    auto VALUE = std::string{"and the value for the key"};
    add_data(KEY, VALUE, 1);

    VALUE = std::string{"nevalue"};
    override_data(KEY, VALUE, 1);
}

TEST_F(hash_mapped_table_test, test_get_name){
    const std::string name{"TBALE X"};
    m_uut = hash_mapped_table(name);
    EXPECT_EQ(name, m_uut.get_name());
}
}
