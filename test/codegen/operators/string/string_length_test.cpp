#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

class StringLengthTest : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(StringLengthTest, HelloWorld)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringLength, false, "Hello world");
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 11);
}

TEST_F(StringLengthTest, HelloWorld_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringLength, true, "Hello world");
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 11);
}

TEST_F(StringLengthTest, Abc)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringLength, false, "abc");
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3);
}

TEST_F(StringLengthTest, Abc_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringLength, true, "abc");
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3);
}

TEST_F(StringLengthTest, Abcdef)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringLength, false, "abcdef");
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 6);
}

TEST_F(StringLengthTest, Abcdef_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringLength, true, "abcdef");
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 6);
}

TEST_F(StringLengthTest, UnicodeString)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringLength, false, "ábč");
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3);
}

TEST_F(StringLengthTest, UnicodeString_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringLength, true, "ábč");
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3);
}
