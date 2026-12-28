#pragma once
#ifdef LIBFT_TEST_BUILD
namespace application_service_test
{
enum stage
{
    encode_token,
    session_clock,
    session_key,
    audit_value,
    session_commit,
    signal_commit,
    signal_message,
    signal_consume,
    failure_clock
};
inline thread_local void (*observe)(stage, ft_size_t) = ft_nullptr;
inline thread_local ft_bool fail_entropy = FT_FALSE;
inline thread_local int32_t entropy_calls = 0;
inline thread_local void (*wipe)(ft_size_t) = ft_nullptr;
inline thread_local void (*before_settings_copy)() = ft_nullptr;
inline thread_local void (*before_store_copy)() = ft_nullptr;
}
#endif
