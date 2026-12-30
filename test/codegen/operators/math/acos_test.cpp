#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

class AcosTest : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(AcosTest, One)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, false, 1.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(AcosTest, One_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, true, 1.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(AcosTest, OneHalf)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, false, 0.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(std::round(result.toDouble() * 100) / 100, 60.0);
}

TEST_F(AcosTest, OneHalf_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, true, 0.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(std::round(result.toDouble() * 100) / 100, 60.0);
}

TEST_F(AcosTest, PositiveZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, false, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 90.0);
}

TEST_F(AcosTest, PositiveZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, true, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 90.0);
}

TEST_F(AcosTest, NegativeZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, false, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 90.0);
}

TEST_F(AcosTest, NegativeZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, true, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 90.0);
}

TEST_F(AcosTest, NegativeOneHalf)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, false, -0.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(std::round(result.toDouble() * 100) / 100, 120.0);
}

TEST_F(AcosTest, NegativeOneHalf_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, true, -0.5);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(std::round(result.toDouble() * 100) / 100, 120.0);
}

TEST_F(AcosTest, NegativeOne)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, false, -1.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 180.0);
}

TEST_F(AcosTest, NegativeOne_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, true, -1.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 180.0);
}

TEST_F(AcosTest, OutOfRangePositive)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, false, 1.1);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AcosTest, OutOfRangePositive_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, true, 1.1);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AcosTest, OutOfRangeNegative)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, false, -1.2);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AcosTest, OutOfRangeNegative_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, true, -1.2);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AcosTest, PositiveInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, false, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AcosTest, PositiveInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, true, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AcosTest, NegativeInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, false, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AcosTest, NegativeInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, true, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(AcosTest, NaN)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, false, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 90.0);
}

TEST_F(AcosTest, NaN_Const)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Acos, true, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 90.0);
}
