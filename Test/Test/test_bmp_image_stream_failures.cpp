#include "test_bmp_image_fixture.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include <cerrno>
#include <cstdio>

#ifdef LIBFT_TEST_BUILD

enum bmp_file_stage
{
    BMP_END_SEEK,
    BMP_TELL,
    BMP_REWIND,
    BMP_READ_SLICES,
    BMP_READ_ZERO,
    BMP_READ_ERROR,
    BMP_READ_PREFIX_ZERO,
    BMP_READ_PREFIX_ERROR,
    BMP_READ_CLOSE,
    BMP_WRITE_SLICES,
    BMP_WRITE_ZERO,
    BMP_WRITE_PREFIX_ERROR,
    BMP_WRITE_CLOSE,
    BMP_PIXEL_DENIAL,
    BMP_LOAD_WRAPPER,
    BMP_SAVE_WRAPPER,
    BMP_EMPTY,
    BMP_BUFFER_DENIAL
};

struct bmp_stream_trace
{
    bmp_file_stage stage;
    test_cma_failure_controller *controller;
    ft_size_t seeks;
    ft_size_t tells;
    ft_size_t calls;
    ft_size_t closes;
    ft_size_t transferred;
    const uint8_t *start;
    ft_bool contiguous;
    int32_t arm_status;
};

static thread_local bmp_stream_trace g_bmp_trace;

static int64_t bmp_test_seek(int32_t descriptor, int64_t offset, int32_t origin)
{
    const bmp_file_stage stage = g_bmp_trace.stage;

    if (origin == SEEK_CUR)
        ++g_bmp_trace.tells;
    else
        ++g_bmp_trace.seeks;
    if ((stage == BMP_END_SEEK && origin == SEEK_END)
        || (stage == BMP_TELL && origin == SEEK_CUR)
        || (stage == BMP_REWIND && origin == SEEK_SET))
        return (-1);
    const int64_t position = cmp_file_seek(descriptor, offset, origin);
    if (position == 0 && origin == SEEK_SET && stage == BMP_BUFFER_DENIAL)
    {
        g_bmp_trace.arm_status = test_cma_failure_controller_fail_next(
            *g_bmp_trace.controller, TEST_CMA_FAILURE_ALLOCATE);
    }
    return (position);
}

static int32_t bmp_after_close()
{
    ++g_bmp_trace.closes;
    if (g_bmp_trace.stage == BMP_PIXEL_DENIAL)
    {
        g_bmp_trace.arm_status = test_cma_failure_controller_fail_next(
            *g_bmp_trace.controller, TEST_CMA_FAILURE_ALLOCATE);
    }
    if (g_bmp_trace.stage == BMP_READ_CLOSE || g_bmp_trace.stage == BMP_WRITE_CLOSE)
        return (-1);
    return (0);
}

static void record_bmp_request(const void *buffer, ft_size_t requested)
{
    const auto *bytes = static_cast<const uint8_t *>(buffer);

    if (g_bmp_trace.calls == 0)
        g_bmp_trace.start = bytes;
    ++g_bmp_trace.calls;
    if (g_bmp_trace.start + g_bmp_trace.transferred != bytes
        || requested != sizeof(BMP_TEST_FILE) - g_bmp_trace.transferred)
        g_bmp_trace.contiguous = FT_FALSE;
    return ;
}

static int64_t bmp_test_read(int32_t descriptor, void *bytes, ft_size_t count)
{
    const bmp_file_stage stage = g_bmp_trace.stage;

    if (stage == BMP_PIXEL_DENIAL)
        return (su_read(descriptor, bytes, count));
    record_bmp_request(bytes, count);
    if (stage == BMP_READ_ZERO || (stage == BMP_READ_PREFIX_ZERO && g_bmp_trace.calls == 2))
        return (0);
    if (stage == BMP_READ_ERROR || (stage == BMP_READ_PREFIX_ERROR && g_bmp_trace.calls == 2))
        return (-1);
    if (stage != BMP_READ_CLOSE && count > 7)
        count = 7;
    const int64_t result = su_read(descriptor, bytes, count);
    if (result > 0)
        g_bmp_trace.transferred += static_cast<ft_size_t>(result);
    return (result);
}

static int64_t bmp_test_write(int32_t descriptor, const void *bytes, ft_size_t count)
{
    int64_t result = 0;

    record_bmp_request(bytes, count);
    if (g_bmp_trace.stage == BMP_WRITE_ZERO)
        return (0);
    if (g_bmp_trace.stage == BMP_WRITE_PREFIX_ERROR && g_bmp_trace.calls == 2)
    {
        errno = EIO;
        return (-1);
    }
    if (g_bmp_trace.stage != BMP_WRITE_CLOSE && count > 7)
        count = 7;
    if (cmp_write(descriptor, bytes, count, &result) != FT_ERR_SUCCESS)
        return (-1);
    if (result > 0)
        g_bmp_trace.transferred += static_cast<ft_size_t>(result);
    return (result);
}

static int32_t check_bmp_load_stage(bmp_file_stage stage, int32_t expected,
    ft_size_t seeks, ft_size_t tells, ft_size_t calls, ft_size_t transferred)
{
    char path[512];
    uint8_t bytes[sizeof(BMP_TEST_FILE)];
    ft_size_t length = sizeof(bytes);
    test_cma_failure_controller controller;
    bmp_image image;

    std::memcpy(bytes, BMP_TEST_FILE, length);
    if (stage == BMP_PIXEL_DENIAL)
    {
        length = 58;
        bytes[2] = 58;
        bytes[18] = 1;
        bytes[34] = 4;
        bytes[57] = 0;
    }
    if (stage == BMP_EMPTY)
        length = 0;
    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        file_write_all(path, reinterpret_cast<const char *>(bytes), length));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    const auto previous = g_su_stream_test_hooks;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    g_bmp_trace = {};
    g_bmp_trace.stage = stage;
    g_bmp_trace.controller = &controller;
    g_bmp_trace.contiguous = FT_TRUE;
    g_su_stream_test_hooks = {bmp_test_read, bmp_test_seek, bmp_after_close};
    const int32_t status = image.initialize(path);
    g_su_stream_test_hooks = previous;
    g_bmp_trace.controller = ft_nullptr;
    const int32_t diagnostic = bmp_image::_last_error;
    const ft_bool empty = image._initialised_state == FT_CLASS_STATE_DESTROYED
        && !image._pixels && !image._width && !image._height && !image._pixel_size;
    const ft_bool decoded = image._initialised_state == FT_CLASS_STATE_INITIALISED
        && image._width == 2 && image._height == 1 && image._pixel_size == 8
        && image._pixels && std::memcmp(image._pixels, BMP_TEST_DECODED, 8) == 0;
    const ft_size_t outstanding = controller.allocation_slots;
    const int32_t destroyed = image.destroy();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    int32_t retry = FT_ERR_SUCCESS;
    if (stage == BMP_PIXEL_DENIAL || stage == BMP_BUFFER_DENIAL)
        retry = image.initialize(path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroyed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(expected, status);
    FT_ASSERT_EQ(status, diagnostic);
    FT_ASSERT_EQ(1U, g_bmp_trace.closes);
    FT_ASSERT_EQ(seeks, g_bmp_trace.seeks);
    FT_ASSERT_EQ(tells, g_bmp_trace.tells);
    FT_ASSERT_EQ(calls, g_bmp_trace.calls);
    FT_ASSERT_EQ(transferred, g_bmp_trace.transferred);
    FT_ASSERT_EQ(FT_TRUE, g_bmp_trace.contiguous);
    if (expected == FT_ERR_SUCCESS)
        FT_ASSERT_EQ(FT_TRUE, decoded);
    else
    {
        FT_ASSERT_EQ(FT_TRUE, empty);
        FT_ASSERT_EQ(0U, outstanding);
    }
    if (stage == BMP_PIXEL_DENIAL)
        FT_ASSERT_EQ(4U, controller.denied_size);
    if (stage == BMP_BUFFER_DENIAL)
        FT_ASSERT_EQ(62U, controller.denied_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_bmp_trace.arm_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    return (1);
}

FT_TEST(test_bmp_file_stage_end_seek)
{
    FT_ASSERT_EQ(1, check_bmp_load_stage(BMP_END_SEEK, FT_ERR_IO, 1, 0, 0, 0));
    return (1);
}

FT_TEST(test_bmp_file_stage_tell)
{
    FT_ASSERT_EQ(1, check_bmp_load_stage(BMP_TELL, FT_ERR_IO, 1, 1, 0, 0));
    return (1);
}

FT_TEST(test_bmp_file_stage_rewind)
{
    FT_ASSERT_EQ(1, check_bmp_load_stage(BMP_REWIND, FT_ERR_IO, 2, 1, 0, 0));
    return (1);
}

FT_TEST(test_bmp_file_stage_read_slices)
{
    FT_ASSERT_EQ(1, check_bmp_load_stage(BMP_READ_SLICES, FT_ERR_SUCCESS, 2, 1, 9, 62));
    return (1);
}

FT_TEST(test_bmp_file_stage_read_zero)
{
    FT_ASSERT_EQ(1, check_bmp_load_stage(BMP_READ_ZERO, FT_ERR_IO, 2, 1, 1, 0));
    return (1);
}

FT_TEST(test_bmp_file_stage_read_error)
{
    FT_ASSERT_EQ(1, check_bmp_load_stage(BMP_READ_ERROR, FT_ERR_IO, 2, 1, 1, 0));
    return (1);
}

FT_TEST(test_bmp_file_stage_read_prefix_zero)
{
    FT_ASSERT_EQ(1, check_bmp_load_stage(BMP_READ_PREFIX_ZERO, FT_ERR_IO, 2, 1, 2, 7));
    return (1);
}

FT_TEST(test_bmp_file_stage_read_prefix_error)
{
    FT_ASSERT_EQ(1, check_bmp_load_stage(BMP_READ_PREFIX_ERROR, FT_ERR_IO, 2, 1, 2, 7));
    return (1);
}

FT_TEST(test_bmp_file_stage_read_close)
{
    FT_ASSERT_EQ(1, check_bmp_load_stage(BMP_READ_CLOSE, FT_ERR_IO, 2, 1, 1, 62));
    return (1);
}

FT_TEST(test_bmp_file_stage_buffer_denial)
{
    FT_ASSERT_EQ(1, check_bmp_load_stage(BMP_BUFFER_DENIAL, FT_ERR_NO_MEMORY, 2, 1, 0, 0));
    return (1);
}

FT_TEST(test_bmp_file_stage_pixel_denial)
{
    FT_ASSERT_EQ(1, check_bmp_load_stage(BMP_PIXEL_DENIAL, FT_ERR_NO_MEMORY, 2, 1, 0, 0));
    return (1);
}

FT_TEST(test_bmp_file_stage_empty)
{
    FT_ASSERT_EQ(1, check_bmp_load_stage(BMP_EMPTY, FT_ERR_OUT_OF_RANGE, 2, 1, 0, 0));
    return (1);
}

static int32_t check_bmp_save_stage(bmp_file_stage stage, int32_t expected,
    ft_size_t calls, ft_size_t length)
{
    bmp_image image;
    char path[512];
    test_cma_failure_controller controller;
    ft_string bytes;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize(BMP_TEST_FILE, 62));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.initialize());
    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    const auto previous = g_su_stream_test_hooks;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    g_bmp_trace = {};
    g_bmp_trace.stage = stage;
    g_bmp_trace.contiguous = FT_TRUE;
    g_su_stream_test_hooks.after_close = bmp_after_close;
    su_set_write_syscall_hook(bmp_test_write);
    const int32_t status = image.save(path, 24);
    su_reset_write_syscall_hook();
    g_su_stream_test_hooks = previous;
    const int32_t diagnostic = image.get_error();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    const int32_t read_status = file_read_all(path, bytes);
    const int32_t retry = image.save(path, 24);
    ft_string complete;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, complete.initialize());
    const int32_t retry_read = file_read_all(path, complete);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(expected, status);
    FT_ASSERT_EQ(expected, diagnostic);
    FT_ASSERT_EQ(1U, g_bmp_trace.closes);
    FT_ASSERT_EQ(FT_TRUE, g_bmp_trace.contiguous);
    FT_ASSERT_EQ(calls, g_bmp_trace.calls);
    FT_ASSERT_EQ(length, g_bmp_trace.transferred);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_status);
    FT_ASSERT_EQ(length, bytes.size());
    if (length)
        FT_ASSERT_EQ(0, std::memcmp(bytes.c_str(), BMP_TEST_FILE, length));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry_read);
    FT_ASSERT_EQ(sizeof(BMP_TEST_FILE), complete.size());
    FT_ASSERT_EQ(0, std::memcmp(complete.c_str(), BMP_TEST_FILE, complete.size()));
    FT_ASSERT_EQ(1, check_bmp_decoded(image));
    return (1);
}

FT_TEST(test_bmp_file_stage_write_slices)
{
    FT_ASSERT_EQ(1, check_bmp_save_stage(BMP_WRITE_SLICES, FT_ERR_SUCCESS, 9, 62));
    return (1);
}

FT_TEST(test_bmp_file_stage_write_zero)
{
    FT_ASSERT_EQ(1, check_bmp_save_stage(BMP_WRITE_ZERO, FT_ERR_IO, 1, 0));
    return (1);
}

FT_TEST(test_bmp_file_stage_write_prefix_error)
{
    FT_ASSERT_EQ(1, check_bmp_save_stage(BMP_WRITE_PREFIX_ERROR, FT_ERR_IO, 2, 7));
    return (1);
}

FT_TEST(test_bmp_file_stage_write_close)
{
    FT_ASSERT_EQ(1, check_bmp_save_stage(BMP_WRITE_CLOSE, FT_ERR_IO, 1, 62));
    return (1);
}

FT_TEST(test_bmp_file_stage_save_wrapper_failure)
{
    bmp_image image;
    char path[512];
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, image.initialize(BMP_TEST_FILE, 62));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    (void)su_take_file_stream_cleanup_close_result_for_test();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    su_force_file_stream_allocation_failure(FT_TRUE);
    const int32_t status = image.save(path);
    su_force_file_stream_allocation_failure(FT_FALSE);
    const int32_t closed = su_take_file_stream_cleanup_close_result_for_test();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, closed);
    FT_ASSERT_EQ(1, check_bmp_decoded(image));
    return (1);
}

FT_TEST(test_bmp_file_stage_load_wrapper_failure)
{
    bmp_image image;
    char path[512];
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(1, bmp_temp_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path,
        reinterpret_cast<const char *>(BMP_TEST_FILE), sizeof(BMP_TEST_FILE)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    (void)su_take_file_stream_cleanup_close_result_for_test();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    su_force_file_stream_allocation_failure(FT_TRUE);
    const int32_t status = image.initialize(path);
    su_force_file_stream_allocation_failure(FT_FALSE);
    const int32_t closed = su_take_file_stream_cleanup_close_result_for_test();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, closed);
    return (1);
}
#endif
