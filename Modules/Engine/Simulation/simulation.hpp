#ifndef FT_SIMULATION_HPP
# define FT_SIMULATION_HPP

#include "../../Core/Errno/errno.hpp"

constexpr uint32_t FT_SIMULATION_VERSION = 1U;
constexpr uint64_t FT_SIMULATION_SECOND = 1000000000ULL;

struct ft_simulation_config
{
    uint32_t tick_rate;
    uint64_t seed;
    uint64_t content_version;
};

struct ft_simulation_actions
{
    uint64_t held;
    uint64_t pressed;
    uint64_t released;
};

struct ft_simulation_tick
{
    uint64_t index;
    ft_simulation_config config;
    ft_simulation_actions actions;
};

struct ft_simulation_snapshot
{
    uint32_t version;
    ft_simulation_tick next;
    uint64_t pending_ticks;
    uint64_t fraction;
    ft_bool paused;
};

struct ft_simulation_record
{
    uint32_t version;
    ft_simulation_tick tick;
    ft_bool has_hash;
    uint64_t state_hash;
};

struct ft_simulation_difference
{
    uint64_t tick;
    uint64_t expected;
    uint64_t actual;
};

typedef int32_t (*ft_simulation_phase)(void *context,
    const ft_simulation_tick &tick) noexcept;

struct ft_simulation_callbacks
{
    ft_simulation_phase input;
    ft_simulation_phase update;
    ft_simulation_phase physics;
    ft_simulation_phase events;
    ft_simulation_phase commit;
    uint64_t (*state_hash)(const void *context) noexcept;
    void (*record)(void *context, const ft_simulation_record &entry) noexcept;
};

// Single-threaded. Callbacks borrow the context until destroy or move.
class ft_simulation
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        uint8_t _initialised_state;
        ft_simulation_snapshot _state;
        ft_simulation_callbacks _callbacks;
        void *_context;
        int32_t _failure;
        ft_bool _dispatching;

        ft_bool compatible(const ft_simulation_config &config) const noexcept;
        int32_t ready() const noexcept;
        int32_t dispatch(const ft_simulation_tick &tick) noexcept;
        int32_t execute(const ft_simulation_record *playback,
            ft_simulation_difference *difference) noexcept;

    public:
        ft_simulation() noexcept;
        ~ft_simulation() noexcept;
        ft_simulation(const ft_simulation &other) = delete;
        ft_simulation(ft_simulation &&other) = delete;
        ft_simulation &operator=(const ft_simulation &other) = delete;
        ft_simulation &operator=(ft_simulation &&other) = delete;

        int32_t initialize(const ft_simulation_config &config,
            const ft_simulation_callbacks &callbacks, void *context) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_simulation &other) noexcept;

        int32_t submit(const ft_simulation_actions &actions) noexcept;
        int32_t set_paused(ft_bool paused) noexcept;
        int32_t advance(uint64_t elapsed_nanoseconds, uint64_t maximum_ticks) noexcept;
        int32_t step() noexcept;
        uint64_t completed_ticks() const noexcept;
        int32_t capture(ft_simulation_snapshot &snapshot) const noexcept;
        int32_t restore(const ft_simulation_snapshot &snapshot) noexcept;
        int32_t replay(const ft_simulation_record &entry,
            ft_simulation_difference &difference) noexcept;
};

#endif
