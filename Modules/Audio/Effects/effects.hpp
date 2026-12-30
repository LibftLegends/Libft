#ifndef FT_AUDIO_EFFECTS_HPP
# define FT_AUDIO_EFFECTS_HPP

#include "../Mixer/mixer.hpp"

struct ft_delay_mix
{
    uint32_t dry = FT_MIXER_UNITY;
    uint32_t wet = 500U;
    uint32_t feedback = 0U;
};

// One control thread. Delay length counts frames, process counts samples.
class ft_audio_delay
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        uint8_t _initialised_state;
        int16_t *_history;
        ft_size_t _count;
        ft_size_t _cursor;
        ft_delay_mix _mix;

    public:
        ft_audio_delay() noexcept;
        ~ft_audio_delay() noexcept;
        ft_audio_delay(const ft_audio_delay &other) = delete;
        ft_audio_delay(ft_audio_delay &&other) = delete;
        ft_audio_delay &operator=(const ft_audio_delay &other) = delete;
        ft_audio_delay &operator=(ft_audio_delay &&other) = delete;

        int32_t initialize(ft_size_t frames, ft_delay_mix mix = {}) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_audio_delay &other) noexcept;
        ft_size_t delay_frames() const noexcept;
        int32_t set_mix(ft_delay_mix mix) noexcept;
        int32_t clear() noexcept;
        int32_t process(int16_t *samples, ft_size_t count) noexcept;
};

#endif
