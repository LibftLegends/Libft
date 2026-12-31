#ifndef GPGR_FT_GPU_CANVAS_HPP
# define GPGR_FT_GPU_CANVAS_HPP

#include "../../Graphics/Render2D/render2d.hpp"
#include "ft_gpu_shader.hpp"
#include "ft_gpu_texture.hpp"
#include "../../Graphics/Material/gpu_material.hpp"
#include "../../Graphics/Lighting/gpu_lighting.hpp"
#include "../../Graphics/RenderTarget/render_target.hpp"

const char *gpu_canvas_vertex_source() noexcept;

class ft_gpu_canvas
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        ft_gpu_shader _shader;
        ft_gpu_shader _material_shader;
        ft_gpu_shader _resolve_shader;
        ft_gpu_shader _lighting_shader;
        GLuint _array;
        GLuint _framebuffer;
        GLuint _target;
        GLuint _image;
        ft_render_size _size;
        ft_render_size _sheet;
        uint8_t _initialised_state;

        int32_t draw_sheet(GLuint image, ft_render_size sheet,
            const ft_sprite_instance *sprites, ft_size_t count,
            const ft_gpu_material *material = nullptr) noexcept;
        int32_t replace_target(ft_render_size size) noexcept;
        void bind(GLuint framebuffer, GLuint texture, ft_render_size size) const noexcept;
        void emit(const ft_sprite_instance *sprites, ft_size_t count,
            ft_render_size output, const ft_gpu_material *material = nullptr) const noexcept;

    public:
        ft_gpu_canvas() noexcept;
        ft_gpu_canvas(const ft_gpu_canvas &other) = delete;
        ft_gpu_canvas(ft_gpu_canvas &&other) = delete;
        ft_gpu_canvas &operator=(const ft_gpu_canvas &other) = delete;
        ft_gpu_canvas &operator=(ft_gpu_canvas &&other) = delete;
        ~ft_gpu_canvas() noexcept;

        int32_t initialize(ft_render_size size) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_gpu_canvas &other) noexcept;
        ft_render_size size() const noexcept;
        int32_t resize(ft_render_size size) noexcept;
        int32_t upload(const ft_sprite_view &image) noexcept;
        int32_t clear(uint32_t background) noexcept;
        int32_t draw(const ft_sprite_instance *sprites, ft_size_t count) noexcept;
        int32_t draw(const ft_gpu_texture &texture, const ft_sprite_instance *sprites,
            ft_size_t count) noexcept;
        int32_t draw_material(const ft_gpu_material &material,
            const ft_sprite_instance *sprites, ft_size_t count) noexcept;
        int32_t illuminate(const ft_gpu_canvas &source, const ft_gpu_lighting &pass) noexcept;
        int32_t resolve(const ft_gpu_canvas &source,
            const ft_color_matrix &matrix = {}) noexcept;
        int32_t capture(uint32_t *pixels, ft_size_t count) const noexcept;
        int32_t present(ft_render_size framebuffer) const noexcept;
};

#endif
