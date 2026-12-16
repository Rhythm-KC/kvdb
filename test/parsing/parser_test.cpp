#include "core/instruction.h"
#include "parsing/errors.h"
#include "parsing/parser.h"

#include <gtest/gtest.h>

namespace parsing
{
class parser_test: public testing::Test
{
    protected:
        parser m_uut;
};

TEST_F(parser_test, test_parsing_empyt_cmd){

    auto result =  m_uut.parse(std::string{""});
    EXPECT_EQ(result.error().type, error_type::NO_CMD_FOUND);
    EXPECT_EQ(result.error().message, "NO VALID COMMAND FOUND");
}

TEST_F(parser_test, test_parsing_empyt_just_spaces){
    auto result =  m_uut.parse(std::string{"    "});
    EXPECT_EQ(result.error().type, error_type::NO_CMD_FOUND);
    EXPECT_EQ(result.error().message, "NO VALID COMMAND FOUND");
}

TEST_F(parser_test, test_parse_with_non_existing_command){
    auto result =  m_uut.parse(std::string{"crate"});
    EXPECT_EQ(result.error().type, error_type::UNEXPECTED_TOKEN);
    EXPECT_EQ(result.error().message, "Unknown instruction crate");
}

TEST_F(parser_test, test_parse_create){
    auto result =  m_uut.parse(std::string{"create table"});
    EXPECT_TRUE(result.has_value());
    const auto& cmd = std::get<core::create_instruction>(result->instruction);
    EXPECT_EQ(cmd, core::create_instruction{"table"});
}

TEST_F(parser_test, test_parse_create_with_too_many_args){
    auto result =  m_uut.parse(std::string{"create table abcd efg"});
    EXPECT_EQ(result.error().type, error_type::INCORRECT_ARGUMENTS);
    EXPECT_EQ(result.error().message, "Create only takes one argument for tablename");
}

TEST_F(parser_test, test_parse_create_with_random_case_instruction){
    auto result =  m_uut.parse(std::string{"cReAte able"});
    EXPECT_TRUE(result.has_value());
    const auto& cmd = std::get<core::create_instruction>(result->instruction);
    EXPECT_EQ(cmd, core::create_instruction{"able"});
}

TEST_F(parser_test, test_parse_write){
    auto result =  m_uut.parse(std::string{"write table key value"});
    EXPECT_TRUE(result.has_value());
    const auto& cmd = std::get<core::write_instruction>(result->instruction);
    EXPECT_EQ(cmd, core::write_instruction("table", "key", "value", false));
}
//
TEST_F(parser_test, test_parse_write_with_override){
    auto result =  m_uut.parse(std::string{"write table key value -o"});
    EXPECT_TRUE(result.has_value());
    const auto& cmd = std::get<core::write_instruction>(result->instruction);
    EXPECT_EQ(cmd, core::write_instruction("table", "key", "value", true));
}

TEST_F(parser_test, test_parse_write_with_invalid_optinal_value){
    auto result =  m_uut.parse(std::string{"write table key value -r"});
    EXPECT_EQ(result.error().type, error_type::UNEXPECTED_TOKEN);
    EXPECT_EQ(result.error().message, "Write only accepts one optional argument -o");
}

TEST_F(parser_test, test_parse_write_with_multiple_value_after_optinal_value){
    auto result =  m_uut.parse(std::string{"write table key value -r abcd"});
    EXPECT_EQ(result.error().type, error_type::UNEXPECTED_TOKEN);
    EXPECT_EQ(result.error().message, "Write only accepts one optional argument -o");
}

TEST_F(parser_test, test_parse_view){
    auto result =  m_uut.parse(std::string{"view table"});
    EXPECT_TRUE(result.has_value());
    const auto& cmd = std::get<core::view_instruction>(result->instruction);
    EXPECT_EQ(cmd, core::view_instruction(std::nullopt, "table"));
}

TEST_F(parser_test, test_parse_view_with_count_value){
    auto result =  m_uut.parse(std::string{"view table count"});
    EXPECT_EQ(result.error().type, error_type::UNEXPECTED_TOKEN);
    EXPECT_EQ(result.error().message, "View only accepts count as positive numbers");
}

TEST_F(parser_test, test_parse_view_with_count){
    auto result =  m_uut.parse(std::string{"view table 11"});
    EXPECT_TRUE(result.has_value());
    const auto& cmd = std::get<core::view_instruction>(result->instruction);
    EXPECT_EQ(cmd, core::view_instruction(11, "table"));
}
//
TEST_F(parser_test, test_parse_view_with_negative_count){
    auto result =  m_uut.parse(std::string{"view table -200"});
    EXPECT_EQ(result.error().type, error_type::UNEXPECTED_TOKEN);
    EXPECT_EQ(result.error().message, "View only accepts count as positive numbers");
}

TEST_F(parser_test, test_exit){
    auto result =  m_uut.parse(std::string{"EXIT"});
    EXPECT_TRUE(result.has_value());
    const auto& cmd = std::get<core::exit_instruction>(result->instruction);
    EXPECT_EQ(cmd, core::exit_instruction{});
}
}
