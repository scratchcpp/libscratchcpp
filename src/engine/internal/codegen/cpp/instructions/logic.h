// SPDX-License-Identifier: Apache-2.0

#pragma once

#include "instructiongroup.h"
#include "../cppexpression.h"

namespace libscratchcpp::cppins
{

class Logic : public InstructionGroup
{
    public:
        using InstructionGroup::InstructionGroup;

        ProcessResult process(CppInstruction *ins) override;

    private:
        CppInstruction *buildAnd(CppInstruction *ins);
        CppInstruction *buildOr(CppInstruction *ins);
        CppInstruction *buildNot(CppInstruction *ins);
        CppInstruction *buildBinaryOp(CppInstruction *ins, const std::string &op);
        void assignResult(CppInstruction *ins, const CppExpression &expression);
};

} // namespace libscratchcpp::cppins
