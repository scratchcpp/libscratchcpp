#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

class AsinTest : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(AsinTest, One)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, false, 1.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 90.0);
}

TEST_F(AsinTest, One_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, true, 1.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 90.0);
}

TEST_F(AsinTest, OneHalf)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, false, 0.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(std::round(result.toDouble() * 100) / 100, 30.0);
}

TEST_F(AsinTest, OneHalf_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, true, 0.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(std::round(result.toDouble() * 100) / 100, 30.0);
}

TEST_F(AsinTest, PositiveZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, false, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(AsinTest, PositiveZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, true, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(AsinTest, NegativeZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, false, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(AsinTest, NegativeZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, true, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(AsinTest, NegativeOneHalf)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, false, -0.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(std::round(result.toDouble() * 100) / 100, -30.0);
}

TEST_F(AsinTest, NegativeOneHalf_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, true, -0.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(std::round(result.toDouble() * 100) / 100, -30.0);
}

TEST_F(AsinTest, NegativeOne)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, false, -1.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -90.0);
}

TEST_F(AsinTest, NegativeOne_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, true, -1.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -90.0);
}

TEST_F(AsinTest, OutOfRangePositive)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, false, 1.1);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AsinTest, OutOfRangePositive_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, true, 1.1);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AsinTest, OutOfRangeNegative)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, false, -1.2);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AsinTest, OutOfRangeNegative_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, true, -1.2);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AsinTest, PositiveInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, false, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AsinTest, PositiveInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, true, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AsinTest, NegativeInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, false, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AsinTest, NegativeInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, true, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AsinTest, NaN)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, false, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(AsinTest, NaN_Const)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Asin, true, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}
