#ifndef VOXEL_LIFECYCLE_GUARD_HPP
# define VOXEL_LIFECYCLE_GUARD_HPP

#include "../../Core/Errno/errno_lifecycle.hpp"

class voxel_lifecycle_guard
{
    public:
        template <typename Owner>
        static void require_active(const Owner &owner, const char *method) noexcept
        {
            errno_abort_if_uninitialised_or_destroyed(owner._initialised_state, method);
            return ;
        }
};

#endif
