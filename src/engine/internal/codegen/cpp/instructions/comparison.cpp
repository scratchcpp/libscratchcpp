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
    return buildComparison(ins, "==");
}

CppInstruction *Comparison::buildCmpGT(CppInstruction *ins)
{
    return buildComparison(ins, ">");
}

CppInstruction *Comparison::buildCmpLT(CppInstruction *ins)
{
    return buildComparison(ins, "<");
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

CppInstruction *Comparison::buildComparison(CppInstruction *ins, const std::string &op)
{
    assert(ins->args.size() == 2);
    const auto &args = ins->getArgs();
    auto *lhs = args[0].second;
    auto *rhs = args[1].second;

    if (lhs->isConst() && rhs->isConst()) {
        const auto &a = lhs->constValue();
        const auto &b = rhs->constValue();
        const bool result = op == "==" ? a == b : op == ">" ? a > b : a < b;
        assignResult(ins, result ? "true" : "false");
        return ins->getNext();
    }

    using Expr = CppExpression;
    if (lhs->type() == Compiler::StaticType::Bool && rhs->type() == Compiler::StaticType::Bool) {
        const auto *a = m_codeGen.castValue(lhs, Compiler::StaticType::Bool);
        const auto *b = m_codeGen.castValue(rhs, Compiler::StaticType::Bool);
        assignResult(ins, Expr::binary(m_codeGen.expression(a), op, m_codeGen.expression(b)));
        return ins->getNext();
    }

    const auto a = getNumericOperand(lhs);
    const auto b = getNumericOperand(rhs);
    const auto numericComparison = Expr::binary(a.number, op, b.number);
    const auto bothValid = Expr::binary(a.valid, "&&", b.valid);

    if (lhs->type() == Compiler::StaticType::Number && rhs->type() == Compiler::StaticType::Number) {
        // NaN compares as the string "NaN": equal to itself and above every other number.
        const auto neitherValid = Expr::binary(Expr::unary("!", a.valid), "&&", Expr::unary("!", b.valid));
        const auto nanComparison = op == "==" ? neitherValid : op == ">" ? Expr::binary(Expr::unary("!", a.valid), "&&", b.valid) : Expr::binary(a.valid, "&&", Expr::unary("!", b.valid));
        assignResult(ins, Expr::conditional(bothValid, numericComparison, nanComparison));
        return ins->getNext();
    }

    m_codeGen.emitIfElse(
        bothValid,
        [&]() { assignResult(ins, numericComparison); },
        [&]() {
            // Convert only in the fallback branch, preserving the original values and string formatting.
            const auto *string1 = m_codeGen.castStringValue(lhs);
            const auto *string2 = m_codeGen.castStringValue(rhs);
            m_codeGen.includeHeader(CppCodeGenerator::Header::StringFunctions);
            const auto comparison = Expr::call("string_compare_case_insensitive", { m_codeGen.expression(string1), m_codeGen.expression(string2) });
            assignResult(ins, Expr::binary(comparison, op, "0"));
        });
    return ins->getNext();
}

Comparison::NumericOperand Comparison::getNumericOperand(CppValue *value)
{
    using Expr = CppExpression;
    const auto *number = m_codeGen.createTemporary(CppIdentifier::Type::Double, "number", "0.0");
    const auto *valid = m_codeGen.createTemporary(CppIdentifier::Type::Bool, "validNumber", "false");
    m_codeGen.visitValue(value, [&](Compiler::StaticType type, const Expr &source) {
        switch (type) {
            case Compiler::StaticType::Number:
                m_codeGen.includeHeader(CppCodeGenerator::Header::Cmath);
                m_codeGen.emitAssignment(number, source);
                m_codeGen.emitAssignment(valid, Expr::unary("!", Expr::call("std::isnan", { source })));
                break;
            case Compiler::StaticType::Bool:
                m_codeGen.emitAssignment(number, Expr::call("static_cast<double>", { source }));
                m_codeGen.emitAssignment(valid, "true");
                break;
            case Compiler::StaticType::String:
                m_codeGen.includeHeader(CppCodeGenerator::Header::ValueFunctions);
                m_codeGen.emitAssignment(number, Expr::call("value_stringToDoubleWithCheck", { source, Expr::unary("&", m_codeGen.expression(valid)) }));
                break;
            default:
                throw std::runtime_error("unsupported comparison operand type");
        }
    });
    return { m_codeGen.expression(number), m_codeGen.expression(valid) };
}

void Comparison::assignResult(CppInstruction *ins, const CppExpression &expression)
{
    const auto *result = m_codeGen.getNamedIdentifier(ins->getFunctionReturnReg(), CppIdentifier::Type::Bool, "ret", true);
    m_codeGen.emitAssignment(result, expression);
}
