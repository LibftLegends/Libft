#ifndef FT_GPU_SCENE_HPP
# define FT_GPU_SCENE_HPP

#include "../../Graphics/Mesh/upload.hpp"
#include "../../Graphics/Render3D/projection.hpp"
#include "../../Graphics/Lighting/deferred.hpp"
#include "../../Graphics/Shadow/depth_pass.hpp"
#include "ft_gpu_shader.hpp"

struct ft_gpu_geometry
{
    GLuint array;
    GLuint vertices;
    GLuint indices;
    GLsizei count;
};

struct ft_gpu_surface
{
    GLuint framebuffer;
    GLuint array;
    GLuint color;
    GLuint depth;
    ft_render_size size;
};

struct ft_gpu_scene_light
{
    const ft_gpu_surface *shadow;
    const ft_camera *camera;
    ft_deferred_light pass;
};

int32_t gpgr_illuminate_many(const ft_gpu_surface &target, const ft_gpu_surface &scene,
    const ft_camera &camera, const ft_gpu_scene_light *lights, ft_size_t count,
    const ft_gpu_shader &shader) noexcept;

ft_gpu_program_source gpgr_geometry_source() noexcept;
ft_gpu_program_source gpgr_deferred_source() noexcept;
int32_t gpgr_upload_geometry(ft_gpu_geometry &target, ft_mesh_view mesh) noexcept;
void gpgr_release_geometry(ft_gpu_geometry &target) noexcept;
int32_t gpgr_resize_surface(ft_gpu_surface &target, ft_render_size size) noexcept;
void gpgr_release_surface(ft_gpu_surface &target) noexcept;
int32_t gpgr_clear_surface(const ft_gpu_surface &target, uint32_t rgb) noexcept;
int32_t gpgr_draw_geometry(const ft_gpu_surface &target, const ft_gpu_geometry &mesh,
    const ft_camera &camera, const ft_gpu_shader &shader, uint32_t rgb) noexcept;
int32_t gpgr_illuminate(const ft_gpu_surface &target, const ft_gpu_surface &scene,
    const ft_camera &camera, const ft_gpu_surface &shadow, const ft_camera &light_camera,
    const ft_deferred_light &light, const ft_gpu_shader &shader) noexcept;

#endif
