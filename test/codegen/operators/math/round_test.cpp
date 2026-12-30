#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

class RoundTest : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(RoundTest, FourPointZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, false, 4.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(RoundTest, FourPointZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, true, 4.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(RoundTest, NegativeFourPointZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, false, -4.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -4.0);
}

TEST_F(RoundTest, NegativeFourPointZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, true, -4.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -4.0);
}

TEST_F(RoundTest, ThreePointTwo)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, false, 3.2);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3.0);
}

TEST_F(RoundTest, ThreePointTwo_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, true, 3.2);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3.0);
}

TEST_F(RoundTest, ThreePointFive)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, false, 3.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(RoundTest, ThreePointFive_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, true, 3.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(RoundTest, ThreePointSix)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, false, 3.6);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(RoundTest, ThreePointSix_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, true, 3.6);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(RoundTest, NegativeTwoPointFour)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, false, -2.4);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -2.0);
}

TEST_F(RoundTest, NegativeTwoPointFour_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, true, -2.4);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -2.0);
}

TEST_F(RoundTest, NegativeTwoPointFive)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, false, -2.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -2.0);
}

TEST_F(RoundTest, NegativeTwoPointFive_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, true, -2.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -2.0);
}

TEST_F(RoundTest, NegativeTwoPointSix)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, false, -2.6);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -3.0);
}

TEST_F(RoundTest, NegativeTwoPointSix_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, true, -2.6);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -3.0);
}

TEST_F(RoundTest, NegativeZeroPointFour)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, false, -0.4);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.0);
}

TEST_F(RoundTest, NegativeZeroPointFour_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, true, -0.4);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.0);
}

TEST_F(RoundTest, NegativeZeroPointFive)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, false, -0.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.0);
}

TEST_F(RoundTest, NegativeZeroPointFive_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, true, -0.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.0);
}

TEST_F(RoundTest, NegativeZeroPointFiftyOne)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, false, -0.51);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -1.0);
}

TEST_F(RoundTest, NegativeZeroPointFiftyOne_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, true, -0.51);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -1.0);
}

TEST_F(RoundTest, Infinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, false, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(RoundTest, Infinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, true, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(RoundTest, NegativeInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, false, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(RoundTest, NegativeInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, true, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(RoundTest, NaN)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, false, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0);
}

TEST_F(RoundTest, NaN_Const)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Round, true, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0);
}
