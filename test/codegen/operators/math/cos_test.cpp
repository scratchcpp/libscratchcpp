#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

class CosTest : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(CosTest, SixtyDegrees)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, false, 60.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.5);
}

TEST_F(CosTest, SixtyDegrees_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, true, 60.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.5);
}

TEST_F(CosTest, NinetyDegrees)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, false, 90.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(CosTest, NinetyDegrees_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, true, 90.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(CosTest, SixHundredDegrees)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, false, 600.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.5);
}

TEST_F(CosTest, SixHundredDegrees_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, true, 600.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -0.5);
}

TEST_F(CosTest, AlmostNinetyDegrees)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, false, 89.9999999971352);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1e-10);
}

TEST_F(CosTest, AlmostNinetyDegrees_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, true, 89.9999999971352);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1e-10);
}

TEST_F(CosTest, VeryCloseToNinetyDegrees)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, false, 89.999999999);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(CosTest, VeryCloseToNinetyDegrees_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, true, 89.999999999);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(CosTest, NegativeSixtyDegrees)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, false, -60.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.5);
}

TEST_F(CosTest, NegativeSixtyDegrees_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, true, -60.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.5);
}

TEST_F(CosTest, NegativeNinetyDegrees)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, false, -90.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(CosTest, NegativeNinetyDegrees_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, true, -90.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(CosTest, PositiveZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, false, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(CosTest, PositiveZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, true, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(CosTest, NegativeZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, false, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(CosTest, NegativeZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, true, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(CosTest, PositiveInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, false, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(CosTest, PositiveInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, true, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(CosTest, NegativeInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, false, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(CosTest, NegativeInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, true, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(CosTest, NaN)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, false, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(CosTest, NaN_Const)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Cos, true, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}
