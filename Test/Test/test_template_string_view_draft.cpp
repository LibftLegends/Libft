#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/string_view.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cstring>

// TV-L01
FT_TEST(test_template_tv_l01)
{
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.data() == ft_nullptr);
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

// TV-L02
FT_TEST(test_template_tv_l02)
{
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, 0U));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.data() == ft_nullptr);
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

// TV-L03
FT_TEST(test_template_tv_l03)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data, 0U));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.data() == data);
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

// TV-L04
FT_TEST(test_template_tv_l04)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.data() == data);
    FT_ASSERT_EQ(5U, owner.size());
    return (1);
}

// TV-L05
FT_TEST(test_template_tv_l05)
{
    wchar_t data[] = L"view";
    ft_string_view<wchar_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT(owner.data() == data);
    FT_ASSERT_EQ(4U, owner.size());
    return (1);
}

// TV-L06
FT_TEST(test_template_tv_l06)
{
    char data[] = {'q', 0, 'r'};
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data, 3U));
    FT_ASSERT(owner.data() == data);
    FT_ASSERT_EQ(3U, owner.size());
    FT_ASSERT_EQ('r', static_cast<char>(owner[2]));
    return (1);
}

// TV-L07
FT_TEST(test_template_tv_l07)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_string_view::initialize",
        "ft_string_view::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TV-L08
FT_TEST(test_template_tv_l08)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_string_view::initialize(string)",
        "ft_string_view::initialize(string)", [&]() { (void)owner.initialize(data); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TV-L09
FT_TEST(test_template_tv_l09)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_string_view::initialize(string,size)",
        "ft_string_view::initialize(string,size)", [&]() { (void)owner.initialize(data, 3U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TV-L10
FT_TEST(test_template_tv_l10)
{
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// TV-L11
FT_TEST(test_template_tv_l11)
{
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// TV-L12
FT_TEST(test_template_tv_l12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._data && !owner._size && !owner._mutex);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp("abcde", data));
    return (1);
}

// TV-L13
FT_TEST(test_template_tv_l13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        char data[] = "abcde";
        ft_string_view<char> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(owner._mutex);
        ft_size_t index = 0;
        while (index < heap.control.allocation_slots
            && heap.control.allocations[index].memory_pointer != owner._mutex)
            ++index;
        FT_ASSERT(index < heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TV-L14
FT_TEST(test_template_tv_l14)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const char other[] = "ad";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(other));
    FT_ASSERT(owner.data() == other);
    FT_ASSERT_EQ(2U, owner.size());
    return (1);
}

// TV-L15
FT_TEST(test_template_tv_l15)
{
    ft_string_view<char> owner;
    ft_string_view<char> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(ft_nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.data() == ft_nullptr);
    FT_ASSERT_EQ(0U, owner.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// TV-L16
FT_TEST(test_template_tv_l16)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string_view<char> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.data() == data);
    FT_ASSERT_EQ(5U, owner.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// TV-L17
FT_TEST(test_template_tv_l17)
{
    ft_string_view<char> owner;
    ft_string_view<char> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._data && !owner._size && !owner._mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// TV-L18
FT_TEST(test_template_tv_l18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_string_view<char> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._data && !owner._size && !owner._mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// TV-L19
FT_TEST(test_template_tv_l19)
{
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string_view<char> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._data && !owner._size && !owner._mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// TV-L20
FT_TEST(test_template_tv_l20)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto mutex = owner._mutex;
    FT_ASSERT(mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(mutex == owner._mutex);
    FT_ASSERT(owner.data() == data);
    FT_ASSERT_EQ(5U, owner.size());
    return (1);
}

// TV-L21
FT_TEST(test_template_tv_l21)
{
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._data && !owner._size && !owner._mutex);
    return (1);
}

// TV-L22
FT_TEST(test_template_tv_l22)
{
    ft_string_view<char> owner;
    ft_string_view<char> source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string_view::move",
        "ft_string_view::move", [&]() { (void)owner.move(source); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TV-L23
FT_TEST(test_template_tv_l23)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_string_view<char> source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string_view::move",
        "ft_string_view::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._mutex && owner._data == data && owner._size == 5U); }));
    return (1);
}

// TV-L24
FT_TEST(test_template_tv_l24)
{
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string_view<char> source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_string_view::move",
        "ft_string_view::move", [&]() { (void)owner.move(source); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TV-L25
FT_TEST(test_template_tv_l25)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto mutex = owner._mutex;
    FT_ASSERT(mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(mutex == owner._mutex);
    return (1);
}

// TV-L26
FT_TEST(test_template_tv_l26)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(owner.data() == data);
    FT_ASSERT_EQ(5U, owner.size());
    FT_ASSERT(!owner._mutex);
    return (1);
}

// TV-L27
FT_TEST(test_template_tv_l27)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner._mutex);
    return (1);
}

// TV-L28
FT_TEST(test_template_tv_l28)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// TV-L29
FT_TEST(test_template_tv_l29)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    const auto old = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const auto status = owner.enable_thread_safety();
    const bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = old;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// TV-O01
FT_TEST(test_template_tv_o01)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    char saved[] = "xyz";
    ft_string_view<char> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize(saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.substr(2U, 0U, result));
    FT_ASSERT(result.data() == data + 2);
    FT_ASSERT_EQ(0U, result.size());
    return (1);
}

// TV-O02
FT_TEST(test_template_tv_o02)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    char saved[] = "xyz";
    ft_string_view<char> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize(saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.substr(5U, 2U, result));
    FT_ASSERT(result.data() == data + 5);
    FT_ASSERT_EQ(0U, result.size());
    return (1);
}

// TV-O03
FT_TEST(test_template_tv_o03)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    char saved[] = "xyz";
    ft_string_view<char> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize(saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.substr(2U, ft_string_view<char>::npos - 1U, result));
    FT_ASSERT(result.data() == data + 2);
    FT_ASSERT_EQ(3U, result.size());
    return (1);
}

// TV-O04
FT_TEST(test_template_tv_o04)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    char saved[] = "xyz";
    ft_string_view<char> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize(saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.substr(2U, ft_string_view<char>::npos, result));
    FT_ASSERT(result.data() == data + 2);
    FT_ASSERT_EQ(3U, result.size());
    return (1);
}

// TV-O05
FT_TEST(test_template_tv_o05)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    char saved[] = "xyz";
    ft_string_view<char> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize(saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.substr(2U, result));
    FT_ASSERT(result.data() == data + 2);
    FT_ASSERT_EQ(3U, result.size());
    return (1);
}

// TV-O06
FT_TEST(test_template_tv_o06)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    char saved[] = "xyz";
    ft_string_view<char> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize(saved));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.substr(6U, 2U, result));
    FT_ASSERT(result.data() == saved);
    FT_ASSERT_EQ(3U, result.size());
    return (1);
}

// TV-O07
FT_TEST(test_template_tv_o07)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    char saved[] = "xyz";
    ft_string_view<char> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize(saved));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.substr(ft_string_view<char>::npos, 2U, result));
    FT_ASSERT(result.data() == saved);
    FT_ASSERT_EQ(3U, result.size());
    return (1);
}

// TV-O08
FT_TEST(test_template_tv_o08)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto mutex = owner._mutex;
    FT_ASSERT(mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.substr(1U, 3U, owner));
    FT_ASSERT(mutex == owner._mutex);
    FT_ASSERT(owner.data() == data + 1);
    FT_ASSERT_EQ(3U, owner.size());
    return (1);
}

// TV-O09
FT_TEST(test_template_tv_o09)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    auto proxy = owner[2];
    FT_ASSERT_EQ('c', static_cast<char>(proxy));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy.get_error());
    return (1);
}

// TV-O10
FT_TEST(test_template_tv_o10)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    auto proxy = owner[5];
    FT_ASSERT_EQ(0, static_cast<char>(proxy));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, proxy.get_error());
    return (1);
}

// TV-O11
FT_TEST(test_template_tv_o11)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data, 0U));
    auto proxy = owner[0];
    FT_ASSERT_EQ(0, static_cast<char>(proxy));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, proxy.get_error());
    return (1);
}

// TV-O12
FT_TEST(test_template_tv_o12)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    ft_string_view<char> other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(data, 0U));
    FT_ASSERT(other.compare(owner) < 0);
    return (1);
}

// TV-O13
FT_TEST(test_template_tv_o13)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    ft_string_view<char> other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(data, 0U));
    FT_ASSERT(owner.compare(other) > 0);
    return (1);
}

// TV-O14
FT_TEST(test_template_tv_o14)
{
    ft_string_view<wchar_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(L"abc"));
    ft_string_view<wchar_t> other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(L"abd"));
    FT_ASSERT(owner.compare(other) < 0);
    return (1);
}

// TV-O15
FT_TEST(test_template_tv_o15)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto mutex = owner._mutex;
    FT_ASSERT(mutex);
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT(acquired);
    const auto result = owner.compare(owner);
    const auto depth = mutex->_lock_depth.load();
    owner.unlock(acquired);
    FT_ASSERT_EQ(1U, depth);
    FT_ASSERT_EQ(0U, mutex->_lock_depth.load());
    FT_ASSERT_EQ(0, result);
    return (1);
}

// TV-O26
FT_TEST(test_template_tv_o26)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto mutex = owner._mutex;
    FT_ASSERT(mutex);
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT(acquired);
    owner.unlock(FT_FALSE);
    const auto depth = mutex->_lock_depth.load();
    owner.unlock(acquired);
    FT_ASSERT_EQ(1U, depth);
    FT_ASSERT_EQ(0U, mutex->_lock_depth.load());
    return (1);
}

// TV-O16
FT_TEST(test_template_tv_o16)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(!owner.data());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.data() == data);
    FT_ASSERT_EQ(5U, owner.size());
    return (1);
}

// TV-O17
FT_TEST(test_template_tv_o17)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.size());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.data() == data);
    FT_ASSERT_EQ(5U, owner.size());
    return (1);
}

// TV-O18
FT_TEST(test_template_tv_o18)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT(owner.empty());
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.data() == data);
    FT_ASSERT_EQ(5U, owner.size());
    return (1);
}

// TV-O19
FT_TEST(test_template_tv_o19)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        auto proxy = owner[2];
        FT_ASSERT_EQ(0, static_cast<char>(proxy));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, proxy.get_error());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(owner.data() == data);
    FT_ASSERT_EQ(5U, owner.size());
    return (1);
}

// TV-O20
FT_TEST(test_template_tv_o20)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    char saved[] = "xyz";
    ft_string_view<char> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize(saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.compare(result));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    return (1);
}

// TV-O21
FT_TEST(test_template_tv_o21)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    char saved[] = "xyz";
    ft_string_view<char> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize(saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.compare(result));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    return (1);
}

// TV-O22
FT_TEST(test_template_tv_o22)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    char saved[] = "xyz";
    ft_string_view<char> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize(saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.substr(2U, 1U, result));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(result.data() == saved);
    FT_ASSERT_EQ(3U, result.size());
    return (1);
}

// TV-O23
FT_TEST(test_template_tv_o23)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    char saved[] = "xyz";
    ft_string_view<char> result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.initialize(saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.substr(2U, result));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(result.data() == saved);
    FT_ASSERT_EQ(3U, result.size());
    return (1);
}

// TV-O24
FT_TEST(test_template_tv_o24)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT(!acquired);
    return (1);
}

// TV-O25
FT_TEST(test_template_tv_o25)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT(!acquired);
    return (1);
}

// TV-O27
FT_TEST(test_template_tv_o27)
{
    char data[] = "abcde";
    ft_string_view<char> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(data));
    (void)owner[6];
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_INVALID_ARGUMENT), owner.get_error_str()));
    return (1);
}
