// SPDX-License-Identifier: Apache-2.0

#include <scratchcpp/compilerlocalvariable.h>
#include <scratchcpp/variable.h>
#include <scratchcpp/list.h>
#include <iostream>
#include <fstream>
#include <cctype>
#include <filesystem>
#include <functional>

#include "cppcodebuilder.h"
#include "cppcodesaver.h"
#include "cppcompilercontext.h"
#include "cppexecutablecode.h"
#include "cppinstruction.h"
#include "cppconstant.h"
#include "../typeutils.h"
#include "../optimizationutils.h"

using namespace libscratchcpp;

CppCodeBuilder::CppCodeBuilder(CppCompilerContext *ctx, BlockPrototype *procedurePrototype, Compiler::CodeType codeType) :
    m_ctx(ctx),
    m_testCodeId(ctx->testCodeId().empty() ? CppCompilerContext::nextTestCodeId() : ctx->testCodeId()),
    m_procedurePrototype(procedurePrototype),
    m_codeType(codeType),
    m_codeGen(ctx->target()),
    m_instructionBuilder(m_codeGen),
    m_codeAnalyzer(ctx),
    m_warp(procedurePrototype ? procedurePrototype->warp() : false)
{
}

std::shared_ptr<ExecutableCode> CppCodeBuilder::build()
{
    if (m_ctx->generatedCodeFactory()) {
        if (auto generatedCode = m_ctx->generatedCodeFactory()(m_testCodeId, m_ctx))
            return generatedCode;

        throw std::runtime_error("No generated C++ test script for '" + m_testCodeId + "'");
    }

    if (!m_warp) {
        // Do not create coroutine if there are no yield instructions nor non-warp procedure calls
        if (!m_instructions.containsInstruction([](const CppInstruction *ins) {
                return ins->type == CppInstruction::Type::Yield || (ins->type == CppInstruction::Type::CallProcedure && ins->procedurePrototype && !ins->procedurePrototype->warp());
            })) {
            m_warp = true;
        }

        // Only create coroutines in scripts
        if (m_codeType != Compiler::CodeType::Script)
            m_warp = true;
    }

    if (m_warp) {
#ifdef ENABLE_CODE_ANALYZER
        // Analyze the script (type analysis, optimizations, etc.)
        // NOTE: Do this only for warp scripts
        m_codeAnalyzer.analyzeScript(m_instructions);
#endif
    }

    m_codeGen.setCodeType(m_codeType);

    // Build recorded instructions
    CppInstruction *ins = m_instructions.first();

    try {
        m_codeGen.prepareVariables(ins, m_warp);

        while (ins)
            ins = m_instructionBuilder.process(ins);

        m_codeGen.syncVariables();
    } catch (std::exception &e) {
        std::cerr << e.what() << std::endl;
    }

    CppInstruction *lastInstruction = m_instructions.last();
    CppValue *returnValue = lastInstruction ? lastInstruction->getFunctionReturnReg() : m_lastConstValue;

    if (returnValue && !returnValue->isConst() && !m_codeGen.hasIdentifier(returnValue))
        returnValue = nullptr;

    m_codeGen.setCodeType(m_codeType, returnValue);

    if (!m_testCodeId.empty() && !CppCompilerContext::testGenerationDirectory().empty()) {
        std::string suffix;

        for (unsigned char character : m_testCodeId)
            suffix += std::isalnum(character) ? static_cast<char>(character) : '_';

        const std::string uniqueSuffix = suffix + "_" + std::to_string(std::hash<std::string>{}(m_testCodeId));
        const std::string className = "Script_" + uniqueSuffix;
        const std::string fileName = "script_" + uniqueSuffix;
        m_codeGen.setGeneratedName(className, fileName);

        try {
            const std::filesystem::path destination = CppCompilerContext::testGenerationDirectory();
            CppCodeSaver::save(m_codeGen, m_ctx, destination.string());

            const std::string sourceFileName = fileName + ".cpp";
            std::filesystem::path generatedSource;

            for (const auto &file : std::filesystem::recursive_directory_iterator(destination)) {
                if (file.path().filename() == sourceFileName) {
                    generatedSource = file.path();
                    break;
                }
            }

            if (generatedSource.empty())
                throw std::runtime_error("generated test source file was not written");

            std::ofstream manifest(destination / "test_scripts.txt", std::ios::app);
            manifest.exceptions(std::ios::failbit | std::ios::badbit);
            manifest << m_testCodeId << '\t' << className << '\t'
                     << std::filesystem::relative(generatedSource, destination).generic_string() << '\n';
            manifest.close();
        } catch (const std::exception &e) {
            throw std::runtime_error("Could not generate C++ test script '" + m_testCodeId + "': " + e.what());
        }
    }

    auto source = std::make_shared<CppCodeSource>(CppCodeSaver::generate(m_codeGen));
    return std::make_shared<CppExecutableCode>(m_ctx, std::vector<CppObjectPointerDescriptor>{}, std::move(source));
}

void CppCodeBuilder::save(const std::string &destination)
{
    CppInstruction *lastInstruction = m_instructions.last();
    CppValue *returnValue = lastInstruction ? lastInstruction->getFunctionReturnReg() : m_lastConstValue;

    if (returnValue && !returnValue->isConst() && !m_codeGen.hasIdentifier(returnValue))
        returnValue = nullptr;

    m_codeGen.setCodeType(m_codeType, returnValue);
    CppCodeSaver::save(m_codeGen, m_ctx, destination);
}

CompilerValue *CppCodeBuilder::addFunctionCall(const std::string &functionName, Compiler::StaticType returnType, const Compiler::ArgTypes &argTypes, const Compiler::Args &args)
{
    assert(argTypes.size() == args.size());

    auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::FunctionCall, m_loopCondition);
    ins->functionName = functionName;

    for (size_t i = 0; i < args.size(); i++)
        ins->args.push_back({ argTypes[i], dynamic_cast<CppValue *>(args[i]) });

    m_instructions.addInstruction(ins);

    if (returnType != Compiler::StaticType::Void) {
        auto reg = std::make_shared<CppValue>(returnType);

        if (TypeUtils::isSingleType(returnType))
            reg->isRawValue = true;

        ins->setFunctionReturnReg(reg.get());
        return addValue(reg, ins);
    }

    return nullptr;
}

CompilerValue *CppCodeBuilder::addTargetFunctionCall(const std::string &functionName, Compiler::StaticType returnType, const Compiler::ArgTypes &argTypes, const Compiler::Args &args)
{
    CompilerValue *ret = addFunctionCall(functionName, returnType, argTypes, args);
    m_instructions.last()->functionTargetArg = true;
    return ret;
}

CompilerValue *CppCodeBuilder::addFunctionCallWithCtx(const std::string &functionName, Compiler::StaticType returnType, const Compiler::ArgTypes &argTypes, const Compiler::Args &args)
{
    CompilerValue *ret = addFunctionCall(functionName, returnType, argTypes, args);
    m_instructions.last()->functionCtxArg = true;
    return ret;
}

CompilerConstant *CppCodeBuilder::addConstValue(const Value &value)
{
    auto constValue = std::make_shared<CppConstant>(TypeUtils::mapType(value.type()), value);
    auto genericValue = std::static_pointer_cast<CppValue>(constValue);
    m_lastConstValue = genericValue.get();
    return static_cast<CompilerConstant *>(static_cast<CppConstant *>(addValue(genericValue, nullptr)));
}

CompilerValue *CppCodeBuilder::addTargetPointer(const std::string &name)
{
    return addValue(std::make_shared<CppPointerValue>(CppObjectPointerDescriptor(CppObjectPointerDescriptor::Kind::Target, name)), nullptr);
}

CompilerValue *CppCodeBuilder::addVariablePointer(Variable *variable)
{
    assert(variable);
    return addValue(std::make_shared<CppPointerValue>(CppObjectPointerDescriptor(CppObjectPointerDescriptor::Kind::Variable, variable->id())), nullptr);
}

CompilerValue *CppCodeBuilder::addListPointer(List *list)
{
    assert(list);
    return addValue(std::make_shared<CppPointerValue>(CppObjectPointerDescriptor(CppObjectPointerDescriptor::Kind::List, list->id())), nullptr);
}

CompilerValue *CppCodeBuilder::addTimerPointer()
{
    return addValue(std::make_shared<CppPointerValue>(CppObjectPointerDescriptor(CppObjectPointerDescriptor::Kind::Timer)), nullptr);
}

CompilerValue *CppCodeBuilder::addEffectPointer(const std::string &name)
{
    return addValue(std::make_shared<CppPointerValue>(CppObjectPointerDescriptor(CppObjectPointerDescriptor::Kind::Effect, name)), nullptr);
}

CompilerValue *CppCodeBuilder::addStringChar(CompilerValue *string, CompilerValue *index)
{
    return createOp(CppInstruction::Type::StringChar, Compiler::StaticType::String, { Compiler::StaticType::String, Compiler::StaticType::Number }, { string, index });
}

CompilerValue *CppCodeBuilder::addStringLength(CompilerValue *string)
{
    return createOp(CppInstruction::Type::StringLength, Compiler::StaticType::Number, Compiler::StaticType::String, { string });
}

CompilerValue *CppCodeBuilder::addLoopIndex()
{
    return createOp(CppInstruction::Type::LoopIndex, Compiler::StaticType::Number, {}, {});
}

CompilerValue *CppCodeBuilder::addLocalVariableValue(CompilerLocalVariable *variable)
{
    auto ret = createOp(CppInstruction::Type::ReadLocalVariable, variable->type(), variable->type(), { variable->ptr() });
    ret->isRawValue = TypeUtils::isSingleType(variable->type());
    return ret;
}

CompilerValue *CppCodeBuilder::addVariableValue(Variable *variable)
{
    CppInstruction ins(CppInstruction::Type::ReadVariable, m_loopCondition);
    ins.targetVariable = variable;
    auto ret = createOp(ins, Compiler::StaticType::Unknown);
    ret->isRawValue = false;
    return ret;
}

CompilerValue *CppCodeBuilder::addListContents(List *list)
{
    CppInstruction ins(CppInstruction::Type::GetListContents, m_loopCondition);
    ins.targetList = list;
    return createOp(ins, Compiler::StaticType::String);
}

CompilerValue *CppCodeBuilder::addListItem(List *list, CompilerValue *index)
{
    CppInstruction ins(CppInstruction::Type::GetListItem, m_loopCondition);
    ins.targetList = list;
    auto *result = createOp(ins, Compiler::StaticType::Unknown, Compiler::StaticType::Number, { index });
    result->isRawValue = false;
    return result;
}

CompilerValue *CppCodeBuilder::addListItemIndex(List *list, CompilerValue *item)
{
    CppInstruction ins(CppInstruction::Type::GetListItemIndex, m_loopCondition);
    ins.targetList = list;
    return createOp(ins, Compiler::StaticType::Number, Compiler::StaticType::Unknown, { item });
}

CompilerValue *CppCodeBuilder::addListContains(List *list, CompilerValue *item)
{
    CppInstruction ins(CppInstruction::Type::ListContainsItem, m_loopCondition);
    ins.targetList = list;
    return createOp(ins, Compiler::StaticType::Bool, Compiler::StaticType::Unknown, { item });
}

CompilerValue *CppCodeBuilder::addListSize(List *list)
{
    CppInstruction ins(CppInstruction::Type::GetListSize, m_loopCondition);
    ins.targetList = list;
    return createOp(ins, Compiler::StaticType::Number);
}

CompilerValue *CppCodeBuilder::addProcedureArgument(const std::string &name)
{
    if (!m_procedurePrototype)
        return addConstValue(Value());

    const auto &argNames = m_procedurePrototype->argumentNames();
    auto it = std::find(argNames.begin(), argNames.end(), name);

    if (it == argNames.end()) {
        std::cout << "warning: could not find argument '" << name << "' in custom block '" << m_procedurePrototype->procCode() << "'" << std::endl;
        return addConstValue(Value());
    }

    const auto index = it - argNames.begin();
    const Compiler::StaticType type = getProcedureArgType(m_procedurePrototype->argumentTypes()[index]);
    auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::ProcedureArg, m_loopCondition);
    auto ret = std::make_shared<CppValue>(type);
    ret->isRawValue = (type != Compiler::StaticType::Unknown);
    ins->setFunctionReturnReg(ret.get());
    ins->procedureArgIndex = index;

    m_instructions.addInstruction(ins);
    return addValue(ret, ins);
}

CompilerValue *CppCodeBuilder::createAdd(CompilerValue *operand1, CompilerValue *operand2)
{
    return createOp(CppInstruction::Type::Add, Compiler::StaticType::Number, Compiler::StaticType::Number, { operand1, operand2 });
}

CompilerValue *CppCodeBuilder::createSub(CompilerValue *operand1, CompilerValue *operand2)
{
    return createOp(CppInstruction::Type::Sub, Compiler::StaticType::Number, Compiler::StaticType::Number, { operand1, operand2 });
}

CompilerValue *CppCodeBuilder::createMul(CompilerValue *operand1, CompilerValue *operand2)
{
    return createOp(CppInstruction::Type::Mul, Compiler::StaticType::Number, Compiler::StaticType::Number, { operand1, operand2 });
}

CompilerValue *CppCodeBuilder::createDiv(CompilerValue *operand1, CompilerValue *operand2)
{
    return createOp(CppInstruction::Type::Div, Compiler::StaticType::Number, Compiler::StaticType::Number, { operand1, operand2 });
}

CompilerValue *CppCodeBuilder::createRandom(CompilerValue *from, CompilerValue *to)
{
    return createOp(CppInstruction::Type::Random, Compiler::StaticType::Number, Compiler::StaticType::Unknown, { from, to });
}

CompilerValue *CppCodeBuilder::createRandomInt(CompilerValue *from, CompilerValue *to)
{
    return createOp(CppInstruction::Type::RandomInt, Compiler::StaticType::Number, Compiler::StaticType::Number, { from, to });
}

CompilerValue *CppCodeBuilder::createCmpEQ(CompilerValue *operand1, CompilerValue *operand2)
{
    return createOp(CppInstruction::Type::CmpEQ, Compiler::StaticType::Bool, Compiler::StaticType::Number, { operand1, operand2 });
}

CompilerValue *CppCodeBuilder::createCmpGT(CompilerValue *operand1, CompilerValue *operand2)
{
    return createOp(CppInstruction::Type::CmpGT, Compiler::StaticType::Bool, Compiler::StaticType::Number, { operand1, operand2 });
}

CompilerValue *CppCodeBuilder::createCmpLT(CompilerValue *operand1, CompilerValue *operand2)
{
    return createOp(CppInstruction::Type::CmpLT, Compiler::StaticType::Bool, Compiler::StaticType::Number, { operand1, operand2 });
}

CompilerValue *CppCodeBuilder::createStrCmpEQ(CompilerValue *string1, CompilerValue *string2, bool caseSensitive)
{
    return createOp(caseSensitive ? CppInstruction::Type::StrCmpEQCS : CppInstruction::Type::StrCmpEQCI, Compiler::StaticType::Bool, Compiler::StaticType::String, { string1, string2 });
}

CompilerValue *CppCodeBuilder::createAnd(CompilerValue *operand1, CompilerValue *operand2)
{
    return createOp(CppInstruction::Type::And, Compiler::StaticType::Bool, Compiler::StaticType::Bool, { operand1, operand2 });
}

CompilerValue *CppCodeBuilder::createOr(CompilerValue *operand1, CompilerValue *operand2)
{
    return createOp(CppInstruction::Type::Or, Compiler::StaticType::Bool, Compiler::StaticType::Bool, { operand1, operand2 });
}

CompilerValue *CppCodeBuilder::createNot(CompilerValue *operand)
{
    return createOp(CppInstruction::Type::Not, Compiler::StaticType::Bool, Compiler::StaticType::Bool, { operand });
}

CompilerValue *CppCodeBuilder::createMod(CompilerValue *num1, CompilerValue *num2)
{
    return createOp(CppInstruction::Type::Mod, Compiler::StaticType::Number, Compiler::StaticType::Number, { num1, num2 });
}

CompilerValue *CppCodeBuilder::createRound(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Round, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createAbs(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Abs, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createFloor(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Floor, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createCeil(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Ceil, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createSqrt(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Sqrt, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createSin(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Sin, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createCos(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Cos, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createTan(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Tan, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createAsin(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Asin, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createAcos(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Acos, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createAtan(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Atan, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createLn(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Ln, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createLog10(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Log10, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createExp(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Exp, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createExp10(CompilerValue *num)
{
    return createOp(CppInstruction::Type::Exp10, Compiler::StaticType::Number, Compiler::StaticType::Number, { num });
}

CompilerValue *CppCodeBuilder::createStringConcat(CompilerValue *string1, CompilerValue *string2)
{
    return createOp(CppInstruction::Type::StringConcat, Compiler::StaticType::String, Compiler::StaticType::String, { string1, string2 });
}

CompilerValue *CppCodeBuilder::createSelect(CompilerValue *cond, CompilerValue *trueValue, CompilerValue *falseValue, Compiler::StaticType valueType)
{
    CppValue *ret = createOp(CppInstruction::Type::Select, valueType, { Compiler::StaticType::Bool, valueType, valueType }, { cond, trueValue, falseValue });
    ret->isRawValue = TypeUtils::isSingleType(valueType);
    return ret;
}

CompilerLocalVariable *CppCodeBuilder::createLocalVariable(Compiler::StaticType type)
{
    auto ptr = createOp(CppInstruction::Type::CreateLocalVariable, type);
    ptr->isRawValue = TypeUtils::isSingleType(type);
    auto var = std::make_shared<CompilerLocalVariable>(ptr);
    m_localVars.push_back(var);
    return var.get();
}

void CppCodeBuilder::createLocalVariableWrite(CompilerLocalVariable *variable, CompilerValue *value)
{
    createOp(CppInstruction::Type::WriteLocalVariable, Compiler::StaticType::Void, variable->type(), { variable->ptr(), value });
}

void CppCodeBuilder::createVariableWrite(Variable *variable, CompilerValue *value)
{
    CppInstruction ins(CppInstruction::Type::WriteVariable, m_loopCondition);
    ins.targetVariable = variable;
    createOp(ins, Compiler::StaticType::Void, Compiler::StaticType::Unknown, { value });
}

void CppCodeBuilder::createListClear(List *list)
{
    CppInstruction ins(CppInstruction::Type::ClearList, m_loopCondition);
    ins.targetList = list;
    createOp(ins, Compiler::StaticType::Void);
}

void CppCodeBuilder::createListRemove(List *list, CompilerValue *index)
{
    CppInstruction ins(CppInstruction::Type::RemoveListItem, m_loopCondition);
    ins.targetList = list;
    createOp(ins, Compiler::StaticType::Void, Compiler::StaticType::Number, { index });
}

void CppCodeBuilder::createListAppend(List *list, CompilerValue *item)
{
    CppInstruction ins(CppInstruction::Type::AppendToList, m_loopCondition);
    ins.targetList = list;
    createOp(ins, Compiler::StaticType::Void, OptimizationUtils::optimizeValueType(m_ctx, item), { item });
}

void CppCodeBuilder::createListInsert(List *list, CompilerValue *index, CompilerValue *item)
{
    CppInstruction ins(CppInstruction::Type::InsertToList, m_loopCondition);
    ins.targetList = list;
    createOp(ins, Compiler::StaticType::Void, { Compiler::StaticType::Number, OptimizationUtils::optimizeValueType(m_ctx, item) }, { index, item });
}

void CppCodeBuilder::createListReplace(List *list, CompilerValue *index, CompilerValue *item)
{
    CppInstruction ins(CppInstruction::Type::ListReplace, m_loopCondition);
    ins.targetList = list;
    createOp(ins, Compiler::StaticType::Void, { Compiler::StaticType::Number, OptimizationUtils::optimizeValueType(m_ctx, item) }, { index, item });
}

void CppCodeBuilder::beginIfStatement(CompilerValue *cond)
{
    auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::BeginIf, m_loopCondition);
    ins->args.push_back({ Compiler::StaticType::Bool, dynamic_cast<CppValue *>(cond) });
    m_instructions.addInstruction(ins);
}

void CppCodeBuilder::beginElseBranch()
{
    auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::BeginElse, m_loopCondition);
    m_instructions.addInstruction(ins);
}

void CppCodeBuilder::endIf()
{
    auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::EndIf, m_loopCondition);
    m_instructions.addInstruction(ins);
}

void CppCodeBuilder::beginRepeatLoop(CompilerValue *count)
{
    assert(!m_loopCondition);

    auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::BeginRepeatLoop, m_loopCondition);
    ins->args.push_back({ Compiler::StaticType::Number, dynamic_cast<CppValue *>(count) });
    m_instructions.addInstruction(ins);
}

void CppCodeBuilder::beginWhileLoop(CompilerValue *cond)
{
    assert(m_loopCondition);
    m_loopCondition = false;

    auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::BeginWhileLoop, m_loopCondition);
    ins->args.push_back({ Compiler::StaticType::Bool, dynamic_cast<CppValue *>(cond) });
    m_instructions.addInstruction(ins);
}

void CppCodeBuilder::beginRepeatUntilLoop(CompilerValue *cond)
{
    assert(m_loopCondition);
    m_loopCondition = false;

    auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::BeginRepeatUntilLoop, m_loopCondition);
    ins->args.push_back({ Compiler::StaticType::Bool, dynamic_cast<CppValue *>(cond) });
    m_instructions.addInstruction(ins);
}

void CppCodeBuilder::beginLoopCondition()
{
    assert(!m_loopCondition);

    auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::BeginLoopCondition, m_loopCondition);
    m_instructions.addInstruction(ins);
    m_loopCondition = true;
}

void CppCodeBuilder::endLoop()
{
    if (!m_warp) {
        auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::Yield, m_loopCondition);
        m_instructions.addInstruction(ins);
    }

    auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::EndLoop, m_loopCondition);
    m_instructions.addInstruction(ins);
}

void CppCodeBuilder::yield()
{
    auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::Yield, m_loopCondition);
    m_instructions.addInstruction(ins);
}

void CppCodeBuilder::createStop()
{
    auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::Stop, m_loopCondition);
    m_instructions.addInstruction(ins);
}

void CppCodeBuilder::createThreadStop()
{
    auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::ThreadStop, m_loopCondition);
    m_instructions.addInstruction(ins);
}

void CppCodeBuilder::invalidateTarget()
{
    auto ins = std::make_shared<CppInstruction>(CppInstruction::Type::InvalidateTarget, m_loopCondition);
    m_instructions.addInstruction(ins);
}

void CppCodeBuilder::createProcedureCall(BlockPrototype *prototype, const Compiler::Args &args)
{
    assert(prototype);
    assert(prototype->argumentTypes().size() == args.size());
    const auto &procedureArgs = prototype->argumentTypes();
    Compiler::ArgTypes types;

    for (BlockPrototype::ArgType type : procedureArgs)
        types.push_back(getProcedureArgType(type));

    CppInstruction ins(CppInstruction::Type::CallProcedure, m_loopCondition);
    ins.procedurePrototype = prototype;
    createOp(ins, Compiler::StaticType::Void, types, args);
}

void CppCodeBuilder::createPrint(CompilerValue *string)
{
    createOp(CppInstruction::Type::Print, Compiler::StaticType::Void, Compiler::StaticType::String, { string });
}

CppValue *CppCodeBuilder::addValue(std::shared_ptr<CppValue> value, std::shared_ptr<CppInstruction> ins)
{
    value->instruction = ins;
    m_values.push_back(value);
    return value.get();
}

Compiler::StaticType CppCodeBuilder::getProcedureArgType(BlockPrototype::ArgType type)
{
    return type == BlockPrototype::ArgType::Bool ? Compiler::StaticType::Bool : Compiler::StaticType::Unknown;
}

CppValue *CppCodeBuilder::createOp(CppInstruction::Type type, Compiler::StaticType retType, Compiler::StaticType argType, const Compiler::Args &args)
{
    return createOp({ type, m_loopCondition }, retType, argType, args);
}

CppValue *CppCodeBuilder::createOp(CppInstruction::Type type, Compiler::StaticType retType, const Compiler::ArgTypes &argTypes, const Compiler::Args &args)
{
    return createOp({ type, m_loopCondition }, retType, argTypes, args);
}

CppValue *CppCodeBuilder::createOp(const CppInstruction &ins, Compiler::StaticType retType, Compiler::StaticType argType, const Compiler::Args &args)
{
    std::vector<Compiler::StaticType> types;
    types.reserve(args.size());

    for (size_t i = 0; i < args.size(); i++)
        types.push_back(argType);

    return createOp(ins, retType, types, args);
}

CppValue *CppCodeBuilder::createOp(const CppInstruction &ins, Compiler::StaticType retType, const Compiler::ArgTypes &argTypes, const Compiler::Args &args)
{
    auto createdIns = std::make_shared<CppInstruction>(ins);
    m_instructions.addInstruction(createdIns);

    for (size_t i = 0; i < args.size(); i++)
        createdIns->args.push_back({ argTypes[i], dynamic_cast<CppValue *>(args[i]) });

    if (retType != Compiler::StaticType::Void) {
        auto ret = std::make_shared<CppValue>(retType);
        ret->isRawValue = true;
        createdIns->functionReturnReg = ret.get();
        return addValue(ret, createdIns);
    }

    return nullptr;
}
