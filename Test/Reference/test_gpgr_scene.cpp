#include "../../Modules/Backends/GPGR/gpu_scene.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_window.hpp"
#include "../../Modules/Graphics/Shadow/shadow.hpp"
#include <cmath>
#include <cstring>
#include <memory>
#include <chrono>
#include <cstdio>
#ifdef _WIN32
# include "../../Modules/Backends/GPGR/gpgr_window_test_hooks.hpp"
# include <cinttypes>
# include <psapi.h>
# ifdef FT_SCENE_MEMORY
#  include "../../Modules/Memory/CMA/CMA.hpp"
# endif
# ifdef FT_REQUEST_DISCRETE
extern "C"
{
    __declspec(dllexport) DWORD NvOptimusEnablement = 1U;
    __declspec(dllexport) int32_t AmdPowerXpressRequestHighPerformance = 1;
}
# endif
#elif defined(__linux__)
extern "C" int __wrap_XMapWindow(Display *, Window)
{
    return (1);
}
#endif

#ifndef FT_SCENE_FRAMES
# define FT_SCENE_FRAMES 2048
#endif

#ifndef FT_SCENE_RESOURCE_INTERVAL
# define FT_SCENE_RESOURCE_INTERVAL 64
#endif

#ifndef FT_SCENE_CYCLES
# define FT_SCENE_CYCLES 1
#endif

static int32_t sample_process(const char *phase)
{
#if defined(_WIN32) && defined(FT_SCENE_MEMORY)
    PROCESS_MEMORY_COUNTERS_EX counters{};
    DWORD handles = 0;
    HANDLE process = GetCurrentProcess();
    if (!GetProcessMemoryInfo(process, reinterpret_cast<PROCESS_MEMORY_COUNTERS *>(&counters),
            sizeof(counters)) || !GetProcessHandleCount(process, &handles))
        return (21);
    std::printf("Memory %s %" PRIu64 " %u %u %u\n", phase,
        static_cast<uint64_t>(counters.PrivateUsage), static_cast<uint32_t>(handles),
        static_cast<uint32_t>(GetGuiResources(process, GR_GDIOBJECTS)),
        static_cast<uint32_t>(GetGuiResources(process, GR_USEROBJECTS)));
    ft_size_t allocations = 0;
    ft_size_t releases = 0;
    ft_size_t current = 0;
    ft_size_t peak = 0;
    if (cma_get_extended_stats(&allocations, &releases, &current, &peak))
        return (31);
    std::printf("CMA %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",
        allocations, releases, current, peak);
# ifdef FT_SCENE_HEAP
    HEAP_SUMMARY heap{};
    heap.cb = sizeof(heap);
    if (!HeapSummary(GetProcessHeap(), 0, &heap))
        return (32);
    MEMORY_BASIC_INFORMATION region{};
    uintptr_t address = 0;
    uint64_t committed = 0;
    uint64_t writable = 0;
    uint64_t mapped = 0;
    uint64_t write_combined = 0;
    while (VirtualQuery(reinterpret_cast<void *>(address), &region, sizeof(region)))
    {
        if (region.State == MEM_COMMIT && region.Type == MEM_PRIVATE)
        {
            committed += region.RegionSize;
            if (region.Protect == PAGE_READWRITE)
                writable += region.RegionSize;
            if (region.Protect & PAGE_WRITECOMBINE)
                write_combined += region.RegionSize;
        }
        if (region.State == MEM_COMMIT && region.Type == MEM_MAPPED)
            mapped += region.RegionSize;
        const uintptr_t next = reinterpret_cast<uintptr_t>(region.BaseAddress) + region.RegionSize;
        if (next <= address)
            return (33);
        address = next;
    }
    std::printf("Heap %zu %zu %zu %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",
        heap.cbAllocated, heap.cbCommitted, heap.cbReserved, committed, writable, mapped, write_combined);
# endif
    std::fflush(stdout);
#else
    (void)phase;
#endif
    return (0);
}

#ifdef _WIN32
using object_query = GLboolean (APIENTRY *)(GLuint);

static object_query load_query(const char *name)
{
    uintptr_t address = reinterpret_cast<uintptr_t>(wglGetProcAddress(name));
    if (address <= 3 || address == UINTPTR_MAX)
        return (nullptr);
    return (reinterpret_cast<object_query>(address));
}
#endif

struct scene_queries
{
#ifdef _WIN32
    object_query buffer = load_query("glIsBuffer");
    object_query array = load_query("glIsVertexArray");
    object_query framebuffer = load_query("glIsFramebuffer");
    object_query program = load_query("glIsProgram");
#else
    decltype(&glIsBuffer) buffer = glIsBuffer;
    decltype(&glIsVertexArray) array = glIsVertexArray;
    decltype(&glIsFramebuffer) framebuffer = glIsFramebuffer;
    decltype(&glIsProgram) program = glIsProgram;
#endif
};

static ft_bool mesh_state(const scene_queries &queries, const ft_gpu_geometry &mesh, GLboolean live)
{
    return (queries.buffer(mesh.vertices) == live && queries.buffer(mesh.indices) == live
        && queries.array(mesh.array) == live);
}

static ft_bool surface_state(const scene_queries &queries, const ft_gpu_surface &surface, GLboolean live)
{
    return (glIsTexture(surface.depth) == live && glIsTexture(surface.color) == live
        && queries.framebuffer(surface.framebuffer) == live && queries.array(surface.array) == live);
}

static int32_t check_objects(const scene_queries &queries, const ft_gpu_geometry &mesh,
    const ft_gpu_surface (&surfaces)[3], GLuint geometry, GLuint lighting, GLboolean live)
{
    if (!mesh_state(queries, mesh, live)
        || queries.program(geometry) != live || queries.program(lighting) != live)
        return (23);
    uint32_t index = 0;
    while (index < 3)
    {
        if (!surface_state(queries, surfaces[index++], live))
            return (24);
    }
    if (glGetError())
        return (26);
    return (0);
}

static ft_bool same_surface(const ft_gpu_surface &first, const ft_gpu_surface &second)
{
    return (first.framebuffer == second.framebuffer && first.array == second.array
        && first.depth == second.depth && first.color == second.color
        && first.size.width == second.size.width && first.size.height == second.size.height);
}

static int32_t resize_checked(const scene_queries &queries, ft_gpu_surface &surface, ft_render_size size)
{
    const ft_gpu_surface previous = surface;
    if (gpgr_resize_surface(surface, size))
        return (3);
    if (previous.framebuffer)
    {
        if (previous.size.width == size.width && previous.size.height == size.height)
        {
            if (!same_surface(previous, surface))
                return (35);
        }
        else if (!surface_state(queries, previous, GL_FALSE))
            return (29);
    }
    // Generated array names become queryable objects only after their first bind.
    GLint saved = 0;
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &saved);
    glBindVertexArray(surface.array);
    glBindVertexArray(static_cast<GLuint>(saved));
    if (glGetError() || !surface_state(queries, surface, GL_TRUE))
        return (30);
    return (0);
}

static int32_t sample_red(const ft_gpu_surface &surface)
{
    uint8_t bytes[4]{};
    glBindFramebuffer(GL_READ_FRAMEBUFFER, surface.framebuffer);
    glReadPixels(surface.size.width / 2, surface.size.height / 2, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, bytes);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    return (bytes[0]);
}

static int32_t compare_lights(const ft_gpu_surface &result, const ft_gpu_surface &scene,
    const ft_gpu_surface &shadow, const ft_camera &camera, const ft_gpu_shader &shader, bool readback)
{
    static float samples[128 * 128];
    static double depths[128 * 128];
    ft_size_t index = 0;
    while (index < 128 * 128)
    {
        samples[index] = 1.0F;
        depths[index] = 0.0;
        if ((index % 128) < 64)
        {
            samples[index] = 0.0F;
            depths[index] = camera.near_plane;
        }
        index++;
    }
    glBindTexture(GL_TEXTURE_2D, shadow.depth);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 128, 128, GL_DEPTH_COMPONENT, GL_FLOAT, samples);
    glBindTexture(GL_TEXTURE_2D, 0);
    ft_render_position receiver{};
    if (camera_unproject(camera, scene.size, {64.5, 63.5, 2.0}, receiver))
        return (13);
    ft_camera sun = camera;
    ft_deferred_light pass{{{0,0,1},0xffffff,0.5},0.125F,0.01F,0};
    ft_gpu_scene_light lights[8]{};
    lights[0] = {&shadow, &sun, pass};
    lights[1] = {&scene, &camera, pass};
    lights[1].pass.light.intensity = 0.125;
    if (gpgr_illuminate_many(result, scene, camera, lights, 9, shader) != FT_ERR_OUT_OF_RANGE
        || gpgr_illuminate_many(result, scene, camera, lights, 3, shader) != FT_ERR_INVALID_ARGUMENT)
        return (14);
    int32_t angle = -3;
    while (angle <= 3)
    {
        double radians = angle * 0.016;
        sun.pose.xx = std::cos(radians);
        sun.pose.zz = sun.pose.xx;
        sun.pose.xz = std::sin(radians);
        sun.pose.zx = -sun.pose.xz;
        ft_camera_sample point{};
        if (camera_project(sun, shadow.size, receiver, point))
            return (15);
        uint32_t radius = 0;
        while (radius <= 8)
        {
            double visibility = 0;
            lights[0].pass.radius = radius;
            if (shadow_visibility({depths, 128 * 128}, shadow.size, point, 0.01, radius, visibility)
                || gpgr_illuminate_many(result, scene, camera, lights, 2, shader))
                return (16);
            double expected = 255.0 * (0.25 + 0.5 * visibility);
            int32_t actual = 0;
            if (readback)
                actual = sample_red(result);
            if (readback && std::abs(expected - actual) > 1.1)
            {
                std::printf("angle %d radius %u expected %.2f got %d\n", angle, radius, expected, actual);
                return (17);
            }
            radius++;
        }
        angle++;
    }
    index = 0;
    while (index < 8)
    {
        lights[index] = lights[1];
        lights[index++].pass.light.intensity = 0.0625;
    }
    if (gpgr_illuminate_many(result, scene, camera, lights, 8, shader)
        || (readback && std::abs(sample_red(result) - 159) > 1))
        return (18);
    return (0);
}

#if defined(FT_SCENE_IDLE_SECONDS) || defined(FT_SCENE_SETTLE_SECONDS)
static int32_t sample_wait(const char *phase, uint32_t duration)
{
    uint32_t seconds = 0;
    while (seconds < duration)
    {
        Sleep(1000);
        ++seconds;
        if ((seconds % 10 == 0 || seconds == duration) && sample_process(phase))
            return (21);
    }
    return (0);
}
#endif

[[maybe_unused]] static int32_t exercise(bool setup_only, bool readback)
{
    const scene_queries queries{};
    if (!queries.buffer || !queries.array || !queries.framebuffer || !queries.program)
        return (22);
    ft_gpu_shader geometry;
    ft_gpu_shader lighting;
    ft_gpu_program_diagnostic diagnostic{};
    if (geometry.initialize(gpgr_geometry_source(), diagnostic)
        || lighting.initialize(gpgr_deferred_source(), diagnostic))
    {
        std::puts(diagnostic.message);
        return (2);
    }
    ft_gpu_surface scene{}, shadow{}, result{};
    ft_gpu_geometry mesh{};
    ft_camera camera{};
    camera.near_plane = 0.1;
    camera.far_plane = 100.0;
    ft_deferred_light light{{{0,0,1},0xffffff,0.75},0.25F,0.01F,1};
    ft_render_position points[] = {{-1,-1,-2},{1,-1,-2},{0,1,-2}};
    uint32_t indices[] = {0,1,2};
    ft_mesh_view view{points,3,indices,3};
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glViewport(2, 3, 5, 6);
    auto start = std::chrono::steady_clock::now();
    uint32_t frame = 0;
    while (frame < FT_SCENE_FRAMES)
    {
        ft_render_size size{128,128};
        if (frame % 2)
            camera.projection = FT_CAMERA_ORTHOGRAPHIC;
        else
            camera.projection = FT_CAMERA_PERSPECTIVE;
        if (!(frame % FT_SCENE_RESOURCE_INTERVAL))
        {
            int32_t status = resize_checked(queries, scene, {64,64});
            if (!status)
                status = resize_checked(queries, scene, size);
            if (!status)
                status = resize_checked(queries, shadow, size);
            if (!status)
                status = resize_checked(queries, result, size);
            if (status)
                return (status);
            const ft_gpu_geometry previous = mesh;
            if (gpgr_upload_geometry(mesh, view))
                return (3);
            if (previous.array && !mesh_state(queries, previous, GL_FALSE))
                return (36);
            const ft_gpu_surface original_surface = scene;
            if (gpgr_resize_surface(scene,{INT32_MAX,32}) != FT_ERR_OUT_OF_RANGE
                || !same_surface(original_surface, scene) || !surface_state(queries, scene, GL_TRUE))
                return (4);
            const ft_gpu_geometry uploaded = mesh;
            indices[2] = 3;
            if (gpgr_upload_geometry(mesh,view) != FT_ERR_OUT_OF_RANGE
                || mesh.array != uploaded.array || mesh.vertices != uploaded.vertices
                || mesh.indices != uploaded.indices || mesh.count != uploaded.count
                || !mesh_state(queries, mesh, GL_TRUE) || glGetError())
                return (5);
            indices[2] = 2;
        }
        if (!setup_only)
        {
            ft_camera nearer = camera;
            nearer.pose.position_z = -1;
            light.radius = frame % 3;
            if (gpgr_clear_surface(scene,0) || gpgr_clear_surface(shadow,0)
                || gpgr_draw_geometry(scene,mesh,camera,geometry,0xff0000)
                || gpgr_draw_geometry(shadow,mesh,nearer,geometry,0xffffff)
                || gpgr_illuminate(result,scene,camera,shadow,camera,light,lighting))
                return (6);
            if (frame < 6)
            {
                int32_t shadowed = 0;
                if (readback)
                    shadowed = sample_red(result);
                if (readback && (shadowed < 62 || shadowed > 66))
                {
                    std::printf("Unexpected shadow %d\n",shadowed);
                    return (7);
                }
                if (gpgr_clear_surface(shadow,0)
                    || gpgr_illuminate(result,scene,camera,shadow,camera,light,lighting)
                    || (readback && sample_red(result) < 253))
                    return (8);
                if (frame < 2)
                {
                    int32_t status = compare_lights(result, scene, shadow, camera, lighting, readback);
                    if (status)
                        return (status);
                }
                if (gpgr_draw_geometry(scene,mesh,nearer,geometry,0x00ff00)
                    || gpgr_draw_geometry(scene,mesh,camera,geometry,0xff0000)
                    || (readback && sample_red(scene) != 0))
                    return (9);
            }
            if (frame >= 6)
            {
                ft_gpu_scene_light lights[2] = {{&shadow, &camera, light}, {&scene, &camera, light}};
                lights[1].pass.light.intensity = 0.25;
                if (gpgr_illuminate_many(result, scene, camera, lights, 2, lighting))
                    return (19);
                if (readback && frame % 256 == 6 && std::abs(sample_red(result) - 128) > 1)
                    return (20);
            }
            GLint viewport[4]{};
            glGetIntegerv(GL_VIEWPORT, viewport);
            if (!glIsEnabled(GL_BLEND) || glIsEnabled(GL_DEPTH_TEST)
                || viewport[0] != 2 || viewport[2] != 5 || glGetError())
                return (10);
        }
        frame++;
#ifdef FT_SCENE_MEMORY
        if (frame % 100000 == 0 && sample_process("rendering"))
            return (21);
#endif
    }
    glFinish();
    const char *phase = "drawn";
    const char *workload = "depth and shadow frames";
    if (setup_only)
    {
        phase = "prepared";
        workload = "setup iterations";
    }
    else if (!readback)
        workload = "frames without readback";
    std::printf("%u %s in %.2f ms\n", frame, workload,
        std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());
    const ft_gpu_geometry original = mesh;
    const ft_gpu_surface surfaces[3] = {scene, shadow, result};
    const GLuint geometry_program = geometry._program;
    const GLuint lighting_program = lighting._program;
    int32_t status = check_objects(queries, original, surfaces, geometry_program, lighting_program, GL_TRUE);
    if (status)
        return (status);
    if (sample_process(phase))
        return (21);
#ifdef FT_SCENE_IDLE_SECONDS
    if (sample_wait("idle", FT_SCENE_IDLE_SECONDS))
        return (21);
#endif
    gpgr_release_geometry(mesh);
    gpgr_release_geometry(mesh);
    gpgr_release_surface(scene);
    gpgr_release_surface(result);
    gpgr_release_surface(shadow);
    gpgr_release_surface(shadow);
    if (geometry.destroy() || lighting.destroy())
        return (28);
    glFinish();
    status = check_objects(queries, original, surfaces, geometry_program, lighting_program, GL_FALSE);
    if (status)
        return (status);
    if (sample_process("released"))
        return (21);
    if (mesh.array || scene.depth || glGetError())
        return (11);
    return (0);
}

int main(int argc, char **argv)
{
    const bool setup_only = argc == 2 && std::strcmp(argv[1], "--setup-only") == 0;
    const bool no_readback = argc == 2 && std::strcmp(argv[1], "--no-readback") == 0;
    if (argc != 1 && !setup_only && !no_readback)
        return (34);
#ifdef FT_SCENE_CONTEXT_ONLY
    if (setup_only || no_readback)
        return (34);
#endif
#ifdef _WIN32
    g_gpgr_window_calls.hidden = FT_TRUE;
#endif
#ifdef FT_SCENE_REUSE_CONTEXT
    constexpr ft_bool REUSE_CONTEXT = FT_TRUE;
#else
    constexpr ft_bool REUSE_CONTEXT = FT_FALSE;
#endif
    std::unique_ptr<ft_gpu_window> window;
    uint32_t cycle = 0;
    while (cycle < FT_SCENE_CYCLES)
    {
        std::printf("Cycle %u\n", ++cycle);
        if (!window)
        {
            if (sample_process("before"))
                return (21);
            window.reset(ft_gpu_window::create());
            if (!window || !window->initialize("Hidden GPGR scene check",320,180,FT_FALSE))
                return (1);
        }
        std::printf("Renderer %s\n", glGetString(GL_RENDERER));
        if (sample_process("initialized"))
            return (21);
        int32_t status = 0;
#ifndef FT_SCENE_CONTEXT_ONLY
        status = exercise(setup_only, !no_readback);
#endif
        if (REUSE_CONTEXT && !status)
        {
#ifdef FT_SCENE_SETTLE_SECONDS
            status = sample_wait("retained", FT_SCENE_SETTLE_SECONDS);
#endif
            if (!status && cycle < FT_SCENE_CYCLES)
                continue ;
        }
        if (window->destroy())
            return (12);
        window.reset();
        if (status)
            return (status);
#ifdef _WIN32
        if (wglGetCurrentContext() || wglGetCurrentDC())
            return (27);
#elif defined(__linux__)
        if (glXGetCurrentContext())
            return (27);
#endif
        if (sample_process("destroyed"))
            return (21);
#ifdef FT_SCENE_SETTLE_SECONDS
        if (!REUSE_CONTEXT && sample_wait("settled", FT_SCENE_SETTLE_SECONDS))
            return (21);
#endif
    }
    return (0);
}
