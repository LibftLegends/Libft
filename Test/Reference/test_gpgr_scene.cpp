#include "../../Modules/Backends/GPGR/gpu_scene.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_window.hpp"
#include <memory>
#include <chrono>
#include <cstdio>
#ifdef _WIN32
# include "../../Modules/Backends/GPGR/gpgr_window_test_hooks.hpp"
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

static int32_t sample_red(const ft_gpu_surface &surface)
{
    uint8_t bytes[4]{};
    glBindFramebuffer(GL_READ_FRAMEBUFFER, surface.framebuffer);
    glReadPixels(surface.size.width / 2, surface.size.height / 2, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, bytes);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    return (bytes[0]);
}

static int32_t exercise()
{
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
    while (frame < 2048)
    {
        ft_render_size size{128,128};
        if (frame % 2)
            camera.projection = FT_CAMERA_ORTHOGRAPHIC;
        else
            camera.projection = FT_CAMERA_PERSPECTIVE;
        if (!(frame % 64))
        {
            if (gpgr_resize_surface(scene,{64,64}) || gpgr_resize_surface(scene,size)
                || gpgr_resize_surface(shadow,size) || gpgr_resize_surface(result,size)
                || gpgr_upload_geometry(mesh,view))
                return (3);
            GLuint old = scene.depth;
            if (gpgr_resize_surface(scene,{INT32_MAX,32}) != FT_ERR_OUT_OF_RANGE || old != scene.depth)
                return (4);
            indices[2] = 3;
            if (gpgr_upload_geometry(mesh,view) != FT_ERR_OUT_OF_RANGE)
                return (5);
            indices[2] = 2;
        }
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
            int32_t shadowed = sample_red(result);
            if (shadowed < 62 || shadowed > 66)
            {
                std::printf("Unexpected shadow %d\n",shadowed);
                return (7);
            }
            if (gpgr_clear_surface(shadow,0)
                || gpgr_illuminate(result,scene,camera,shadow,camera,light,lighting)
                || sample_red(result) < 253)
                return (8);
            if (gpgr_draw_geometry(scene,mesh,nearer,geometry,0x00ff00)
                || gpgr_draw_geometry(scene,mesh,camera,geometry,0xff0000)
                || sample_red(scene) != 0)
                return (9);
        }
        GLint viewport[4]{};
        glGetIntegerv(GL_VIEWPORT, viewport);
        if (!glIsEnabled(GL_BLEND) || glIsEnabled(GL_DEPTH_TEST)
            || viewport[0] != 2 || viewport[2] != 5 || glGetError())
            return (10);
        frame++;
    }
    glFinish();
    std::printf("2048 depth and shadow frames in %.2f ms\n",
        std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());
    gpgr_release_geometry(mesh);
    gpgr_release_geometry(mesh);
    gpgr_release_surface(scene);
    gpgr_release_surface(result);
    gpgr_release_surface(shadow);
    gpgr_release_surface(shadow);
    if (mesh.array || scene.depth || glGetError())
        return (11);
    return (0);
}

int main()
{
#ifdef _WIN32
    g_gpgr_window_calls.hidden = FT_TRUE;
#endif
    std::unique_ptr<ft_gpu_window> window(ft_gpu_window::create());
    if (!window || !window->initialize("Hidden GPGR scene check",320,180,FT_FALSE))
        return (1);
    std::printf("Renderer %s\n", glGetString(GL_RENDERER));
    int32_t status = exercise();
    if (window->destroy())
        return (12);
    return (status);
}
