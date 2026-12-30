#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

class Exp10Test : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(Exp10Test, One)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, false, 1.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 10.0);
}

TEST_F(Exp10Test, One_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, true, 1.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 10.0);
}

TEST_F(Exp10Test, Three)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, false, 3.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1000.0);
}

TEST_F(Exp10Test, Three_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, true, 3.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1000.0);
}

TEST_F(Exp10Test, PositiveZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, false, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(Exp10Test, PositiveZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, true, 0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(Exp10Test, NegativeZero)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, false, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(Exp10Test, NegativeZero_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, true, -0.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(Exp10Test, NegativeOne)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, false, -1.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.1);
}

TEST_F(Exp10Test, NegativeOne_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, true, -1.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.1);
}

TEST_F(Exp10Test, NegativeFive)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, false, -5.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.00001);
}

TEST_F(Exp10Test, NegativeFive_Const)
{
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, true, -5.0);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.00001);
}

TEST_F(Exp10Test, PositiveInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, false, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(Exp10Test, PositiveInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, true, inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), inf);
}

TEST_F(Exp10Test, NegativeInfinity)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, false, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(Exp10Test, NegativeInfinity_Const)
{
    static const double inf = std::numeric_limits<double>::infinity();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, true, -inf);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 0.0);
}

TEST_F(Exp10Test, NaN)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, false, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}

TEST_F(Exp10Test, NaN_Const)
{
    static const double nan = std::numeric_limits<double>::quiet_NaN();
    const auto result = m_utils.getOpResult(CodeGenTestUtils::OpType::Exp10, true, nan);
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    ASSERT_EQ(result.toDouble(), 1.0);
}
