#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/math.hpp"
#include "test_math_lock_trace.hpp"
#include <cmath>

#include "../../Modules/Template/move.hpp"
#include "../../Modules/Basic/basic.hpp"

// MLAF-01
FT_TEST(test_math_vector2_source_lock_copy)
{
    vector2 source(1, 2);
    vector2 destination(-1, -2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.initialize(source);
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source.get_x());
    FT_ASSERT_DOUBLE_EQ(2, source.get_y());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination.get_x());
    FT_ASSERT_DOUBLE_EQ(2, destination.get_y());
    return (1);
}

// MLAF-02
FT_TEST(test_math_vector2_source_lock_move)
{
    vector2 source(1, 2);
    vector2 destination(-1, -2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.move(source);
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source.get_x());
    FT_ASSERT_DOUBLE_EQ(2, source.get_y());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination.get_x());
    FT_ASSERT_DOUBLE_EQ(2, destination.get_y());
    return (1);
}

// MLAF-03
FT_TEST(test_math_vector2_source_lock_rvalue)
{
    vector2 source(1, 2);
    vector2 destination(-1, -2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.initialize(ft_move(source));
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source.get_x());
    FT_ASSERT_DOUBLE_EQ(2, source.get_y());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination.get_x());
    FT_ASSERT_DOUBLE_EQ(2, destination.get_y());
    return (1);
}

// MLAF-04
FT_TEST(test_math_vector3_source_lock_copy)
{
    vector3 source(1, 2, 3);
    vector3 destination(-1, -2, -3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.initialize(source);
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source.get_x());
    FT_ASSERT_DOUBLE_EQ(2, source.get_y());
    FT_ASSERT_DOUBLE_EQ(3, source.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination.get_x());
    FT_ASSERT_DOUBLE_EQ(2, destination.get_y());
    FT_ASSERT_DOUBLE_EQ(3, destination.get_z());
    return (1);
}

// MLAF-05
FT_TEST(test_math_vector3_source_lock_move)
{
    vector3 source(1, 2, 3);
    vector3 destination(-1, -2, -3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.move(source);
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source.get_x());
    FT_ASSERT_DOUBLE_EQ(2, source.get_y());
    FT_ASSERT_DOUBLE_EQ(3, source.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination.get_x());
    FT_ASSERT_DOUBLE_EQ(2, destination.get_y());
    FT_ASSERT_DOUBLE_EQ(3, destination.get_z());
    return (1);
}

// MLAF-06
FT_TEST(test_math_vector3_source_lock_rvalue)
{
    vector3 source(1, 2, 3);
    vector3 destination(-1, -2, -3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.initialize(ft_move(source));
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source.get_x());
    FT_ASSERT_DOUBLE_EQ(2, source.get_y());
    FT_ASSERT_DOUBLE_EQ(3, source.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination.get_x());
    FT_ASSERT_DOUBLE_EQ(2, destination.get_y());
    FT_ASSERT_DOUBLE_EQ(3, destination.get_z());
    return (1);
}

// MLAF-07
FT_TEST(test_math_vector4_source_lock_copy)
{
    vector4 source(1, 2, 3, 4);
    vector4 destination(-1, -2, -3, -4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.initialize(source);
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source.get_x());
    FT_ASSERT_DOUBLE_EQ(2, source.get_y());
    FT_ASSERT_DOUBLE_EQ(3, source.get_z());
    FT_ASSERT_DOUBLE_EQ(4, source.get_w());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination.get_x());
    FT_ASSERT_DOUBLE_EQ(2, destination.get_y());
    FT_ASSERT_DOUBLE_EQ(3, destination.get_z());
    FT_ASSERT_DOUBLE_EQ(4, destination.get_w());
    return (1);
}

// MLAF-08
FT_TEST(test_math_vector4_source_lock_move)
{
    vector4 source(1, 2, 3, 4);
    vector4 destination(-1, -2, -3, -4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.move(source);
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source.get_x());
    FT_ASSERT_DOUBLE_EQ(2, source.get_y());
    FT_ASSERT_DOUBLE_EQ(3, source.get_z());
    FT_ASSERT_DOUBLE_EQ(4, source.get_w());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination.get_x());
    FT_ASSERT_DOUBLE_EQ(2, destination.get_y());
    FT_ASSERT_DOUBLE_EQ(3, destination.get_z());
    FT_ASSERT_DOUBLE_EQ(4, destination.get_w());
    return (1);
}

// MLAF-09
FT_TEST(test_math_vector4_source_lock_rvalue)
{
    vector4 source(1, 2, 3, 4);
    vector4 destination(-1, -2, -3, -4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.initialize(ft_move(source));
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source.get_x());
    FT_ASSERT_DOUBLE_EQ(2, source.get_y());
    FT_ASSERT_DOUBLE_EQ(3, source.get_z());
    FT_ASSERT_DOUBLE_EQ(4, source.get_w());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination.get_x());
    FT_ASSERT_DOUBLE_EQ(2, destination.get_y());
    FT_ASSERT_DOUBLE_EQ(3, destination.get_z());
    FT_ASSERT_DOUBLE_EQ(4, destination.get_w());
    return (1);
}

// MLAF-10
FT_TEST(test_math_matrix2_source_lock_copy)
{
    matrix2 source(1, 2, 3, 4);
    matrix2 destination(-1, -2, -3, -4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.initialize(source);
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(2, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(3, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(4, source._m[1][1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(2, destination._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(3, destination._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(4, destination._m[1][1]);
    return (1);
}

// MLAF-11
FT_TEST(test_math_matrix2_source_lock_move)
{
    matrix2 source(1, 2, 3, 4);
    matrix2 destination(-1, -2, -3, -4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.move(source);
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(2, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(3, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(4, source._m[1][1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(2, destination._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(3, destination._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(4, destination._m[1][1]);
    return (1);
}

// MLAF-12
FT_TEST(test_math_matrix2_source_lock_rvalue)
{
    matrix2 source(1, 2, 3, 4);
    matrix2 destination(-1, -2, -3, -4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.initialize(ft_move(source));
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(2, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(3, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(4, source._m[1][1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(2, destination._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(3, destination._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(4, destination._m[1][1]);
    return (1);
}

// MLAF-13
FT_TEST(test_math_matrix3_source_lock_copy)
{
    matrix3 source(1, 2, 3, 4, 5, 6, 7, 8, 9);
    matrix3 destination(-1, -2, -3, -4, -5, -6, -7, -8, -9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.initialize(source);
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(2, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(3, source._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(4, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(5, source._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(6, source._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(7, source._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(8, source._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(9, source._m[2][2]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(2, destination._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(3, destination._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(4, destination._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(5, destination._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(6, destination._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(7, destination._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(8, destination._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(9, destination._m[2][2]);
    return (1);
}

// MLAF-14
FT_TEST(test_math_matrix3_source_lock_move)
{
    matrix3 source(1, 2, 3, 4, 5, 6, 7, 8, 9);
    matrix3 destination(-1, -2, -3, -4, -5, -6, -7, -8, -9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.move(source);
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(2, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(3, source._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(4, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(5, source._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(6, source._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(7, source._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(8, source._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(9, source._m[2][2]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(2, destination._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(3, destination._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(4, destination._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(5, destination._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(6, destination._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(7, destination._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(8, destination._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(9, destination._m[2][2]);
    return (1);
}

// MLAF-15
FT_TEST(test_math_matrix3_source_lock_rvalue)
{
    matrix3 source(1, 2, 3, 4, 5, 6, 7, 8, 9);
    matrix3 destination(-1, -2, -3, -4, -5, -6, -7, -8, -9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.initialize(ft_move(source));
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(2, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(3, source._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(4, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(5, source._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(6, source._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(7, source._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(8, source._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(9, source._m[2][2]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(2, destination._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(3, destination._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(4, destination._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(5, destination._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(6, destination._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(7, destination._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(8, destination._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(9, destination._m[2][2]);
    return (1);
}

// MLAF-18
FT_TEST(test_math_matrix4_source_lock_rvalue)
{
    matrix4 source(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
    matrix4 destination(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.initialize(ft_move(source));
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(2, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(3, source._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(4, source._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(5, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6, source._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(7, source._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(8, source._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(9, source._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(10, source._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(11, source._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(12, source._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(13, source._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(14, source._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(15, source._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(16, source._m[3][3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(2, destination._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(3, destination._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(4, destination._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(5, destination._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6, destination._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(7, destination._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(8, destination._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(9, destination._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(10, destination._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(11, destination._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(12, destination._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(13, destination._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(14, destination._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(15, destination._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(16, destination._m[3][3]);
    return (1);
}

// MLAF-19
FT_TEST(test_math_quaternion_source_lock_copy)
{
    quaternion source(1, 2, 3, 4);
    quaternion destination(-1, -2, -3, -4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.initialize(source);
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source.get_w());
    FT_ASSERT_DOUBLE_EQ(2, source.get_x());
    FT_ASSERT_DOUBLE_EQ(3, source.get_y());
    FT_ASSERT_DOUBLE_EQ(4, source.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination.get_w());
    FT_ASSERT_DOUBLE_EQ(2, destination.get_x());
    FT_ASSERT_DOUBLE_EQ(3, destination.get_y());
    FT_ASSERT_DOUBLE_EQ(4, destination.get_z());
    return (1);
}

// MLAF-20
FT_TEST(test_math_quaternion_source_lock_move)
{
    quaternion source(1, 2, 3, 4);
    quaternion destination(-1, -2, -3, -4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.move(source);
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source.get_w());
    FT_ASSERT_DOUBLE_EQ(2, source.get_x());
    FT_ASSERT_DOUBLE_EQ(3, source.get_y());
    FT_ASSERT_DOUBLE_EQ(4, source.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination.get_w());
    FT_ASSERT_DOUBLE_EQ(2, destination.get_x());
    FT_ASSERT_DOUBLE_EQ(3, destination.get_y());
    FT_ASSERT_DOUBLE_EQ(4, destination.get_z());
    return (1);
}

// MLAF-21
FT_TEST(test_math_quaternion_source_lock_rvalue)
{
    quaternion source(1, 2, 3, 4);
    quaternion destination(-1, -2, -3, -4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = destination.initialize(ft_move(source));
    trace.stop();
    const auto diagnostic = destination.get_error();
    const char *message = destination.get_error_str();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, diagnostic);
    FT_ASSERT(message && !ft_strcmp(message, ft_strerror(FT_ERR_INTERNAL)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && !mutex->_lock_depth.load());
    FT_ASSERT_DOUBLE_EQ(1, source.get_w());
    FT_ASSERT_DOUBLE_EQ(2, source.get_x());
    FT_ASSERT_DOUBLE_EQ(3, source.get_y());
    FT_ASSERT_DOUBLE_EQ(4, source.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1, destination.get_w());
    FT_ASSERT_DOUBLE_EQ(2, destination.get_x());
    FT_ASSERT_DOUBLE_EQ(3, destination.get_y());
    FT_ASSERT_DOUBLE_EQ(4, destination.get_z());
    return (1);
}
