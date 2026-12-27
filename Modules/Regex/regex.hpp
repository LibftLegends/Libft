#ifndef REGEX_HPP
# define REGEX_HPP

#include "../Basic/basic.hpp"
#include "../CPP_class/class_string.hpp"
#include "../Errno/errno.hpp"

typedef struct regex_capture_group
{
    ft_bool     matched;
    ft_size_t   start_index;
    ft_size_t   length;
} regex_capture_group;

int32_t     regex_validate_pattern(const char *pattern) noexcept;
int32_t     regex_is_match(const char *pattern, const char *text,
                ft_bool *is_match) noexcept;
int32_t     regex_search(const char *pattern, const char *text,
                ft_bool *is_found) noexcept;
// Counts non-overlapping ECMAScript matches and writes the count on success.
int32_t     regex_count_matches(const char *pattern, const char *text,
                ft_size_t *match_count) noexcept;
// The caller must initialize output and verify success before calling.
// ft_string::assign enforces the lifecycle state when storing the result.
int32_t     regex_replace_all(const char *pattern, const char *replacement,
                const char *text, ft_string *output) noexcept;
int32_t     regex_capture_count(const char *pattern,
                ft_size_t *capture_count) noexcept;
// Reports the required capture count when the supplied array is too small.
int32_t     regex_capture_groups(const char *pattern, const char *text,
                regex_capture_group *captures, ft_size_t capture_capacity,
                ft_size_t *capture_count) noexcept;

#endif
