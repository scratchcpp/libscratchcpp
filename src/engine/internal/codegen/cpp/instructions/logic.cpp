// SPDX-License-Identifier: Apache-2.0

#include "logic.h"
#include "../cppinstruction.h"
#include "../cppcodegenerator.h"

using namespace libscratchcpp;
using namespace libscratchcpp::cppins;

ProcessResult Logic::process(CppInstruction *ins)
{
    ProcessResult ret(true, ins);

    switch (ins->type) {
        case CppInstruction::Type::And:
            ret.next = buildAnd(ins);
            break;

        case CppInstruction::Type::Or:
            ret.next = buildOr(ins);
            break;

        case CppInstruction::Type::Not:
            ret.next = buildNot(ins);
            break;

        default:
            ret.match = false;
            ret.next = (ins);
            break;
    }

    return ret;
}

CppInstruction *Logic::buildAnd(CppInstruction *ins)
{
    return buildBinaryOp(ins, "&&");
}

CppInstruction *Logic::buildOr(CppInstruction *ins)
{
    return buildBinaryOp(ins, "||");
}

CppInstruction *Logic::buildNot(CppInstruction *ins)
{
    assert(ins->args.size() == 1);
    const auto *operand = m_codeGen.castValue(ins->getArgs()[0].second, Compiler::StaticType::Bool);
    assignResult(ins, CppExpression::unary("!", m_codeGen.expression(operand)));
    return ins->getNext();
}

CppInstruction *Logic::buildBinaryOp(CppInstruction *ins, const std::string &op)
{
    assert(ins->args.size() == 2);
    const auto &args = ins->getArgs();

    // Both operands have already been evaluated by their producing instructions.
    const auto *lhs = m_codeGen.castValue(args[0].second, Compiler::StaticType::Bool);
    const auto *rhs = m_codeGen.castValue(args[1].second, Compiler::StaticType::Bool);
    assignResult(ins, CppExpression::binary(m_codeGen.expression(lhs), op, m_codeGen.expression(rhs)));
    return ins->getNext();
}

void Logic::assignResult(CppInstruction *ins, const CppExpression &expression)
{
    const auto *result = m_codeGen.getNamedIdentifier(ins->getFunctionReturnReg(), CppIdentifier::Type::Bool, "ret", true);
    m_codeGen.emitAssignment(result, expression);
}
