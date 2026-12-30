#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

class StringConcatTest : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(StringConcatTest, HelloWorld)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringConcat, false, "Hello ", "world");
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "Hello world");
}

TEST_F(StringConcatTest, HelloWorld_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringConcat, true, "Hello ", "world");
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "Hello world");
}

TEST_F(StringConcatTest, AbcDef)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringConcat, false, "abc", "def");
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "abcdef");
}

TEST_F(StringConcatTest, AbcDef_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringConcat, true, "abc", "def");
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "abcdef");
}

TEST_F(StringConcatTest, UnicodeStrings)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringConcat, false, "ábč", "ďéfgh");
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "ábčďéfgh");
}

TEST_F(StringConcatTest, UnicodeStrings_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringConcat, true, "ábč", "ďéfgh");
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "ábčďéfgh");
}
