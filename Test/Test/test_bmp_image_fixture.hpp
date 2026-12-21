#ifndef TEST_BMP_IMAGE_FIXTURE_HPP
# define TEST_BMP_IMAGE_FIXTURE_HPP

#include "../test_internal.hpp"
#include "../../Modules/BMP/bmp.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

inline constexpr uint8_t BMP_TEST_FILE[] = {
    'B', 'M', 62, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0,
    40, 0, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0, 1, 0, 24, 0,
    0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 30, 20, 10, 60, 50, 40, 0, 0
};
static_assert(sizeof(BMP_TEST_FILE) == 62);
inline constexpr uint8_t BMP_TEST_DECODED[] = {10, 20, 30, 255, 40, 50, 60, 255};
inline constexpr uint8_t BMP_TEST_RGBA[] = {
    12, 27, 38, 49, 52, 61, 79, 81,
    93, 107, 118, 125, 137, 142, 155, 169
};

#ifdef LIBFT_TEST_BUILD
static inline int32_t check_bmp_empty(const bmp_image &image, uint8_t state)
{
    FT_ASSERT_EQ(state, image._initialised_state);
    FT_ASSERT(image._pixels == ft_nullptr);
    FT_ASSERT_EQ(0U, image._width);
    FT_ASSERT_EQ(0U, image._height);
    FT_ASSERT_EQ(0U, image._pixel_size);
    return (1);
}
#endif

static inline int32_t check_bmp_pattern(const bmp_image &image, const uint8_t *pixels)
{
    FT_ASSERT_EQ(2U, image.width());
    FT_ASSERT_EQ(2U, image.height());
    FT_ASSERT_EQ(sizeof(BMP_TEST_RGBA), image.pixel_size());
    FT_ASSERT(pixels && image.data() == pixels);
    FT_ASSERT_EQ(0, std::memcmp(pixels, BMP_TEST_RGBA, sizeof(BMP_TEST_RGBA)));
    return (1);
}

static inline int32_t check_bmp_decoded(const bmp_image &image)
{
    FT_ASSERT_EQ(2U, image.width());
    FT_ASSERT_EQ(1U, image.height());
    FT_ASSERT_EQ(sizeof(BMP_TEST_DECODED), image.pixel_size());
    FT_ASSERT(image.data() != ft_nullptr);
    FT_ASSERT_EQ(0, std::memcmp(image.data(), BMP_TEST_DECODED, sizeof(BMP_TEST_DECODED)));
    return (1);
}

static inline int32_t bmp_temp_file(char (&path)[512])
{
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "bmp_case_XXXXXX");

    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    return (1);
}
#endif
