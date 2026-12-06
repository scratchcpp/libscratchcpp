// SPDX-License-Identifier: Apache-2.0

#include <gtest/gtest.h>
#include <cmath>
#include <limits>
#include <scratchcpp/compilerconstant.h>
#include <scratchcpp/executablecode.h>
#include <scratchcpp/executioncontext.h>
#include <scratchcpp/script.h>
#include <scratchcpp/thread.h>
#include <scratchcpp/value.h>
#include <engine/internal/codegen/cpp/cppexecutioncontext.h>

#include "../codegentestutils.h"
#include "../testfunctions.h"

using namespace libscratchcpp;

class GeneratedCppExecutionTest : public testing::Test
{
    protected:
        std::shared_ptr<ExecutionContext> createContext(const std::shared_ptr<ExecutableCode> &code)
        {
            m_thread.reset();
            m_script = std::make_unique<Script>(&m_utils.target(), nullptr, nullptr);
            m_script->setCode(code);
            m_thread = std::make_unique<Thread>(&m_utils.target(), nullptr, m_script.get());
            return code->createExecutionContext(m_thread.get());
        }

        CodeGenTestUtils m_utils;
        std::unique_ptr<Script> m_script;
        std::unique_ptr<Thread> m_thread;
};

// The generator pass records builders; codegen_test executes the compiled output.
TEST_F(GeneratedCppExecutionTest, ScriptRunsNativeCalls)
{
    auto *builder = m_utils.createBuilder(true);
    builder->addFunctionCall("test_reset_counter", Compiler::StaticType::Void, {}, {});
    builder->addFunctionCall("test_increment_counter", Compiler::StaticType::Void, {}, {});
    builder->addFunctionCall("test_increment_counter", Compiler::StaticType::Void, {}, {});
    auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    auto ctx = createContext(code);
    EXPECT_FALSE(code->isFinished(ctx.get()));
    code->run(ctx.get());
    EXPECT_EQ(test_get_counter(), 2);
    EXPECT_TRUE(code->isFinished(ctx.get()));
}

TEST_F(GeneratedCppExecutionTest, NumericReporterReturnsNativeResult)
{
    auto *builder = m_utils.createReporterBuilder(nullptr);
    auto *value = builder->addConstValue(42.5);
    builder->addFunctionCall("test_const_number", Compiler::StaticType::Number, { Compiler::StaticType::Number }, { value });
    auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    auto ctx = createContext(code);
    ValueData result = code->runReporter(ctx.get());
    EXPECT_TRUE(value_isNumber(&result));
    EXPECT_EQ(value_toDouble(&result), 42.5);
    value_free(&result);
}

TEST_F(GeneratedCppExecutionTest, StringReporterReturnsOwnedCopy)
{
    auto *builder = m_utils.createReporterBuilder(nullptr);
    auto *constant = builder->addConstValue("generated string");
    auto *string = builder->addFunctionCall("test_const_string", Compiler::StaticType::String, { Compiler::StaticType::String }, { constant });
    builder->addFunctionCall("test_const_unknown", Compiler::StaticType::Unknown, { Compiler::StaticType::Unknown }, { string });
    auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    auto ctx = createContext(code);
    for (int i = 0; i < 20; ++i) {
        ValueData result = code->runReporter(ctx.get());
        EXPECT_TRUE(value_isString(&result));
        EXPECT_EQ(Value(result).toString(), "generated string");
        value_free(&result);
    }
}

TEST_F(GeneratedCppExecutionTest, PredicateReturnsNativeResult)
{
    for (bool expected : { false, true }) {
        auto *builder = m_utils.createPredicateBuilder(nullptr);
        auto *value = builder->addConstValue(expected);
        builder->addFunctionCall("test_const_bool", Compiler::StaticType::Bool, { Compiler::StaticType::Bool }, { value });
        auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
        continue;
#endif
        auto ctx = createContext(code);
        EXPECT_EQ(code->runPredicate(ctx.get()), expected);
    }
}

// Arithmetic operators

TEST_F(GeneratedCppExecutionTest, ArithmeticBinaryOperators)
{
    auto *builder = m_utils.createReporterBuilder(nullptr);
    // (50 + 25) * 2 - 100 / 4
    auto *sum = builder->createAdd(builder->addConstValue(50), builder->addConstValue(25));
    auto *mul = builder->createMul(sum, builder->addConstValue(2));
    auto *div = builder->createDiv(builder->addConstValue(100), builder->addConstValue(4));
    builder->createSub(mul, div);
    auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#else
    Script script(&m_utils.target(), nullptr, nullptr);
    script.setCode(code);
    Thread thread(&m_utils.target(), nullptr, &script);
    auto ctx = code->createExecutionContext(&thread);
    ValueData data = code->runReporter(ctx.get());
    EXPECT_EQ(value_toDouble(&data), 125.0);
    value_free(&data);
#endif
}

TEST_F(GeneratedCppExecutionTest, ArithmeticModuloAndRounding)
{
    auto *builder = m_utils.createReporterBuilder(nullptr);
    auto *mod = builder->createMod(builder->addConstValue(10), builder->addConstValue(3));
    builder->createRound(mod);
    auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#else
    Script script(&m_utils.target(), nullptr, nullptr);
    script.setCode(code);
    Thread thread(&m_utils.target(), nullptr, &script);
    auto ctx = code->createExecutionContext(&thread);
    ValueData data = code->runReporter(ctx.get());
    EXPECT_EQ(value_toDouble(&data), 1.0);
    value_free(&data);
#endif
}

TEST_F(GeneratedCppExecutionTest, ArithmeticUnaryOperators)
{
    auto *builder = m_utils.createReporterBuilder(nullptr);
    // sqrt(abs(-16))
    auto *absValue = builder->createAbs(builder->addConstValue(-16));
    builder->createSqrt(absValue);
    auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#else
    Script script(&m_utils.target(), nullptr, nullptr);
    script.setCode(code);
    Thread thread(&m_utils.target(), nullptr, &script);
    auto ctx = code->createExecutionContext(&thread);
    ValueData data = code->runReporter(ctx.get());
    EXPECT_EQ(value_toDouble(&data), 4.0);
    value_free(&data);
#endif
}

TEST_F(GeneratedCppExecutionTest, NestedLogicPredicate)
{
    for (bool lhs : { false, true }) {
        for (bool rhs : { false, true }) {
            auto *builder = m_utils.createPredicateBuilder(nullptr);
            auto *a = builder->addFunctionCall("test_const_bool", Compiler::StaticType::Bool, { Compiler::StaticType::Bool }, { builder->addConstValue(lhs) });
            auto *b = builder->addFunctionCall("test_const_bool", Compiler::StaticType::Bool, { Compiler::StaticType::Bool }, { builder->addConstValue(rhs) });
            auto *left = builder->createAnd(a, builder->createNot(b));
            auto *right = builder->createAnd(builder->createNot(a), b);
            builder->createOr(left, right);
            auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
            continue;
#endif
            auto ctx = createContext(code);
            EXPECT_EQ(code->runPredicate(ctx.get()), lhs != rhs);
        }
    }
}

TEST_F(GeneratedCppExecutionTest, RuntimeNaNIsFalseInLogic)
{
    for (bool boxed : { false, true }) {
        auto *builder = m_utils.createPredicateBuilder(nullptr);
        auto *number = builder->createDiv(builder->addConstValue(0.0), builder->addConstValue(0.0));
        if (boxed)
            number = builder->addFunctionCall("test_const_number_unknown", Compiler::StaticType::Unknown, { Compiler::StaticType::Number }, { number });
        builder->createNot(number);
        auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
        continue;
#endif
        auto ctx = createContext(code);
        EXPECT_TRUE(code->runPredicate(ctx.get())) << "boxed: " << boxed;
    }
}

TEST_F(GeneratedCppExecutionTest, StringOperationsComposeWithConversions)
{
    auto *builder = m_utils.createPredicateBuilder(nullptr);
    auto *number = builder->addFunctionCall("test_const_number", Compiler::StaticType::Number, { Compiler::StaticType::Number }, { builder->addConstValue(12.5) });
    auto *boolean = builder->addFunctionCall("test_const_bool", Compiler::StaticType::Bool, { Compiler::StaticType::Bool }, { builder->addConstValue(true) });
    auto *joined = builder->createStringConcat(number, boolean);
    auto *letter = builder->addStringChar(joined, builder->addConstValue(4));
    auto *length = builder->addStringLength(joined);
    auto *letterMatches = builder->createStrCmpEQ(letter, builder->addConstValue("T"), false);
    auto *lengthMatches = builder->createStrCmpEQ(length, builder->addConstValue("8"), true);
    builder->createAnd(letterMatches, lengthMatches);
    auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    auto ctx = createContext(code);
    EXPECT_TRUE(code->runPredicate(ctx.get()));
}

TEST_F(GeneratedCppExecutionTest, StringCharChecksRuntimeIndices)
{
    const std::vector<std::pair<double, std::string>> cases = {
        { -2.0, "" },
        { -0.5, "a" },
        { 0.0, "a" },
        { 1.9, "b" },
        { 2.0, "c" },
        { 3.0, "" },
        { 1e100, "" },
        { std::numeric_limits<double>::infinity(), "" },
        { -std::numeric_limits<double>::infinity(), "" }
    };
    for (const auto &[index, expected] : cases) {
        auto *builder = m_utils.createReporterBuilder(nullptr);
        auto *position = builder->addFunctionCall("test_const_number", Compiler::StaticType::Number, { Compiler::StaticType::Number }, { builder->addConstValue(index) });
        builder->addStringChar(builder->addConstValue("abc"), position);
        auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
        continue;
#endif
        auto ctx = createContext(code);
        ValueData result = code->runReporter(ctx.get());
        EXPECT_EQ(Value(result).toString(), expected) << "index: " << index;
        value_free(&result);
    }
}

TEST_F(GeneratedCppExecutionTest, StringConcatOwnsUtf16ReporterResults)
{
    auto *builder = m_utils.createReporterBuilder(nullptr);
    auto *joined = builder->createStringConcat(builder->addConstValue("A😀"), builder->addConstValue("áb"));
    builder->createStringConcat(joined, builder->addConstValue(""));
    auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    auto ctx = createContext(code);
    ValueData first = code->runReporter(ctx.get());
    ValueData second = code->runReporter(ctx.get());
    EXPECT_EQ(Value(first).toUtf16(), u"A😀áb");
    EXPECT_EQ(Value(second).toUtf16(), u"A😀áb");
    value_free(&second);
    EXPECT_EQ(Value(first).toUtf16(), u"A😀áb");
    value_free(&first);
}

TEST_F(GeneratedCppExecutionTest, StringLengthAndCharUseUtf16CodeUnits)
{
    const std::u16string text = u"A😀B";
    for (size_t i = 0; i < text.size(); ++i) {
        auto *builder = m_utils.createReporterBuilder(nullptr);
        auto *joined = builder->createStringConcat(builder->addConstValue("A😀"), builder->addConstValue("B"));
        builder->addStringChar(joined, builder->addConstValue(static_cast<double>(i)));
        auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
        continue;
#endif
        auto ctx = createContext(code);
        ValueData result = code->runReporter(ctx.get());
        EXPECT_EQ(Value(result).toUtf16(), text.substr(i, 1));
        value_free(&result);
    }
    auto *builder = m_utils.createReporterBuilder(nullptr);
    builder->addStringLength(builder->addConstValue("A😀B"));
    auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    auto ctx = createContext(code);
    ValueData result = code->runReporter(ctx.get());
    EXPECT_EQ(value_toDouble(&result), 4.0);
    value_free(&result);
}

TEST_F(GeneratedCppExecutionTest, ComparisonsPreserveNumericAndStringSemantics)
{
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const std::vector<std::pair<Value, Value>> cases = {
        { 1, 2 }, { inf, inf }, { -inf, inf }, { nan, nan }, { nan, 0 }, { nan, true }, { nan, "NaN" },
        { 2, "02" }, { "02", "2" }, { "", "0" }, { "", 0 }, { " ", 0 }, { "10", "2" },
        { "abc", "ABC" }, { true, "true" }, { false, "false" }, { "ábč", "ÁBČ" }, { " 12.5 ", 12.5 }
    };
    for (int representation = 0; representation < 3; ++representation) {
        for (const auto &[lhs, rhs] : cases) {
            for (int op = 0; op < 3; ++op) {
                auto *builder = m_utils.createPredicateBuilder(nullptr);
                const auto input = [&](const Value &value) -> CompilerValue * {
                    const auto type = value.type() == ValueType::Number ? Compiler::StaticType::Number : value.type() == ValueType::Bool ? Compiler::StaticType::Bool : Compiler::StaticType::String;
                    CompilerValue *raw;
                    if (value.type() == ValueType::Number && std::isnan(value.data().numberValue))
                        raw = builder->createDiv(builder->addConstValue(0), builder->addConstValue(0));
                    else {
                        const char *function = type == Compiler::StaticType::Number ? "test_const_number" : type == Compiler::StaticType::Bool ? "test_const_bool" : "test_const_string";
                        raw = builder->addFunctionCall(function, type, { type }, { builder->addConstValue(value) });
                    }
                    if (representation == 0)
                        return raw;
                    const auto types =
                        representation == 1 ? Compiler::StaticType::Unknown : type | (type == Compiler::StaticType::String ? Compiler::StaticType::Number : Compiler::StaticType::String);
                    return builder->addFunctionCall("test_const_unknown", types, { Compiler::StaticType::Unknown }, { raw });
                };
                auto *a = input(lhs);
                auto *b = input(rhs);
                if (op == 0)
                    builder->createCmpEQ(a, b);
                else if (op == 1)
                    builder->createCmpGT(a, b);
                else
                    builder->createCmpLT(a, b);
                auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
                continue;
#endif
                auto ctx = createContext(code);
                const bool expected = op == 0 ? lhs == rhs : op == 1 ? lhs > rhs : lhs < rhs;
                EXPECT_EQ(code->runPredicate(ctx.get()), expected) << "representation: " << representation << ", operator: " << op << ", lhs: " << lhs.toString() << ", rhs: " << rhs.toString();
            }
        }
    }
}

TEST_F(GeneratedCppExecutionTest, ComparisonPreservesConstantNaN)
{
    auto *builder = m_utils.createPredicateBuilder(nullptr);
    auto *zero = builder->addFunctionCall("test_const_number", Compiler::StaticType::Number, { Compiler::StaticType::Number }, { builder->addConstValue(0) });
    builder->createCmpGT(builder->addConstValue(std::numeric_limits<double>::quiet_NaN()), zero);
    auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    auto ctx = createContext(code);
    EXPECT_TRUE(code->runPredicate(ctx.get()));
}

TEST_F(GeneratedCppExecutionTest, TargetInvalidationAndReset)
{
    auto *builder = m_utils.createBuilder(false);
    builder->invalidateTarget();
    builder->createThreadStop();
    auto code = builder->build();
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
    return;
#endif
    auto ctx = createContext(code);
    auto *cpp = static_cast<CppExecutionContext *>(ctx.get());
    EXPECT_TRUE(cpp->targetValid());
    code->run(ctx.get());
    EXPECT_FALSE(cpp->targetValid());
    EXPECT_TRUE(code->isFinished(ctx.get()));
    code->reset(ctx.get());
    EXPECT_TRUE(cpp->targetValid());
}
