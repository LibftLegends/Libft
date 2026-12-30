#ifndef FT_GRAPHICS_ANIMATION_HPP
# define FT_GRAPHICS_ANIMATION_HPP

#include "../Render2D/render2d.hpp"

struct ft_animation_frame
{
    ft_render_rect source;
    uint32_t ticks;
};

struct ft_animation_clip
{
    uint64_t id;
    const ft_animation_frame *frames;
    uint32_t count;
    ft_bool loop;
};

struct ft_animation_state
{
    uint64_t clip_id;
    uint64_t next_id;
    uint64_t tick;
    uint64_t duration;
    uint32_t frame;
    ft_render_rect source;
    ft_bool paused;
    ft_bool finished;
};

// Single-threaded. Keep active and queued frame arrays alive and immutable.
class ft_sprite_animation
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        uint8_t _initialised_state;
        ft_animation_clip _clip;
        ft_animation_clip _next;
        uint64_t _duration;
        uint64_t _next_duration;
        uint64_t _tick;
        uint64_t _frame_start;
        uint32_t _frame;
        ft_bool _paused;

        void select_tick(uint64_t tick) noexcept;
        void start(ft_animation_clip clip, uint64_t duration) noexcept;

    public:
        ft_sprite_animation() noexcept;
        ~ft_sprite_animation() noexcept;
        ft_sprite_animation(const ft_sprite_animation &other) = delete;
        ft_sprite_animation(ft_sprite_animation &&other) = delete;
        ft_sprite_animation &operator=(const ft_sprite_animation &other) = delete;
        ft_sprite_animation &operator=(ft_sprite_animation &&other) = delete;

        int32_t initialize(ft_animation_clip clip) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_sprite_animation &other) noexcept;
        int32_t play(ft_animation_clip clip) noexcept;
        int32_t queue(ft_animation_clip clip) noexcept;
        int32_t cancel_transition() noexcept;
        int32_t set_paused(ft_bool paused) noexcept;
        int32_t seek(uint64_t tick) noexcept;
        int32_t advance(uint64_t ticks) noexcept;
        ft_animation_state state() const noexcept;
        int32_t draw(ft_renderer &renderer, const ft_sprite_view &atlas,
            ft_render_rect destination) const noexcept;
};

#endif
