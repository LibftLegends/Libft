#define pt_thread_create capture_async_create
#define pt_thread_detach capture_async_detach
#define pt_async captured_async
#include "../../Modules/PThread/pthread.hpp"
#undef pt_async
#undef pt_thread_detach
#undef pt_thread_create
#include "../test_internal.hpp"
#include "../../Modules/Template/promise.hpp"
#include "test_parser_argument_fixture.hpp"
#include <memory>
#include <cerrno>

namespace
{
struct submission
{
    int32_t attempts{};
    int32_t callbacks{};
    int32_t releases{};
    ft_bool fail{};
    ft_bool published{};
    ft_promise<int32_t> result;
};
thread_local submission *active{};

struct tracked_release
{
    void operator()(submission *state) const
    {
        ++state->releases;
        if (!state->fail)
            state->published = state->result.is_ready();
        return ;
    }
};

int32_t submit(submission &state)
{
    active = &state;
    std::unique_ptr<submission, tracked_release> token(&state);
    const auto status = captured_async(state.result, [resource = ft_move(token)]()
    {
        ++resource->callbacks;
        return (37);
    });
    active = ft_nullptr;
    return (status);
}
}

int capture_async_create(pthread_t *thread, const pthread_attr_t *,
    void *(*run)(void *), void *payload)
{
    ++active->attempts;
    if (active->fail)
        return (EAGAIN);
    *thread = pthread_self();
    (void)run(payload);
    return (0);
}

int capture_async_detach(pthread_t)
{
    return (0);
}

// PTU-23
FT_TEST(test_pthread_async_create_error)
{
    submission state;
    state.fail = FT_TRUE;
    FT_ASSERT_EQ(EAGAIN, submit(state));
    FT_ASSERT_EQ(1, state.attempts);
    FT_ASSERT_EQ(0, state.callbacks);
    FT_ASSERT_EQ(1, state.releases);
    FT_ASSERT(!state.result.is_ready());
    return (1);
}

// PTU-24
FT_TEST(test_pthread_async_release_after_publish)
{
    submission state;
    FT_ASSERT_EQ(0, submit(state));
    FT_ASSERT_EQ(1, state.attempts);
    FT_ASSERT_EQ(1, state.callbacks);
    FT_ASSERT_EQ(1, state.releases);
    FT_ASSERT(state.published);
    FT_ASSERT_EQ(37, state.result.get());
    return (1);
}

// PTH-ARG-09D
FT_TEST(test_pthread_async_destroyed_promise)
{
    submission state;
    state.fail = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, state.result.destroy());
    const auto aborted = argument_guard(FT_CLASS_STATE_DESTROYED, "pt_async", "ft_promise", [&]()
    {
        active = &state;
    (void)captured_async(state.result, [&]()
        {
            ++state.callbacks;
            return (37);
        });
        return ;
    }, [&]()
    {
        return (state.attempts == 0 && state.callbacks == 0);
    });
    active = ft_nullptr;
FT_ASSERT_EQ(1, aborted);
    return (1);
}
