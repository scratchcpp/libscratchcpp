#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

class LnTest : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(LnTest, ExpOfOne)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, false, std::exp(1.0));
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(LnTest, ExpOfOne_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, true, std::exp(1.0));
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(LnTest, ExpOfTwo)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, false, std::exp(2.0));
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 2.0);
}

TEST_F(LnTest, ExpOfTwo_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, true, std::exp(2.0));
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 2.0);
}

TEST_F(LnTest, ExpOfZeroPointThree)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, false, std::exp(0.3));
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(std::round(result.toDouble() * 100) / 100, 0.3);
}

TEST_F(LnTest, ExpOfZeroPointThree_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, true, std::exp(0.3));
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(std::round(result.toDouble() * 100) / 100, 0.3);
}

TEST_F(LnTest, One)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, false, 1.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(LnTest, One_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, true, 1.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(LnTest, PositiveZero)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, false, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(LnTest, PositiveZero_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, true, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(LnTest, NegativeZero)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, false, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(LnTest, NegativeZero_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, true, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(LnTest, NegativeNumber)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, false, -0.7);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(LnTest, NegativeNumber_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, true, -0.7);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(LnTest, PositiveInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, false, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(LnTest, PositiveInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, true, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(LnTest, NegativeInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, false, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(LnTest, NegativeInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, true, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(LnTest, NaN)
{
    static const double inf = std::numeric_limits<double>::infinity();
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, false, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(LnTest, NaN_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ln, true, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}
