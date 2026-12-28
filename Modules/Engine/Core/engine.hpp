#ifndef FT_ENGINE_HPP
# define FT_ENGINE_HPP

#include "../../Core/Errno/errno.hpp"

class ft_engine;

typedef int32_t (*ft_engine_callback)(ft_engine &engine, void *context,
    uint64_t tick) noexcept;

struct ft_engine_callbacks
{
    ft_engine_callback poll;
    ft_engine_callback update;
    ft_engine_callback present;
};

// Single-threaded. The caller owns the context and keeps it alive until destroy.
class ft_engine
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        uint8_t _initialised_state;
        ft_engine_callbacks _callbacks;
        void *_context;
        uint64_t _completed_steps;
        int32_t _failure;
        ft_bool _stopped;
        ft_bool _stepping;

        int32_t advance() noexcept;

    public:
        ft_engine() noexcept;
        ~ft_engine() noexcept;
        ft_engine(const ft_engine &other) = delete;
        ft_engine(ft_engine &&other) = delete;
        ft_engine &operator=(const ft_engine &other) = delete;
        ft_engine &operator=(ft_engine &&other) = delete;

        int32_t initialize(const ft_engine_callbacks &callbacks, void *context) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_engine &other) noexcept;

        int32_t step() noexcept;
        int32_t run() noexcept;
        int32_t run(uint64_t maximum_steps) noexcept;
        int32_t request_stop() noexcept;
        ft_bool is_stopped() const noexcept;
        uint64_t completed_steps() const noexcept;
};

#endif
