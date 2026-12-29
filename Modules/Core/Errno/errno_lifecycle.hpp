#ifndef FT_ERRNO_LIFECYCLE_HPP
# define FT_ERRNO_LIFECYCLE_HPP

#include <cstdint>

void    errno_abort_if_uninitialised_or_destroyed(uint8_t initialised_state,
            const char *method_name);
void    errno_abort_if_uninitialised(uint8_t initialised_state,
            const char *method_name);
void    errno_abort_lifecycle(uint8_t initialised_state, const char *method_name,
            const char *reason);

#endif
