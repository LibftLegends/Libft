#ifndef TEST_GAME_LIFECYCLE_HELPERS_HPP
#define TEST_GAME_LIFECYCLE_HELPERS_HPP

#include "test_lifecycle_guard_fixture.hpp"

template <typename TypeName, typename Concrete = TypeName>
static int32_t expect_game_lifecycle_sigabrt(void (*operation)(TypeName &))
{
    // Run before initialize(), with a valid C++ object and virtual table.
    Concrete value;
    return (test_guard_abort([&]()
    {
        operation(value);
        return ;
    }));
}

template <typename TypeName>
static int32_t run_game_lifecycle_default(void (*operation)(TypeName &))
{
    TypeName value;

    operation(value);
    return (0);
}

#endif
