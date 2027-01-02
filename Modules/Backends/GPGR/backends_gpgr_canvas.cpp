#include "ft_gpu_canvas.hpp"
#include "gpgr_texture_internal.hpp"
#include "../../Core/Errno/errno_internal.hpp"

#ifdef __APPLE__
# include "../../System/Compatebility/compatebility_gpu_surface.hpp"
#endif

ft_bool gpgr_has_current_context() noexcept
{
#ifdef __APPLE__
    return (cmp_gpu_context_current());
#else
    return (glGetString(GL_VERSION) != ft_nullptr);
#endif
}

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

const char *gpu_canvas_vertex_source() noexcept
{
    return (canvas_vertex);
}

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

static const char *const material_fragment = R"(#version 150
uniform sampler2D sheet;
uniform vec4 tint;
uniform int cutoff;
flat in ivec4 region;
flat in ivec4 bounds;
out vec4 color;
void main()
{
    uvec2 local = uvec2(ivec2(gl_FragCoord.xy) - bounds.xy);
    ivec2 offset = ivec2(local * uvec2(abs(region.zw)) / uvec2(bounds.zw));
    if (region.w < 0)
        offset.y = -1 - offset.y;
    vec4 pixel = texelFetch(sheet, region.xy + offset, 0);
    color = floor(pixel * tint * 255.0 + 0.5) / 255.0;
    if (cutoff >= 0)
        color.a = step(float(cutoff), floor(color.a * 255.0 + 0.5));
}
)";

static const char *const resolve_fragment = R"(#version 150
uniform sampler2D sheet;
uniform vec4 transformRows[3];
flat in ivec4 region;
flat in ivec4 bounds;
out vec4 color;
void main()
{
    uvec2 local = uvec2(ivec2(gl_FragCoord.xy) - bounds.xy);
    ivec2 offset = ivec2(local * uvec2(region.zw) / uvec2(bounds.zw));
    vec4 pixel = texelFetch(sheet, region.xy + offset, 0);
    vec4 bytes = vec4(floor(pixel.rgb * 255.0 + 0.5), 1.0);
    vec3 rgb = vec3(dot(bytes, transformRows[0]), dot(bytes, transformRows[1]),
        dot(bytes, transformRows[2]));
    color = vec4(floor(clamp(rgb, 0.0, 255.0) + 0.5) / 255.0, pixel.a);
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

int32_t gpgr_create_texture(GLuint &texture, ft_render_size size,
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
    int32_t status = gpgr_create_texture(texture, size, nullptr, 0);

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
    if (!gpgr_has_current_context())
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
        (void)this->_lighting_shader.destroy();
        (void)this->_resolve_shader.destroy();
        (void)this->_material_shader.destroy();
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
    if (other._lighting_shader.ready())
        (void)this->_lighting_shader.move(other._lighting_shader);
    if (other._resolve_shader.ready())
        (void)this->_resolve_shader.move(other._resolve_shader);
    if (other._material_shader.ready())
        (void)this->_material_shader.move(other._material_shader);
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
    status = gpgr_create_texture(texture, image.size, image.pixels, static_cast<GLint>(image.stride));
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
    ft_render_size output, const ft_gpu_material *material) const noexcept
{
    const ft_gpu_shader *program = &this->_shader;
    uint32_t tint = 0xffffffffU;
    int32_t cutoff = -1;
    if (material)
    {
        tint = material->tint;
        if (material->mode == FT_MATERIAL_OPAQUE)
            cutoff = 0;
        if (material->mode == FT_MATERIAL_MASK)
            cutoff = material->cutoff;
        program = &this->_material_shader;
        if (material->program)
            program = material->program;
        program->use();
        glUniform1i(program->uniform("sheet"), 0);
        glUniform1i(program->uniform("cutoff"), cutoff);
        glUniform4f(program->uniform("tint"),
            static_cast<float>((tint >> 16U) & 255U) / 255.0F,
            static_cast<float>((tint >> 8U) & 255U) / 255.0F,
            static_cast<float>(tint & 255U) / 255.0F, static_cast<float>(tint >> 24U) / 255.0F);
    }
    glUniform2f(program->uniform("outputSize"), static_cast<float>(output.width),
        static_cast<float>(output.height));
    const GLint sources = program->uniform("sources[0]");
    const GLint destinations = program->uniform("destinations[0]");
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
    return (this->draw_sheet(this->_image, this->_sheet, sprites, count));
}

int32_t ft_gpu_canvas::draw(const ft_gpu_texture &texture, const ft_sprite_instance *sprites,
    ft_size_t count) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_gpu_canvas::draw");
    const ft_render_size sheet = texture.size();
    return (this->draw_sheet(texture._image, sheet, sprites, count));
}

int32_t ft_gpu_canvas::draw_material(const ft_gpu_material &material,
    const ft_sprite_instance *sprites, ft_size_t count) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_gpu_canvas::draw_material");
    const int32_t status = gpu_material_validate(material);
    if (status)
        return (status);
    const ft_render_size sheet = material.texture->size();
    if (material.program && (material.program->uniform("outputSize") < 0
            || material.program->uniform("destinations[0]") < 0))
        return (FT_ERR_INVALID_ARGUMENT);
    return (this->draw_sheet(material.texture->_image, sheet, sprites, count, &material));
}

int32_t ft_gpu_canvas::draw_sheet(GLuint image, ft_render_size sheet,
    const ft_sprite_instance *sprites, ft_size_t count, const ft_gpu_material *material) noexcept
{
    if (count == 0U)
        return (FT_ERR_SUCCESS);
    if (sprites == nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_sprite_instance))
        return (FT_ERR_OUT_OF_RANGE);
    if (!image)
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
        if (source.x < 0 || source.y < 0 || source.x > sheet.width - source.width
            || source.y > sheet.height - source.height)
            return (FT_ERR_OUT_OF_RANGE);
    }
    if (material && !material->program && !this->_material_shader.ready())
    {
        const int32_t status = this->_material_shader.initialize(canvas_vertex, material_fragment);
        if (status)
            return (status);
    }
    this->bind(this->_framebuffer, image, this->_size);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    this->emit(sprites, count, this->_size, material);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDisable(GL_BLEND);
    glBindFramebuffer(GL_FRAMEBUFFER, 0U);
    return (canvas_status());
}

ft_render_size ft_gpu_canvas::size() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_gpu_canvas::size");
    return (this->_size);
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

int32_t ft_gpu_canvas::resolve(const ft_gpu_canvas &source,
    const ft_color_matrix &matrix) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_gpu_canvas::resolve");
    const ft_render_size input = source.size();
    if (this == &source)
        return (FT_ERR_INVALID_ARGUMENT);
    int32_t status = render_target_validate_matrix(matrix);
    if (status)
        return (status);
    if (!this->_resolve_shader.ready())
    {
        status = this->_resolve_shader.initialize(canvas_vertex, resolve_fragment);
        if (status)
            return (status);
    }
    GLfloat rows[3][4];
    uint32_t row = 0U;
    while (row < 3U)
    {
        uint32_t column = 0U;
        while (column < 4U)
        {
            rows[row][column] = static_cast<float>(matrix.rows[row][column]);
            ++column;
        }
        ++row;
    }
    this->bind(this->_framebuffer, source._target, this->_size);
    glDisable(GL_BLEND);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    this->_resolve_shader.use();
    glUniform4fv(this->_resolve_shader.uniform("transformRows[0]"), 3, rows[0]);
    const ft_sprite_instance quad = {{0, 0, input.width, input.height},
        {0, 0, this->_size.width, this->_size.height}};
    ft_gpu_material pass = {};
    pass.program = &this->_resolve_shader;
    this->emit(&quad, 1U, this->_size, &pass);
    glBindFramebuffer(GL_FRAMEBUFFER, 0U);
    return (canvas_status());
}

static const char *const lighting_fragment = R"(#version 150
uniform sampler2D sheet;
uniform sampler2D normalMap;
uniform sampler2D shadowMap;
uniform int useNormals;
uniform int useShadow;
uniform int receiver;
uniform int radius;
uniform int lightCount;
uniform vec3 ambient;
uniform vec4 directions[8];
uniform vec3 channels[8];
flat in ivec4 region;
flat in ivec4 bounds;
out vec4 color;

float visibility(ivec2 position)
{
    if (useShadow == 0)
        return 1.0;
    if (useShadow == 2)
        return texelFetch(shadowMap, position, 0).r;
    ivec2 limit = textureSize(shadowMap, 0) - 1;
    ivec2 first = max(ivec2(0), position - radius);
    ivec2 last = min(limit, position + radius);
    float lit = 0.0;
    for (int y = first.y; y <= last.y; ++y)
    {
        for (int x = first.x; x <= last.x; ++x)
        {
            int depth = int(texelFetch(shadowMap, ivec2(x, y), 0).r * 255.0 + 0.5);
            if (depth == 0 || depth >= receiver)
                lit += 1.0;
        }
    }
    ivec2 extent = last - first + 1;
    return lit / float(extent.x * extent.y);
}

void main()
{
    uvec2 local = uvec2(ivec2(gl_FragCoord.xy) - bounds.xy);
    ivec2 position = region.xy + ivec2(local * uvec2(region.zw) / uvec2(bounds.zw));
    vec4 pixel = texelFetch(sheet, position, 0);
    vec3 normal = vec3(0.0, 0.0, 1.0);
    if (useNormals != 0)
    {
        vec3 unpacked = floor(texelFetch(normalMap, position, 0).rgb * 255.0 + 0.5) - 128.0;
        if (dot(unpacked, unpacked) > 0.0)
            normal = normalize(unpacked);
    }
    vec3 direct = vec3(0.0);
    for (int index = 0; index < lightCount; ++index)
    {
        float cosine = clamp(dot(normal, normalize(directions[index].xyz)), 0.0, 1.0);
        direct += channels[index] * min(255.0, cosine * directions[index].w);
    }
    vec3 light = min(vec3(1.0), ambient + direct * visibility(position));
    color = vec4(floor(pixel.rgb * light * 255.0 + 0.5) / 255.0, pixel.a);
}
)";

static void lighting_rgb(uint32_t color, GLfloat *values) noexcept
{
    values[0] = static_cast<float>((color >> 16U) & 255U) / 255.0F;
    values[1] = static_cast<float>((color >> 8U) & 255U) / 255.0F;
    values[2] = static_cast<float>(color & 255U) / 255.0F;
    return ;
}

static void lighting_uniforms(const ft_gpu_shader &shader, const ft_gpu_lighting &pass) noexcept
{
    GLfloat directions[FT_GPU_LIGHT_LIMIT][4];
    GLfloat channels[FT_GPU_LIGHT_LIMIT][3];
    GLfloat ambient[3];
    ft_size_t index = 0U;
    while (index < pass.count)
    {
        const ft_directional_light &light = pass.lights[index];
        const ft_render_position &direction = light.toward_light;
        const double scale = std::fmax(std::abs(direction.x),
            std::fmax(std::abs(direction.y), std::abs(direction.z)));
        directions[index][0] = static_cast<float>(direction.x / scale);
        directions[index][1] = static_cast<float>(direction.y / scale);
        directions[index][2] = static_cast<float>(direction.z / scale);
        directions[index][3] = static_cast<float>(light.intensity);
        lighting_rgb(light.rgb, channels[index]);
        ++index;
    }
    lighting_rgb(pass.ambient, ambient);
    shader.use();
    glUniform3fv(shader.uniform("ambient"), 1, ambient);
    glUniform1i(shader.uniform("lightCount"), static_cast<GLint>(pass.count));
    if (pass.count)
    {
        glUniform4fv(shader.uniform("directions[0]"), static_cast<GLsizei>(pass.count), directions[0]);
        glUniform3fv(shader.uniform("channels[0]"), static_cast<GLsizei>(pass.count), channels[0]);
    }
    glUniform1i(shader.uniform("normalMap"), 1);
    glUniform1i(shader.uniform("shadowMap"), 2);
    glUniform1i(shader.uniform("useNormals"), pass.normals != nullptr);
    GLint mode = 0;
    if (pass.shadow)
        mode = 1;
    else if (pass.visibility)
        mode = 2;
    glUniform1i(shader.uniform("useShadow"), mode);
    glUniform1i(shader.uniform("receiver"), pass.receiver_depth - pass.bias);
    glUniform1i(shader.uniform("radius"), static_cast<GLint>(pass.radius));
    return ;
}

int32_t ft_gpu_canvas::illuminate(const ft_gpu_canvas &source,
    const ft_gpu_lighting &pass) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_gpu_canvas::illuminate");
    const ft_render_size input = source.size();
    if (this == &source)
        return (FT_ERR_INVALID_ARGUMENT);
    int32_t status = gpu_lighting_validate(pass);
    if (status)
        return (status);
    if (pass.normals && (pass.normals->size().width != input.width
        || pass.normals->size().height != input.height))
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_gpu_texture *map = pass.shadow;
    if (pass.visibility)
        map = pass.visibility;
    if (map && (map->size().width != input.width || map->size().height != input.height))
        return (FT_ERR_INVALID_ARGUMENT);
    if (!this->_lighting_shader.ready())
    {
        status = this->_lighting_shader.initialize(canvas_vertex, lighting_fragment);
        if (status)
            return (status);
    }
    this->bind(this->_framebuffer, source._target, this->_size);
    glDisable(GL_BLEND);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    lighting_uniforms(this->_lighting_shader, pass);
    if (pass.normals)
    {
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, pass.normals->_image);
    }
    if (map)
    {
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, map->_image);
    }
    glActiveTexture(GL_TEXTURE0);
    const ft_sprite_instance quad = {{0, 0, input.width, input.height},
        {0, 0, this->_size.width, this->_size.height}};
    ft_gpu_material material = {};
    material.program = &this->_lighting_shader;
    this->emit(&quad, 1U, this->_size, &material);
    glBindFramebuffer(GL_FRAMEBUFFER, 0U);
    return (canvas_status());
}
