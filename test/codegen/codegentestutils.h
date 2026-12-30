#pragma once

#include <scratchcpp/compiler.h>
#include <enginemock.h>
#include <targetmock.h>
#include <randomgeneratormock.h>

#include <engine/internal/codegen/icodebuilder.h>

// Each operator test records one reporter; execution assertions belong to the compiled pass.
#ifdef LIBSCRATCHCPP_CPP_TEST_GENERATOR
#define ASSERT_NUM_OP1(utils, type, rawArg, v) \
    do { \
        (void)(utils).getOpResult(type, rawArg, v); \
        return; \
    } while (false)

#define ASSERT_NUM_OP2(utils, type, rawArgs, v1, v2) \
    do { \
        (void)(utils).getOpResult(type, rawArgs, v1, v2); \
        return; \
    } while (false)

#define ASSERT_BOOL_OP1(utils, type, rawArg, v) \
    do { \
        (void)(utils).getOpResult(type, rawArg, v); \
        return; \
    } while (false)

#define ASSERT_BOOL_OP2(utils, type, rawArgs, v1, v2) \
    do { \
        (void)(utils).getOpResult(type, rawArgs, v1, v2); \
        return; \
    } while (false)

#define ASSERT_STRING_OP1(utils, type, rawArg, v) \
    do { \
        (void)(utils).getOpResult(type, rawArg, v); \
        return; \
    } while (false)

#define ASSERT_STRING_OP2(utils, type, rawArgs, v1, v2) \
    do { \
        (void)(utils).getOpResult(type, rawArgs, v1, v2); \
        return; \
    } while (false)

#else
#define ASSERT_NUM_OP1(utils, type, rawArg, v)                                                                                                                                                         \
    Value result = utils.getOpResult(type, rawArg, v);                                                                                                                                                 \
    Value expected = utils.getExpectedOpResult(type, v);                                                                                                                                               \
    ASSERT_EQ(result.isNaN(), expected.isNaN());                                                                                                                                                       \
    ASSERT_EQ(result.toDouble(), expected.toDouble());

#define ASSERT_NUM_OP2(utils, type, rawArgs, v1, v2)                                                                                                                                                   \
    Value result = utils.getOpResult(type, rawArgs, v1, v2);                                                                                                                                           \
    Value expected = utils.getExpectedOpResult(type, v1, v2);                                                                                                                                          \
    ASSERT_EQ(result.isNaN(), expected.isNaN());                                                                                                                                                       \
    ASSERT_EQ(result.toDouble(), expected.toDouble());

#define ASSERT_BOOL_OP1(utils, type, rawArg, v) ASSERT_EQ(utils.getOpResult(type, rawArg, v).toBool(), m_utils.getExpectedOpResult(type, v).toBool());
#define ASSERT_BOOL_OP2(utils, type, rawArgs, v1, v2) ASSERT_EQ(utils.getOpResult(type, rawArgs, v1, v2).toBool(), m_utils.getExpectedOpResult(type, v1, v2).toBool());

#define ASSERT_STRING_OP1(utils, type, rawArg, v) ASSERT_EQ(utils.getOpResult(type, rawArg, v).toString(), m_utils.getExpectedOpResult(type, v).toString());
#define ASSERT_STRING_OP2(utils, type, rawArgs, v1, v2) ASSERT_EQ(utils.getOpResult(type, rawArgs, v1, v2).toString(), m_utils.getExpectedOpResult(type, v1, v2).toString());
#endif

namespace libscratchcpp
{

class CompilerContext;

class CodeGenTestUtils
{
    public:
        enum class OpType
        {
            Add,
            Sub,
            Mul,
            Div,
            Random,
            RandomInt,
            CmpEQ,
            CmpGT,
            CmpLT,
            StrCmpEQCS,
            StrCmpEQCI,
            And,
            Or,
            Not,
            Mod,
            Round,
            Abs,
            Floor,
            Ceil,
            Sqrt,
            Sin,
            Cos,
            Tan,
            Asin,
            Acos,
            Atan,
            Ln,
            Log10,
            Exp,
            Exp10,
            StringConcat,
            StringChar,
            StringLength
        };

        CodeGenTestUtils();

        ICodeBuilder *createBuilder(Target *target, BlockPrototype *procedurePrototype, Compiler::CodeType codeType = Compiler::CodeType::Script);
        ICodeBuilder *createBuilder(Target *target, bool warp);
        ICodeBuilder *createBuilder(bool warp);

        ICodeBuilder *createReporterBuilder(Target *target);
        ICodeBuilder *createPredicateBuilder(Target *target);

        CompilerValue *callConstFuncForType(ValueType type, CompilerValue *arg);
        CompilerValue *callConstFuncForType(ValueType type, CompilerValue *arg, Compiler::StaticType returnType);

        Value getOpResult(OpType type, bool rawArg, const Value &v);
        Value getOpResult(OpType type, bool rawArgs, const Value &v1, const Value &v2);

        Value getExpectedOpResult(OpType type, const Value &v);
        Value getExpectedOpResult(OpType type, const Value &v1, const Value &v2);

        EngineMock &engine();
        TargetMock &target();
        const RandomGeneratorMock &rng() const;

    private:
        CompilerValue *addOp(OpType type, CompilerValue *arg);
        CompilerValue *addOp(OpType type, CompilerValue *arg1, CompilerValue *arg2);

        std::unordered_map<Target *, std::shared_ptr<CompilerContext>> m_contexts;
        std::vector<std::shared_ptr<CompilerContext>> m_contextList;
        std::shared_ptr<ICodeBuilder> m_builder;
        std::shared_ptr<BlockPrototype> m_procedurePrototype;
        EngineMock m_engine;
        TargetMock m_target; // NOTE: isStage() is used for call expectations
        RandomGeneratorMock m_rng;
        const std::vector<std::shared_ptr<Target>> m_emptyTargets;
};

} // namespace libscratchcpp
