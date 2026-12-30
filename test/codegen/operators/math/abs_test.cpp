#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

class AbsTest : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(AbsTest, PositiveFour)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, false, 4.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(AbsTest, PositiveFour_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, true, 4.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(AbsTest, PositiveDecimal)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, false, 3.2);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3.2);
}

TEST_F(AbsTest, PositiveDecimal_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, true, 3.2);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3.2);
}

TEST_F(AbsTest, NegativeTwo)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, false, -2.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 2.0);
}

TEST_F(AbsTest, NegativeTwo_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, true, -2.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 2.0);
}

TEST_F(AbsTest, NegativeDecimalTwoPointFive)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, false, -2.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 2.5);
}

TEST_F(AbsTest, NegativeDecimalTwoPointFive_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, true, -2.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 2.5);
}

TEST_F(AbsTest, NegativeDecimalTwoPointSix)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, false, -2.6);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 2.6);
}

TEST_F(AbsTest, NegativeDecimalTwoPointSix_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, true, -2.6);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 2.6);
}

TEST_F(AbsTest, PositiveZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, false, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(AbsTest, PositiveZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, true, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(AbsTest, NegativeZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, false, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(AbsTest, NegativeZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, true, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(AbsTest, PositiveInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, false, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(AbsTest, PositiveInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, true, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(AbsTest, NegativeInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, false, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(AbsTest, NegativeInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, true, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(AbsTest, NaN)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, false, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0);
}

TEST_F(AbsTest, NaN_Const)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Abs, true, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0);
}
