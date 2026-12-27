#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>
#include "../../Modules/Compatebility/compatebility_service_test_hooks.hpp"
#include "../../Modules/System_utils/system_utils_service_test_hooks.hpp"
#include <csignal>

namespace
{
volatile std::sig_atomic_t delivered = 0;
volatile std::sig_atomic_t replaced = 0;
volatile std::sig_atomic_t correct_context = 0;
int32_t cookie = 0;

static void receive_signal(int32_t number, void *context)
{
    delivered = number;
    correct_context = context == &cookie;
    return ;
}

static void previous_callback(int32_t number, void *)
{
    replaced = number;
    return ;
}

struct signal_fixture
{
    cmp_service_native_calls saved = g_cmp_service_native;
    inline static thread_local signal_fixture *active = ft_nullptr;
    ft_bool fail_term = FT_FALSE;
    ft_bool fail_console = FT_FALSE;
    ft_bool valid = FT_TRUE;
    int32_t installs = 0;
    int32_t restores = 0;
    int32_t console_calls = 0;

    static ft_bool observe(int number, ft_bool restore)
    {
        signal_fixture &p = *active;
        if (number != SIGINT && number != SIGTERM)
            return (FT_FALSE);
        if (restore)
        {
            ++p.restores;
            return (FT_FALSE);
        }
        ++p.installs;
        if (number == SIGINT)
            p.valid = p.valid && p.installs == 1;
        else
            p.valid = p.valid && p.installs == 2;
        return (number == SIGTERM && p.fail_term);
    }

#if defined(_WIN32) || defined(_WIN64)
    using disposition = void (*)(int);
    disposition interrupt = SIG_ERR;
    disposition terminate = SIG_ERR;

    static disposition install(int number, disposition handler) noexcept
    {
        if (observe(number, handler == SIG_IGN))
            return (SIG_ERR);
        return (std::signal(number, handler));
    }

    static BOOL WINAPI console(PHANDLER_ROUTINE handler, BOOL add)
    {
        if (add)
        {
            ++active->console_calls;
            active->valid = active->valid && handler && active->installs == 2;
            if (active->fail_console)
                return (FALSE);
        }
        return (SetConsoleCtrlHandler(handler, add));
    }

    ft_bool restored()
    {
        const auto first = std::signal(SIGINT, SIG_IGN);
        const auto second = std::signal(SIGTERM, SIG_IGN);
        return (first == SIG_IGN && second == SIG_IGN);
    }
#else
    struct sigaction interrupt = {};
    struct sigaction terminate = {};
    ft_bool int_saved = FT_FALSE;
    ft_bool term_saved = FT_FALSE;

    static int install(int number, const struct sigaction *action, struct sigaction *old) noexcept
    {
        if (observe(number, action && action->sa_handler == SIG_IGN))
            return (-1);
        return (::sigaction(number, action, old));
    }

    ft_bool restored()
    {
        struct sigaction first = {};
        struct sigaction second = {};
        return (::sigaction(SIGINT, ft_nullptr, &first) == 0
            && ::sigaction(SIGTERM, ft_nullptr, &second) == 0
            && first.sa_handler == SIG_IGN && second.sa_handler == SIG_IGN);
    }
#endif

    ft_bool begin()
    {
        cmp_service_clear_signal_handlers();
        delivered = 0;
        replaced = 0;
        correct_context = 0;
        active = this;
#if defined(_WIN32) || defined(_WIN64)
        interrupt = std::signal(SIGINT, SIG_IGN);
        terminate = std::signal(SIGTERM, SIG_IGN);
        if (interrupt == SIG_ERR || terminate == SIG_ERR)
            return (FT_FALSE);
        g_cmp_service_native.console = console;
#else
        struct sigaction ignore = {};
        ignore.sa_handler = SIG_IGN;
        sigemptyset(&ignore.sa_mask);
        int_saved = ::sigaction(SIGINT, &ignore, &interrupt) == 0;
        term_saved = ::sigaction(SIGTERM, &ignore, &terminate) == 0;
        if (!int_saved || !term_saved)
            return (FT_FALSE);
#endif
        g_cmp_service_native.install = install;
        return (FT_TRUE);
    }

    ~signal_fixture()
    {
        g_cmp_service_native = saved;
        cmp_service_clear_signal_handlers();
        active = ft_nullptr;
#if defined(_WIN32) || defined(_WIN64)
        if (interrupt != SIG_ERR)
            std::signal(SIGINT, interrupt);
        if (terminate != SIG_ERR)
            std::signal(SIGTERM, terminate);
#else
        if (int_saved)
            ::sigaction(SIGINT, &interrupt, ft_nullptr);
        if (term_saved)
            ::sigaction(SIGTERM, &terminate, ft_nullptr);
#endif
    }
};
}

// CSV-05
FT_TEST(test_cmp_service_contract_interrupt)
{
    signal_fixture p;
    FT_ASSERT(p.begin());
    FT_ASSERT_EQ(0, cmp_service_install_signal_handlers(receive_signal, &cookie));
    FT_ASSERT_EQ(0, std::raise(SIGINT));
    FT_ASSERT_EQ(SIGINT, delivered);
    return (1);
}

// CSV-06
FT_TEST(test_cmp_service_contract_context)
{
    signal_fixture p;
    FT_ASSERT(p.begin());
    FT_ASSERT_EQ(0, cmp_service_install_signal_handlers(receive_signal, &cookie));
    FT_ASSERT_EQ(0, std::raise(SIGTERM));
    FT_ASSERT_EQ(SIGTERM, delivered);
    FT_ASSERT_EQ(1, correct_context);
    return (1);
}

// CSV-07
FT_TEST(test_cmp_service_contract_restore_interrupt)
{
    signal_fixture p;
    FT_ASSERT(p.begin());
    FT_ASSERT_EQ(0, cmp_service_install_signal_handlers(receive_signal, &cookie));
    cmp_service_clear_signal_handlers();
    FT_ASSERT(p.restored());
    FT_ASSERT(!cmp_service_callback_present_for_test());
    return (1);
}

// CSV-08
FT_TEST(test_cmp_service_contract_replacement)
{
    signal_fixture p;
    FT_ASSERT(p.begin());
    FT_ASSERT_EQ(0, cmp_service_install_signal_handlers(previous_callback, ft_nullptr));
    FT_ASSERT_EQ(0, cmp_service_install_signal_handlers(receive_signal, &cookie));
    FT_ASSERT_EQ(0, std::raise(SIGTERM));
    FT_ASSERT_EQ(0, replaced);
    FT_ASSERT_EQ(SIGTERM, delivered);
    FT_ASSERT_EQ(1, correct_context);
    return (1);
}

// CSV-09
FT_TEST(test_cmp_service_contract_term_rollback)
{
    signal_fixture p;
    FT_ASSERT(p.begin());
    p.fail_term = FT_TRUE;
    FT_ASSERT_EQ(-1, cmp_service_install_signal_handlers(receive_signal, &cookie));
    FT_ASSERT(p.valid && p.installs == 2);
    FT_ASSERT_EQ(1, p.restores);
    FT_ASSERT_EQ(0, p.console_calls);
    FT_ASSERT(p.restored());
    FT_ASSERT(!cmp_service_callback_present_for_test());
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CSV-10
FT_TEST(test_cmp_service_contract_console_rollback)
{
    signal_fixture p;
    FT_ASSERT(p.begin());
    p.fail_console = FT_TRUE;
    FT_ASSERT_EQ(-1, cmp_service_install_signal_handlers(receive_signal, &cookie));
    FT_ASSERT(p.valid && p.installs == 2);
    FT_ASSERT_EQ(2, p.restores);
    FT_ASSERT_EQ(1, p.console_calls);
    FT_ASSERT(p.restored());
    FT_ASSERT(!cmp_service_callback_present_for_test());
    return (1);
}
#endif
