#include "tables/hash_mapped_table_store.h"
#include "tables/table_error.h"

#include <gtest/gtest.h>

namespace tables
{
class hash_mapped_table_store_test : public testing::Test
{
    protected:
        hash_mapped_table_store m_uut;
};

TEST_F(hash_mapped_table_store_test, test_create){

    auto result =  m_uut.create("abc");
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value().get().get_name(), "abc");
}

TEST_F(hash_mapped_table_store_test, test_create_with_same_table_name_gives_error){

    auto result =  m_uut.create("abc");
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value().get().get_name(), "abc");
    auto result2 =  m_uut.create("abc");
    EXPECT_EQ(result2.error(), table_error::TABEL_EXISTS);
}

TEST_F(hash_mapped_table_store_test, test_get_with_no_table){
    auto result =  m_uut.get("abc");
    EXPECT_EQ(result.error(), table_error::TABLE_NOT_FOUND);
}

TEST_F(hash_mapped_table_store_test, test_get_existing_table){
    EXPECT_TRUE(m_uut.create("random").has_value());
    auto result =  m_uut.get("random");
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value().get().get_name(), "random");
}

}
