#pragma once

#include "../tracer/tracer_macros.h"
#include "exception.h"
#include <assert.h>

#define ASSERT_IMPL(expr, exception)                                           \
    if (!(expr))                                                               \
    {                                                                          \
        TRACE_ERROR() << "Assertion failed! Expression: " << #expr             \
                      << ". File : " << TRACE_CURRENT_FILE                     \
                      << ". Line: " << TRACE_CURRENT_LINE                      \
                      << ". Function: " << TRACE_CURRENT_FUNCTION;             \
        throw (exception);                                                     \
    }

#define ASSERT(expr) ASSERT_IMPL(expr, std::runtime_error("Assertion failed"))

#define ASSERT_WIN32(hr)                                                       \
    ASSERT_IMPL(hr == S_OK, HR_EXCEPTION(hr))