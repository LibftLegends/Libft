#include "../test_internal.hpp"
#include "../../Modules/RNG/rng_stream.hpp"
#include "../../Modules/RNG/rng_internal.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

namespace
{
int32_t same_draw(rng_stream &first, rng_stream &second)
{
    const auto left = first.random_int();
    const auto right = second.random_int();
    return (left.key == FT_ERR_SUCCESS && right.key == FT_ERR_SUCCESS
        && left.value == right.value);
}
}

// RGS-L01
FT_TEST(test_rng_stream_transition_destroy_u)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT(!stream.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, stream.state_for_validation());
    return (1);
}

// RGS-L02
FT_TEST(test_rng_stream_transition_destroy_i)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT(!stream.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream.state_for_validation());
    return (1);
}

// RGS-L03
FT_TEST(test_rng_stream_transition_destroy_d)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT(!stream.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream.state_for_validation());
    return (1);
}

// RGS-L04
FT_TEST(test_rng_stream_transition_fresh_snapshot)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream.state_for_validation());
    FT_ASSERT_EQ(1, same_draw(stream, peer));
    return (1);
}

// RGS-L12
FT_TEST(test_rng_stream_transition_copy_destroyed_to_u)
{
    rng_stream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(!target.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.state_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.state_for_validation());
    return (1);
}

// RGS-L13
FT_TEST(test_rng_stream_transition_copy_destroyed_to_i)
{
    rng_stream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(!target.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.state_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.state_for_validation());
    return (1);
}

// RGS-L14
FT_TEST(test_rng_stream_transition_copy_destroyed_to_d)
{
    rng_stream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(!target.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.state_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.state_for_validation());
    return (1);
}

// RGS-L15
FT_TEST(test_rng_stream_transition_rvalue_destroyed_to_u)
{
    rng_stream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(!target.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.state_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.state_for_validation());
    return (1);
}

// RGS-L16
FT_TEST(test_rng_stream_transition_rvalue_destroyed_to_i)
{
    rng_stream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(!target.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.state_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.state_for_validation());
    return (1);
}

// RGS-L17
FT_TEST(test_rng_stream_transition_rvalue_destroyed_to_d)
{
    rng_stream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(!target.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.state_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.state_for_validation());
    return (1);
}

// RGS-L18
FT_TEST(test_rng_stream_transition_copy_live_to_i)
{
    rng_stream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.reseed(9073U));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(9073U));
    FT_ASSERT_EQ(1, same_draw(source, peer));
    auto *mutex = source.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(!target.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source.state_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target.state_for_validation());
    FT_ASSERT(source.get_mutex_for_validation() == mutex);
    FT_ASSERT_EQ(1, same_draw(target, source));
    return (1);
}

// RGS-L19
FT_TEST(test_rng_stream_transition_copy_live_to_d)
{
    rng_stream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.reseed(9073U));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(9073U));
    FT_ASSERT_EQ(1, same_draw(source, peer));
    auto *mutex = source.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(!target.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source.state_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target.state_for_validation());
    FT_ASSERT(source.get_mutex_for_validation() == mutex);
    FT_ASSERT_EQ(1, same_draw(target, source));
    return (1);
}

// RGS-L20
FT_TEST(test_rng_stream_transition_rvalue_live_to_i)
{
    rng_stream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.reseed(9073U));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(9073U));
    FT_ASSERT_EQ(1, same_draw(source, peer));
    auto *mutex = source.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(!target.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source.state_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target.state_for_validation());
    FT_ASSERT(source.get_mutex_for_validation() == mutex);
    FT_ASSERT_EQ(1, same_draw(target, peer));
    return (1);
}

// RGS-L21
FT_TEST(test_rng_stream_transition_rvalue_live_to_d)
{
    rng_stream source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.reseed(9073U));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(9073U));
    FT_ASSERT_EQ(1, same_draw(source, peer));
    auto *mutex = source.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(!target.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source.state_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target.state_for_validation());
    FT_ASSERT(source.get_mutex_for_validation() == mutex);
    FT_ASSERT_EQ(1, same_draw(target, peer));
    return (1);
}

// RGS-L22
FT_TEST(test_rng_stream_transition_self_copy_live)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    auto *mutex = stream.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(9073U));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(9073U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(stream));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream.state_for_validation());
    FT_ASSERT(stream.get_mutex_for_validation() == mutex);
    FT_ASSERT_EQ(1, same_draw(stream, peer));
    return (1);
}

// RGS-L23
FT_TEST(test_rng_stream_transition_self_rvalue_live)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    auto *mutex = stream.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(9073U));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(9073U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(ft_move(stream)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream.state_for_validation());
    FT_ASSERT(stream.get_mutex_for_validation() == mutex);
    FT_ASSERT_EQ(1, same_draw(stream, peer));
    return (1);
}

// RGS-L24
FT_TEST(test_rng_stream_transition_self_copy_destroyed)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(stream));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream.state_for_validation());
    return (1);
}

// RGS-L25
FT_TEST(test_rng_stream_transition_self_rvalue_destroyed)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(ft_move(stream)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream.state_for_validation());
    return (1);
}

// RGS-L28
FT_TEST(test_rng_stream_transition_copy_lock_failure)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    auto *mutex = stream.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(9073U));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(9073U));
    rng_stream target;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = target.initialize(stream);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(!target.get_mutex_for_validation());
    FT_ASSERT(stream.get_mutex_for_validation() == mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.state_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream.state_for_validation());
    FT_ASSERT_EQ(1, same_draw(stream, peer));
    return (1);
}

// RGS-L29
FT_TEST(test_rng_stream_transition_rvalue_lock_failure)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    auto *mutex = stream.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(9073U));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(9073U));
    rng_stream target;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = target.initialize(ft_move(stream));
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(!target.get_mutex_for_validation());
    FT_ASSERT(stream.get_mutex_for_validation() == mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.state_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream.state_for_validation());
    FT_ASSERT_EQ(1, same_draw(stream, peer));
    return (1);
}

// RGS-L30
FT_TEST(test_rng_stream_transition_repeat_enable)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    auto *mutex = stream.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT(stream.get_mutex_for_validation() == mutex);
    return (1);
}

// RGS-L31
FT_TEST(test_rng_stream_transition_repeat_disable)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.disable_thread_safety());
    FT_ASSERT(!stream.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream.state_for_validation());
    return (1);
}

// RGS-F01
FT_TEST(test_rng_stream_transition_small_poisson_lock_failure)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    auto *mutex = stream.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(9073U));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(9073U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex->lock());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = stream.random_poisson(3.0);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const ft_bool held = mutex->lockState();
    const auto released = mutex->unlock();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT_EQ(0, result.value);
    FT_ASSERT(held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, released);
    FT_ASSERT(!mutex->lockState());
    FT_ASSERT_EQ(1, same_draw(stream, peer));
    return (1);
}

// RGS-F02
FT_TEST(test_rng_stream_transition_gamma_lock_failure)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    auto *mutex = stream.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(9073U));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(9073U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex->lock());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = stream.random_gamma(2.0f, 3.0f);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const ft_bool held = mutex->lockState();
    const auto released = mutex->unlock();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT_EQ(0, result.value);
    FT_ASSERT(held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, released);
    FT_ASSERT(!mutex->lockState());
    FT_ASSERT_EQ(1, same_draw(stream, peer));
    return (1);
}

// RGS-F03
FT_TEST(test_rng_stream_transition_beta_lock_failure)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    auto *mutex = stream.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(9073U));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(9073U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex->lock());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = stream.random_beta(2.0f, 3.0f);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const ft_bool held = mutex->lockState();
    const auto released = mutex->unlock();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT_EQ(0, result.value);
    FT_ASSERT(held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, released);
    FT_ASSERT(!mutex->lockState());
    FT_ASSERT_EQ(1, same_draw(stream, peer));
    return (1);
}

// RGS-F04
FT_TEST(test_rng_stream_transition_chi_lock_failure)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    auto *mutex = stream.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(9073U));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(9073U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex->lock());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = stream.random_chi_squared(4.0f);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const ft_bool held = mutex->lockState();
    const auto released = mutex->unlock();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT_EQ(0, result.value);
    FT_ASSERT(held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, released);
    FT_ASSERT(!mutex->lockState());
    FT_ASSERT_EQ(1, same_draw(stream, peer));
    return (1);
}

// RGS-F05
FT_TEST(test_rng_stream_transition_large_poisson_lock_failure)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    auto *mutex = stream.get_mutex_for_validation();
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.reseed(9073U));
    rng_stream peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.reseed(9073U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex->lock());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = stream.random_poisson(20.0);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const ft_bool held = mutex->lockState();
    const auto released = mutex->unlock();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT_EQ(0, result.value);
    FT_ASSERT(held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, released);
    FT_ASSERT(!mutex->lockState());
    FT_ASSERT_EQ(1, same_draw(stream, peer));
    return (1);
}

// RGS-F06
FT_TEST(test_rng_stream_transition_native_backing_retry)
{
    rng_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = stream.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!stream.get_mutex_for_validation());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream.state_for_validation());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT(stream.get_mutex_for_validation() != ft_nullptr);
    return (1);
}
