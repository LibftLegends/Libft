#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/event_emitter.hpp"
#include "test_parser_dom_fixture.hpp"
#include <thread>
#include <chrono>
#include <cstring>

namespace
{
struct event_key
{
    static inline thread_local int32_t made{};
    static inline thread_local int32_t drops{};
    int32_t n;
    explicit event_key(int32_t id) : n(id) { ++made; }
    event_key(const event_key &other) : n(other.n) { ++made; }
    event_key(event_key &&other) : n(other.n) { ++made; other.n = -1; }
    ~event_key() { ++drops; }
    bool operator==(const event_key &other) const { return (n == other.n); }
};
using registry = ft_event_emitter<event_key, int32_t &>;
void add_one(int32_t &trace) { trace = trace * 10 + 1; }
void add_two(int32_t &trace) { trace = trace * 10 + 2; }

struct dispatch_gate
{
    std::atomic<int32_t> active{};
    std::atomic<int32_t> calls{};
    std::atomic<bool> entered{};
    std::atomic<bool> attempted{};
    std::atomic<bool> failed{};
};
thread_local dispatch_gate *current_gate;
int32_t notify_attempt(const pt_recursive_mutex *mutex)
{
    if (!mutex->_lock_depth.load())
        current_gate->failed.store(true);
    current_gate->attempted.store(true);
    return (FT_ERR_SUCCESS);
}
bool reached(std::atomic<bool> &flag)
{
    const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    while (!flag.load() && std::chrono::steady_clock::now() < limit)
        std::this_thread::yield();
    return (flag.load());
}
void coordinated(dispatch_gate &gate)
{
    if (++gate.active != 1)
        gate.failed.store(true);
    if (++gate.calls == 1)
    {
        gate.entered.store(true);
        if (!reached(gate.attempted))
            gate.failed.store(true);
    }
    --gate.active;
}
}

// EME-L03
FT_TEST(test_template_eme_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// EME-L05
FT_TEST(test_template_eme_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    registry owner(2U);
    const auto made = event_key::made;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(made, event_key::made);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// EME-L06
FT_TEST(test_template_eme_l06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    registry owner(2U);
    const auto made = event_key::made;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT(heap.control.denied_size);
    FT_ASSERT_EQ(made, event_key::made);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(owner.empty());
    return (1);
}

// EME-L07
FT_TEST(test_template_eme_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    registry owner(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// EME-L08
FT_TEST(test_template_eme_l08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = event_key::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(before + 2, event_key::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// EME-L09
FT_TEST(test_template_eme_l09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    const auto before = event_key::drops;
    {
        registry owner(2U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.on(a, add_one);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    }
    FT_ASSERT_EQ(before + 1, event_key::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// EME-L10
FT_TEST(test_template_eme_l10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    const auto before = event_key::drops;
    {
        registry owner(2U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        owner.on(a, add_one);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(before + 1, event_key::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// EME-L11
FT_TEST(test_template_eme_l11)
{
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    event_key a(1);
    int32_t trace = 0;
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(0, trace);
    {
        registry fresh;
        (void)fresh;
    }
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    return (1);
}

// EME-L13
FT_TEST(test_template_eme_l13)
{
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(2U, owner.size());
    int32_t trace = 0;
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, trace);
    return (1);
}

// EME-L14
FT_TEST(test_template_eme_l14)
{
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.empty());
    return (1);
}

// EME-L15
FT_TEST(test_template_eme_l15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    registry owner(1U);
    registry source(4U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(heap.control.request_bytes[0], heap.control.request_bytes[1]);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// EME-L16
FT_TEST(test_template_eme_l16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    registry source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    const auto before = event_key::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 2, event_key::drops);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.empty());
    return (1);
}

// EME-L17
FT_TEST(test_template_eme_l17)
{
    event_key a(1);
    registry source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.is_thread_safe());
    int32_t trace = 0;
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.empty());
    return (1);
}

// EME-L18
FT_TEST(test_template_eme_l18)
{
    event_key a(1);
    registry source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto made = event_key::made;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(made, event_key::made);
    int32_t trace = 0;
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, trace);
    return (1);
}

// EME-L19
FT_TEST(test_template_eme_l19)
{
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    registry source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    source.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    const auto before = event_key::drops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(before + 1, event_key::drops);
    int32_t trace = 0;
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, trace);
    return (1);
}

// EME-L20
FT_TEST(test_template_eme_l20)
{
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// EME-L21
FT_TEST(test_template_eme_l21)
{
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// EME-L22
FT_TEST(test_template_eme_l22)
{
    registry owner(2U);
    registry source(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(owner.empty());
    return (1);
}

// EME-O01
FT_TEST(test_template_eme_o01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    registry owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner.size());
    int32_t trace = 0;
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, trace);
    return (1);
}

// EME-O02
FT_TEST(test_template_eme_o02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    registry owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, owner.size());
    owner.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    int32_t trace = 0;
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, trace);
    return (1);
}

// EME-O03
FT_TEST(test_template_eme_o03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    event_key b(2);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto attempts = heap.control.allocation_attempts;
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    a.n = 2;
    b.n = 1;
    int32_t trace = 0;
    owner.emit(b, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, trace);
    return (1);
}

// EME-O04
FT_TEST(test_template_eme_o04)
{
    event_key a(1);
    event_key b(2);
    registry owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = event_key::drops;
    owner.on(b, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 1, event_key::drops);
    int32_t trace = 0;
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, trace);
    owner.emit(b, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, trace);
    return (1);
}

// EME-O05
FT_TEST(test_template_eme_o05)
{
    event_key a(1);
    event_key b(2);
    event_key c(3);
    registry owner(3U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(b, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(c, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto before = event_key::drops;
    owner.remove_listener(b, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(before + 2, event_key::drops);
    int32_t trace = 0;
    owner.emit(b, trace);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(0, trace);
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, trace);
    owner.emit(c, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, trace);
    return (1);
}

// EME-O06
FT_TEST(test_template_eme_o06)
{
    event_key a(1);
    event_key b(2);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(b, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.remove_listener(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    int32_t trace = 0;
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(0, trace);
    owner.emit(b, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(2, trace);
    return (1);
}

// EME-O07
FT_TEST(test_template_eme_o07)
{
    event_key a(1);
    event_key b(2);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(b, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.remove_listener(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    int32_t trace = 0;
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(0, trace);
    owner.emit(b, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, trace);
    return (1);
}

// EME-O08
FT_TEST(test_template_eme_o08)
{
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.remove_listener(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(owner.empty());
    return (1);
}

// EME-O09
FT_TEST(test_template_eme_o09)
{
    event_key a(1);
    event_key b(2);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    int32_t trace = 0;
    owner.emit(b, trace);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(0, trace);
    return (1);
}

// EME-O10
FT_TEST(test_template_eme_o10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    const auto attempts = heap.control.allocation_attempts;
    const auto before = event_key::drops;
    owner.clear();
    FT_ASSERT_EQ(before + 2, event_key::drops);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    int32_t trace = 0;
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, trace);
    return (1);
}

// EME-O11
FT_TEST(test_template_eme_o11)
{
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.clear();
    FT_ASSERT(owner.is_thread_safe());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    int32_t trace = 0;
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, trace);
    return (1);
}

// EME-O12
FT_TEST(test_template_eme_o12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto before = event_key::drops;
    owner.clear();
    FT_ASSERT_EQ(before + 0, event_key::drops);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// EME-O13
FT_TEST(test_template_eme_o13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    int32_t trace = 0;
    {
        parser_lock_error fault;
        owner.on(a, add_one);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, trace);
    FT_ASSERT_EQ(2U, owner.size());
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, trace);
    return (1);
}

// EME-O14
FT_TEST(test_template_eme_o14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    int32_t trace = 0;
    {
        parser_lock_error fault;
        owner.emit(a, trace);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, trace);
    FT_ASSERT_EQ(2U, owner.size());
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, trace);
    return (1);
}

// EME-O15
FT_TEST(test_template_eme_o15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    int32_t trace = 0;
    {
        parser_lock_error fault;
        owner.remove_listener(a, add_one);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, trace);
    FT_ASSERT_EQ(2U, owner.size());
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, trace);
    return (1);
}

// EME-O16
FT_TEST(test_template_eme_o16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    int32_t trace = 0;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(0U, owner.size());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, trace);
    FT_ASSERT_EQ(2U, owner.size());
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, trace);
    return (1);
}

// EME-O17
FT_TEST(test_template_eme_o17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    int32_t trace = 0;
    {
        parser_lock_error fault;
        FT_ASSERT(owner.empty());

        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, trace);
    FT_ASSERT_EQ(2U, owner.size());
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, trace);
    return (1);
}

// EME-O18
FT_TEST(test_template_eme_o18)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    int32_t trace = 0;
    {
        parser_lock_error fault;
        owner.clear();
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, trace);
    FT_ASSERT_EQ(2U, owner.size());
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, trace);
    return (1);
}

// EME-O19
FT_TEST(test_template_eme_o19)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.on(a, add_two);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    int32_t trace = 0;
    {
        parser_lock_error fault;
        ft_bool acquired = FT_TRUE;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.lock(&acquired));
        FT_ASSERT(!acquired);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    }
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, trace);
    FT_ASSERT_EQ(2U, owner.size());
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, trace);
    return (1);
}

// EME-O20
FT_TEST(test_template_eme_o20)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner.is_thread_safe());
    int32_t trace = 0;
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(1, trace);
    return (1);
}

// EME-O21
FT_TEST(test_template_eme_o21)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    event_key a(1);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// EME-O22
FT_TEST(test_template_eme_o22)
{
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    event_key a(1);
    int32_t trace = 0;
    owner.emit(a, trace);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_error());
    FT_ASSERT_EQ(0, trace);
    FT_ASSERT_EQ(0, std::strcmp(ft_strerror(FT_ERR_NOT_FOUND), owner.get_error_str()));
    return (1);
}

// EME-O23
FT_TEST(test_template_eme_o23)
{
    ft_event_emitter<int32_t, dispatch_gate &> owner;
    dispatch_gate gate;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(3, coordinated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    int32_t first_status = FT_ERR_INTERNAL;
    int32_t second_status = FT_ERR_INTERNAL;
    std::thread first([&]() {
        owner.emit(3, gate);
        first_status = owner.get_error();
    });
    std::thread second([&]() {
        if (!reached(gate.entered))
            return ;
        current_gate = &gate;
        pt_recursive_mutex_attempt_for_test = notify_attempt;
        owner.emit(3, gate);
        second_status = owner.get_error();
        pt_recursive_mutex_attempt_for_test = ft_nullptr;
        current_gate = ft_nullptr;
    });
    first.join();
    second.join();
    FT_ASSERT(!gate.failed.load());
    FT_ASSERT_EQ(2, gate.calls.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second_status);
    return (1);
}

// EME-O24
FT_TEST(test_template_eme_o24)
{
    event_key a(1);
    event_key b(2);
    registry owner(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(a, add_one);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    int32_t status = FT_ERR_INTERNAL;
    int32_t missing = FT_ERR_INTERNAL;
    int32_t seen = 0;
    int32_t untouched = 0;
    std::atomic<bool> sent{};
    std::atomic<bool> checked{};
    std::thread first([&]() {
        owner.emit(a, seen);
        sent.store(true);
        if (reached(checked))
            status = owner.get_error();
    });
    std::thread second([&]() {
        if (!reached(sent))
            return ;
        owner.emit(b, untouched);
        missing = owner.get_error();
        checked.store(true);
    });
    first.join();
    second.join();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, missing);
    FT_ASSERT_EQ(1, seen);
    FT_ASSERT_EQ(0, untouched);
    return (1);
}
