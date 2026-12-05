// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <functional>
#include <utility>
#include <vector>

#include "cppfunctioncall.h"

namespace libscratchcpp
{

// A deferred expression writer. Captured operands remain valid until emission.
class CppExpression
{
    public:
        using Writer = std::function<void(CppCodeStream &)>;

        CppExpression(const char *literal) :
            CppExpression(std::string(literal))
        {
        }
        explicit CppExpression(std::string literal) :
            m_write([literal = std::move(literal)](CppCodeStream &out) { out.addToLine(literal); })
        {
        }
        explicit CppExpression(Writer write) :
            m_write(std::move(write))
        {
        }

        void emit(CppCodeStream &out) const { m_write(out); }

        static CppExpression call(std::string name, std::vector<CppExpression> args = {})
        {
            return CppExpression([name = std::move(name), args = std::move(args)](CppCodeStream &out) {
                CppFunctionCall call(out, name);
                for (const auto &arg : args)
                    call.param([&arg](CppCodeStream &stream) { arg.emit(stream); });
            });
        }

        static CppExpression member(const CppNamedIdentifier *object, std::string name)
        {
            if (!object->isMemberAccessible())
                throw std::runtime_error("cannot access member of '" + object->name + "'");

            return CppExpression([object, name = std::move(name)](CppCodeStream &out) {
                out.addToLine(object->name);
                out.addToLine(object->isPointer() ? "->" : ".");
                out.addToLine(name);
            });
        }

        static CppExpression subscript(CppExpression array, CppExpression index)
        {
            return CppExpression([array = std::move(array), index = std::move(index)](CppCodeStream &out) {
                out.addToLine("(");
                array.emit(out);
                out.addToLine(")[");
                index.emit(out);
                out.addToLine("]");
            });
        }

        static CppExpression unary(std::string op, CppExpression operand)
        {
            return CppExpression([op = std::move(op), operand = std::move(operand)](CppCodeStream &out) {
                out.addToLine("(" + op + "(");
                operand.emit(out);
                out.addToLine("))");
            });
        }

        static CppExpression binary(CppExpression lhs, std::string op, CppExpression rhs)
        {
            return CppExpression([lhs = std::move(lhs), op = std::move(op), rhs = std::move(rhs)](CppCodeStream &out) {
                out.addToLine("(");
                lhs.emit(out);
                out.addToLine(" " + op + " ");
                rhs.emit(out);
                out.addToLine(")");
            });
        }

        static CppExpression conditional(CppExpression condition, CppExpression ifTrue, CppExpression ifFalse)
        {
            return CppExpression([condition = std::move(condition), ifTrue = std::move(ifTrue), ifFalse = std::move(ifFalse)](CppCodeStream &out) {
                out.addToLine("(");
                condition.emit(out);
                out.addToLine(" ? ");
                ifTrue.emit(out);
                out.addToLine(" : ");
                ifFalse.emit(out);
                out.addToLine(")");
            });
        }

    private:
        Writer m_write;
};

} // namespace libscratchcpp
