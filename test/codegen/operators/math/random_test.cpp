#include <gtest/gtest.h>
#include <scratchcpp/value.h>

#include "codegentestutils.h"

using ::testing::Return;

class RandomTest : public testing::Test
{
    public:
        CodeGenTestUtils m_utils;
};

TEST_F(RandomTest, IntegerRange)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).WillRepeatedly(Return(-18));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, -45, 12);
}

TEST_F(RandomTest, IntegerRange_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).WillRepeatedly(Return(-18));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, -45, 12);
}

TEST_F(RandomTest, DoubleAsInteger)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).WillRepeatedly(Return(5));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, -45.0, 12.0);
}

TEST_F(RandomTest, DoubleAsInteger_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).WillRepeatedly(Return(5));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, -45.0, 12.0);
}

TEST_F(RandomTest, DoubleRange)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(12, 6.05)).WillRepeatedly(Return(3.486789));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, 12, 6.05);
}

TEST_F(RandomTest, DoubleRange_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(12, 6.05)).WillRepeatedly(Return(3.486789));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, 12, 6.05);
}

TEST_F(RandomTest, NegativeDoubleRange)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(-78.686, -45)).WillRepeatedly(Return(-59.468873));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, -78.686, -45);
}

TEST_F(RandomTest, NegativeDoubleRange_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(-78.686, -45)).WillRepeatedly(Return(-59.468873));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, -78.686, -45);
}

TEST_F(RandomTest, ReversedDoubleRange)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(6.05, -78.686)).WillRepeatedly(Return(-28.648764));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, 6.05, -78.686);
}

TEST_F(RandomTest, ReversedDoubleRange_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(6.05, -78.686)).WillRepeatedly(Return(-28.648764));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, 6.05, -78.686);
}

TEST_F(RandomTest, StringIntegerRange)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "-45", "12");
}

TEST_F(RandomTest, StringIntegerRange_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "-45", "12");
}

TEST_F(RandomTest, StringDoubleToInteger)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(-45, 12)).WillRepeatedly(Return(5.2));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "-45.0", "12");
}

TEST_F(RandomTest, StringDoubleToInteger_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(-45, 12)).WillRepeatedly(Return(5.2));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "-45.0", "12");
}

TEST_F(RandomTest, StringIntegerToDouble)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(-45, 12)).WillRepeatedly(Return(-15.5787));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "-45", "12.0");
}

TEST_F(RandomTest, StringIntegerToDouble_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(-45, 12)).WillRepeatedly(Return(-15.5787));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "-45", "12.0");
}

TEST_F(RandomTest, StringDoubleRange)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(-45, 12)).WillRepeatedly(Return(2.587964));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "-45.0", "12.0");
}

TEST_F(RandomTest, StringDoubleRange_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(-45, 12)).WillRepeatedly(Return(2.587964));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "-45.0", "12.0");
}

TEST_F(RandomTest, StringReversedDoubleRange)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(6.05, -78.686)).WillRepeatedly(Return(5.648764));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "6.05", "-78.686");
}

TEST_F(RandomTest, StringReversedDoubleRange_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(6.05, -78.686)).WillRepeatedly(Return(5.648764));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "6.05", "-78.686");
}

TEST_F(RandomTest, MixedStringIntegerWithNumber)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "-45", 12);
}

TEST_F(RandomTest, MixedStringIntegerWithNumber_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "-45", 12);
}

TEST_F(RandomTest, MixedNumberWithStringInteger)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, -45, "12");
}

TEST_F(RandomTest, MixedNumberWithStringInteger_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(-45, 12)).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, -45, "12");
}

TEST_F(RandomTest, MixedStringDoubleWithNumber)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(-45, 12)).WillRepeatedly(Return(5.2));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "-45.0", 12);
}

TEST_F(RandomTest, MixedStringDoubleWithNumber_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(-45, 12)).WillRepeatedly(Return(5.2));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "-45.0", 12);
}

TEST_F(RandomTest, MixedNumberWithStringDouble)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(-45, 12)).WillRepeatedly(Return(-15.5787));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, -45, "12.0");
}

TEST_F(RandomTest, MixedNumberWithStringDouble_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(-45, 12)).WillRepeatedly(Return(-15.5787));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, -45, "12.0");
}

TEST_F(RandomTest, MixedDoubleWithStringDouble)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(6.05, -78.686)).WillRepeatedly(Return(5.648764));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, 6.05, "-78.686");
}

TEST_F(RandomTest, MixedDoubleWithStringDouble_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(6.05, -78.686)).WillRepeatedly(Return(5.648764));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, 6.05, "-78.686");
}

TEST_F(RandomTest, MixedStringDoubleWithDouble)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(6.05, -78.686)).WillRepeatedly(Return(5.648764));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "6.05", -78.686);
}

TEST_F(RandomTest, MixedStringDoubleWithDouble_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble(6.05, -78.686)).WillRepeatedly(Return(5.648764));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "6.05", -78.686);
}

TEST_F(RandomTest, BooleanRange)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(0, 1)).WillRepeatedly(Return(1));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, false, true);
}

TEST_F(RandomTest, BooleanRange_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(0, 1)).WillRepeatedly(Return(1));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, false, true);
}

TEST_F(RandomTest, BooleanWithNumber)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(1, 5)).WillRepeatedly(Return(1));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, true, 5);
}

TEST_F(RandomTest, BooleanWithNumber_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(1, 5)).WillRepeatedly(Return(1));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, true, 5);
}

TEST_F(RandomTest, NumberWithBoolean)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(8, 0)).WillRepeatedly(Return(1));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, 8, false);
}

TEST_F(RandomTest, NumberWithBoolean_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(8, 0)).WillRepeatedly(Return(1));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, 8, false);
}

TEST_F(RandomTest, NaNWithNumber)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(0, 5)).WillRepeatedly(Return(5));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "NaN", 5);
}

TEST_F(RandomTest, NaNWithNumber_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(0, 5)).WillRepeatedly(Return(5));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "NaN", 5);
}

TEST_F(RandomTest, NumberWithNaN)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(5, 0)).WillRepeatedly(Return(3));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, 5, "NaN");
}

TEST_F(RandomTest, NumberWithNaN_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(5, 0)).WillRepeatedly(Return(3));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, 5, "NaN");
}

TEST_F(RandomTest, NaNWithNaN)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(0, 0)).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "NaN", "NaN");
}

TEST_F(RandomTest, NaNWithNaN_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint(0, 0)).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "NaN", "NaN");
}

TEST_F(RandomTest, InfinityWithNumber)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "Infinity", 2);
}

TEST_F(RandomTest, InfinityWithNumber_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "Infinity", 2);
}

TEST_F(RandomTest, NumberWithInfinity)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, -8, "Infinity");
}

TEST_F(RandomTest, NumberWithInfinity_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, -8, "Infinity");
}

TEST_F(RandomTest, NegativeInfinityWithNumber)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "-Infinity", -2);
}

TEST_F(RandomTest, NegativeInfinityWithNumber_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "-Infinity", -2);
}

TEST_F(RandomTest, NumberWithNegativeInfinity)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, 8, "-Infinity");
}

TEST_F(RandomTest, NumberWithNegativeInfinity_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, 8, "-Infinity");
}

TEST_F(RandomTest, InfinityWithDouble)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "Infinity", 2.5);
}

TEST_F(RandomTest, InfinityWithDouble_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "Infinity", 2.5);
}

TEST_F(RandomTest, DoubleWithInfinity)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, -8.09, "Infinity");
}

TEST_F(RandomTest, DoubleWithInfinity_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, -8.09, "Infinity");
}

TEST_F(RandomTest, NegativeInfinityWithDouble)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "-Infinity", -2.5);
}

TEST_F(RandomTest, NegativeInfinityWithDouble_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "-Infinity", -2.5);
}

TEST_F(RandomTest, DoubleWithNegativeInfinity)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, 8.09, "-Infinity");
}

TEST_F(RandomTest, DoubleWithNegativeInfinity_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, 8.09, "-Infinity");
}

TEST_F(RandomTest, InfinityWithInfinity)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "Infinity", "Infinity");
}

TEST_F(RandomTest, InfinityWithInfinity_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "Infinity", "Infinity");
}

TEST_F(RandomTest, NegativeInfinityWithNegativeInfinity)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "-Infinity", "-Infinity");
}

TEST_F(RandomTest, NegativeInfinityWithNegativeInfinity_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "-Infinity", "-Infinity");
}

TEST_F(RandomTest, InfinityWithNegativeInfinity)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "Infinity", "-Infinity");
}

TEST_F(RandomTest, InfinityWithNegativeInfinity_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "Infinity", "-Infinity");
}

TEST_F(RandomTest, NegativeInfinityWithInfinity)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, false, "-Infinity", "Infinity");
}

TEST_F(RandomTest, NegativeInfinityWithInfinity_Const)
{
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randint).WillRepeatedly(Return(0));
#endif
#ifndef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    EXPECT_CALL(m_utils.rng(), randintDouble).WillRepeatedly(Return(0));
#endif
    ASSERT_NUM_OP2(m_utils, CodeGenTestUtils::OpType::Random, true, "-Infinity", "Infinity");
}
