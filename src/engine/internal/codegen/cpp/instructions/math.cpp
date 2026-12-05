// SPDX-License-Identifier: Apache-2.0

#include "math.h"
#include "../cppinstruction.h"
#include "../cppcodegenerator.h"

using namespace libscratchcpp;
using namespace libscratchcpp::cppins;

namespace
{

using Expr = CppExpression;
const Expr PI = "3.1415926535897931";

Expr roundTo10(const Expr &expr)
{
    return Expr::binary(Expr::call("std::round", { Expr::binary(expr, "*", "1e10") }), "/", "1e10");
}

Expr toRadians(const Expr &degrees)
{
    return Expr::binary(Expr::binary(degrees, "*", PI), "/", "180.0");
}

Expr toDegrees(const Expr &radians)
{
    return Expr::binary(Expr::binary(radians, "*", "180.0"), "/", PI);
}

// Normalize negative zero where Scratch requires positive zero.
Expr positiveZero(const Expr &expr)
{
    return Expr::binary(expr, "+", "0.0");
}

} // namespace

ProcessResult Math::process(CppInstruction *ins)
{
    ProcessResult ret(true, ins);

    switch (ins->type) {
        case CppInstruction::Type::Add:
            ret.next = buildAdd(ins);
            break;

        case CppInstruction::Type::Sub:
            ret.next = buildSub(ins);
            break;

        case CppInstruction::Type::Mul:
            ret.next = buildMul(ins);
            break;

        case CppInstruction::Type::Div:
            ret.next = buildDiv(ins);
            break;

        case CppInstruction::Type::Random:
            ret.next = buildRandom(ins);
            break;

        case CppInstruction::Type::RandomInt:
            ret.next = buildRandomInt(ins);
            break;

        case CppInstruction::Type::Mod:
            ret.next = buildMod(ins);
            break;

        case CppInstruction::Type::Round:
            ret.next = buildRound(ins);
            break;

        case CppInstruction::Type::Abs:
            ret.next = buildAbs(ins);
            break;

        case CppInstruction::Type::Floor:
            ret.next = buildFloor(ins);
            break;

        case CppInstruction::Type::Ceil:
            ret.next = buildCeil(ins);
            break;

        case CppInstruction::Type::Sqrt:
            ret.next = buildSqrt(ins);
            break;

        case CppInstruction::Type::Sin:
            ret.next = buildSin(ins);
            break;

        case CppInstruction::Type::Cos:
            ret.next = buildCos(ins);
            break;

        case CppInstruction::Type::Tan:
            ret.next = buildTan(ins);
            break;

        case CppInstruction::Type::Asin:
            ret.next = buildAsin(ins);
            break;

        case CppInstruction::Type::Acos:
            ret.next = buildAcos(ins);
            break;

        case CppInstruction::Type::Atan:
            ret.next = buildAtan(ins);
            break;

        case CppInstruction::Type::Ln:
            ret.next = buildLn(ins);
            break;

        case CppInstruction::Type::Log10:
            ret.next = buildLog10(ins);
            break;

        case CppInstruction::Type::Exp:
            ret.next = buildExp(ins);
            break;

        case CppInstruction::Type::Exp10:
            ret.next = buildExp10(ins);
            break;

        default:
            ret.match = false;
            break;
    }

    return ret;
}

CppInstruction *Math::buildAdd(CppInstruction *ins)
{
    return buildBinaryOp(ins, "+");
}

CppInstruction *Math::buildSub(CppInstruction *ins)
{
    return buildBinaryOp(ins, "-");
}

CppInstruction *Math::buildMul(CppInstruction *ins)
{
    return buildBinaryOp(ins, "*");
}

CppInstruction *Math::buildDiv(CppInstruction *ins)
{
    return buildBinaryOp(ins, "/");
}

CppInstruction *Math::buildRandom(CppInstruction *ins)
{
    assert(ins->args.size() == 2);
    const auto &args = ins->getArgs();
    const auto *from = materializeOperand(getNumberOperand(args[0].second));
    const auto *to = materializeOperand(getNumberOperand(args[1].second));

    m_codeGen.includeHeader(CppCodeGenerator::Header::Cmath);
    m_codeGen.includeHeader(CppCodeGenerator::Header::Functions);

    const auto *sum = m_codeGen.createTemporary(CppIdentifier::Type::Double, "sum", Expr::binary(m_codeGen.expression(from), "+", m_codeGen.expression(to)));

    // Preserve the original values for the integer check, including string formatting.
    const bool numbers = args[0].first == Compiler::StaticType::Number && args[1].first == Compiler::StaticType::Number;
    const auto *value1 = numbers ? from : m_codeGen.castValue(args[0].second, Compiler::StaticType::Unknown);
    const auto *value2 = numbers ? to : m_codeGen.castValue(args[1].second, Compiler::StaticType::Unknown);
    const auto random = Expr::call(numbers ? "value_random" : "value_randomValue", { m_codeGen.contextExpression(), m_codeGen.expression(value1), m_codeGen.expression(value2) });

    // If the sum is infinite or NaN, return it without calling the RNG.
    assignResult(ins, Expr::conditional(Expr::call("std::isfinite", { m_codeGen.expression(sum) }), random, m_codeGen.expression(sum)));
    return ins->getNext();
}

CppInstruction *Math::buildRandomInt(CppInstruction *ins)
{
    assert(ins->args.size() == 2);
    const auto &args = ins->getArgs();
    const auto *from = getNumberOperand(args[0].second);
    const auto *to = getNumberOperand(args[1].second);

    m_codeGen.includeHeader(CppCodeGenerator::Header::Functions);
    assignResult(ins, Expr::call("value_randomInt", { m_codeGen.contextExpression(), isNanSafe(from), isNanSafe(to) }));
    return ins->getNext();
}

CppInstruction *Math::buildMod(CppInstruction *ins)
{
    assert(ins->args.size() == 2);
    const auto &args = ins->getArgs();
    const auto num1 = m_codeGen.expression(materializeOperand(getNumberOperand(args[0].second)));
    const auto num2 = m_codeGen.expression(materializeOperand(getNumberOperand(args[1].second)));

    m_codeGen.includeHeader(CppCodeGenerator::Header::Cmath);
    const auto rem = m_codeGen.expression(m_codeGen.createTemporary(CppIdentifier::Type::Double, "rem", Expr::call("std::fmod", { num1, num2 })));
    assignResult(ins, Expr::conditional(Expr::binary(Expr::binary(rem, "/", num2), "<", "0.0"), Expr::binary(rem, "+", num2), rem));
    return ins->getNext();
}

CppInstruction *Math::buildRound(CppInstruction *ins)
{
    return buildUnaryOp(ins, [](const Expr &num) {
        return Expr::conditional(
            Expr::binary(num, ">=", "0.0"),
            Expr::call("std::round", { num }),
            Expr::conditional(Expr::binary(num, ">=", "-0.5"), "-0.0", Expr::call("std::floor", { Expr::binary(num, "+", "0.5") })));
    });
}

CppInstruction *Math::buildAbs(CppInstruction *ins)
{
    return buildUnaryOp(ins, [](const Expr &num) { return Expr::call("std::fabs", { num }); });
}

CppInstruction *Math::buildFloor(CppInstruction *ins)
{
    return buildUnaryOp(ins, [](const Expr &num) { return Expr::call("std::floor", { num }); });
}

CppInstruction *Math::buildCeil(CppInstruction *ins)
{
    return buildUnaryOp(ins, [](const Expr &num) { return Expr::call("std::ceil", { num }); });
}

CppInstruction *Math::buildSqrt(CppInstruction *ins)
{
    return buildUnaryOp(ins, [](const Expr &num) { return positiveZero(Expr::call("std::sqrt", { num })); });
}

CppInstruction *Math::buildSin(CppInstruction *ins)
{
    return buildUnaryOp(ins, [](const Expr &num) { return positiveZero(roundTo10(Expr::call("std::sin", { toRadians(num) }))); });
}

CppInstruction *Math::buildCos(CppInstruction *ins)
{
    return buildUnaryOp(ins, [](const Expr &num) { return roundTo10(Expr::call("std::cos", { toRadians(num) })); });
}

CppInstruction *Math::buildTan(CppInstruction *ins)
{
    m_codeGen.includeHeader(CppCodeGenerator::Header::Limits);
    return buildUnaryOp(ins, [this](const Expr &num) {
        const auto mod = m_codeGen.expression(m_codeGen.createTemporary(CppIdentifier::Type::Double, "mod", Expr::call("std::fmod", { num, "360.0" })));
        const auto inf = Expr::call("std::numeric_limits<double>::infinity");
        const auto negativeInf = Expr::binary("0.0", "-", inf);
        const auto positivePole = Expr::binary(Expr::binary(mod, "==", "-270.0"), "||", Expr::binary(mod, "==", "90.0"));
        const auto negativePole = Expr::binary(Expr::binary(mod, "==", "-90.0"), "||", Expr::binary(mod, "==", "270.0"));
        const auto result = positiveZero(roundTo10(Expr::call("std::tan", { toRadians(num) })));
        return Expr::conditional(positivePole, inf, Expr::conditional(negativePole, negativeInf, result));
    });
}

CppInstruction *Math::buildAsin(CppInstruction *ins)
{
    return buildUnaryOp(ins, [](const Expr &num) { return positiveZero(toDegrees(Expr::call("std::asin", { num }))); });
}

CppInstruction *Math::buildAcos(CppInstruction *ins)
{
    return buildUnaryOp(ins, [](const Expr &num) { return toDegrees(Expr::call("std::acos", { num })); });
}

CppInstruction *Math::buildAtan(CppInstruction *ins)
{
    return buildUnaryOp(ins, [](const Expr &num) { return toDegrees(Expr::call("std::atan", { num })); });
}

CppInstruction *Math::buildLn(CppInstruction *ins)
{
    return buildUnaryOp(ins, [](const Expr &num) { return Expr::call("std::log", { num }); });
}

CppInstruction *Math::buildLog10(CppInstruction *ins)
{
    return buildUnaryOp(ins, [](const Expr &num) { return Expr::call("std::log10", { num }); });
}

CppInstruction *Math::buildExp(CppInstruction *ins)
{
    return buildUnaryOp(ins, [](const Expr &num) { return Expr::call("std::exp", { num }); });
}

CppInstruction *Math::buildExp10(CppInstruction *ins)
{
    return buildUnaryOp(ins, [](const Expr &num) { return Expr::call("std::pow", { "10.0", num }); });
}

CppInstruction *Math::buildBinaryOp(CppInstruction *ins, const std::string &op)
{
    assert(ins->args.size() == 2);
    const auto &args = ins->getArgs();
    const auto *op1 = getNumberOperand(args[0].second);
    const auto *op2 = getNumberOperand(args[1].second);
    assignResult(ins, Expr::binary(isNanSafe(op1), op, isNanSafe(op2)));
    return ins->getNext();
}

CppInstruction *Math::buildUnaryOp(CppInstruction *ins, const UnaryOpBuilder &build)
{
    assert(ins->args.size() == 1);
    const auto *operand = materializeOperand(getNumberOperand(ins->getArgs()[0].second));
    m_codeGen.includeHeader(CppCodeGenerator::Header::Cmath);
    assignResult(ins, build(m_codeGen.expression(operand)));
    return ins->getNext();
}

const CppIdentifier *Math::getNumberOperand(CppValue *value)
{
    return m_codeGen.castValue(value, Compiler::StaticType::Number);
}

CppExpression Math::isNanSafe(const CppIdentifier *operand)
{
    const auto expr = m_codeGen.expression(operand);
    // Constant numeric casts already replace NaN with zero.
    if (operand->isConst())
        return expr;

    m_codeGen.includeHeader(CppCodeGenerator::Header::Cmath);
    return Expr::conditional(Expr::call("std::isnan", { expr }), "0.0", expr);
}

// Evaluate the NaN guard once when an operation reuses its operand.
const CppIdentifier *Math::materializeOperand(const CppIdentifier *operand)
{
    if (operand->isConst())
        return operand;

    return m_codeGen.createTemporary(CppIdentifier::Type::Double, "num", isNanSafe(operand));
}

void Math::assignResult(CppInstruction *ins, const CppExpression &expression)
{
    const auto *result = m_codeGen.getNamedIdentifier(ins->getFunctionReturnReg(), CppIdentifier::Type::Double, "ret", true);
    m_codeGen.emitAssignment(result, expression);
}
