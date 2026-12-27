#ifndef TEST_SYSTEM_UTILS_ENV_FIXTURE_HPP
# define TEST_SYSTEM_UTILS_ENV_FIXTURE_HPP
#include "../test_internal.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "test_cma_failure_injection.hpp"

#include "../../Modules/System_utils/system_utils_env_test_hooks.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Template/move.hpp"
#include <cerrno>
#include <cstring>

struct environment_fixture
{
    inline static thread_local environment_fixture *current = ft_nullptr;
    char data[5][64] = {};
    char *entries[6] = {};
    char changes[8] = {};
    uint32_t calls = 0U;
    uint32_t denied = 0U;
    uint32_t removals = 0U;
    su_environment_probe probe{};
    test_cma_failure_controller memory{};
    t_su_environment_snapshot snapshot;

    environment_fixture()
    {
        current = this;
        probe.entries = entries;
        probe.apply = apply;
        su_environment_probe_for_test = &probe;
    }

    ~environment_fixture()
    {
        su_environment_probe_for_test = ft_nullptr;
        current = ft_nullptr;
        su_environment_snapshot_dispose(&snapshot);
        if (memory.active)
            (void)test_cma_failure_controller_end(memory);
    }

    ft_bool track()
    {
        return (test_cma_failure_controller_initialize(memory) == FT_ERR_SUCCESS
            && test_cma_failure_controller_begin(memory) == FT_ERR_SUCCESS);
    }

    void put(uint32_t index, const char *text)
    {
        if (index >= 5U || std::strlen(text) >= sizeof(data[0]))
            return ;
        std::strcpy(data[index], text);
        entries[index] = data[index];
    }

    static int32_t apply(const char *name, const char *value)
    {
        environment_fixture &fixture = *current;
        if (fixture.calls >= 8U || std::strlen(name) != 1U)
            return (FT_ERR_INTERNAL);
        fixture.changes[fixture.calls++] = name[0];
        if (fixture.calls == fixture.denied)
            return (FT_ERR_IO);
        uint32_t index = 0U;
        while (fixture.entries[index] && fixture.entries[index][0] != name[0])
            ++index;
        if (value == ft_nullptr)
        {
            ++fixture.removals;
            while (fixture.entries[index])
            {
                fixture.entries[index] = fixture.entries[index + 1U];
                ++index;
            }
        }
        else
        {
            if (index >= 5U || std::strlen(value) > 60U)
                return (FT_ERR_INTERNAL);
            char text[64] = {name[0], '='};
            std::strcpy(text + 2, value);
            fixture.put(index, text);
        }
        return (FT_ERR_SUCCESS);
    }

    int32_t capture()
    {
        return (su_environment_snapshot_capture(&snapshot));
    }

    int32_t restore()
    {
        return (su_environment_snapshot_restore(&snapshot));
    }

    ft_bool saved(const char *text)
    {
        return (snapshot.entries.is_initialised() == FT_CLASS_STATE_INITIALISED
            && snapshot.entries.size() == 1U && snapshot.entries[0] == text);
    }
};

#endif
