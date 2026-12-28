#include "../test_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/DUMB/dumb_io.hpp"
#include "../../Modules/DUMB/controls.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <string>
#include <unistd.h>

namespace
{
struct binary_file
{
    char path[1024]{};
    char bytes[4] = {'x', 0, 'y', 'z'};
    test_cma_failure_controller control{};
    int32_t fault = 0;
    int32_t sizes = 0;
    int32_t seeks = 0;
    int32_t tells = 0;
    int32_t reads = 0;
    int32_t writes = 0;
    int32_t closes = 0;
    ft_size_t transferred = 0;
    inline static thread_local binary_file *active = ft_nullptr;

    int32_t prepare()
    {
        const auto fd = test_create_temp_file_from_template(path, sizeof(path), "dioXXXXXX");
        if (fd < 0 || close(fd) != 0)
            return (0);
        return (ft_write_file(path, bytes, 4U) == FT_ERR_SUCCESS);
    }

    int32_t observe(int32_t stage)
    {
        fault = stage;
        active = this;
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_begin(control) == FT_ERR_SUCCESS);
    }

    ~binary_file()
    {
        active = ft_nullptr;
        if (control.active)
            (void)test_cma_failure_controller_end(control);
        if (path[0])
            (void)unlink(path);
    }
};

int32_t observed_size(FILE *file, ft_size_t *size)
{
    auto &f = *binary_file::active;
    ++f.sizes;
    if (f.fault <= 27)
        return (FT_ERR_IO);
    return (cmp_file_stream_size(file, size));
}

int32_t observed_seek(FILE *file, int32_t offset, int32_t origin)
{
    auto &f = *binary_file::active;
    ++f.seeks;
    if ((origin == SEEK_END && f.fault == 25) || (origin == SEEK_SET && f.fault == 27))
        return (-1);
    return (std::fseek(file, offset, origin));
}

int64_t observed_tell(FILE *file)
{
    auto &f = *binary_file::active;
    ++f.tells;
    if (f.fault == 26)
        return (-1);
    return (std::ftell(file));
}

ft_size_t observed_read(void *bytes, ft_size_t size, ft_size_t count, FILE *file)
{
    auto &f = *binary_file::active;
    ++f.reads;
    if (f.fault == 28 && count > 1U)
        --count;
    f.transferred = std::fread(bytes, size, count, file);
    return (f.transferred);
}

ft_size_t observed_write(const void *bytes, ft_size_t size, ft_size_t count, FILE *file)
{
    auto &f = *binary_file::active;
    ++f.writes;
    if (f.fault == 29 && count > 1U)
        --count;
    f.transferred = std::fwrite(bytes, size, count, file);
    return (f.transferred);
}

int32_t observed_close(FILE *file)
{
    auto &f = *binary_file::active;
    ++f.closes;
    const auto result = std::fclose(file);
    if (f.fault == 30 || f.fault == 31)
        return (-1);
    return (result);
}
}

#define ft_read_file observed_read_file
#define ft_write_file observed_write_file
#define cmp_file_stream_size observed_size
#define fseek observed_seek
#define ftell observed_tell
#define fread observed_read
#define fwrite observed_write
#define fclose observed_close
#include "../../Modules/Backends/DUMB/backends_dumb_io.cpp"
#undef fclose
#undef fwrite
#undef fread
#undef ftell
#undef fseek
#undef cmp_file_stream_size
#undef ft_write_file
#undef ft_read_file

// DCC-18
FT_TEST(test_dumb_boundary_keyboard_layout_ft_dumb_keyboard_layout_azerty)
{
    const auto original = ft_dumb_controls_get_keyboard_layout();
    ft_dumb_controls_set_keyboard_layout(FT_DUMB_KEYBOARD_LAYOUT_QWERTY);
    const auto before = ft_dumb_controls_get_keyboard_layout();
    ft_dumb_controls_set_keyboard_layout(FT_DUMB_KEYBOARD_LAYOUT_AZERTY);
    const auto after = ft_dumb_controls_get_keyboard_layout();
    ft_dumb_controls_set_keyboard_layout(original);
    FT_ASSERT_EQ(FT_DUMB_KEYBOARD_LAYOUT_QWERTY, before);
    FT_ASSERT_EQ(FT_DUMB_KEYBOARD_LAYOUT_AZERTY, after);
    return (1);
}

// DCC-22
FT_TEST(test_dumb_boundary_keyboard_layout_ft_dumb_keyboard_layout_qwerty)
{
    const auto original = ft_dumb_controls_get_keyboard_layout();
    ft_dumb_controls_set_keyboard_layout(FT_DUMB_KEYBOARD_LAYOUT_AZERTY);
    const auto before = ft_dumb_controls_get_keyboard_layout();
    ft_dumb_controls_set_keyboard_layout(FT_DUMB_KEYBOARD_LAYOUT_QWERTY);
    const auto after = ft_dumb_controls_get_keyboard_layout();
    ft_dumb_controls_set_keyboard_layout(original);
    FT_ASSERT_EQ(FT_DUMB_KEYBOARD_LAYOUT_AZERTY, before);
    FT_ASSERT_EQ(FT_DUMB_KEYBOARD_LAYOUT_QWERTY, after);
    return (1);
}

// DCC-20
FT_TEST(test_dumb_boundary_mouse_captured_ft_false)
{
    const auto original = ft_dumb_controls_get_mouse_captured();
    ft_dumb_controls_set_mouse_captured(FT_TRUE);
    const auto before = ft_dumb_controls_get_mouse_captured();
    ft_dumb_controls_set_mouse_captured(FT_FALSE);
    const auto after = ft_dumb_controls_get_mouse_captured();
    ft_dumb_controls_set_mouse_captured(original);
    FT_ASSERT_EQ(FT_TRUE, before);
    FT_ASSERT_EQ(FT_FALSE, after);
    return (1);
}

// DCC-23
FT_TEST(test_dumb_boundary_mouse_captured_ft_true)
{
    const auto original = ft_dumb_controls_get_mouse_captured();
    ft_dumb_controls_set_mouse_captured(FT_FALSE);
    const auto before = ft_dumb_controls_get_mouse_captured();
    ft_dumb_controls_set_mouse_captured(FT_TRUE);
    const auto after = ft_dumb_controls_get_mouse_captured();
    ft_dumb_controls_set_mouse_captured(original);
    FT_ASSERT_EQ(FT_FALSE, before);
    FT_ASSERT_EQ(FT_TRUE, after);
    return (1);
}

// DU-O13-IS-DOWN-COUNT
FT_TEST(test_dumb_boundary_is_down_limit)
{
    FT_ASSERT_EQ(FT_FALSE, ft_dumb_control_is_down(FT_DUMB_CONTROL_COUNT));
    return (1);
}

// DU-O13-WAS-PRESSED-COUNT
FT_TEST(test_dumb_boundary_was_pressed_limit)
{
    FT_ASSERT_EQ(FT_FALSE, ft_dumb_control_was_pressed(FT_DUMB_CONTROL_COUNT));
    return (1);
}

// DCC-07
FT_TEST(test_dumb_boundary_read_null_path)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    char *out = f.bytes;
    ft_size_t size = 71U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_read_file(ft_nullptr, &out, &size));
    FT_ASSERT(out == f.bytes && size == 71U);
    return (1);
}

// DCC-08
FT_TEST(test_dumb_boundary_read_null_output)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    char *out = f.bytes;
    ft_size_t size = 71U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_read_file(f.path, ft_nullptr, &size));
    FT_ASSERT(out == f.bytes && size == 71U);
    return (1);
}

// DCC-09
FT_TEST(test_dumb_boundary_read_null_length)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    char *out = f.bytes;
    ft_size_t size = 71U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_read_file(f.path, &out, ft_nullptr));
    FT_ASSERT(out == f.bytes && size == 71U);
    return (1);
}

// DCC-10
FT_TEST(test_dumb_boundary_read_missing)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    char *out = f.bytes;
    ft_size_t size = 71U;
    FT_ASSERT_EQ(0, unlink(f.path));
    const auto status = ft_read_file(f.path, &out, &size);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ENOENT), status);
    FT_ASSERT(!out && !size);
    return (1);
}

// DCC-11
FT_TEST(test_dumb_boundary_read_denied)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    char *out = f.bytes;
    ft_size_t size = 71U;
    cma_set_alloc_limit(1U);
    const auto status = ft_read_file(f.path, &out, &size);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(!out && !size);
    return (1);
}

// DCC-13
FT_TEST(test_dumb_boundary_write_null_path)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_write_file(ft_nullptr, "a", 1U));
    return (1);
}

// DCC-14
FT_TEST(test_dumb_boundary_write_null_bytes)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_write_file(f.path, ft_nullptr, 4U));
    return (1);
}

// DCC-15
FT_TEST(test_dumb_boundary_write_missing_directory)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(0, unlink(f.path));
    const auto missing = std::string(f.path) + "/output";
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ENOENT), ft_write_file(missing.c_str(), f.bytes, 4U));
    return (1);
}

// DCC-24
FT_TEST(test_dumb_boundary_file_fallback)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.observe(24));
    char *out = f.bytes;
    ft_size_t size = 71U;
    const auto status = observed_read_file(f.path, &out, &size);
    FT_ASSERT_EQ(1, f.sizes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(out && size == 4U && std::memcmp(out, f.bytes, 4U) == 0);
    cma_free(out);
    FT_ASSERT_EQ(2, f.seeks);
    FT_ASSERT_EQ(1, f.tells);
    FT_ASSERT_EQ(1, f.reads);
    FT_ASSERT_EQ(1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.closes);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DCC-25
FT_TEST(test_dumb_boundary_file_seek_end)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.observe(25));
    char *out = f.bytes;
    ft_size_t size = 71U;
    const auto status = observed_read_file(f.path, &out, &size);
    FT_ASSERT_EQ(1, f.sizes);
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT(!out && !size);
    FT_ASSERT_EQ(1, f.seeks);
    FT_ASSERT_EQ(0, f.tells);
    FT_ASSERT_EQ(0, f.reads);
    FT_ASSERT_EQ(0U, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.closes);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DCC-26
FT_TEST(test_dumb_boundary_file_tell)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.observe(26));
    char *out = f.bytes;
    ft_size_t size = 71U;
    const auto status = observed_read_file(f.path, &out, &size);
    FT_ASSERT_EQ(1, f.sizes);
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT(!out && !size);
    FT_ASSERT_EQ(1, f.seeks);
    FT_ASSERT_EQ(1, f.tells);
    FT_ASSERT_EQ(0, f.reads);
    FT_ASSERT_EQ(0U, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.closes);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DCC-27
FT_TEST(test_dumb_boundary_file_rewind)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.observe(27));
    char *out = f.bytes;
    ft_size_t size = 71U;
    const auto status = observed_read_file(f.path, &out, &size);
    FT_ASSERT_EQ(1, f.sizes);
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT(!out && !size);
    FT_ASSERT_EQ(2, f.seeks);
    FT_ASSERT_EQ(1, f.tells);
    FT_ASSERT_EQ(0, f.reads);
    FT_ASSERT_EQ(0U, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.closes);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DCC-28
FT_TEST(test_dumb_boundary_file_short_read)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.observe(28));
    char *out = f.bytes;
    ft_size_t size = 71U;
    const auto status = observed_read_file(f.path, &out, &size);
    FT_ASSERT_EQ(1, f.sizes);
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT(!out && !size);
    FT_ASSERT_EQ(0, f.seeks);
    FT_ASSERT_EQ(0, f.tells);
    FT_ASSERT_EQ(1, f.reads);
    FT_ASSERT_EQ(1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(3U, f.transferred);
    FT_ASSERT_EQ(1, f.closes);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DCC-29
FT_TEST(test_dumb_boundary_file_short_write)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.observe(29));
    FT_ASSERT_EQ(FT_ERR_IO, observed_write_file(f.path, f.bytes, 4U));
    FT_ASSERT_EQ(1, f.writes);
    FT_ASSERT_EQ(3U, f.transferred);
    FT_ASSERT_EQ(1, f.closes);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DCC-30
FT_TEST(test_dumb_boundary_file_close_nonempty)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.observe(30));
    FT_ASSERT_EQ(FT_ERR_IO, observed_write_file(f.path, f.bytes, 4U));
    FT_ASSERT_EQ(1, f.writes);
    FT_ASSERT_EQ(4U, f.transferred);
    FT_ASSERT_EQ(1, f.closes);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DCC-31
FT_TEST(test_dumb_boundary_file_close_empty)
{
    binary_file f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.observe(31));
    FT_ASSERT_EQ(FT_ERR_IO, observed_write_file(f.path, f.bytes, 0U));
    FT_ASSERT_EQ(0, f.writes);
    FT_ASSERT_EQ(0U, f.transferred);
    FT_ASSERT_EQ(1, f.closes);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}
