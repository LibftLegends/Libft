#include "shader.hpp"
#include <cmath>

int32_t shader_fragment(const ft_material &material, ft_fragment fragment,
    const ft_shader_stage *stages, ft_size_t count, ft_material_sample &output) noexcept
{
    if ((!stages && count) || !std::isfinite(fragment.depth) || fragment.depth < 0.0
        || !std::isfinite(fragment.u) || !std::isfinite(fragment.v))
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_shader_stage))
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0U;
    while (index < count)
    {
        if (!stages[index++].apply)
            return (FT_ERR_INVALID_ARGUMENT);
    }
    ft_material_sample sample = {};
    int32_t status = material_sample(material, fragment.u, fragment.v, sample);
    if (status != FT_ERR_SUCCESS)
        return (status);
    index = 0U;
    while (index < count && !sample.discard)
    {
        const ft_shader_stage &stage = stages[index++];
        status = stage.apply(stage.context, fragment, sample);
        if (status != FT_ERR_SUCCESS)
            return (status);
        if (sample.discard != FT_FALSE && sample.discard != FT_TRUE)
            return (FT_ERR_INVALID_ARGUMENT);
    }
    if (sample.discard)
        sample.color = 0U;
    output = sample;
    return (FT_ERR_SUCCESS);
}
