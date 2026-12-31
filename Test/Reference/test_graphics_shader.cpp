#include "../../Modules/Graphics/Shader/shader.hpp"
#include <cstdio>

static int32_t checker(void *context, const ft_fragment &fragment, ft_material_sample &sample) noexcept
{
    const int32_t span = *static_cast<const int32_t *>(context);
    if (((fragment.position.x / span) ^ (fragment.position.y / span)) & 1)
        sample.color ^= 0x00ffffffU;
    return (FT_ERR_SUCCESS);
}

int main()
{
    int32_t span = 8;
    const ft_shader_stage stage = {checker, &span};
    const ft_material material = {0xff123456U};
    int32_t index = 0;
    while (index < 65536)
    {
        const int32_t x = index % 256;
        const int32_t y = index / 256;
        const ft_fragment fragment = {{x, y}, x / 256.0, y / 256.0, 0};
        ft_material_sample sample = {};
        if (shader_fragment(material, fragment, &stage, 1U, sample) != FT_ERR_SUCCESS)
            return (1);
        uint32_t expected = 0xff123456U;
        if ((x % 16 < 8) != (y % 16 < 8))
            expected = 0xffedcba9U;
        if (sample.discard || sample.color != expected)
            return (1);
        ++index;
    }
    std::printf("65536 fragments verified\n");
    return (0);
}
