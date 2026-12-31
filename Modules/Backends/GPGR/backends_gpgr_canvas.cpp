#include "ft_gpu_canvas.hpp"
#include "../../Core/Errno/errno_internal.hpp"

static const char *const canvas_vertex = R"(#version 150
uniform vec4 destinations[64];
uniform vec4 sources[64];
uniform vec2 outputSize;
flat out ivec4 region;
flat out ivec4 bounds;
void main()
{
    const int indices[6] = int[6](0, 1, 2, 2, 1, 3);
    int index = indices[gl_VertexID % 6];
    vec2 corner = vec2(index & 1, (index >> 1) & 1);
    vec4 destination = destinations[gl_VertexID / 6];
    vec4 source = sources[gl_VertexID / 6];
    region = ivec4(source);
    bounds = ivec4(destination);
    vec2 position = (destination.xy + destination.zw * corner) / outputSize;
    gl_Position = vec4(2.0 * position - 1.0, 0.0, 1.0);
}
)";

static const char *const canvas_fragment = R"(#version 150
uniform sampler2D sheet;
flat in ivec4 region;
flat in ivec4 bounds;
out vec4 color;
void main()
{
    uvec2 local = uvec2(ivec2(gl_FragCoord.xy) - bounds.xy);
    ivec2 offset = ivec2(local * uvec2(abs(region.zw)) / uvec2(bounds.zw));
    if (region.w < 0)
        offset.y = -1 - offset.y;
    color = texelFetch(sheet, region.xy + offset, 0);
}
)";

static int32_t canvas_status() noexcept
{
    const GLenum error = glGetError();

    if (error == GL_NO_ERROR)
        return (FT_ERR_SUCCESS);
    while (glGetError() != GL_NO_ERROR)
        continue ;
    if (error == GL_OUT_OF_MEMORY)
        return (FT_ERR_NO_MEMORY);
    return (FT_ERR_INTERNAL);
}

static int32_t check_size(ft_render_size size) noexcept
{
    if (size.width <= 0 || size.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    GLint limit = 0;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &limit);
    if (size.width > limit || size.height > limit || size.width > 65535 || size.height > 65535)
        return (FT_ERR_OUT_OF_RANGE);
    return (FT_ERR_SUCCESS);
}

static int32_t create_texture(GLuint &texture, ft_render_size size,
    const uint32_t *pixels, GLint stride) noexcept
{
    const int32_t status = check_size(size);
    if (status != FT_ERR_SUCCESS)
        return (status);
    glActiveTexture(GL_TEXTURE0);
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0U);
    glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0);
    glPixelStorei(GL_UNPACK_SKIP_ROWS, 0);
    glPixelStorei(GL_UNPACK_SWAP_BYTES, GL_FALSE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, stride);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, size.width, size.height, 0,
        GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, pixels);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    return (canvas_status());
}

ft_gpu_canvas::ft_gpu_canvas() noexcept
    : _array(0U), _framebuffer(0U), _target(0U), _image(0U), _size{},
      _sheet{}, _initialised_state(FT_CLASS_STATE_UNINITIALISED)
{
    return ;
}

ft_gpu_canvas::~ft_gpu_canvas() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_gpu_canvas::replace_target(ft_render_size size) noexcept
{
    GLuint texture = 0U;
    GLuint framebuffer = 0U;
    int32_t status = create_texture(texture, size, nullptr, 0);

    if (status == FT_ERR_SUCCESS)
    {
        glGenFramebuffers(1, &framebuffer);
        glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);
        const GLenum complete = glCheckFramebufferStatus(GL_FRAMEBUFFER);
        glDisable(GL_SCISSOR_TEST);
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        glClearColor(0.0F, 0.0F, 0.0F, 1.0F);
        glClear(GL_COLOR_BUFFER_BIT);
        glBindFramebuffer(GL_FRAMEBUFFER, 0U);
        status = canvas_status();
        if (status == FT_ERR_SUCCESS && complete != GL_FRAMEBUFFER_COMPLETE)
            status = FT_ERR_INITIALIZATION_FAILED;
    }
    if (status != FT_ERR_SUCCESS)
    {
        glDeleteFramebuffers(1, &framebuffer);
        glDeleteTextures(1, &texture);
        return (status);
    }
    glDeleteFramebuffers(1, &this->_framebuffer);
    glDeleteTextures(1, &this->_target);
    this->_target = texture;
    this->_framebuffer = framebuffer;
    this->_size = size;
    return (FT_ERR_SUCCESS);
}

int32_t ft_gpu_canvas::initialize(ft_render_size size) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_gpu_canvas::initialize", "already initialised");
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    if (size.width <= 0 || size.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (!glGetString(GL_VERSION))
        return (FT_ERR_INVALID_STATE);
#ifndef __APPLE__
    if (!gpgr_load_gl_functions())
        return (FT_ERR_INITIALIZATION_FAILED);
#endif
    int32_t status = this->_shader.initialize(canvas_vertex, canvas_fragment);
    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    glGenVertexArrays(1, &this->_array);
    status = this->replace_target(size);
    if (status != FT_ERR_SUCCESS)
        (void)this->destroy();
    return (status);
}

int32_t ft_gpu_canvas::destroy() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        glUseProgram(0U);
        glDeleteVertexArrays(1, &this->_array);
        glDeleteFramebuffers(1, &this->_framebuffer);
        glDeleteTextures(1, &this->_target);
        glDeleteTextures(1, &this->_image);
        (void)this->_shader.destroy();
    }
    this->_array = 0U;
    this->_framebuffer = 0U;
    this->_target = 0U;
    this->_image = 0U;
    this->_size = {};
    this->_sheet = {};
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_gpu_canvas::move(ft_gpu_canvas &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_gpu_canvas::move", "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    (void)this->destroy();
    if (other._initialised_state == FT_CLASS_STATE_DESTROYED)
        return (FT_ERR_SUCCESS);
    const int32_t status = this->_shader.move(other._shader);
    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_array = other._array;
    this->_framebuffer = other._framebuffer;
    this->_target = other._target;
    this->_image = other._image;
    this->_size = other._size;
    this->_sheet = other._sheet;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    other._initialised_state = FT_CLASS_STATE_DESTROYED;
    return (other.destroy());
}

int32_t ft_gpu_canvas::resize(ft_render_size size) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_gpu_canvas::resize");
    if (size.width == this->_size.width && size.height == this->_size.height)
        return (FT_ERR_SUCCESS);
    return (this->replace_target(size));
}

int32_t ft_gpu_canvas::upload(const ft_sprite_view &image) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_gpu_canvas::upload");
    int32_t status = render2d_validate_image(image);

    if (status != FT_ERR_SUCCESS)
        return (status);
    if (image.stride > INT32_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    GLuint texture = 0U;
    status = create_texture(texture, image.size, image.pixels, static_cast<GLint>(image.stride));
    if (status != FT_ERR_SUCCESS)
    {
        glDeleteTextures(1, &texture);
        return (status);
    }
    glDeleteTextures(1, &this->_image);
    this->_image = texture;
    this->_sheet = image.size;
    return (FT_ERR_SUCCESS);
}

void ft_gpu_canvas::bind(GLuint framebuffer, GLuint texture, ft_render_size size) const noexcept
{
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    glViewport(0, 0, size.width, size.height);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_DITHER);
    glDisable(GL_FRAMEBUFFER_SRGB);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    glBindVertexArray(this->_array);
    this->_shader.use();
    return ;
}

int32_t ft_gpu_canvas::clear(uint32_t background) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_gpu_canvas::clear");
    this->bind(this->_framebuffer, 0U, this->_size);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glClearColor(static_cast<float>((background >> 16U) & 255U) / 255.0F,
        static_cast<float>((background >> 8U) & 255U) / 255.0F,
        static_cast<float>(background & 255U) / 255.0F, 1.0F);
    glClear(GL_COLOR_BUFFER_BIT);
    glBindFramebuffer(GL_FRAMEBUFFER, 0U);
    return (canvas_status());
}

void ft_gpu_canvas::emit(const ft_sprite_instance *sprites, ft_size_t count,
    ft_render_size output) const noexcept
{
    glUniform2f(this->_shader.uniform("outputSize"), static_cast<float>(output.width),
        static_cast<float>(output.height));
    const GLint sources = this->_shader.uniform("sources[0]");
    const GLint destinations = this->_shader.uniform("destinations[0]");
    GLfloat uv[64][4];
    GLfloat positions[64][4];

    while (count)
    {
        GLsizei batch = 0;
        while (batch < 64 && count)
        {
            const ft_render_rect &source = sprites->source;
            const ft_render_rect &destination = sprites->destination;
            uv[batch][0] = static_cast<float>(source.x);
            uv[batch][1] = static_cast<float>(source.y);
            uv[batch][2] = static_cast<float>(source.width);
            uv[batch][3] = static_cast<float>(source.height);
            positions[batch][0] = static_cast<float>(destination.x);
            positions[batch][1] = static_cast<float>(destination.y);
            positions[batch][2] = static_cast<float>(destination.width);
            positions[batch][3] = static_cast<float>(destination.height);
            ++sprites;
            ++batch;
            --count;
        }
        glUniform4fv(sources, batch, uv[0]);
        glUniform4fv(destinations, batch, positions[0]);
        glDrawArrays(GL_TRIANGLES, 0, batch * 6);
    }
    return ;
}

int32_t ft_gpu_canvas::draw(const ft_sprite_instance *sprites, ft_size_t count) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_gpu_canvas::draw");
    if (count == 0U)
        return (FT_ERR_SUCCESS);
    if (sprites == nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_sprite_instance))
        return (FT_ERR_OUT_OF_RANGE);
    if (!this->_image)
        return (FT_ERR_INVALID_STATE);
    ft_size_t index = 0U;
    while (index < count)
    {
        const ft_render_rect &source = sprites[index].source;
        const ft_render_rect &destination = sprites[index++].destination;
        if (source.width <= 0 || source.height <= 0 || destination.width <= 0 || destination.height <= 0)
            return (FT_ERR_INVALID_ARGUMENT);
        if (destination.width > 65535 || destination.height > 65535)
            return (FT_ERR_OUT_OF_RANGE);
        if (source.x < 0 || source.y < 0 || source.x > this->_sheet.width - source.width
            || source.y > this->_sheet.height - source.height)
            return (FT_ERR_OUT_OF_RANGE);
    }
    this->bind(this->_framebuffer, this->_image, this->_size);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    this->emit(sprites, count, this->_size);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDisable(GL_BLEND);
    glBindFramebuffer(GL_FRAMEBUFFER, 0U);
    return (canvas_status());
}

int32_t ft_gpu_canvas::capture(uint32_t *pixels, ft_size_t count) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_gpu_canvas::capture");
    if (!pixels)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count < static_cast<ft_size_t>(this->_size.width) * static_cast<ft_size_t>(this->_size.height))
        return (FT_ERR_OUT_OF_RANGE);
    glBindFramebuffer(GL_FRAMEBUFFER, this->_framebuffer);
    glBindBuffer(GL_PIXEL_PACK_BUFFER, 0U);
    glPixelStorei(GL_PACK_SKIP_PIXELS, 0);
    glPixelStorei(GL_PACK_SKIP_ROWS, 0);
    glPixelStorei(GL_PACK_SWAP_BYTES, GL_FALSE);
    glPixelStorei(GL_PACK_ALIGNMENT, 4);
    glPixelStorei(GL_PACK_ROW_LENGTH, 0);
    glReadPixels(0, 0, this->_size.width, this->_size.height, GL_BGRA,
        GL_UNSIGNED_INT_8_8_8_8_REV, pixels);
    glBindFramebuffer(GL_FRAMEBUFFER, 0U);
    return (canvas_status());
}

int32_t ft_gpu_canvas::present(ft_render_size framebuffer) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_gpu_canvas::present");
    if (framebuffer.width <= 0 || framebuffer.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (framebuffer.width > 65535 || framebuffer.height > 65535)
        return (FT_ERR_OUT_OF_RANGE);
    this->bind(0U, this->_target, framebuffer);
    glDisable(GL_BLEND);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    const ft_sprite_instance screen = {{0, this->_size.height, this->_size.width, -this->_size.height},
        {0, 0, framebuffer.width, framebuffer.height}};
    this->emit(&screen, 1U, framebuffer);
    return (canvas_status());
}
