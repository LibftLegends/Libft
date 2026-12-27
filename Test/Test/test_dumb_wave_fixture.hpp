#pragma once
#include "test_lifecycle_guard_fixture.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/DUMB/sound_device.hpp"
#include "../../Modules/DUMB/wav_test_hooks.hpp"
#include <cstring>
#include <cstdio>
#include <unistd.h>

namespace
{
struct wave_file
{
    uint8_t bytes[128]{};
    uint32_t size = 0;
    char path[1024]{};

    void put(uint32_t offset, uint32_t value)
    {
        uint32_t index = 0;
        while (index < 4U)
        {
            bytes[offset + index] = static_cast<uint8_t>(value >> (index * 8U));
            ++index;
        }
    }

    void chunk(const char *id, uint32_t length)
    {
        std::memcpy(bytes + size, id, 4U);
        put(size + 4U, length);
        size += 8U;
    }

    void data(uint32_t count, uint8_t first)
    {
        chunk("data", count);
        uint32_t index = 0;
        while (index < count)
        {
            bytes[size++] = static_cast<uint8_t>(first + index);
            ++index;
        }
        size += count & 1U;
    }

    void build(uint32_t count = 8U, uint32_t rate = 22050U, uint8_t first = 41U,
        ft_bool reversed = FT_FALSE)
    {
        size = 12U;
        std::memcpy(bytes, "RIFF", 4U);
        std::memcpy(bytes + 8U, "WAVE", 4U);
        if (reversed)
            data(count, first);
        chunk("fmt ", 16U);
        put(size, 0x00010001U);
        put(size + 4U, rate);
        put(size + 8U, rate * 2U);
        put(size + 12U, 0x00100002U);
        size += 16U;
        if (!reversed)
            data(count, first);
        put(4U, size - 8U);
    }

    int32_t save()
    {
        const auto fd = test_create_temp_file_from_template(path, sizeof(path), "waveXXXXXX");
        if (fd < 0 || close(fd) != 0)
            return (0);
        auto *file = std::fopen(path, "wb");
        if (!file)
            return (0);
        const auto written = std::fwrite(bytes, 1U, size, file);
        return (std::fclose(file) == 0 && written == size);
    }

    ~wave_file()
    {
        if (path[0])
            (void)unlink(path);
    }
};

struct wave_case
{
    wave_file base;
    wave_file next;
    test_cma_failure_controller control{};
    ft_sound_clip clip;
    wav_trace trace{};
    const uint8_t *original = ft_nullptr;
    const ft_sound_spec *spec = ft_nullptr;
    ft_size_t live = 0;
    ft_size_t attempts = 0;

    int32_t prepare()
    {
        base.build(4U, 11025U, 11U);
        if (!base.save() || !next.save())
            return (0);
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS
            || test_cma_failure_controller_begin(control) != FT_ERR_SUCCESS)
            return (0);
        if (clip.initialize() != FT_ERR_SUCCESS || clip.load_wav(base.path) != FT_ERR_SUCCESS)
            return (0);
        original = clip.get_data();
        spec = clip.get_spec();
        live = control.allocation_slots;
        attempts = control.allocation_attempts;
        return (original && spec && clip.get_size() == 4U && clip._capacity == 4U);
    }

    int32_t load(const char *path)
    {
        auto *previous = wav_trace::active;
        wav_trace::active = &trace;
        const auto status = clip.load_wav(path);
        wav_trace::active = previous;
        return (status);
    }

    int32_t unchanged()
    {
        const uint8_t expected[] = {11, 12, 13, 14};
        return (clip.get_data() == original && clip.get_size() == 4U
            && clip._capacity == 4U && clip.get_spec() == spec
            && spec->freq == 11025 && spec->channels == 1
            && std::memcmp(original, expected, 4U) == 0 && live == control.allocation_slots);
    }

    ~wave_case()
    {
        if (control.active)
        {
            (void)clip.destroy();
            (void)test_cma_failure_controller_end(control);
        }
    }
};
}
