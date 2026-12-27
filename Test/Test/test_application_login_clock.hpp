#ifndef TEST_APPLICATION_LOGIN_CLOCK_HPP
# define TEST_APPLICATION_LOGIN_CLOCK_HPP

# include "../../Modules/Time/time.hpp"
# include <chrono>

// A one-second token must not expire just because a file write crossed a wall-clock second.
struct application_login_clock
{
    inline static thread_local std::chrono::system_clock::time_point current;

    static std::chrono::system_clock::time_point now()
    {
        return (current);
    }

    application_login_clock()
    {
        current = std::chrono::system_clock::now();
        time_set_clock_now_hook(now);
    }

    ~application_login_clock()
    {
        time_reset_clock_now_hook();
    }

    void advance_seconds(int32_t seconds)
    {
        current += std::chrono::seconds(seconds);
        return ;
    }
};

#endif
