#include "../../Modules/Audio/Effects/effects.hpp"

// A two-frame echo. The second buffer contains only the effect tail.
int main()
{
    static constexpr int16_t hit[] = {8000, -4000};
    ft_audio_mixer mixer;
    ft_audio_delay delay;
    int16_t block[4] = {};

    if (mixer.initialize() != FT_ERR_SUCCESS
        || delay.initialize(2U, {1000U, 500U, 250U}) != FT_ERR_SUCCESS
        || mixer.play(1U, {hit, 2U}, FT_MIXER_UNITY, FT_FALSE) != FT_ERR_SUCCESS)
        return (1);
    if (mixer.mix(block, 4U) != FT_ERR_SUCCESS || delay.process(block, 4U) != FT_ERR_SUCCESS
        || block[0] != 8000 || block[1] != -4000 || mixer.active_count() != 0U)
        return (1);
    if (mixer.mix(block, 4U) != FT_ERR_SUCCESS || delay.process(block, 4U) != FT_ERR_SUCCESS
        || block[0] != 4000 || block[1] != -2000)
        return (1);
    if (delay.clear() != FT_ERR_SUCCESS || mixer.mix(block, 4U) != FT_ERR_SUCCESS
        || delay.process(block, 4U) != FT_ERR_SUCCESS || block[0] != 0 || block[1] != 0)
        return (1);
    return (0);
}
