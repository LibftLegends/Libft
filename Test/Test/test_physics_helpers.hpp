#ifndef TEST_PHYSICS_HELPERS_HPP
# define TEST_PHYSICS_HELPERS_HPP

#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/Collision/collision.hpp"

static constexpr ft_physics_body PLAYER = {{0.0, 0.0, 0.0}, {0.5, 1.0, 0.5}};

static int32_t setup_obstacle(geometry_aabb3 &box, ft_physics_vector lower, ft_physics_vector upper)
{
    const int32_t status = box.minimum.initialize(lower.x, lower.y, lower.z);

    if (status != FT_ERR_SUCCESS)
        return (status);
    return (box.maximum.initialize(upper.x, upper.y, upper.z));
}

#endif
