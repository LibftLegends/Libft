#pragma once

#include "vault.hpp"
#include "../../Modules/Graphics/Render3D/render3d.hpp"

constexpr ft_render_size CANVAS = {320, 180};

struct vault_menu
{
    ft_bool open = FT_TRUE;
    uint32_t selection = 0U;
    const char *message = "ENTER TO SELECT";
};

int32_t vault_draw(const vault &room, ft_renderer &renderer, const vault_menu &menu) noexcept;
