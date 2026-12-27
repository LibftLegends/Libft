#pragma once
#include "../test_internal.hpp"

namespace
{
struct node_sample
{
    static inline thread_local int32_t drops{};
    static inline thread_local int32_t copies{};
    static inline thread_local int32_t moves{};
    int32_t value{};
    node_sample() = default;
    explicit node_sample(int32_t n) : value(n) {}
    node_sample(const node_sample &src) : value(src.value) { ++copies; }
    node_sample(node_sample &&src) : value(src.value) { ++moves; src.value = -1; }
    node_sample &operator=(const node_sample &src)
    {
        ++copies;
        value = src.value;
        return (*this);
    }
    node_sample &operator=(node_sample &&src)
    {
        ++moves;
        value = src.value;
        src.value = -1;
        return (*this);
    }
    ~node_sample() { ++drops; }
};
}
