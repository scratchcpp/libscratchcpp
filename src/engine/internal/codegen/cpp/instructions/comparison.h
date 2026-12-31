// SPDX-License-Identifier: Apache-2.0

#pragma once

#include "instructiongroup.h"
#include "../cppexpression.h"

#include <string>

namespace libscratchcpp
{

class CppValue;

namespace cppins
{

class Comparison : public InstructionGroup
{
    public:
        using InstructionGroup::InstructionGroup;

        ProcessResult process(CppInstruction *ins) override;
        void emitComparison(CppValue *lhs, CppValue *rhs, const std::string &op, const CppNamedIdentifier *dst);

    private:
        struct NumericOperand
        {
                CppExpression number;
                CppExpression valid;
        };

        CppInstruction *buildComparison(CppInstruction *ins, const std::string &op);
        NumericOperand getNumericOperand(CppValue *value);

        CppInstruction *buildCmpEQ(CppInstruction *ins);
        CppInstruction *buildCmpGT(CppInstruction *ins);
        CppInstruction *buildCmpLT(CppInstruction *ins);
        CppInstruction *buildStrCmpEQCS(CppInstruction *ins);
        CppInstruction *buildStrCmpEQCI(CppInstruction *ins);
        CppInstruction *buildStringComparison(CppInstruction *ins, const std::string &function);
};

} // namespace cppins

} // namespace libscratchcpp
