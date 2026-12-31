#ifndef FT_DEVELOPMENT_DOCUMENTATION_HPP
# define FT_DEVELOPMENT_DOCUMENTATION_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_feature_help
{
    const char *name;
    const char *guide;
    const char *test_target;
    const char *dependencies;
};

ft_size_t development_feature_count() noexcept;
int32_t development_feature_at(ft_size_t index, ft_feature_help &output) noexcept;
int32_t development_feature_find(const char *name, ft_feature_help &output) noexcept;

#endif
