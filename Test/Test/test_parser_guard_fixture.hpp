#pragma once
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Errno/errno_internal.hpp"
#include <unistd.h>

namespace
{
struct parser_diagnostic
{
    int32_t descriptor;
    uint8_t state;
    const char *method;
    const char *reason;
};
inline thread_local parser_diagnostic expected_parser_guard{};

inline void parser_observe(uint8_t state, const char *method, const char *reason) noexcept
{
    const auto &expected = expected_parser_guard;
    const char matched = state == expected.state && method && reason
        && std::strcmp(method, expected.method) == 0
        && std::strcmp(reason, expected.reason) == 0;
    (void)write(expected.descriptor, &matched, 1);
}

template <typename Operation>
int32_t parser_guard(uint8_t state, const char *method, Operation operation,
    const char *reason = "called while object is uninitialised or destroyed")
{
    int32_t descriptors[2];
    FT_ASSERT_EQ(0, pipe(descriptors));
    const auto previous = g_errno_lifecycle_observer;
    const auto prior = expected_parser_guard;
    expected_parser_guard = {descriptors[1], state, method, reason};
    g_errno_lifecycle_observer = parser_observe;
    const int32_t aborted = test_guard_abort(operation);
    g_errno_lifecycle_observer = previous;
    expected_parser_guard = prior;
    (void)close(descriptors[1]);
    char result[2]{};
    const auto count = read(descriptors[0], result, sizeof(result));
    (void)close(descriptors[0]);
    FT_ASSERT_EQ(1, aborted);
    FT_ASSERT_EQ(1, count);
    FT_ASSERT_EQ(1, result[0]);
    return (1);
}
}
