#ifndef FT_TRANSFORM_HPP
# define FT_TRANSFORM_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_transform_handle
{
    ft_size_t index;
    uint64_t generation;
};

struct ft_transform_local
{
    double position_x = 0.0;
    double position_y = 0.0;
    double radians = 0.0; // Rotation about Z.
    double scale_x = 1.0;
    double scale_y = 1.0;
    double position_z = 0.0;
    double radians_x = 0.0;
    double radians_y = 0.0;
    double scale_z = 1.0;
};

// Affine matrix acting on column vectors. The first six members retain
// their planar order. The implicit fourth row is (0, 0, 0, 1).
struct ft_transform_world
{
    double xx;
    double xy;
    double position_x;
    double yx;
    double yy;
    double position_y;
    double xz = 0.0;
    double yz = 0.0;
    double zx = 0.0;
    double zy = 0.0;
    double zz = 1.0;
    double position_z = 0.0;
};

struct ft_transform_slot;

// Single-threaded hierarchy. Persist IDs, never live handles.
class ft_transform_tree
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        uint8_t _initialised_state;
        ft_transform_slot *_slots;
        ft_size_t _capacity;
        ft_transform_slot *_free;

        ft_transform_slot **lookup(uint64_t stable_id) const noexcept;
        void detach(ft_transform_slot &slot) noexcept;
        ft_bool contains(ft_transform_handle handle) const noexcept;

    public:
        ft_transform_tree() noexcept;
        ~ft_transform_tree() noexcept;
        ft_transform_tree(const ft_transform_tree &other) = delete;
        ft_transform_tree(ft_transform_tree &&other) = delete;
        ft_transform_tree &operator=(const ft_transform_tree &other) = delete;
        ft_transform_tree &operator=(ft_transform_tree &&other) = delete;

        int32_t initialize(ft_size_t capacity) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_transform_tree &other) noexcept;

        int32_t create(uint64_t stable_id, ft_transform_handle &handle) noexcept;
        int32_t find(uint64_t stable_id, ft_transform_handle &handle) const noexcept;
        int32_t remove(ft_transform_handle handle) noexcept;
        int32_t set_local(ft_transform_handle handle, const ft_transform_local &local) noexcept;
        int32_t get_local(ft_transform_handle handle, ft_transform_local &local) const noexcept;
        int32_t set_parent(ft_transform_handle handle, ft_transform_handle parent) noexcept;
        int32_t get_parent(ft_transform_handle handle, ft_transform_handle &parent) const noexcept;
        int32_t get_world(ft_transform_handle handle, ft_transform_world &world) const noexcept;
};

#endif
