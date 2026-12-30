#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

class Log10Test : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(Log10Test, Ten)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, false, 10.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(Log10Test, Ten_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, true, 10.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(Log10Test, OneThousand)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, false, 1000.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3.0);
}

TEST_F(Log10Test, OneThousand_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, true, 1000.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 3.0);
}

TEST_F(Log10Test, ZeroPointZeroOne)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, false, 0.01);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -2.0);
}

TEST_F(Log10Test, ZeroPointZeroOne_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, true, 0.01);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -2.0);
}

TEST_F(Log10Test, PositiveZero)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, false, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(Log10Test, PositiveZero_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, true, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(Log10Test, NegativeZero)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, false, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(Log10Test, NegativeZero_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, true, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(Log10Test, NegativeNumber)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, false, -0.7);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(Log10Test, NegativeNumber_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, true, -0.7);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(Log10Test, PositiveInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, false, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(Log10Test, PositiveInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, true, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(Log10Test, NegativeInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, false, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(Log10Test, NegativeInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, true, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_TRUE(result.isNaN());
}

TEST_F(Log10Test, NaN)
{
    static const double inf = std::numeric_limits<double>::infinity();
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, false, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}

TEST_F(Log10Test, NaN_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Log10, true, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), -inf);
}
