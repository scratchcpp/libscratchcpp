// SPDX-License-Identifier: Apache-2.0

#include "string.h"
#include "../cppinstruction.h"
#include "../cppcodegenerator.h"

using namespace libscratchcpp;
using namespace libscratchcpp::cppins;

ProcessResult String::process(CppInstruction *ins)
{
    ProcessResult ret(true, ins);

    switch (ins->type) {
        case CppInstruction::Type::StringConcat:
            ret.next = buildStringConcat(ins);
            break;

        case CppInstruction::Type::StringChar:
            ret.next = buildStringChar(ins);
            break;

        case CppInstruction::Type::StringLength:
            ret.next = buildStringLength(ins);
            break;

        default:
            ret.match = false;
            break;
    }

    return ret;
}

CppInstruction *String::buildStringConcat(CppInstruction *ins)
{
    assert(ins->args.size() == 2);
    const auto &args = ins->getArgs();
    const auto *lhs = m_codeGen.castStringValue(args[0].second);
    const auto *rhs = m_codeGen.castStringValue(args[1].second);
    const auto *result = m_codeGen.createStringResult(ins->getFunctionReturnReg());

    m_codeGen.includeHeader(CppCodeGenerator::Header::StringFunctions);
    m_codeGen.includeHeader(CppCodeGenerator::Header::Cstring);

    using Expr = CppExpression;
    const auto lhsSize = Expr::member(lhs, "size");
    const auto rhsSize = Expr::member(rhs, "size");
    const auto size = Expr::member(result, "size");
    const auto data = Expr::member(result, "data");
    m_codeGen.emitAssignment(size, Expr::binary(lhsSize, "+", rhsSize));
    m_codeGen.emitStatement(Expr::call("string_alloc", { m_codeGen.expression(result), size }));

    // Empty StringPtrs can have a null data pointer. Only copy nonempty ranges.
    const auto charSize = Expr::call("sizeof", { "char16_t" });
    const auto copyLeft = Expr::call("std::memcpy", { data, Expr::member(lhs, "data"), Expr::binary(lhsSize, "*", charSize) });
    const auto copyRight = Expr::call("std::memcpy", { Expr::binary(data, "+", lhsSize), Expr::member(rhs, "data"), Expr::binary(rhsSize, "*", charSize) });
    m_codeGen.emitStatement(Expr::conditional(Expr::binary(lhsSize, "!=", "0"), copyLeft, "nullptr"));
    m_codeGen.emitStatement(Expr::conditional(Expr::binary(rhsSize, "!=", "0"), copyRight, "nullptr"));
    m_codeGen.emitAssignment(Expr::subscript(data, size), "u'\\0'");
    return ins->getNext();
}

CppInstruction *String::buildStringChar(CppInstruction *ins)
{
    assert(ins->args.size() == 2);
    const auto &args = ins->getArgs();
    const auto *string = m_codeGen.castStringValue(args[0].second);
    const auto *index = m_codeGen.castValue(args[1].second, Compiler::StaticType::Number);
    const auto *result = m_codeGen.createStringResult(ins->getFunctionReturnReg());

    m_codeGen.includeHeader(CppCodeGenerator::Header::StringFunctions);
    m_codeGen.includeHeader(CppCodeGenerator::Header::Cmath);

    using Expr = CppExpression;
    // Truncate before testing the zero-based index, including negative fractions.
    const auto position = m_codeGen.expression(m_codeGen.createTemporary(CppIdentifier::Type::Double, "index", Expr::call("std::trunc", { m_codeGen.expression(index) })));
    const auto size = Expr::call("static_cast<double>", { Expr::member(string, "size") });
    const auto inRange =
        m_codeGen.expression(m_codeGen.createTemporary(CppIdentifier::Type::Bool, "inRange", Expr::binary(Expr::binary(position, ">=", "0.0"), "&&", Expr::binary(position, "<", size))));
    m_codeGen.emitStatement(Expr::call("string_alloc", { m_codeGen.expression(result), "1" }));
    const auto data = Expr::member(result, "data");
    // The conditional prevents out-of-range reads and casts of nonfinite indices.
    const auto character = Expr::subscript(Expr::member(string, "data"), Expr::call("static_cast<size_t>", { position }));
    m_codeGen.emitAssignment(Expr::subscript(data, "0"), Expr::conditional(inRange, character, "u'\\0'"));
    m_codeGen.emitAssignment(Expr::subscript(data, "1"), "u'\\0'");
    m_codeGen.emitAssignment(Expr::member(result, "size"), Expr::conditional(inRange, "1", "0"));
    return ins->getNext();
}

CppInstruction *String::buildStringLength(CppInstruction *ins)
{
    assert(ins->args.size() == 1);
    const auto *string = m_codeGen.castStringValue(ins->getArgs()[0].second);
    const auto *result = m_codeGen.getNamedIdentifier(ins->getFunctionReturnReg(), CppIdentifier::Type::Double, "ret", true);
    m_codeGen.includeHeader(CppCodeGenerator::Header::StringPtr);
    m_codeGen.emitAssignment(result, CppExpression::call("static_cast<double>", { CppExpression::member(string, "size") }));
    return ins->getNext();
}
