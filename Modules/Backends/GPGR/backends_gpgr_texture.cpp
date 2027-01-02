#include "gpgr_texture_internal.hpp"
#include "../../Core/Errno/errno_internal.hpp"

ft_gpu_texture::ft_gpu_texture() noexcept
    : _image(0U), _size{}, _key{}, _initialised_state(FT_CLASS_STATE_UNINITIALISED)
{
    return ;
}

ft_gpu_texture::~ft_gpu_texture() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_gpu_texture::replace(const ft_sprite_view &image, ft_texture_key key) noexcept
{
    GLuint next = 0U;
    const int32_t status = gpgr_create_texture(next, image.size, image.pixels,
        static_cast<GLint>(image.stride));
    if (status != FT_ERR_SUCCESS)
    {
        if (next)
            glDeleteTextures(1, &next);
        return (status);
    }
    if (this->_image)
        glDeleteTextures(1, &this->_image);
    this->_image = next;
    this->_size = image.size;
    this->_key = key;
    return (FT_ERR_SUCCESS);
}

static int32_t gpgr_validate_texture(const ft_sprite_view &image) noexcept
{
    const int32_t status = render2d_validate_image(image);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (image.stride > INT32_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    return (FT_ERR_SUCCESS);
}

int32_t ft_gpu_texture::initialize(const ft_sprite_view &image, ft_texture_key key) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_gpu_texture::initialize",
            "object is already initialised");
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    int32_t status = gpgr_validate_texture(image);
    if (status)
        return (status);
    if (!gpgr_has_current_context())
        return (FT_ERR_INVALID_STATE);
#ifndef __APPLE__
    if (!gpgr_load_gl_functions())
        return (FT_ERR_INITIALIZATION_FAILED);
#endif
    status = this->replace(image, key);
    if (!status)
        this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (status);
}

int32_t ft_gpu_texture::destroy() noexcept
{
    if (this->_image)
        glDeleteTextures(1, &this->_image);
    this->_image = 0U;
    this->_key = {};
    this->_size = {};
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_gpu_texture::move(ft_gpu_texture &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_gpu_texture::move",
            "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    (void)this->destroy();
    this->_image = other._image;
    this->_size = other._size;
    this->_key = other._key;
    this->_initialised_state = other._initialised_state;
    other._image = 0U;
    return (other.destroy());
}

ft_render_size ft_gpu_texture::size() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_gpu_texture::size");
    return (this->_size);
}

ft_bool ft_gpu_texture::matches(ft_texture_key key) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_gpu_texture::matches");
    return (key.asset != 0U && key.asset == this->_key.asset && key.revision == this->_key.revision);
}

int32_t ft_gpu_texture::refresh(const ft_sprite_view &image, ft_texture_key key) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_gpu_texture::refresh");
    const int32_t status = gpgr_validate_texture(image);
    if (status)
        return (status);
    if (this->matches(key))
    {
        if (image.size.width != this->_size.width || image.size.height != this->_size.height)
            return (FT_ERR_INVALID_ARGUMENT);
        return (FT_ERR_SUCCESS);
    }
    return (this->replace(image, key));
}
