// SPDX-License-Identifier: Apache-2.0

#include "variables.h"
#include "../cppcodegenerator.h"
#include "../cppinstruction.h"
#include "../../typeutils.h"

using namespace libscratchcpp;
using namespace libscratchcpp::cppins;

ProcessResult Variables::process(CppInstruction *ins)
{
    ProcessResult ret(true, ins);

    switch (ins->type) {
        case CppInstruction::Type::CreateLocalVariable:
            ret.next = buildCreateLocalVariable(ins);
            break;

        case CppInstruction::Type::WriteLocalVariable:
            ret.next = buildWriteLocalVariable(ins);
            break;

        case CppInstruction::Type::ReadLocalVariable:
            ret.next = buildReadLocalVariable(ins);
            break;

        case CppInstruction::Type::WriteVariable:
            ret.next = buildWriteVariable(ins);
            break;

        case CppInstruction::Type::ReadVariable:
            ret.next = buildReadVariable(ins);
            break;

        default:
            ret.match = false;
            break;
    }

    return ret;
}

CppInstruction *Variables::buildCreateLocalVariable(CppInstruction *ins)
{
    auto *local = ins->getFunctionReturnReg();
    const auto type = local->type();

    if (type == Compiler::StaticType::String) {
        const auto *dst = m_codeGen.createStringResult(local);
        m_codeGen.includeHeader(CppCodeGenerator::Header::StringFunctions);
        m_codeGen.emitStatement(CppExpression::call("string_assign_cstring", { m_codeGen.expression(dst), "nullptr" }));
    } else if (TypeUtils::isSingleType(type)) {
        const auto *dst = m_codeGen.getNamedIdentifier(local, m_codeGen.getType(type), "local", true);
        m_codeGen.emitAssignment(dst, "{}");
    } else {
        const auto *dst = m_codeGen.createOwnedValue(local, "local");
        m_codeGen.includeHeader(CppCodeGenerator::Header::ValueFunctions);
        m_codeGen.emitStatement(CppExpression::call("value_assign_double", { m_codeGen.expression(dst), "0.0" }));
    }

    return ins->getNext();
}

CppInstruction *Variables::buildWriteLocalVariable(CppInstruction *ins)
{
    const auto args = ins->getArgs();
    const auto &[type, local] = args[0];
    auto *value = args[1].second;
    const auto *dst = m_codeGen.getNamedIdentifier(local, m_codeGen.getType(type), "local", true);

    if (type == Compiler::StaticType::String) {
        const auto *src = m_codeGen.castStringValue(value);
        m_codeGen.emitStatement(CppExpression::call("string_assign", { m_codeGen.expression(dst), m_codeGen.expression(src) }));
    } else if (!TypeUtils::isSingleType(type)) {
        m_codeGen.emitValueStore(dst, Compiler::StaticType::Unknown, value, type);
    } else if (value->type() == type) {
        // Preserve the original value, including NaN, when no conversion is needed.
        m_codeGen.visitValue(value, [&](Compiler::StaticType, const CppExpression &expr) { m_codeGen.emitAssignment(dst, expr); });
    } else {
        m_codeGen.emitAssignment(dst, m_codeGen.expression(m_codeGen.castValue(value, type)));
    }

    return ins->getNext();
}

CppInstruction *Variables::buildReadLocalVariable(CppInstruction *ins)
{
    const auto args = ins->getArgs();
    const auto &[type, local] = args[0];
    const auto *src = m_codeGen.getNamedIdentifier(local, m_codeGen.getType(type), "local", true);
    auto *result = ins->getFunctionReturnReg();

    if (type == Compiler::StaticType::String) {
        const auto *dst = m_codeGen.createStringResult(result);
        m_codeGen.emitStatement(CppExpression::call("string_assign", { m_codeGen.expression(dst), m_codeGen.expression(src) }));
    } else if (TypeUtils::isSingleType(type)) {
        const auto *dst = m_codeGen.getNamedIdentifier(result, m_codeGen.getType(type), "localValue", true);
        m_codeGen.emitAssignment(dst, m_codeGen.expression(src));
    } else {
        m_codeGen.emitValueRead(result, src);
    }

    return ins->getNext();
}

CppInstruction *Variables::buildWriteVariable(CppInstruction *ins)
{
    const auto args = ins->getArgs();
    const auto &[type, value] = args[0];
    m_codeGen.emitVariableWrite(ins->targetVariable, ins->targetType, value, type);
    return ins->getNext();
}

CppInstruction *Variables::buildReadVariable(CppInstruction *ins)
{
    m_codeGen.emitVariableRead(ins->targetVariable, ins->getFunctionReturnReg());
    return ins->getNext();
}
