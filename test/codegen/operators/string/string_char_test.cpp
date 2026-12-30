#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

class StringCharTest : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(StringCharTest, HelloWorldSecondChar)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringChar, false, "Hello world", 1);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "e");
}

TEST_F(StringCharTest, HelloWorldSecondChar_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringChar, true, "Hello world", 1);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "e");
}

TEST_F(StringCharTest, HelloWorldZeroIndex)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringChar, false, "Hello world", 0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "H");
}

TEST_F(StringCharTest, HelloWorldZeroIndex_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringChar, true, "Hello world", 0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "H");
}

TEST_F(StringCharTest, HelloWorldOutOfRange)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringChar, false, "Hello world", 11);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "");
}

TEST_F(StringCharTest, HelloWorldOutOfRange_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringChar, true, "Hello world", 11);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "");
}

TEST_F(StringCharTest, AbcThirdChar)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringChar, false, "abc", 2);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "c");
}

TEST_F(StringCharTest, AbcThirdChar_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringChar, true, "abc", 2);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "c");
}

TEST_F(StringCharTest, AbcNegativeIndex)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringChar, false, "abc", -1);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "");
}

TEST_F(StringCharTest, AbcNegativeIndex_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringChar, true, "abc", -1);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "");
}

TEST_F(StringCharTest, AbcOutOfRange)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringChar, false, "abc", 3);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "");
}

TEST_F(StringCharTest, AbcOutOfRange_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringChar, true, "abc", 3);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "");
}

TEST_F(StringCharTest, UnicodeString)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringChar, false, "ábč", 0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "á");
}

TEST_F(StringCharTest, UnicodeString_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::StringChar, true, "ábč", 0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toString(), "á");
}
