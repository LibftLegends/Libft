#ifndef GPGR_FT_GPU_TEXTURE_HPP
# define GPGR_FT_GPU_TEXTURE_HPP

#include "../../Graphics/Texture/texture.hpp"
#include "gpgr_gl_funcs.hpp"

class ft_gpu_texture
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        friend class ft_gpu_canvas;
        GLuint _image;
        ft_render_size _size;
        ft_texture_key _key;
        uint8_t _initialised_state;

        int32_t replace(const ft_sprite_view &image, ft_texture_key key) noexcept;

    public:
        ft_gpu_texture() noexcept;
        ft_gpu_texture(const ft_gpu_texture &other) = delete;
        ft_gpu_texture(ft_gpu_texture &&other) = delete;
        ft_gpu_texture &operator=(const ft_gpu_texture &other) = delete;
        ft_gpu_texture &operator=(ft_gpu_texture &&other) = delete;
        ~ft_gpu_texture() noexcept;

        int32_t initialize(const ft_sprite_view &image, ft_texture_key key = {}) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_gpu_texture &other) noexcept;
        ft_render_size size() const noexcept;
        ft_bool matches(ft_texture_key key) const noexcept;
        int32_t refresh(const ft_sprite_view &image, ft_texture_key key = {}) noexcept;
};

#endif
