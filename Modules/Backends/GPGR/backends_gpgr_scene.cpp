#include "gpu_scene.hpp"

ft_gpu_program_source gpgr_geometry_source() noexcept
{
    static const char *const VERTEX = R"(#version 150
in vec3 position;
uniform mat4 clip;
void main()
{
    gl_Position = clip * vec4(position, 1.0);
}
)";
    static const char *const FRAGMENT = R"(#version 150
uniform vec3 albedo;
out vec4 color;
void main()
{
    color = vec4(albedo, 1.0);
}
)";
    return (ft_gpu_program_source{VERTEX, FRAGMENT});
}

ft_gpu_program_source gpgr_deferred_source() noexcept
{
    static const char *const VERTEX = R"(#version 150
void main()
{
    vec2 p = vec2((gl_VertexID << 1) & 2, gl_VertexID & 2);
    gl_Position = vec4(p * 2.0 - 1.0, 0.0, 1.0);
}
)";
    static const char *const FRAGMENT = R"(#version 150
uniform sampler2D paint;
uniform sampler2D depths;
uniform mat4 clip;
uniform int lightCount;
uniform float ambient;
uniform sampler2D maps[8];
uniform mat4 lightClip[8];
uniform vec3 depthParams[8];
uniform vec3 direction[8];
uniform vec3 radiance[8];
uniform float bias[8];
uniform int radius[8];
out vec4 color;
float linearDepth(float depth, vec3 depthParams)
{
    float value = depthParams.x * depth + depthParams.y;
    if (depthParams.z > 0.5)
        return 1.0 / value;
    return value;
}
float visibility(vec3 point, sampler2D lightDepth, int index)
{
    vec4 projected = lightClip[index] * vec4(point, 1.0);
    if (projected.w <= 0.0)
        return 1.0;
    vec3 uv = 0.5 + 0.5 * projected.xyz / projected.w;
    if (any(lessThan(uv, vec3(0.0))) || any(greaterThanEqual(uv, vec3(1.0))))
        return 1.0;
    ivec2 extent = textureSize(lightDepth,0);
    ivec2 center = ivec2(uv.xy * vec2(extent));
    ivec2 low = max(ivec2(0), center - ivec2(radius[index]));
    ivec2 high = min(extent - 1, center + ivec2(radius[index]));
    float receiver = linearDepth(uv.z, depthParams[index]);
    float lit = 0.0;
    int row = low.y;
    while (row <= high.y)
    {
        int col = low.x;
        while (col <= high.x)
        {
            float stored = texelFetch(lightDepth,ivec2(col,row),0).r;
            if (stored >= 1.0 || receiver - linearDepth(stored, depthParams[index]) <= bias[index])
                lit += 1.0;
            col++;
        }
        row++;
    }
    ivec2 area = high - low + 1;
    return lit / float(area.x * area.y);
}
vec3 contribution(vec3 point, vec3 normal, sampler2D mapDepth, int index)
{
    float diffuse = max(0.0, dot(normal, normalize(direction[index])));
    return diffuse * radiance[index] * visibility(point, mapDepth, index);
}
void main()
{
    ivec2 pixel = ivec2(gl_FragCoord.xy);
    vec3 base = texelFetch(paint,pixel,0).rgb;
    float depth = texelFetch(depths,pixel,0).r;
    vec2 uv = gl_FragCoord.xy / vec2(textureSize(depths,0));
    vec4 position = inverse(clip) * vec4(uv * 2.0 - 1.0,depth * 2.0 - 1.0,1.0);
    vec3 point = position.xyz / position.w;
    vec3 normal = normalize(cross(dFdx(point), dFdy(point)));
    if (depth < 1.0)
    {
        vec3 sum = vec3(ambient);
        // GLSL 1.50 requires constant sampler indices.
        if (lightCount > 0)
            sum += contribution(point, normal, maps[0], 0);
        if (lightCount > 1)
            sum += contribution(point, normal, maps[1], 1);
        if (lightCount > 2)
            sum += contribution(point, normal, maps[2], 2);
        if (lightCount > 3)
            sum += contribution(point, normal, maps[3], 3);
        if (lightCount > 4)
            sum += contribution(point, normal, maps[4], 4);
        if (lightCount > 5)
            sum += contribution(point, normal, maps[5], 5);
        if (lightCount > 6)
            sum += contribution(point, normal, maps[6], 6);
        if (lightCount > 7)
            sum += contribution(point, normal, maps[7], 7);
        base *= sum;
    }
    color = vec4(base,1.0);
}
)";
    return (ft_gpu_program_source{VERTEX, FRAGMENT});
}

static int32_t scene_error() noexcept
{
    GLenum error = glGetError();
    if (error == GL_NO_ERROR)
        return (FT_ERR_SUCCESS);
    while (glGetError() != GL_NO_ERROR)
    {
    }
    if (error == GL_OUT_OF_MEMORY)
        return (FT_ERR_NO_MEMORY);
    return (FT_ERR_SYSTEM);
}

void gpgr_release_geometry(ft_gpu_geometry &target) noexcept
{
    if (target.array)
        glDeleteVertexArrays(1, &target.array);
    if (target.vertices)
        glDeleteBuffers(1, &target.vertices);
    if (target.indices)
        glDeleteBuffers(1, &target.indices);
    target = {};
    return ;
}

int32_t gpgr_upload_geometry(ft_gpu_geometry &target, ft_mesh_view mesh) noexcept
{
    int32_t status = mesh_validate_upload(mesh);
    if (status)
        return (status);
    GLint previous = 0;
    GLint buffer = 0;
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &previous);
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &buffer);
    ft_gpu_geometry next{};
    glGenVertexArrays(1, &next.array);
    glGenBuffers(1, &next.vertices);
    glGenBuffers(1, &next.indices);
    if (!next.array || !next.vertices || !next.indices)
    {
        gpgr_release_geometry(next);
        (void)scene_error();
        return (FT_ERR_NO_MEMORY);
    }
    glBindVertexArray(next.array);
    glBindBuffer(GL_ARRAY_BUFFER, next.vertices);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(mesh.vertex_count * sizeof(ft_render_position)),
        mesh.vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_DOUBLE, GL_FALSE, sizeof(ft_render_position), nullptr);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, next.indices);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(mesh.index_count * sizeof(uint32_t)),
        mesh.indices, GL_STATIC_DRAW);
    next.count = static_cast<GLsizei>(mesh.index_count);
    glBindVertexArray(static_cast<GLuint>(previous));
    glBindBuffer(GL_ARRAY_BUFFER, static_cast<GLuint>(buffer));
    status = scene_error();
    if (status)
    {
        gpgr_release_geometry(next);
        return (status);
    }
    gpgr_release_geometry(target);
    target = next;
    return (FT_ERR_SUCCESS);
}

void gpgr_release_surface(ft_gpu_surface &target) noexcept
{
    if (target.framebuffer)
        glDeleteFramebuffers(1, &target.framebuffer);
    if (target.array)
        glDeleteVertexArrays(1, &target.array);
    if (target.color)
        glDeleteTextures(1, &target.color);
    if (target.depth)
        glDeleteTextures(1, &target.depth);
    target = {};
    return ;
}

static void scene_texture(GLuint texture, ft_render_size size, GLint format, GLenum external) noexcept
{
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, format, size.width, size.height, 0, external, GL_UNSIGNED_INT, nullptr);
    return ;
}

int32_t gpgr_resize_surface(ft_gpu_surface &target, ft_render_size size) noexcept
{
    if (size.width <= 0 || size.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (target.framebuffer && target.size.width == size.width && target.size.height == size.height)
        return (FT_ERR_SUCCESS);
    GLint limit = 0;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &limit);
    if (size.width > limit || size.height > limit)
        return (FT_ERR_OUT_OF_RANGE);
    GLint previous = 0;
    GLint texture = 0;
    GLint unpack = 0;
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &previous);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &texture);
    glGetIntegerv(GL_PIXEL_UNPACK_BUFFER_BINDING, &unpack);
    ft_gpu_surface next{};
    next.size = size;
    glGenFramebuffers(1, &next.framebuffer);
    glGenVertexArrays(1, &next.array);
    glGenTextures(1, &next.color);
    glGenTextures(1, &next.depth);
    if (!next.framebuffer || !next.array || !next.color || !next.depth)
    {
        gpgr_release_surface(next);
        (void)scene_error();
        return (FT_ERR_NO_MEMORY);
    }
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, next.framebuffer);
    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
    scene_texture(next.color, size, GL_RGBA8, GL_RGBA);
    scene_texture(next.depth, size, GL_DEPTH_COMPONENT24, GL_DEPTH_COMPONENT);
    glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, next.color, 0);
    glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, next.depth, 0);
    GLenum state = glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, static_cast<GLuint>(previous));
    glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(texture));
    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, static_cast<GLuint>(unpack));
    int32_t status = scene_error();
    if (status || state != GL_FRAMEBUFFER_COMPLETE)
    {
        gpgr_release_surface(next);
        if (status)
            return (status);
        return (FT_ERR_SYSTEM);
    }
    gpgr_release_surface(target);
    target = next;
    return (FT_ERR_SUCCESS);
}

struct scene_state
{
    GLint framebuffer;
    GLint program;
    GLint array;
    GLint viewport[4];
    GLint function;
    GLboolean write;
    GLboolean mask[4];
    GLboolean depth;
    GLboolean blend;
    GLboolean cull;
    GLboolean scissor;
};

static void begin_draw(const ft_gpu_surface &target, scene_state &saved) noexcept
{
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &saved.framebuffer);
    glGetIntegerv(GL_CURRENT_PROGRAM, &saved.program);
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &saved.array);
    glGetIntegerv(GL_VIEWPORT, saved.viewport);
    glGetIntegerv(GL_DEPTH_FUNC, &saved.function);
    glGetBooleanv(GL_DEPTH_WRITEMASK, &saved.write);
    glGetBooleanv(GL_COLOR_WRITEMASK, saved.mask);
    saved.depth = glIsEnabled(GL_DEPTH_TEST);
    saved.blend = glIsEnabled(GL_BLEND);
    saved.cull = glIsEnabled(GL_CULL_FACE);
    saved.scissor = glIsEnabled(GL_SCISSOR_TEST);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, target.framebuffer);
    glViewport(0, 0, target.size.width, target.size.height);
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);
    glDisable(GL_SCISSOR_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);
    return ;
}

static int32_t end_draw(const scene_state &saved) noexcept
{
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, static_cast<GLuint>(saved.framebuffer));
    glUseProgram(static_cast<GLuint>(saved.program));
    glBindVertexArray(static_cast<GLuint>(saved.array));
    glViewport(saved.viewport[0], saved.viewport[1], saved.viewport[2], saved.viewport[3]);
    glDepthFunc(static_cast<GLenum>(saved.function));
    glDepthMask(saved.write);
    glColorMask(saved.mask[0], saved.mask[1], saved.mask[2], saved.mask[3]);
    if (saved.depth)
        glEnable(GL_DEPTH_TEST);
    else
        glDisable(GL_DEPTH_TEST);
    if (saved.blend)
        glEnable(GL_BLEND);
    if (saved.cull)
        glEnable(GL_CULL_FACE);
    if (saved.scissor)
        glEnable(GL_SCISSOR_TEST);
    return (scene_error());
}

static float channel_value(uint32_t rgb, uint32_t shift) noexcept
{
    return (static_cast<float>((rgb >> shift) & 255U) / 255.0F);
}

int32_t gpgr_clear_surface(const ft_gpu_surface &target, uint32_t rgb) noexcept
{
    if (!target.framebuffer)
        return (FT_ERR_INVALID_ARGUMENT);
    scene_state saved{};
    begin_draw(target, saved);
    GLfloat color[4]{};
    GLdouble depth = 0.0;
    glGetFloatv(GL_COLOR_CLEAR_VALUE, color);
    glGetDoublev(GL_DEPTH_CLEAR_VALUE, &depth);
    glClearColor(channel_value(rgb,16), channel_value(rgb,8), channel_value(rgb,0), 1.0F);
    glClearDepth(1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearDepth(depth);
    glClearColor(color[0], color[1], color[2], color[3]);
    return (end_draw(saved));
}

int32_t gpgr_draw_geometry(const ft_gpu_surface &target, const ft_gpu_geometry &mesh,
    const ft_camera &camera, const ft_gpu_shader &shader, uint32_t rgb) noexcept
{
    if (!target.framebuffer || !mesh.array || mesh.count <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_clip_matrix matrix{};
    int32_t status = render3d_projection(camera, target.size, matrix);
    if (status)
        return (status);
    scene_state saved{};
    begin_draw(target, saved);
    shader.use();
    glUniformMatrix4fv(shader.uniform("clip"), 1, GL_FALSE, matrix.values);
    glUniform3f(shader.uniform("albedo"), channel_value(rgb,16), channel_value(rgb,8), channel_value(rgb,0));
    glBindVertexArray(mesh.array);
    glDrawElements(GL_TRIANGLES, mesh.count, GL_UNSIGNED_INT, nullptr);
    return (end_draw(saved));
}

static void bind_scene_light(const ft_gpu_shader &shader, const ft_deferred_light &light,
    const ft_clip_matrix &light_matrix, const ft_shadow_depth &params, uint32_t index) noexcept
{
    char matrix_name[] = "lightClip[0]";
    char depth_name[] = "depthParams[0]";
    char direction_name[] = "direction[0]";
    char radiance_name[] = "radiance[0]";
    char bias_name[] = "bias[0]";
    char radius_name[] = "radius[0]";
    char map_name[] = "maps[0]";
    char digit = static_cast<char>('0' + index);
    matrix_name[sizeof(matrix_name) - 3] = digit;
    depth_name[sizeof(depth_name) - 3] = digit;
    direction_name[sizeof(direction_name) - 3] = digit;
    radiance_name[sizeof(radiance_name) - 3] = digit;
    bias_name[sizeof(bias_name) - 3] = digit;
    radius_name[sizeof(radius_name) - 3] = digit;
    map_name[sizeof(map_name) - 3] = digit;
    glUniform1i(shader.uniform(map_name), static_cast<GLint>(index + 2));
    glUniformMatrix4fv(shader.uniform(matrix_name), 1, GL_FALSE, light_matrix.values);
    glUniform3f(shader.uniform(depth_name), params.scale, params.offset,
        static_cast<float>(params.perspective));
    const ft_render_position &direction = light.light.toward_light;
    glUniform3f(shader.uniform(direction_name), static_cast<float>(direction.x),
        static_cast<float>(direction.y), static_cast<float>(direction.z));
    float intensity = static_cast<float>(light.light.intensity);
    uint32_t rgb = light.light.rgb;
    glUniform3f(shader.uniform(radiance_name), intensity * channel_value(rgb,16),
        intensity * channel_value(rgb,8), intensity * channel_value(rgb,0));
    glUniform1f(shader.uniform(bias_name), light.bias);
    glUniform1i(shader.uniform(radius_name), static_cast<GLint>(light.radius));
    return ;
}

int32_t gpgr_illuminate_many(const ft_gpu_surface &target, const ft_gpu_surface &scene,
    const ft_camera &camera, const ft_gpu_scene_light *lights, ft_size_t count,
    const ft_gpu_shader &shader) noexcept
{
    if (!target.framebuffer || !scene.framebuffer || !lights || !count
        || target.framebuffer == scene.framebuffer
        || target.size.width != scene.size.width || target.size.height != scene.size.height)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > 8)
        return (FT_ERR_OUT_OF_RANGE);
    ft_clip_matrix matrix{};
    ft_clip_matrix light_matrices[8]{};
    ft_shadow_depth parameters[8]{};
    int32_t status = render3d_projection(camera, scene.size, matrix);
    uint32_t index = 0;
    while (!status && index < count)
    {
        const ft_gpu_scene_light &light = lights[index];
        if (!light.shadow || !light.camera || !light.shadow->framebuffer
            || target.framebuffer == light.shadow->framebuffer)
            return (FT_ERR_INVALID_ARGUMENT);
        status = lighting_validate_pass(light.pass);
        if (!status)
            status = render3d_projection(*light.camera, light.shadow->size, light_matrices[index]);
        if (!status)
            status = shadow_depth_parameters(*light.camera, parameters[index]);
        index++;
    }
    if (status)
        return (status);
    scene_state saved{};
    begin_draw(target, saved);
    glDisable(GL_DEPTH_TEST);
    shader.use();
    GLint active = 0;
    GLint textures[10]{};
    glGetIntegerv(GL_ACTIVE_TEXTURE, &active);
    glUniformMatrix4fv(shader.uniform("clip"), 1, GL_FALSE, matrix.values);
    glUniform1i(shader.uniform("lightCount"), static_cast<GLint>(count));
    glUniform1f(shader.uniform("ambient"), lights[0].pass.ambient);
    glUniform1i(shader.uniform("paint"), 0);
    glUniform1i(shader.uniform("depths"), 1);
    index = 0;
    while (index < count + 2)
    {
        glActiveTexture(GL_TEXTURE0 + index);
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &textures[index]);
        if (index == 0)
            glBindTexture(GL_TEXTURE_2D, scene.color);
        else if (index == 1)
            glBindTexture(GL_TEXTURE_2D, scene.depth);
        else
        {
            uint32_t current = index - 2;
            glBindTexture(GL_TEXTURE_2D, lights[current].shadow->depth);
            bind_scene_light(shader, lights[current].pass, light_matrices[current],
                parameters[current], current);
        }
        index++;
    }
    glBindVertexArray(target.array);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    while (index)
    {
        index--;
        glActiveTexture(GL_TEXTURE0 + index);
        glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(textures[index]));
    }
    glActiveTexture(static_cast<GLenum>(active));
    return (end_draw(saved));
}

int32_t gpgr_illuminate(const ft_gpu_surface &target, const ft_gpu_surface &scene,
    const ft_camera &camera, const ft_gpu_surface &shadow, const ft_camera &light_camera,
    const ft_deferred_light &light, const ft_gpu_shader &shader) noexcept
{
    ft_gpu_scene_light entry{&shadow, &light_camera, light};
    return (gpgr_illuminate_many(target, scene, camera, &entry, 1, shader));
}
