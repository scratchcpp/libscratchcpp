#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

class SinTest : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(SinTest, ThirtyDegrees)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, false, 30.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.5);
}

TEST_F(SinTest, ThirtyDegrees_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, true, 30.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.5);
}

TEST_F(SinTest, NinetyDegrees)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, false, 90.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(SinTest, NinetyDegrees_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, true, 90.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(SinTest, VerySmallAngle)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, false, 2.8e-9);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(SinTest, VerySmallAngle_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, true, 2.8e-9);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(SinTest, SlightlyLargerSmallAngle)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, false, 2.9e-9);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1e-10);
}

TEST_F(SinTest, SlightlyLargerSmallAngle_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, true, 2.9e-9);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1e-10);
}

TEST_F(SinTest, FiveSeventyDegrees)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, false, 570.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.5);
}

TEST_F(SinTest, FiveSeventyDegrees_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, true, 570.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.5);
}

TEST_F(SinTest, NegativeThirtyDegrees)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, false, -30.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.5);
}

TEST_F(SinTest, NegativeThirtyDegrees_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, true, -30.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.5);
}

TEST_F(SinTest, NegativeNinetyDegrees)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, false, -90.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -1.0);
}

TEST_F(SinTest, NegativeNinetyDegrees_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, true, -90.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -1.0);
}

TEST_F(SinTest, PositiveZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, false, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(SinTest, PositiveZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, true, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(SinTest, NegativeZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, false, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(SinTest, NegativeZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, true, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(SinTest, PositiveInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, false, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(SinTest, PositiveInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, true, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(SinTest, NegativeInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, false, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(SinTest, NegativeInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, true, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(SinTest, NaN)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, false, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0);
}

TEST_F(SinTest, NaN_Const)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Sin, true, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0);
}
