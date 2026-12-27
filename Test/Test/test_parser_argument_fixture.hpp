#pragma once
#include "test_parser_guard_fixture.hpp"

// Inspect side effects at the actual abort, including when the signal
// harness executes the call in a child with its own address space.
namespace
{
template <typename Operation, typename Check>
int32_t argument_guard(uint8_t expected, const char *entry, const char *delegate,
    Operation operation, Check check)
{
    static thread_local Check *observe;
    static thread_local const char *receiver;
    static thread_local const char *argument;
    static thread_local uint8_t target;
    static thread_local int32_t output;
    int32_t descriptors[2];
    FT_ASSERT_EQ(0, pipe(descriptors));
    observe = &check;
    receiver = entry;
    argument = delegate;
    target = expected;
    output = descriptors[1];
    const auto previous = g_errno_lifecycle_observer;
    g_errno_lifecycle_observer = [](uint8_t state, const char *method, const char *reason) noexcept
    {
        const char matched = state == target && method && reason
            && (std::strncmp(method, receiver, std::strlen(receiver)) == 0
                || std::strncmp(method, argument, std::strlen(argument)) == 0)
            && (std::strstr(reason, "uninitialised") || std::strstr(reason, "destroyed")
                || (state == FT_CLASS_STATE_UNINITIALISED && std::strstr(reason, "not initialised"))
                || (state == FT_CLASS_STATE_INITIALISED && (std::strstr(reason, "initialised instance")
                    || std::strstr(reason, "already initialised"))))
            && (*observe)();
        (void)write(output, &matched, 1);
    };
    const auto aborted = test_guard_abort(operation);
    g_errno_lifecycle_observer = previous;
    observe = ft_nullptr;
    (void)close(descriptors[1]);
    char result[2]{};
    const auto count = read(descriptors[0], result, sizeof(result));
    (void)close(descriptors[0]);
    return (aborted == 1 && count == 1 && result[0] == 1);
}
}
