#ifndef TEST_CMP_WATCH_FIXTURE_HPP
# define TEST_CMP_WATCH_FIXTURE_HPP

#include "../test_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Compatebility/compatebility_file_watch.hpp"
#include "../../Modules/Compatebility/compatebility_file_watch_test_hooks.hpp"
#include "../../Modules/Errno/errno.hpp"

namespace
{
struct native_watch : filesystem_fixture
{
    cmp_watch_native_calls saved = g_cmp_watch_native;
    cmp_file_watch_context *context = ft_nullptr;
    cmp_file_watch_event event{};
    char history[320] = {};
    ft_bool valid = FT_TRUE;
    ft_bool waiting = FT_FALSE;

    void record(const char *action)
    {
        const ft_size_t used = std::strlen(history);
        if (used + std::strlen(action) + 2U > sizeof(history))
        {
            valid = FT_FALSE;
            return ;
        }
        if (used)
            history[used] = ' ';
        std::strcpy(history + std::strlen(history), action);
        return ;
    }

    ft_bool prepare()
    {
        if (!create())
            return (FT_FALSE);
        context = cmp_file_watch_create();
        return (context != ft_nullptr);
    }

    ft_bool receive()
    {
        event.event_type = FILE_WATCH_EVENT_DELETE;
        event.has_name = FT_TRUE;
        std::memset(event.name, '!', sizeof(event.name));
        waiting = FT_TRUE;
        const ft_bool delivered = cmp_file_watch_wait_event(context, &event);
        waiting = FT_FALSE;
        return (delivered);
    }

    ft_bool untouched() const
    {
        ft_size_t i = 0;
        while (i < sizeof(event.name))
        {
            if (event.name[i] != '!')
                return (FT_FALSE);
            ++i;
        }
        return (event.event_type == FILE_WATCH_EVENT_DELETE && event.has_name);
    }

    ft_bool sequence(const char *expected) const
    {
        if (!valid || std::strcmp(expected, history) != 0)
        {
            ft_test_fail(history, __FILE__, __LINE__);
            return (FT_FALSE);
        }
        return (FT_TRUE);
    }

    void finish()
    {
        if (context)
        {
            cmp_file_watch_destroy(context);
            context = ft_nullptr;
        }
        g_cmp_watch_native = saved;
        return ;
    }
};
}
#endif
