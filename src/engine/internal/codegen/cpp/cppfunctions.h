// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <scratchcpp/executioncontext.h>
#include <scratchcpp/irandomgenerator.h>
#include <scratchcpp/value_functions.h>
#include <iostream>

#include "cppexecutioncontext.h"

namespace libscratchcpp
{

inline void cpp_stop_thread(ExecutionContext *ctx)
{
    static_cast<CppExecutionContext *>(ctx)->setFinished(true);
}

inline void cpp_invalidate_target(ExecutionContext *ctx)
{
    static_cast<CppExecutionContext *>(ctx)->setTargetValid(false);
}

inline void cpp_print(const StringPtr *string)
{
    ValueData value{};
    value.type = ValueType::String;
    value.stringValue = const_cast<StringPtr *>(string);
    std::string text;
    value_toString(&value, &text);
    std::cout << text;
}

/*! Returns a random number in the given range (inclusive).
 *  If both bounds are integers, a random integer is returned.
 */
inline double value_random(ExecutionContext *ctx, double from, double to)
{
    IRandomGenerator *rng = ctx->rng();

    if (value_doubleIsInt(from) && value_doubleIsInt(to))
        return rng->randint(static_cast<long>(from), static_cast<long>(to));

    return rng->randintDouble(from, to);
}

/*! Returns a random number in the given range (inclusive).
 *  The integer check is performed on the original values, which matters for strings
 *  (e. g. "12" is an integer, but "-45.0" isn't, even though both convert to an integer double).
 */
inline double value_randomValue(ExecutionContext *ctx, const ValueData *from, const ValueData *to)
{
    IRandomGenerator *rng = ctx->rng();

    if (value_isInt(from) && value_isInt(to))
        return rng->randint(value_toLong(from), value_toLong(to));

    return rng->randintDouble(value_toDouble(from), value_toDouble(to));
}

/*! Returns a random integer in the given range (inclusive). */
inline double value_randomInt(ExecutionContext *ctx, double from, double to)
{
    return ctx->rng()->randint(static_cast<long>(from), static_cast<long>(to));
}

} // namespace libscratchcpp
