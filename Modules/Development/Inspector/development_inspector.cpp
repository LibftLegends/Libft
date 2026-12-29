#include "inspector.hpp"
#include <cmath>

int32_t development_inspect(const ft_simulation &simulation, ft_inspection_source source,
    ft_inspection_query query, ft_inspection_sample &output) noexcept
{
    ft_simulation_snapshot snapshot = {};
    int32_t status = simulation.capture(snapshot);

    if (status != FT_ERR_SUCCESS)
        return (status);
    if (source.read == nullptr || query.entity == nullptr || query.entity[0] == '\0'
        || query.property == nullptr || query.property[0] == '\0')
        return (FT_ERR_INVALID_ARGUMENT);
    ft_inspection_value value = {};

    status = source.read(source.context, query, value);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (value.kind == FT_INSPECTION_UNSET || value.kind > FT_INSPECTION_BOOLEAN
        || (value.kind == FT_INSPECTION_BOOLEAN && value.boolean_value > FT_TRUE)
        || (value.kind == FT_INSPECTION_REAL && !std::isfinite(value.real_value)))
        return (FT_ERR_INVALID_STATE);
    output = {FT_INSPECTION_VERSION, snapshot.next.index, snapshot.next.config, value};
    return (FT_ERR_SUCCESS);
}
