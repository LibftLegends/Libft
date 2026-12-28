#pragma once
#ifdef LIBFT_TEST_BUILD
namespace api_signing_test
{
enum class step
{
    mac,
    signature,
    scratch,
    commit,
    reserve,
    entry,
    key,
    value,
    normalize,
    base,
    secret,
    oauth_mac,
    encoded,
    output
};
inline thread_local void (*observe)(step, ft_size_t) = ft_nullptr;
inline void mark(step stage, ft_size_t entries = 0)
{
    if (observe)
        observe(stage, entries);
}
}
#endif
