#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

class CeilTest : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(CeilTest, EightPointZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, 8.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 8.0);
}

TEST_F(CeilTest, EightPointZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, 8.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 8.0);
}

TEST_F(CeilTest, ThreePointTwo)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, 3.2);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(CeilTest, ThreePointTwo_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, 3.2);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(CeilTest, ThreePointFive)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, 3.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(CeilTest, ThreePointFive_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, 3.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(CeilTest, ThreePointSix)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, 3.6);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(CeilTest, ThreePointSix_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, 3.6);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(CeilTest, ZeroPointFour)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, 0.4);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(CeilTest, ZeroPointFour_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, 0.4);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(CeilTest, PositiveZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(CeilTest, PositiveZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(CeilTest, NegativeZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.0);
}

TEST_F(CeilTest, NegativeZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.0);
}

TEST_F(CeilTest, NegativeTwoPointFour)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, -2.4);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -2.0);
}

TEST_F(CeilTest, NegativeTwoPointFour_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, -2.4);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -2.0);
}

TEST_F(CeilTest, NegativeTwoPointFive)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, -2.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -2.0);
}

TEST_F(CeilTest, NegativeTwoPointFive_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, -2.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -2.0);
}

TEST_F(CeilTest, NegativeTwoPointSix)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, -2.6);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -2.0);
}

TEST_F(CeilTest, NegativeTwoPointSix_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, -2.6);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -2.0);
}

TEST_F(CeilTest, NegativeZeroPointFour)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, -0.4);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.0);
}

TEST_F(CeilTest, NegativeZeroPointFour_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, -0.4);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.0);
}

TEST_F(CeilTest, NegativeZeroPointFive)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, -0.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.0);
}

TEST_F(CeilTest, NegativeZeroPointFive_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, -0.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.0);
}

TEST_F(CeilTest, NegativeZeroPointFiftyOne)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, -0.51);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.0);
}

TEST_F(CeilTest, NegativeZeroPointFiftyOne_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, -0.51);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.0);
}

TEST_F(CeilTest, PositiveInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(CeilTest, PositiveInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(CeilTest, NegativeInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(CeilTest, NegativeInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(CeilTest, NaN)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, false, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0);
}

TEST_F(CeilTest, NaN_Const)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Ceil, true, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0);
}
