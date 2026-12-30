#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

using ::testing::Return;

class RandomIntTest : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(RandomIntTest, IntegerRange)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).Times(2).WillRepeatedly(Return(-18));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, false, -45, 12);
}

TEST_F(RandomIntTest, IntegerRange_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).Times(2).WillRepeatedly(Return(-18));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, true, -45, 12);
}

TEST_F(RandomIntTest, DoubleAsInteger)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).Times(2).WillRepeatedly(Return(5));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, false, -45.0, 12.0);
}

TEST_F(RandomIntTest, DoubleAsInteger_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).Times(2).WillRepeatedly(Return(5));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, true, -45.0, 12.0);
}

TEST_F(RandomIntTest, TruncatedDoubleRange)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(12, 6)).Times(2).WillRepeatedly(Return(3));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, false, 12, 6.05);
}

TEST_F(RandomIntTest, TruncatedDoubleRange_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(12, 6)).Times(2).WillRepeatedly(Return(3));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, true, 12, 6.05);
}

TEST_F(RandomIntTest, NegativeDoubleRange)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-78, -45)).Times(2).WillRepeatedly(Return(-59));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, false, -78.686, -45);
}

TEST_F(RandomIntTest, NegativeDoubleRange_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-78, -45)).Times(2).WillRepeatedly(Return(-59));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, true, -78.686, -45);
}

TEST_F(RandomIntTest, StringIntegerRange)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).Times(2).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, false, "-45", "12");
}

TEST_F(RandomIntTest, StringIntegerRange_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).Times(2).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, true, "-45", "12");
}

TEST_F(RandomIntTest, StringDoubleToInteger)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).Times(2).WillRepeatedly(Return(5));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, false, "-45.0", "12");
}

TEST_F(RandomIntTest, StringDoubleToInteger_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).Times(2).WillRepeatedly(Return(5));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, true, "-45.0", "12");
}

TEST_F(RandomIntTest, StringIntegerToDouble)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).Times(2).WillRepeatedly(Return(-15));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, false, "-45", "12.0");
}

TEST_F(RandomIntTest, StringIntegerToDouble_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).Times(2).WillRepeatedly(Return(-15));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, true, "-45", "12.0");
}

TEST_F(RandomIntTest, BooleanRange)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(0, 1)).Times(2).WillRepeatedly(Return(1));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, false, false, true);
}

TEST_F(RandomIntTest, BooleanRange_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(0, 1)).Times(2).WillRepeatedly(Return(1));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, true, false, true);
}

TEST_F(RandomIntTest, BooleanWithNumber)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(1, 5)).Times(2).WillRepeatedly(Return(1));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, false, true, 5);
}

TEST_F(RandomIntTest, BooleanWithNumber_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(1, 5)).Times(2).WillRepeatedly(Return(1));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, true, true, 5);
}

TEST_F(RandomIntTest, NumberWithBoolean)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(8, 0)).Times(2).WillRepeatedly(Return(1));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, false, 8, false);
}

TEST_F(RandomIntTest, NumberWithBoolean_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(8, 0)).Times(2).WillRepeatedly(Return(1));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::RandomInt, true, 8, false);
}

// NOTE: Infinity, -Infinity and NaN behavior is undefined
