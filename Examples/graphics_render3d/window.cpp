#include "scene.hpp"
#include "../graphics_renderer/window/present.hpp"
#include "../../Modules/Backends/DUMB/controls.hpp"
#include <chrono>
#include <cstdio>
#include <thread>

static void inspect(const ft_renderer &renderer, const scene_data &scene, ft_render_click click)
{
    ft_render_point cell = {};
    ft_render_position point = {};

    if (renderer.window_to_canvas({click.x, click.y}, cell) != FT_ERR_SUCCESS
        || scene_pick(scene, cell, point) != FT_ERR_SUCCESS)
    {
        std::puts("Background");
        return ;
    }
    const char *projection = "Perspective";

    if (scene.camera.projection == FT_CAMERA_ORTHOGRAPHIC)
        projection = "Orthographic";
    std::printf("%s hit %.6f %.6f %.6f\n", projection, point.x, point.y, point.z);
    return ;
}

int main()
{
    static scene_data scene;
    ft_render_window window;
    ft_renderer renderer;
    const ft_render_window_desc description = {963, 543, "Depth", FT_RENDER_WINDOW_FLAG_RESIZABLE};

    if (scene_initialize(scene) != FT_ERR_SUCCESS || window.initialize() != FT_ERR_SUCCESS
        || window.initialize(description) != FT_ERR_SUCCESS
        || renderer.initialize({SCENE_CANVAS, {}, {}}, present_frame, &window) != FT_ERR_SUCCESS)
        return (1);
    ft_dumb_controls_set_mouse_captured(FT_FALSE);
    const auto start = std::chrono::steady_clock::now();

    while (FT_TRUE)
    {
        const auto now = std::chrono::steady_clock::now();
        ft_render_click click = {};

        if (window.poll_events(click) != FT_ERR_SUCCESS)
            return (1);
        ft_dumb_controls_poll();
        if (window.should_close() || ft_dumb_control_was_pressed(FT_DUMB_CONTROL_BACK))
            break ;
        const ft_render_framebuffer &buffer = window.framebuffer();
        const ft_render_size size = {buffer.width, buffer.height};

        if (size.width <= 0 || size.height <= 0)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            continue ;
        }
        // Only sample depth when the displayed frame still matches the window.
        const ft_render_size previous = renderer.layout().surface.framebuffer;

        if (click.pressed && previous.width == size.width && previous.height == size.height)
            inspect(renderer, scene, click);
        if (ft_dumb_control_was_pressed(FT_DUMB_CONTROL_JUMP))
        {
            if (scene.camera.projection == FT_CAMERA_PERSPECTIVE)
                scene.camera.projection = FT_CAMERA_ORTHOGRAPHIC;
            else
                scene.camera.projection = FT_CAMERA_PERSPECTIVE;
        }
        const double seconds = std::chrono::duration<double>(now - start).count();

        if (renderer.resize({SCENE_CANVAS, size, size}) != FT_ERR_SUCCESS
            || scene_draw(scene, renderer, seconds * 0.8) != FT_ERR_SUCCESS)
            return (1);
        std::this_thread::sleep_until(now + std::chrono::nanoseconds(16666667));
    }
    return (0);
}
