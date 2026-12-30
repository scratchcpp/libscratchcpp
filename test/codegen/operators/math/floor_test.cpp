#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

class FloorTest : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(FloorTest, FourPointZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, 4.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(FloorTest, FourPointZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, 4.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 4.0);
}

TEST_F(FloorTest, ThreePointTwo)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, 3.2);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3.0);
}

TEST_F(FloorTest, ThreePointTwo_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, 3.2);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3.0);
}

TEST_F(FloorTest, ThreePointFive)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, 3.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3.0);
}

TEST_F(FloorTest, ThreePointFive_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, 3.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3.0);
}

TEST_F(FloorTest, ThreePointSix)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, 3.6);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3.0);
}

TEST_F(FloorTest, ThreePointSix_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, 3.6);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3.0);
}

TEST_F(FloorTest, PositiveZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(FloorTest, PositiveZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(FloorTest, NegativeZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.0);
}

TEST_F(FloorTest, NegativeZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.0);
}

TEST_F(FloorTest, NegativeTwoPointFour)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, -2.4);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -3.0);
}

TEST_F(FloorTest, NegativeTwoPointFour_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, -2.4);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -3.0);
}

TEST_F(FloorTest, NegativeTwoPointFive)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, -2.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -3.0);
}

TEST_F(FloorTest, NegativeTwoPointFive_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, -2.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -3.0);
}

TEST_F(FloorTest, NegativeTwoPointSix)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, -2.6);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -3.0);
}

TEST_F(FloorTest, NegativeTwoPointSix_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, -2.6);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -3.0);
}

TEST_F(FloorTest, NegativeZeroPointFour)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, -0.4);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -1.0);
}

TEST_F(FloorTest, NegativeZeroPointFour_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, -0.4);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -1.0);
}

TEST_F(FloorTest, NegativeZeroPointFive)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, -0.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -1.0);
}

TEST_F(FloorTest, NegativeZeroPointFive_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, -0.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -1.0);
}

TEST_F(FloorTest, NegativeZeroPointFiftyOne)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, -0.51);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -1.0);
}

TEST_F(FloorTest, NegativeZeroPointFiftyOne_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, -0.51);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -1.0);
}

TEST_F(FloorTest, PositiveInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(FloorTest, PositiveInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(FloorTest, NegativeInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(FloorTest, NegativeInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(FloorTest, NaN)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, false, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0);
}

TEST_F(FloorTest, NaN_Const)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Floor, true, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0);
}
