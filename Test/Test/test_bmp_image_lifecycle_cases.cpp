#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/BMP/bmp.hpp"

FT_TEST(test_bmp_image_bmp_l20_data)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.data();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l21_data)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.data();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l22_width)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.width();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l23_width)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.width();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l24_height)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.height();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l25_height)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.height();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l26_pixel_size)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pixel_size();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l27_pixel_size)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pixel_size();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l28_enable_thread_safety)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l29_enable_thread_safety)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l30_is_thread_safe)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l31_is_thread_safe)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l32_encoded_size)
{
    bmp_image owner;
    ft_size_t length = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.encoded_size(24, &length);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l33_encoded_size)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_size_t length = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.encoded_size(24, &length);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l34_encode)
{
    bmp_image owner;
    uint8_t buffer[256] = {};
    ft_size_t length = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.encode(buffer, sizeof(buffer), &length, 24);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l35_encode)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    uint8_t buffer[256] = {};
    ft_size_t length = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.encode(buffer, sizeof(buffer), &length, 24);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l36_save)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save("build_logs/guard.bmp");
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l37_save)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save("build_logs/guard.bmp");
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l38_fill)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.fill(1, 2, 3);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l39_fill)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.fill(1, 2, 3);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l40_flip_horizontal)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.flip_horizontal();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l41_flip_horizontal)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.flip_horizontal();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l42_flip_vertical)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.flip_vertical();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l43_flip_vertical)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.flip_vertical();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l44_grayscale)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.grayscale();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l45_grayscale)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.grayscale();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l46_invert_colors)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.invert_colors();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l47_invert_colors)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.invert_colors();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l48_adjust_brightness)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.adjust_brightness(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l49_adjust_brightness)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.adjust_brightness(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l50_crop)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.crop(0, 0, 1, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l51_crop)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.crop(0, 0, 1, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l52_resize_nearest)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.resize_nearest(1, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l53_resize_nearest)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.resize_nearest(1, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l54_get_pixel)
{
    bmp_image owner;
    uint8_t red = 0;
    uint8_t green = 0;
    uint8_t blue = 0;
    uint8_t alpha = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_pixel(0, 0, &red, &green, &blue, &alpha);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l55_get_pixel)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    uint8_t red = 0;
    uint8_t green = 0;
    uint8_t blue = 0;
    uint8_t alpha = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_pixel(0, 0, &red, &green, &blue, &alpha);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l56_set_pixel)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_pixel(0, 0, 1, 2, 3);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l57_set_pixel)
{
    bmp_image owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_pixel(0, 0, 1, 2, 3);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l14_duplicate_initialize)
{
    bmp_image owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l17_initialize_rgb)
{
    bmp_image owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const uint8_t pixel[3] = {1, 2, 3};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize_rgb(pixel, 1, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l58_get_error)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l59_get_error_str)
{
    bmp_image owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_bmp_image_bmp_l60_move)
{
    bmp_image owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    bmp_image source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}
