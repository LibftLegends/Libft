#include "view.hpp"
#include "../../Modules/UI/Font/font.hpp"
#include <cstring>

static constexpr uint32_t GOLD = 0xFFFFC569U;
static constexpr uint32_t MINT = 0xFF66F0D4U;
static constexpr uint32_t INK = 0xFF10132CU;
static constexpr uint32_t SNOW = 0xFFFFF3CEU;

// Three bits per row, top to bottom. Space followed by A through Z.
static constexpr uint16_t MASKS[] = {
    0, 025755, 065656, 034443, 065556, 074647, 074644, 034553, 055755,
    072227, 011152, 055655, 044447, 057755, 057775, 025552, 065644,
    025573, 065655, 034217, 072222, 055557, 055552, 055775, 055255,
    055222, 071247
};

static int32_t label(ft_renderer &renderer, const char *text, int32_t row, int32_t scale) noexcept
{
    uint32_t pixels[81 * 5] = {};
    ft_bitmap_glyph glyphs[27];
    int32_t index = 0;

    while (index < 27)
    {
        glyphs[index] = {static_cast<uint32_t>('A' + index - 1), {index * 3, 0, 3, 5}};
        int32_t bit = 0;

        while (bit < 15)
        {
            if ((MASKS[index] & (1U << (14 - bit))) != 0U)
                pixels[bit / 3 * 81 + index * 3 + bit % 3] = SNOW;
            ++bit;
        }
        ++index;
    }
    glyphs[0].code_point = ' ';
    const ft_bitmap_font font = {{pixels, 405U, {81, 5}, 81U}, glyphs, 27U, 1, 0};
    const ft_size_t length = std::strlen(text);
    ft_render_size size;
    const int32_t status = ui_font_measure(font, text, length, scale, size);

    if (status != FT_ERR_SUCCESS)
        return (status);
    return (ui_font_draw(renderer, font, text, length, scale, {(320 - size.width) / 2, row}));
}

struct mesh
{
    // Floor, 24 grid lines, walls, gate, two pedestals, player and gems.
    ft_render_triangle faces[4U * (1U + 24U + WALL_COUNT + 4U + 4U + 4U) + 12U];
    ft_size_t count;
};

// Only the top and front faces are visible from the fixed orthographic camera.
static void block(mesh &model, double left, double back, double right, double front,
    double base, double top, uint32_t color, uint32_t side) noexcept
{
    const ft_render_position first = {left, top, front};
    const ft_render_position second = {right, top, front};
    const ft_render_position third = {right, top, back};
    const ft_render_position fourth = {left, base, front};

    model.faces[model.count++] = {{first, second, third}, color};
    model.faces[model.count++] = {{first, third, {left, top, back}}, color};
    model.faces[model.count++] = {{first, second, fourth}, side};
    model.faces[model.count++] = {{fourth, second, {right, base, front}}, side};
    return ;
}

static void beacon(mesh &model, double center, uint32_t color, ft_bool taken) noexcept
{
    block(model, center - 60, -410, center + 60, -290, 0, 8, 0xFF141937U, INK);
    block(model, center - 45, -395, center + 45, -305, 8, 11, color, INK);
    if (taken)
        return ;
    const ft_render_position top = {center, 145, -350};
    const ft_render_position bottom = {center, 15, -350};
    const ft_render_position left = {center - 45, 80, -350};
    const ft_render_position right = {center + 45, 80, -350};
    const ft_render_position front = {center, 80, -308};
    const ft_render_position back = {center, 80, -392};

    model.faces[model.count++] = {{left, top, front}, SNOW};
    model.faces[model.count++] = {{right, top, front}, color};
    model.faces[model.count++] = {{left, bottom, front}, color};
    model.faces[model.count++] = {{right, bottom, front}, 0xFF8874CDU};
    model.faces[model.count++] = {{left, top, back}, SNOW};
    model.faces[model.count++] = {{right, top, back}, color};
    return ;
}

static void build(mesh &model, const vault &room, uint32_t keys) noexcept
{
    block(model, -830, -530, 830, 530, -65, 0, 0xFF292F55U, 0xFF181936U);
    int32_t offset = -700;
    while (offset <= 700)
    {
        block(model, offset, -500, offset + 4, 500, 0, 1, 0xFF363D66U, INK);
        if (offset >= -400 && offset <= 400)
            block(model, -800, offset, 800, offset + 4, 0, 1, 0xFF363D66U, INK);
        offset += 100;
    }
    ft_size_t index = 0U;
    while (index < WALL_COUNT)
    {
        const vault_wall &wall = WALLS[index++];
        block(model, wall.left, wall.back, wall.right, wall.front,
            0, 75, 0xFF8986C8U, 0xFF504C89U);
    }
    uint32_t gate = 0xFFBF526AU;

    if (keys == 3U)
        gate = MINT;
    block(model, -90, -510, 90, -425, 0, 4, gate, INK);
    block(model, -120, -530, -90, -480, 0, 140, SNOW, gate);
    block(model, 90, -530, 120, -480, 0, 140, SNOW, gate);
    block(model, -120, -530, 120, -480, 140, 160, SNOW, gate);
    beacon(model, -625, GOLD, keys & 1U);
    beacon(model, 625, MINT, keys & 2U);
    const double center = room.horizontal;
    const double depth = room.depth;

    block(model, center - 32, depth - 15, center + 32, depth + 35, 1, 3, INK, INK);
    block(model, center - 23, depth - 20, center + 23, depth + 20, 3, 55, GOLD, 0xFFD64752U);
    block(model, center - 28, depth - 25, center + 28, depth + 25, 55, 96, SNOW, GOLD);
    block(model, center - 20, depth + 25, center + 20, depth + 28, 62, 87, INK, INK);
    return ;
}

static int32_t overlay(ft_renderer &renderer, const vault_menu &menu, uint32_t keys, ft_bool won) noexcept
{
    const char *options[] = {"PLAY", "SAVE", "LOAD", "RESTART", "QUIT"};
    const char *hint = "FIND BOTH BEACONS    ESC MENU";

    if (keys == 3U)
        hint = "REACH THE GATE    ESC MENU";
    if (won)
        hint = "VAULT OPEN    ESC MENU";
    uint32_t first = 0xFF43436AU;
    uint32_t second = 0xFF43436AU;

    if ((keys & 1U) != 0U)
        first = GOLD;
    if ((keys & 2U) != 0U)
        second = MINT;
    int32_t status = label(renderer, hint, 170, 1);
    if (status == FT_ERR_SUCCESS)
        status = renderer.fill({12, 8, 10, 7}, first);
    if (status == FT_ERR_SUCCESS)
        status = renderer.fill({26, 8, 10, 7}, second);
    if (!menu.open || status != FT_ERR_SUCCESS)
        return (status);
    status = renderer.fill({92, 22, 136, 136}, MINT);
    if (status == FT_ERR_SUCCESS)
        status = renderer.fill({93, 23, 134, 134}, INK);
    if (status == FT_ERR_SUCCESS)
        status = label(renderer, "BEACON VAULT", 32, 2);
    int32_t index = 0;

    while (index < 5 && status == FT_ERR_SUCCESS)
    {
        if (static_cast<uint32_t>(index) == menu.selection)
            status = renderer.fill({104, 49 + index * 18, 112, 16}, 0xFF544E9AU);
        if (status == FT_ERR_SUCCESS)
            status = label(renderer, options[index], 52 + index * 18, 2);
        ++index;
    }
    if (status == FT_ERR_SUCCESS)
        status = label(renderer, menu.message, 144, 1);
    return (status);
}

int32_t vault_draw(const vault &room, ft_renderer &renderer, const vault_menu &menu) noexcept
{
    static double values[320 * 180];
    const ft_depth_buffer depth = {values, 320U * 180U};
    ft_camera camera;
    mesh model;
    uint32_t keys;
    int32_t status = vault_keys(room, keys);

    if (status != FT_ERR_SUCCESS)
        return (status);
    camera.projection = FT_CAMERA_ORTHOGRAPHIC;
    camera.vertical_span = 1260.0;
    camera.far_plane = 3000.0;
    camera.pose = {1, 0, 0, 0, 0.6, 1640, 0, 0.8, 0, -0.8, 0.6, 1200};
    model.count = 0U;
    build(model, room, keys);
    status = renderer.begin(INK, 0xFF080B18U);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = render3d_clear(renderer, depth);
    if (status == FT_ERR_SUCCESS)
        status = render3d_batch(renderer, camera, depth, model.faces, model.count);
    if (status == FT_ERR_SUCCESS)
        status = overlay(renderer, menu, keys, vault_won(room, keys));
    if (status != FT_ERR_SUCCESS)
    {
        (void)renderer.cancel();
        return (status);
    }
    return (renderer.finish());
}
