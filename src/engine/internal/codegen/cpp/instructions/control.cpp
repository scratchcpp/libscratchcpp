// SPDX-License-Identifier: Apache-2.0

#include "control.h"
#include "../cppinstruction.h"
#include "../cppcodegenerator.h"
#include "../../typeutils.h"

using namespace libscratchcpp;
using namespace libscratchcpp::cppins;

ProcessResult Control::process(CppInstruction *ins)
{
    ProcessResult ret(true, ins);

    switch (ins->type) {
        case CppInstruction::Type::Select:
            ret.next = buildSelect(ins);
            break;

        case CppInstruction::Type::Yield:
            ret.next = buildYield(ins);
            break;

        case CppInstruction::Type::BeginIf:
            ret.next = buildBeginIf(ins);
            break;

        case CppInstruction::Type::BeginElse:
            ret.next = buildBeginElse(ins);
            break;

        case CppInstruction::Type::EndIf:
            ret.next = buildEndIf(ins);
            break;

        case CppInstruction::Type::BeginRepeatLoop:
            ret.next = buildBeginRepeatLoop(ins);
            break;

        case CppInstruction::Type::LoopIndex:
            ret.next = buildLoopIndex(ins);
            break;

        case CppInstruction::Type::BeginWhileLoop:
            ret.next = buildBeginWhileLoop(ins);
            break;

        case CppInstruction::Type::BeginRepeatUntilLoop:
            ret.next = buildBeginRepeatUntilLoop(ins);
            break;

        case CppInstruction::Type::BeginLoopCondition:
            ret.next = buildBeginLoopCondition(ins);
            break;

        case CppInstruction::Type::EndLoop:
            ret.next = buildEndLoop(ins);
            break;

        case CppInstruction::Type::Stop:
            ret.next = buildStop(ins);
            break;

        case CppInstruction::Type::ThreadStop:
            ret.next = buildThreadStop(ins);
            break;

        case CppInstruction::Type::InvalidateTarget:
            ret.next = buildInvalidateTarget(ins);
            break;

        case CppInstruction::Type::Print:
            ret.next = buildPrint(ins);
            break;

        default:
            ret.match = false;
            break;
    }

    return ret;
}

CppInstruction *Control::buildSelect(CppInstruction *ins)
{
    assert(ins->args.size() == 3);
    const auto &args = ins->getArgs();
    const auto *condition = m_codeGen.castValue(args[0].second, Compiler::StaticType::Bool);
    const auto type = ins->getFunctionReturnReg()->type();
    const CppIdentifier *ifTrue;
    const CppIdentifier *ifFalse;
    if (type == Compiler::StaticType::String) {
        ifTrue = m_codeGen.castStringValue(args[1].second);
        ifFalse = m_codeGen.castStringValue(args[2].second);
    } else {
        ifTrue = m_codeGen.castValue(args[1].second, type);
        ifFalse = m_codeGen.castValue(args[2].second, type);
    }
    auto trueExpr = m_codeGen.expression(ifTrue);
    auto falseExpr = m_codeGen.expression(ifFalse);
    if (!TypeUtils::isSingleType(type)) {
        trueExpr = CppExpression::unary("*", trueExpr);
        falseExpr = CppExpression::unary("*", falseExpr);
    }
    const auto *result = m_codeGen.getNamedIdentifier(ins->getFunctionReturnReg(), m_codeGen.getType(type), "ret", true);
    m_codeGen.emitAssignment(result, CppExpression::conditional(m_codeGen.expression(condition), trueExpr, falseExpr));
    return ins->getNext();
}

CppInstruction *Control::buildYield(CppInstruction *ins)
{
    // TODO: Suspend execution when coroutine support is implemented.
    return ins->getNext();
}

CppInstruction *Control::buildBeginIf(CppInstruction *ins)
{
    assert(ins->args.size() == 1);
    const auto *condition = m_codeGen.castValue(ins->getArgs()[0].second, Compiler::StaticType::Bool);
    m_codeGen.beginIf(m_codeGen.expression(condition));
    m_ifStatements.push_back(false);
    return ins->getNext();
}

CppInstruction *Control::buildBeginElse(CppInstruction *ins)
{
    assert(!m_ifStatements.empty() && !m_ifStatements.back());
    m_ifStatements.back() = true;
    m_codeGen.beginElse();
    return ins->getNext();
}

CppInstruction *Control::buildEndIf(CppInstruction *ins)
{
    assert(!m_ifStatements.empty());
    m_ifStatements.pop_back();
    m_codeGen.endBlock();
    return ins->getNext();
}

CppInstruction *Control::buildBeginRepeatLoop(CppInstruction *ins)
{
    assert(ins->args.size() == 1);
    const auto *count = m_codeGen.castValue(ins->getArgs()[0].second, Compiler::StaticType::Number);
    m_codeGen.includeHeader(CppCodeGenerator::Header::Cmath);
    // Capture and round the count once. NaN and negative counts fail the loop test;
    // positive infinity keeps the loop running without a float-to-integer cast.
    const auto *rounded = m_codeGen.createTemporary(CppIdentifier::Type::Double, "count", CppExpression::call("std::round", { m_codeGen.expression(count) }));
    const auto *index = m_codeGen.createTemporary(CppIdentifier::Type::UInt64, "index", "0");
    m_loops.push_back({ index });
    m_codeGen.beginWhile(CppExpression::binary(CppExpression::call("static_cast<double>", { m_codeGen.expression(index) }), "<", m_codeGen.expression(rounded)));
    return ins->getNext();
}

CppInstruction *Control::buildLoopIndex(CppInstruction *ins)
{
    assert(!m_loops.empty() && m_loops.back().index);
    const auto *result = m_codeGen.getNamedIdentifier(ins->getFunctionReturnReg(), CppIdentifier::Type::Double, "ret", true);
    m_codeGen.emitAssignment(result, CppExpression::call("static_cast<double>", { m_codeGen.expression(m_loops.back().index) }));
    return ins->getNext();
}

CppInstruction *Control::buildBeginWhileLoop(CppInstruction *ins)
{
    assert(!m_loops.empty() && ins->args.size() == 1);
    const auto *condition = m_codeGen.castValue(ins->getArgs()[0].second, Compiler::StaticType::Bool);
    m_codeGen.beginIf(CppExpression::unary("!", m_codeGen.expression(condition)));
    m_codeGen.emitStatement("break");
    m_codeGen.endBlock();
    return ins->getNext();
}

CppInstruction *Control::buildBeginRepeatUntilLoop(CppInstruction *ins)
{
    assert(!m_loops.empty() && ins->args.size() == 1);
    const auto *condition = m_codeGen.castValue(ins->getArgs()[0].second, Compiler::StaticType::Bool);
    m_codeGen.beginIf(m_codeGen.expression(condition));
    m_codeGen.emitStatement("break");
    m_codeGen.endBlock();
    return ins->getNext();
}

CppInstruction *Control::buildBeginLoopCondition(CppInstruction *ins)
{
    m_loops.push_back({});
    m_codeGen.beginWhile("true");
    return ins->getNext();
}

CppInstruction *Control::buildEndLoop(CppInstruction *ins)
{
    assert(!m_loops.empty());
    const auto loop = m_loops.back();
    m_loops.pop_back();
    if (loop.index)
        m_codeGen.emitAssignment(loop.index, CppExpression::binary(m_codeGen.expression(loop.index), "+", "1"));
    m_codeGen.endBlock();
    return ins->getNext();
}

CppInstruction *Control::buildStop(CppInstruction *ins)
{
    m_codeGen.emitStop();
    return ins->getNext();
}

CppInstruction *Control::buildThreadStop(CppInstruction *ins)
{
    m_codeGen.emitStop(true);
    return ins->getNext();
}

CppInstruction *Control::buildInvalidateTarget(CppInstruction *ins)
{
    m_codeGen.emitInvalidateTarget();
    return ins->getNext();
}

CppInstruction *Control::buildPrint(CppInstruction *ins)
{
    assert(ins->args.size() == 1);
    const auto *string = m_codeGen.castStringValue(ins->getArgs()[0].second);
    m_codeGen.includeHeader(CppCodeGenerator::Header::Functions);
    m_codeGen.emitStatement(CppExpression::call("cpp_print", { m_codeGen.expression(string) }));
    return ins->getNext();
}
