// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <scratchcpp/compiler.h>

#include "instructiongroup.h"
#include "../cppcodegenerator.h"

namespace libscratchcpp
{

namespace cppins
{

class Lists : public InstructionGroup
{
    public:
        using InstructionGroup::InstructionGroup;

        ProcessResult process(CppInstruction *ins) override;

    private:
        CppExpression beginIndexCheck(CppInstruction *ins, bool includeSize = false);
        const CppNamedIdentifier *itemPointer(CppInstruction *ins, const CppExpression &index);
        void storeItem(CppInstruction *ins, const CppNamedIdentifier *item, Compiler::StaticType oldType);
        void emitSearch(CppInstruction *ins, bool contains);

        std::vector<std::shared_ptr<CppValue>> m_searchItems;

        CppInstruction *buildClearList(CppInstruction *ins);
        CppInstruction *buildRemoveListItem(CppInstruction *ins);
        CppInstruction *buildAppendToList(CppInstruction *ins);
        CppInstruction *buildInsertToList(CppInstruction *ins);
        CppInstruction *buildListReplace(CppInstruction *ins);
        CppInstruction *buildGetListContents(CppInstruction *ins);
        CppInstruction *buildGetListItem(CppInstruction *ins);
        CppInstruction *buildGetListSize(CppInstruction *ins);
        CppInstruction *buildGetListItemIndex(CppInstruction *ins);
        CppInstruction *buildListContainsItem(CppInstruction *ins);
};

} // namespace cppins

} // namespace libscratchcpp
