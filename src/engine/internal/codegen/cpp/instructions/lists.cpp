// SPDX-License-Identifier: Apache-2.0

#include "lists.h"
#include "comparison.h"
#include "../../typeutils.h"
#include "../cppinstruction.h"

using namespace libscratchcpp;
using namespace libscratchcpp::cppins;

ProcessResult Lists::process(CppInstruction *ins)
{
    ProcessResult ret(true, ins);

    switch (ins->type) {
        case CppInstruction::Type::ClearList:
            ret.next = buildClearList(ins);
            break;

        case CppInstruction::Type::RemoveListItem:
            ret.next = buildRemoveListItem(ins);
            break;

        case CppInstruction::Type::AppendToList:
            ret.next = buildAppendToList(ins);
            break;

        case CppInstruction::Type::InsertToList:
            ret.next = buildInsertToList(ins);
            break;

        case CppInstruction::Type::ListReplace:
            ret.next = buildListReplace(ins);
            break;

        case CppInstruction::Type::GetListContents:
            ret.next = buildGetListContents(ins);
            break;

        case CppInstruction::Type::GetListItem:
            ret.next = buildGetListItem(ins);
            break;

        case CppInstruction::Type::GetListSize:
            ret.next = buildGetListSize(ins);
            break;

        case CppInstruction::Type::GetListItemIndex:
            ret.next = buildGetListItemIndex(ins);
            break;

        case CppInstruction::Type::ListContainsItem:
            ret.next = buildListContainsItem(ins);
            break;

        default:
            ret.match = false;
            break;
    }

    return ret;
}

using Expr = CppExpression;
using Type = Compiler::StaticType;
using Id = CppIdentifier::Type;

namespace
{

Expr itemTypeBit(const CppNamedIdentifier *item)
{
    // The runtime bit set uses the same representation as Compiler::StaticType.
    static_assert((1u << static_cast<unsigned>(ValueType::Number)) == static_cast<unsigned>(Type::Number));
    static_assert((1u << static_cast<unsigned>(ValueType::Bool)) == static_cast<unsigned>(Type::Bool));
    static_assert((1u << static_cast<unsigned>(ValueType::String)) == static_cast<unsigned>(Type::String));

    return Expr::binary("1u", "<<", Expr::call("static_cast<unsigned>", { Expr::member(item, "type") }));
}

} // namespace

CppExpression Lists::beginIndexCheck(CppInstruction *ins, bool includeSize)
{
    const auto &list = m_codeGen.listStorage(ins->targetList);
    const auto *number = m_codeGen.castValue(ins->getArgs()[0].second, Type::Number);
    m_codeGen.includeHeader(CppCodeGenerator::Header::Cmath);
    const auto *index = m_codeGen.createTemporary(Id::Double, "listIndex", Expr::call("std::trunc", { m_codeGen.expression(number) }));
    const auto value = m_codeGen.expression(index);
    const auto inRange = Expr::binary(Expr::binary(value, ">=", "0"), "&&", Expr::binary(value, includeSize ? "<=" : "<", list.length()));

    // Convert only after checking the bounds, so infinities and NaN never reach an integer cast.
    m_codeGen.beginIf(Expr::call("__builtin_expect", { inRange, "true" }));
    return Expr::call("static_cast<size_t>", { value });
}

const CppNamedIdentifier *Lists::itemPointer(CppInstruction *ins, const CppExpression &index)
{
    const auto &list = m_codeGen.listStorage(ins->targetList);
    const auto *item = m_codeGen.createTemporary(Id::ValueDataPointer, "listItem", Expr::binary(list.data(), "+", index));

    if (list.types) {
        // Only live items obey the type set. Unused capacity can contain older values.
        const auto possible = Expr::binary(m_codeGen.expression(list.types), "&", Expr(std::to_string(static_cast<unsigned>(ins->targetType))));
        m_codeGen.beginIf(Expr::unary("!", Expr::binary(possible, "&", itemTypeBit(item))));
        m_codeGen.emitStatement("__builtin_unreachable()");
        m_codeGen.endBlock();
    }

    return item;
}

void Lists::storeItem(CppInstruction *ins, const CppNamedIdentifier *item, Type oldType)
{
    const auto &list = m_codeGen.listStorage(ins->targetList);
    const auto args = ins->getArgs();
    const auto &[type, value] = args.back();
    m_codeGen.emitValueStore(item, oldType, value, type);

    if (list.types) {
        const auto bit = TypeUtils::isSingleType(type) ? Expr(std::to_string(static_cast<unsigned>(type))) : itemTypeBit(item);
        m_codeGen.emitAssignment(list.types, Expr::binary(m_codeGen.expression(list.types), "|", bit));
    }
}

CppInstruction *Lists::buildClearList(CppInstruction *ins)
{
    if (ins->targetType == Type::Void)
        return ins->getNext();

    const auto &list = m_codeGen.listStorage(ins->targetList);
    m_codeGen.emitStatement(list.call("clear"));

    if (list.size) {
        m_codeGen.emitAssignment(list.size, "0");
        m_codeGen.emitAssignment(list.types, "0");
    }

    return ins->getNext();
}

CppInstruction *Lists::buildRemoveListItem(CppInstruction *ins)
{
    if (ins->targetType == Type::Void)
        return ins->getNext();

    const auto &list = m_codeGen.listStorage(ins->targetList);
    const auto index = beginIndexCheck(ins);
    m_codeGen.emitStatement(list.call("removeAt", { index }));

    if (list.size)
        m_codeGen.emitAssignment(list.size, Expr::binary(list.length(), "-", "1"));

    m_codeGen.endBlock();
    return ins->getNext();
}

CppInstruction *Lists::buildAppendToList(CppInstruction *ins)
{
    const auto &list = m_codeGen.listStorage(ins->targetList);
    const auto *item = m_codeGen.createTemporary(Id::ValueDataPointer, "listItem", "nullptr");
    m_codeGen.beginIf(Expr::binary(Expr::unary("*", m_codeGen.expression(list.allocatedSizePtr)), ">", list.length()));
    m_codeGen.emitAssignment(item, Expr::binary(list.data(), "+", list.length()));
    m_codeGen.emitAssignment(list.runtimeSize(), Expr::binary(list.length(), "+", "1"));
    m_codeGen.beginElse();
    m_codeGen.emitAssignment(item, Expr::unary("&", list.call("appendEmpty")));
    m_codeGen.endBlock();
    storeItem(ins, item, Type::Unknown);

    if (list.size)
        m_codeGen.emitAssignment(list.size, Expr::binary(list.length(), "+", "1"));

    return ins->getNext();
}

CppInstruction *Lists::buildInsertToList(CppInstruction *ins)
{
    const auto &list = m_codeGen.listStorage(ins->targetList);
    const auto index = beginIndexCheck(ins, true);
    const auto *item = m_codeGen.createTemporary(Id::ValueDataPointer, "listItem", Expr::unary("&", list.call("insertEmpty", { index })));
    storeItem(ins, item, Type::Unknown);

    if (list.size)
        m_codeGen.emitAssignment(list.size, Expr::binary(list.length(), "+", "1"));

    m_codeGen.endBlock();
    return ins->getNext();
}

CppInstruction *Lists::buildListReplace(CppInstruction *ins)
{
    if (ins->targetType == Type::Void)
        return ins->getNext();

    const auto index = beginIndexCheck(ins);
    storeItem(ins, itemPointer(ins, index), ins->targetType);
    m_codeGen.endBlock();
    return ins->getNext();
}

CppInstruction *Lists::buildGetListContents(CppInstruction *ins)
{
    const auto &list = m_codeGen.listStorage(ins->targetList);
    const auto *result = m_codeGen.createStringResult(ins->getFunctionReturnReg());
    m_codeGen.emitStatement(list.call("toStringPtr", { m_codeGen.expression(result) }));
    return ins->getNext();
}

CppInstruction *Lists::buildGetListItem(CppInstruction *ins)
{
    auto *result = ins->getFunctionReturnReg();

    if (ins->targetType != Type::Void) {
        const auto index = beginIndexCheck(ins);
        m_codeGen.emitValueRead(result, itemPointer(ins, index), ins->targetType);
        m_codeGen.beginElse();
    }

    // Scratch returns an empty string for missing items, even in numeric lists.
    result->isRawValue = result->type() == Type::String;
    const auto *dst = m_codeGen.getNamedIdentifier(result, m_codeGen.getType(result->type()), "listValue", true);
    const auto *empty = m_codeGen.createStringResult(nullptr);
    m_codeGen.emitStatement(Expr::call("string_assign_cstring", { m_codeGen.expression(empty), "nullptr" }));

    if (result->isRawValue) {
        m_codeGen.emitAssignment(dst, m_codeGen.expression(empty));
    } else {
        m_codeGen.emitAssignment(Expr::member(dst, "stringValue"), m_codeGen.expression(empty));
        m_codeGen.emitAssignment(Expr::member(dst, "type"), "ValueType::String");
    }

    if (ins->targetType != Type::Void)
        m_codeGen.endBlock();

    return ins->getNext();
}

CppInstruction *Lists::buildGetListSize(CppInstruction *ins)
{
    const auto &list = m_codeGen.listStorage(ins->targetList);
    const auto *result = m_codeGen.getNamedIdentifier(ins->getFunctionReturnReg(), Id::Double, "listLength", true);
    m_codeGen.emitAssignment(result, Expr::call("static_cast<double>", { list.length() }));
    return ins->getNext();
}

void Lists::emitSearch(CppInstruction *ins, bool contains)
{
    const auto &list = m_codeGen.listStorage(ins->targetList);
    const auto *result = m_codeGen.getNamedIdentifier(ins->getFunctionReturnReg(), contains ? Id::Bool : Id::Double, "result", true);
    m_codeGen.emitAssignment(result, contains ? "false" : "-1.0");

    if (ins->targetType == Type::Void)
        return;

    const auto *index = m_codeGen.createTemporary(Id::UInt64, "searchIndex", "0");
    const auto pos = m_codeGen.expression(index);
    m_codeGen.beginWhile(Expr::binary(pos, "<", list.length()));
    const auto *ptr = itemPointer(ins, pos);

    // Borrow the current item for the comparison. The loop never mutates the list.
    auto *current = m_searchItems.emplace_back(std::make_shared<CppValue>(ins->targetType)).get();
    const auto *item = m_codeGen.getNamedIdentifier(current, Id::ValueData, "currentItem", true);
    m_codeGen.emitAssignment(item, Expr::unary("*", m_codeGen.expression(ptr)));
    const auto *equal = m_codeGen.createTemporary(Id::Bool, "equal", "false");
    Comparison(m_codeGen).emitComparison(current, ins->getArgs()[0].second, "==", equal);
    m_codeGen.beginIf(m_codeGen.expression(equal));
    m_codeGen.emitAssignment(result, contains ? Expr("true") : Expr::call("static_cast<double>", { pos }));
    m_codeGen.emitStatement("break");
    m_codeGen.endBlock();
    m_codeGen.emitAssignment(index, Expr::binary(pos, "+", "1"));
    m_codeGen.endBlock();
}

CppInstruction *Lists::buildGetListItemIndex(CppInstruction *ins)
{
    emitSearch(ins, false);
    return ins->getNext();
}

CppInstruction *Lists::buildListContainsItem(CppInstruction *ins)
{
    emitSearch(ins, true);
    return ins->getNext();
}
