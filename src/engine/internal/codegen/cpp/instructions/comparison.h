// SPDX-License-Identifier: Apache-2.0

#pragma once

#include "instructiongroup.h"

#include <string>

namespace libscratchcpp::cppins
{

class Comparison : public InstructionGroup
{
    public:
        using InstructionGroup::InstructionGroup;

        ProcessResult process(CppInstruction *ins) override;

    private:
        CppInstruction *buildCmpEQ(CppInstruction *ins);
        CppInstruction *buildCmpGT(CppInstruction *ins);
        CppInstruction *buildCmpLT(CppInstruction *ins);
        CppInstruction *buildStrCmpEQCS(CppInstruction *ins);
        CppInstruction *buildStrCmpEQCI(CppInstruction *ins);
        CppInstruction *buildStringComparison(CppInstruction *ins, const std::string &function);
};

} // namespace libscratchcpp::cppins
