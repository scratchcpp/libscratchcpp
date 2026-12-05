// SPDX-License-Identifier: Apache-2.0

#include "comparison.h"
#include "../cppinstruction.h"
#include "../cppcodegenerator.h"

using namespace libscratchcpp;
using namespace libscratchcpp::cppins;

ProcessResult Comparison::process(CppInstruction *ins)
{
    ProcessResult ret(true, ins);

    switch (ins->type) {
        case CppInstruction::Type::CmpEQ:
            ret.next = buildCmpEQ(ins);
            break;

        case CppInstruction::Type::CmpGT:
            ret.next = buildCmpGT(ins);
            break;

        case CppInstruction::Type::CmpLT:
            ret.next = buildCmpLT(ins);
            break;

        case CppInstruction::Type::StrCmpEQCS:
            ret.next = buildStrCmpEQCS(ins);
            break;

        case CppInstruction::Type::StrCmpEQCI:
            ret.next = buildStrCmpEQCI(ins);
            break;

        default:
            ret.match = false;
            break;
    }

    return ret;
}

CppInstruction *Comparison::buildCmpEQ(CppInstruction *ins)
{
    return ins->getNext();
}

CppInstruction *Comparison::buildCmpGT(CppInstruction *ins)
{
    return ins->getNext();
}

CppInstruction *Comparison::buildCmpLT(CppInstruction *ins)
{
    return ins->getNext();
}

CppInstruction *Comparison::buildStrCmpEQCS(CppInstruction *ins)
{
    return buildStringComparison(ins, "strings_equal_case_sensitive");
}

CppInstruction *Comparison::buildStrCmpEQCI(CppInstruction *ins)
{
    return buildStringComparison(ins, "strings_equal_case_insensitive");
}

CppInstruction *Comparison::buildStringComparison(CppInstruction *ins, const std::string &function)
{
    assert(ins->args.size() == 2);
    const auto &args = ins->getArgs();
    const auto *lhs = m_codeGen.castStringValue(args[0].second);
    const auto *rhs = m_codeGen.castStringValue(args[1].second);
    const auto *result = m_codeGen.getNamedIdentifier(ins->getFunctionReturnReg(), CppIdentifier::Type::Bool, "ret", true);
    m_codeGen.includeHeader(CppCodeGenerator::Header::StringFunctions);
    m_codeGen.emitAssignment(result, CppExpression::call(function, { m_codeGen.expression(lhs), m_codeGen.expression(rhs) }));
    return ins->getNext();
}
