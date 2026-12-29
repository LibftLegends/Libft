#include "test_graphics_renderer_helpers.hpp"
#include "../../Modules/Graphics/Render2D/render2d.hpp"

static constexpr uint32_t PIXELS[] = {0U, 0x80FF0000U, 0xFF00FF00U, 0U,
    0xFFFFFFFFU, 0xFF0000FFU, 0xFF111111U};
static constexpr ft_sprite_view ATLAS = {PIXELS, 7U, {3, 2}, 4U};

FT_TEST(test_graphics_render2d_batch_preflight_preserves_pixels)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    ft_sprite_instance commands[] = {{{0, 0, 3, 2}, {0, 0, 3, 2}},
        {{0, 0, 1, 1}, {INT32_MIN, INT32_MAX, 1, 1}}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, render2d_batch(renderer, {}, nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(17U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_batch(renderer, {}, nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render2d_batch(renderer, ATLAS, nullptr, 1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render2d_batch(renderer, ATLAS, commands, UINT64_MAX));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render2d_batch(renderer, {}, commands, 2U));
    ft_sprite_view truncated = ATLAS;

    --truncated.count;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render2d_batch(renderer, truncated, commands, 2U));
    commands[1].source.x = 3;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render2d_batch(renderer, ATLAS, commands, 2U));
    commands[1].source.x = 0;
    commands[1].source.height = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render2d_batch(renderer, ATLAS, commands, 2U));
    commands[1].source.height = 1;
    commands[1].destination.width = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render2d_batch(renderer, ATLAS, commands, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    ft_size_t index = 0U;

    while (index < 12U)
    {
        FT_ASSERT_EQ(17U, frame.pixels[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_graphics_render2d_batch_order_clipping_and_integer_zoom)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    const ft_sprite_instance commands[] = {
        {{0, 0, 3, 2}, {-1, -1, 3, 2}},
        {{1, 0, 1, 1}, {0, 0, 1, 1}},
        {{0, 1, 3, 1}, {2, 1, 3, 1}},
        {{1, 0, 2, 1}, {0, 2, 4, 1}},
        {{0, 0, 3, 2}, {INT32_MAX, INT32_MIN, 3, 2}},
        {{0, 0, 3, 2}, {0, 0, 3, 0}}
    };
    const uint32_t expected[] = {0xFF80007FU, 0xFF111111U, 0U, 0U,
        0U, 0U, 0xFFFFFFFFU, 0xFF0000FFU,
        0x80FF0000U, 0x80FF0000U, 0xFF00FF00U, 0xFF00FF00U};
    int32_t scale = 1;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    while (scale <= 8)
    {
        const ft_render_size size = {4 * scale + 3, 3 * scale};

        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize({{4, 3}, size, size}));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U, 91U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_batch(renderer, ATLAS, commands, 6U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
        int32_t index = 0;

        while (index < size.width * size.height)
        {
            const int32_t column = index % size.width - 1;
            const int32_t row = index / size.width;
            uint32_t color = 91U;

            if (column >= 0 && column < 4 * scale)
                color = expected[(row / scale) * 4 + column / scale];
            FT_ASSERT_EQ(color, frame.pixels[index]);
            ++index;
        }
        ++scale;
    }
    return (1);
}

FT_TEST(test_graphics_render2d_batch_ten_thousand_commands_no_allocation)
{
    static ft_sprite_instance commands[10000];
    ft_renderer renderer;
    ft_render_frame frame = {};
    const ft_render_size size = {100, 100};
    int32_t index = 0;

    while (index < 10000)
    {
        commands[index] = {{index % 3, 1, 1, 1}, {index % 100, index / 100, 1, 1}};
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({size, size, size}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = render2d_batch(renderer, ATLAS, commands, 10000U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    index = 0;
    while (index < 10000)
    {
        FT_ASSERT_EQ(PIXELS[4 + index % 3], frame.pixels[index]);
        ++index;
    }
    return (1);
}

static void fill_batch_atlas(uint32_t *atlas)
{
    int32_t row = 0;

    while (row < 132)
    {
        int32_t column = 0;

        while (column < 147)
        {
            uint32_t alpha = 255U;

            if (row % 7 == 0 || column % 23 < 3)
                alpha = 0U;
            else if (row % 7 == 1 || column % 23 == 3 || column % 23 == 22)
                alpha = static_cast<uint32_t>(row + column) % 254U + 1U;
            if (row % 7 == 2)
                alpha = 255U;
            atlas[row * 147 + column] = (alpha << 24U)
                | static_cast<uint32_t>(column * 65537 + row * 256);
            ++column;
        }
        ++row;
    }
    return ;
}

FT_TEST(test_graphics_render2d_batch_repeated_tiles_match_individual_draws)
{
    uint32_t atlas[147 * 132];
    const ft_sprite_view image = {atlas, 147U * 132U, {144, 132}, 147U};
    ft_sprite_instance commands[128];
    ft_renderer individual;
    ft_renderer batched;
    ft_render_frame expected = {};
    ft_render_frame actual = {};
    const ft_render_surface surface = {{173, 141}, {185, 141}, {185, 141}};

    fill_batch_atlas(atlas);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, individual.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, batched.initialize(surface));
    int32_t iteration = 0;

    while (iteration < 3)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, individual.begin(0x48243642U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, batched.begin(0x48243642U));
        int32_t index = 0;

        while (index < 128)
        {
            ft_render_rect source = {2, 1, 128, 128};

            if (index % 4 == 1)
                source = {2, 1, 32, 16};
            else if (index % 4 == 2)
                source = {5, 2, 85, 67};
            else if (index % 4 == 3)
                source = {index % 10, 3, 64, 129};
            ft_render_rect destination = {(index * 47) % 300 - 127,
                (index * 53) % 268 - 127, source.width, source.height};

            if (index % 17 == 0)
                destination.width += 7;
            commands[index] = {source, destination};
            FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(individual, image, source, destination));
            ++index;
        }
        FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_batch(batched, image, commands, 128U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, individual.finish());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, batched.finish());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, individual.capture(expected));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, batched.capture(actual));
        index = 0;
        while (index < 185 * 141)
        {
            FT_ASSERT_EQ(expected.pixels[index], actual.pixels[index]);
            ++index;
        }
        index = 0;
        while (index < 147 * 132)
            atlas[index++] ^= 0xFF112233U;
        ++iteration;
    }
    return (1);
}
