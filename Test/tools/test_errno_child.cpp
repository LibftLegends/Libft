#include "../../Modules/Errno/errno_internal.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include <cerrno>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#ifdef LIBFT_TEST_BUILD
# error "Errno diagnostics require the release build"
#endif

static void observed_abort(int32_t)
{
    std::_Exit(83);
}

int32_t main(int32_t argc, char **argv)
{
    if (argc != 2)
        return (2);
    const char *mode = argv[1];
    if (std::strcmp(mode, "control") == 0)
    {
        std::fputs("ready\n", stderr);
        return (0);
    }
    if (std::strcmp(mode, "ERR-O-01") == 0)
    {
        errno = 0;
        ft_exit(ft_nullptr, 37);
    }
    else if (std::strcmp(mode, "ERR-O-03b") == 0)
    {
        errno = 0;
        ft_exit("fixture", 38);
    }
    else if (std::strcmp(mode, "ERR-O-03c") == 0)
    {
        errno = ENOENT;
        ft_exit(ft_nullptr, 39);
    }
    else if (std::strcmp(mode, "ERR-O-03d") == 0)
    {
        errno = ENOENT;
        ft_exit("fixture", 40);
    }
    else if (std::signal(SIGABRT, observed_abort) == SIG_ERR)
        return (3);
    else if (std::strcmp(mode, "ERD-L01") == 0)
        errno_abort_lifecycle(0, "audit::explicit", "fixture reason");
    else if (std::strcmp(mode, "ERD-L02") == 0)
        errno_abort_lifecycle(0, ft_nullptr, "fixture reason");
    else if (std::strcmp(mode, "ERD-L03") == 0)
        errno_abort_lifecycle(0, "audit::explicit", ft_nullptr);
    else if (std::strcmp(mode, "ERD-L04") == 0)
        errno_abort_lifecycle(UINT8_MAX, "audit::explicit", "fixture reason");
    else if (std::strcmp(mode, "ERD-L05") == 0)
        errno_abort_if_uninitialised_or_destroyed(FT_CLASS_STATE_UNINITIALISED,
            "audit::common");
    else if (std::strcmp(mode, "ERD-L06") == 0)
        errno_abort_if_uninitialised_or_destroyed(FT_CLASS_STATE_DESTROYED,
            "audit::common");
    else if (std::strcmp(mode, "ERD-L07") == 0)
        errno_abort_if_uninitialised(FT_CLASS_STATE_UNINITIALISED,
            "audit::uninitialised_only");
    else
        return (4);
    return (5);
}
