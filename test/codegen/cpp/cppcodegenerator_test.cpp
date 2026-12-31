// SPDX-License-Identifier: Apache-2.0

#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <vector>

#include <engine/internal/codegen/cpp/cppcodegenerator.h>
#include <engine/internal/codegen/cpp/cppcodesaver.h>
#include <engine/internal/codegen/cpp/cppcompilercontext.h>
#include <engine/internal/codegen/cpp/cppconstant.h>
#include <engine/internal/codegen/cpp/cppinstruction.h>
#include <engine/internal/codegen/cpp/cppvalue.h>
#include <engine/internal/codegen/cpp/cppexecutablecode.h>
#include <engine/internal/codegen/codebuilderfactory.h>
#include <engine/internal/codegen/icodebuilder.h>
#include <scratchcpp/list.h>
#include <scratchcpp/stage.h>
#include <scratchcpp/variable.h>
#include <scratchcpp/sprite.h>
#include <enginemock.h>

using namespace libscratchcpp;

TEST(CppCodeBuilderTest, UsesGeneratedCodeWithTheBuilderId)
{
    CppCompilerContext context(nullptr, nullptr);
    context.setTestCodeId("builder#0");
    auto code = std::make_shared<CppExecutableCode>(&context);
    context.setGeneratedCodeFactory([&](const std::string &id, CppCompilerContext *ctx) {
        EXPECT_EQ(id, "builder#0");
        EXPECT_EQ(ctx, &context);
        return code;
    });

    auto builder = CodeBuilderFactory::instance()->create(&context, nullptr, Compiler::CodeType::Script);
    context.setTestCodeId("builder#1");
    EXPECT_EQ(builder->build(), code);
}

TEST(CppCodeBuilderTest, MissingGeneratedCodeFailsExplicitly)
{
    CppCompilerContext context(nullptr, nullptr);
    context.setTestCodeId("missing#0");
    context.setGeneratedCodeFactory([](const std::string &, CppCompilerContext *) -> std::shared_ptr<ExecutableCode> { return nullptr; });

    auto builder = CodeBuilderFactory::instance()->create(&context, nullptr, Compiler::CodeType::Script);
    EXPECT_THROW(builder->build(), std::runtime_error);
}

TEST(CppCodeGeneratorTest, StringReturnValueCanBePassedToAnotherCall)
{
    CppCodeGenerator codeGen;
    CppValue stringResult(Compiler::StaticType::String);
    stringResult.isRawValue = true;

    codeGen.createCall("test_function_no_args_ret", CppIdentifier::Type::StringPtr, &stringResult, false, false, {});

    const CppIdentifier *stringArg = codeGen.castValue(&stringResult, Compiler::StaticType::String);
    codeGen.createCall("test_print_string", false, false, { stringArg });

    const std::string source = codeGen.finalize();
    EXPECT_NE(source.find("test_print_string(string0)"), std::string::npos);
}

TEST(CppCodeGeneratorTest, ListStorageCachesSizeAndTypesOnlyInWarpMode)
{
    Sprite sprite;
    auto list = std::make_shared<List>("id", "items");
    sprite.addList(list);
    CppInstruction append(CppInstruction::Type::AppendToList, false);
    CppInstruction read(CppInstruction::Type::GetListItem, false);
    append.targetList = read.targetList = list.get();
    append.next = &read;

    for (bool warp : { false, true }) {
        CppCodeGenerator codeGen(&sprite);
        codeGen.prepareVariables(&append, warp);
        const auto &storage = codeGen.listStorage(list.get());
        EXPECT_EQ(storage.size != nullptr, warp);
        EXPECT_EQ(storage.types != nullptr, warp);
        const std::string source = codeGen.finalize();

        for (const auto *access : { "->dataPtr()", "->sizePtr()", "->allocatedSizePtr()" }) {
            ASSERT_NE(source.find(access), std::string::npos) << source;
            EXPECT_EQ(source.find(access), source.rfind(access)) << source;
        }
    }
}

TEST(CppCodeGeneratorTest, VariableCacheSynchronizesOnlyAtNonWarpYields)
{
    using Type = Compiler::StaticType;
    Sprite sprite;
    auto variable = std::make_shared<Variable>("id", "counter");
    sprite.addVariable(variable);
    CppInstruction write(CppInstruction::Type::WriteVariable, false);
    write.targetVariable = variable.get();
    CppConstant number(Type::Number, 10);

    for (bool warp : { false, true }) {
        CppCodeGenerator codeGen(&sprite);
        codeGen.prepareVariables(&write, warp);
        codeGen.emitVariableWrite(variable.get(), Type::Number, &number, Type::Number);
        codeGen.emitYield();
        const std::string source = codeGen.finalize();
        const auto store = source.find("stackVariable0.numberValue = 10.0;");
        const auto sync = source.find("if (variableChanged0)");

        ASSERT_NE(store, std::string::npos) << source;

        if (warp) {
            EXPECT_EQ(sync, std::string::npos) << source;
        } else {
            ASSERT_NE(sync, std::string::npos) << source;
            EXPECT_GT(sync, store);
            EXPECT_NE(source.find("= stackVariable0;", sync), std::string::npos) << source;
            EXPECT_NE(source.find("stackVariable0 = ", sync), std::string::npos) << source;
        }
    }
}

TEST(CppCodeGeneratorTest, KnownNumberStoreNeedsNoTypeDispatch)
{
    CppCodeGenerator codeGen;
    CppValue number(Compiler::StaticType::Number);
    number.isRawValue = true;
    codeGen.createCall("test_get_number", CppIdentifier::Type::Double, &number, false, false, {});
    CppNamedIdentifier dst(CppIdentifier::Type::ValueDataPointer, "destination");
    codeGen.emitValueStore(&dst, Compiler::StaticType::Number, &number, number.type());

    const std::string source = codeGen.finalize();
    EXPECT_NE(source.find("destination->numberValue = "), std::string::npos) << source;
    EXPECT_EQ(source.find("destination->type"), std::string::npos) << source;
    EXPECT_EQ(source.find("switch ("), std::string::npos) << source;
    EXPECT_EQ(source.find("value_assign_"), std::string::npos) << source;
}

TEST(CppCodeGeneratorTest, VariableStoreRestrictsSourceAndDestinationCases)
{
    using Type = Compiler::StaticType;
    CppCodeGenerator codeGen;
    CppValue value(Type::Number | Type::String);
    codeGen.createCall("native_value", CppIdentifier::Type::ValueData, &value, false, false, {});
    CppNamedIdentifier dst(CppIdentifier::Type::ValueDataPointer, "destination");
    codeGen.emitValueStore(&dst, Type::Bool | Type::String, &value, value.type());

    const std::string source = codeGen.finalize();
    EXPECT_NE(source.find("case ValueType::Number:"), std::string::npos) << source;
    EXPECT_NE(source.find("case ValueType::Bool:"), std::string::npos) << source;
    EXPECT_NE(source.find("case ValueType::String:"), std::string::npos) << source;
    EXPECT_EQ(source.find("boolValue"), std::string::npos) << source;
    EXPECT_NE(source.find("string_pool_free(destination->stringValue)"), std::string::npos) << source;
    EXPECT_NE(source.find("destination->stringValue = string_pool_new()"), std::string::npos) << source;
    EXPECT_NE(source.find("string_assign(destination->stringValue,"), std::string::npos) << source;
    EXPECT_EQ(source.find("value_assign_copy"), std::string::npos) << source;
}

TEST(CppCodeGeneratorTest, ReporterReturnsBoxedResult)
{
    CppCodeGenerator codeGen;
    CppValue reporterResult(Compiler::StaticType::Number);
    reporterResult.isRawValue = true;

    codeGen.createCall("test_get_number", CppIdentifier::Type::Double, &reporterResult, false, false, {});
    codeGen.setCodeType(Compiler::CodeType::Reporter, &reporterResult);

    const std::string source = codeGen.finalize();
    const std::string declaration = codeGen.generatedClassDeclaration();

    EXPECT_NE(source.find("ValueData Script"), std::string::npos);
    EXPECT_NE(source.find("value_assign_copy(&returnValue, &value0);"), std::string::npos) << source;
    EXPECT_NE(declaration.find("ValueData runReporter("), std::string::npos);
}

TEST(CppCodeGeneratorTest, NativeValueResultsHaveScopedOwnership)
{
    CppCodeGenerator codeGen;
    CppValue result(Compiler::StaticType::Unknown);
    codeGen.createCall("native_value", CppIdentifier::Type::ValueData, &result, false, false, {});
    codeGen.setCodeType(Compiler::CodeType::Reporter, &result);

    const std::string source = codeGen.finalize();
    EXPECT_NE(source.find("#include \"cppownedvalue.h\""), std::string::npos);
    EXPECT_NE(source.find("CppOwnedValue ret0;"), std::string::npos);
    EXPECT_NE(source.find("value_assign_copy(&returnValue, &ret0);"), std::string::npos);
}

TEST(CppCodeGeneratorTest, ReporterCanBeConvertedAndBoxedWithoutChangingItsOriginalValue)
{
    CppCodeGenerator codeGen;
    CppValue numberResult(Compiler::StaticType::Number);
    numberResult.isRawValue = true;

    codeGen.createCall("test_get_number", CppIdentifier::Type::Double, &numberResult, false, false, {});

    const CppIdentifier *boolArg = codeGen.castValue(&numberResult, Compiler::StaticType::Bool);
    codeGen.createCall("test_print_bool", false, false, { boolArg });

    const CppIdentifier *numberArg = codeGen.castValue(&numberResult, Compiler::StaticType::Number);
    codeGen.createCall("test_print_number", false, false, { numberArg });

    const CppIdentifier *valueArg = codeGen.castValue(&numberResult, Compiler::StaticType::Unknown);
    codeGen.createCall("test_print_unknown", false, false, { valueArg });

    const std::string source = codeGen.finalize();
    EXPECT_NE(source.find("test_print_bool(castRawValue0)"), std::string::npos);
    EXPECT_NE(source.find("test_print_number(ret0)"), std::string::npos);
    EXPECT_NE(source.find("value0.numberValue = ret0;"), std::string::npos) << source;
    EXPECT_NE(source.find("value0.type = ValueType::Number;"), std::string::npos) << source;
    EXPECT_NE(source.find("test_print_unknown(&value0)"), std::string::npos) << source;
    EXPECT_NE(source.find("ValueData value0;"), std::string::npos) << source;
}

TEST(CppCodeSaverTest, WritesOnePairOfFilesPerScriptInTargetDirectories)
{
    const std::filesystem::path destination = std::filesystem::temp_directory_path() / "libscratchcpp-cpp-code-saver-test";
    std::filesystem::remove_all(destination);

    EngineMock engine;
    auto stage = std::make_shared<Stage>();
    auto sprite0 = std::make_shared<Sprite>();
    auto sprite1 = std::make_shared<Sprite>();
    const std::vector<std::shared_ptr<Target>> targets = { stage, sprite0, sprite1 };
    EXPECT_CALL(engine, targets()).WillRepeatedly(testing::ReturnRef(targets));

    CppCompilerContext stageContext(&engine, stage.get());
    CppCompilerContext sprite0Context(&engine, sprite0.get());
    CppCompilerContext sprite1Context(&engine, sprite1.get());
    CppCodeGenerator stageCode;
    CppCodeGenerator sprite0Code;
    CppCodeGenerator sprite1Code;
    const std::string stageFileName = stageCode.generatedFileName();
    const std::string sprite0FileName = sprite0Code.generatedFileName();
    const std::string sprite1FileName = sprite1Code.generatedFileName();

    CppCodeSaver::save(stageCode, &stageContext, destination.string());
    CppCodeSaver::save(sprite0Code, &sprite0Context, destination.string());
    CppCodeSaver::save(sprite1Code, &sprite1Context, destination.string());

    EXPECT_TRUE(std::filesystem::exists(destination / "src/stage" / (stageFileName + ".cpp")));
    EXPECT_TRUE(std::filesystem::exists(destination / "src/stage" / (stageFileName + ".h")));
    EXPECT_TRUE(std::filesystem::exists(destination / "src/sprites/sprite0" / (sprite0FileName + ".cpp")));
    EXPECT_TRUE(std::filesystem::exists(destination / "src/sprites/sprite0" / (sprite0FileName + ".h")));
    EXPECT_TRUE(std::filesystem::exists(destination / "src/sprites/sprite1" / (sprite1FileName + ".cpp")));
    EXPECT_TRUE(std::filesystem::exists(destination / "src/sprites/sprite1" / (sprite1FileName + ".h")));

    std::filesystem::remove_all(destination);
}

TEST(CppCodeGeneratorTest, RandomIntRuntimeOperandsIncludeCmath)
{
    CppCompilerContext context(nullptr, nullptr);
    auto builder = CodeBuilderFactory::instance()->create(&context, nullptr, Compiler::CodeType::Reporter);
    auto *from = builder->addFunctionCall("test_from", Compiler::StaticType::Number, {}, {});
    auto *to = builder->addFunctionCall("test_to", Compiler::StaticType::Number, {}, {});
    builder->createRandomInt(from, to);
    builder->build();

    const auto destination = std::filesystem::temp_directory_path() / "libscratchcpp-random-int-header-test";
    std::filesystem::remove_all(destination);
    builder->save(destination.string());
    std::string source;
    for (const auto &file : std::filesystem::directory_iterator(destination / "src/stage")) {
        if (file.path().extension() == ".cpp") {
            std::ifstream input(file.path());
            source.assign(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>());
        }
    }
    std::filesystem::remove_all(destination);
    EXPECT_NE(source.find("#include <cmath>"), std::string::npos) << source;
    EXPECT_NE(source.find("std::isnan(ret0)"), std::string::npos) << source;
    EXPECT_NE(source.find("value_randomInt(ctx,"), std::string::npos) << source;
}

TEST(CppExpressionTest, NestedCallsAndConditionalsPreserveGrouping)
{
    CppCodeStream stream;
    const auto sum = CppExpression::binary("a", "+", "b");
    const auto choice = CppExpression::conditional("condition", sum, "fallback");
    CppExpression::call("outer", { CppExpression::call("inner", { choice }), "last" }).emit(stream);
    EXPECT_EQ(stream.code(), "outer(inner((condition ? (a + b) : fallback)), last)");
}

TEST(CppExpressionTest, UnaryExpressionPreservesGrouping)
{
    CppCodeStream stream;
    const auto condition = CppExpression::binary("a", "||", "b");
    CppExpression::binary(CppExpression::unary("!", condition), "&&", "c").emit(stream);
    EXPECT_EQ(stream.code(), "((!((a || b))) && c)");
}

TEST(CppCodeGeneratorTest, BoxedConversionsOnlyEmitPossibleStaticTypes)
{
    const std::vector<Compiler::StaticType> sourceTypes = {
        Compiler::StaticType::Number,
        Compiler::StaticType::Bool,
        Compiler::StaticType::String,
        Compiler::StaticType::Number | Compiler::StaticType::Bool,
        Compiler::StaticType::Number | Compiler::StaticType::String,
        Compiler::StaticType::Bool | Compiler::StaticType::String,
        Compiler::StaticType::Unknown
    };
    for (const auto sourceType : sourceTypes) {
        for (const auto targetType : { Compiler::StaticType::Number, Compiler::StaticType::Bool, Compiler::StaticType::String }) {
            SCOPED_TRACE(static_cast<int>(sourceType));
            SCOPED_TRACE(static_cast<int>(targetType));
            CppCodeGenerator codeGen;
            CppValue value(sourceType);
            codeGen.createCall("test_boxed_value", CppIdentifier::Type::ValueData, &value, false, false, {});
            codeGen.castValue(&value, targetType);
            const auto source = codeGen.finalize();

            EXPECT_NE(source.find("switch ("), std::string::npos) << source;
            EXPECT_EQ(source.find("value_toBool("), std::string::npos) << source;
            EXPECT_EQ(source.find("case ValueType::Number:") != std::string::npos,
                (sourceType & Compiler::StaticType::Number) == Compiler::StaticType::Number) << source;
            EXPECT_EQ(source.find("case ValueType::Bool:") != std::string::npos,
                (sourceType & Compiler::StaticType::Bool) == Compiler::StaticType::Bool) << source;
            EXPECT_EQ(source.find("case ValueType::String:") != std::string::npos,
                (sourceType & Compiler::StaticType::String) == Compiler::StaticType::String) << source;
            if (targetType == Compiler::StaticType::Bool && (sourceType & Compiler::StaticType::Number) == Compiler::StaticType::Number)
                EXPECT_NE(source.find("std::isnan("), std::string::npos) << source;
        }
    }
}

TEST(CppExpressionTest, MemberAndSubscriptExpressionsPreserveAccess)
{
    CppNamedIdentifier string(CppIdentifier::Type::StringPtr, "text");
    CppNamedIdentifier value(CppIdentifier::Type::ValueData, "value");
    CppCodeStream pointerStream;
    CppExpression::subscript(CppExpression::member(&string, "data"), CppExpression::binary("i", "+", "1")).emit(pointerStream);
    EXPECT_EQ(pointerStream.code(), "(text->data)[(i + 1)]");

    CppCodeStream valueStream;
    CppExpression::member(&value, "numberValue").emit(valueStream);
    EXPECT_EQ(valueStream.code(), "value.numberValue");
}

TEST(CppCodeGeneratorTest, BoxedValueVisitorOnlyEmitsPossibleTypes)
{
    const auto number = Compiler::StaticType::Number;
    const auto boolean = Compiler::StaticType::Bool;
    const auto string = Compiler::StaticType::String;
    for (const auto type : { number, boolean, string, number | boolean, number | string, boolean | string, Compiler::StaticType::Unknown }) {
        SCOPED_TRACE(static_cast<int>(type));
        CppCodeGenerator codeGen;
        CppValue value(type);
        codeGen.createCall("test_boxed_value", CppIdentifier::Type::ValueData, &value, false, false, {});
        Compiler::StaticType visited = Compiler::StaticType::Void;
        codeGen.visitValue(&value, [&](Compiler::StaticType from, const CppExpression &expression) {
            visited |= from;
            CppCodeStream stream;
            expression.emit(stream);
            EXPECT_NE(stream.code().find("ret0."), std::string::npos);
        });
        EXPECT_EQ(visited, type);
        const auto source = codeGen.finalize();
        if (type == number || type == boolean || type == string)
            EXPECT_EQ(source.find("switch ("), std::string::npos) << source;
        else {
            EXPECT_EQ(source.find("case ValueType::Number:") != std::string::npos, (type & number) == number) << source;
            EXPECT_EQ(source.find("case ValueType::Bool:") != std::string::npos, (type & boolean) == boolean) << source;
            EXPECT_EQ(source.find("case ValueType::String:") != std::string::npos, (type & string) == string) << source;
        }
    }
}
