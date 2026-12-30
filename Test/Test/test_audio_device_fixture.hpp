#ifndef TEST_AUDIO_DEVICE_FIXTURE_HPP
#define TEST_AUDIO_DEVICE_FIXTURE_HPP

#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Audio/Device/device.hpp"
#include "../../Modules/Backends/DUMB/sound_device.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"

#include <cstring>

namespace
{
struct audio_probe : ft_sound_device
{
    ft_sound_spec spec{};
    int32_t open_status = FT_ERR_SUCCESS;
    int32_t start_status = FT_ERR_SUCCESS;
    int32_t starts = 0;
    int32_t stops = 0;
    int32_t closes = 0;
    int16_t prime[2]{};

    int32_t open(const ft_sound_spec *request) override
    {
        if (open_status == FT_ERR_SUCCESS)
            spec = *request;
        return (open_status);
    }

    void close() override
    {
        ++closes;
        spec = {};
        return ;
    }

    int32_t start_stream() override
    {
        ++starts;
        spec.callback(spec.userdata, reinterpret_cast<uint8_t *>(prime), 4);
        return (start_status);
    }

    void stop() override
    {
        ++stops;
        return ;
    }

    void pause(int32_t) override
    {
        return ;
    }

    void play(const ft_sound_clip *) override
    {
        return ;
    }
};
}

#endif
