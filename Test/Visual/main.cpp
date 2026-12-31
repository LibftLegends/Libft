#include "stages.hpp"
#include <cwchar>
#if defined(_WIN32) && !defined(FT_REQUEST_DISCRETE)
#include "composed.hpp"
#endif

#if defined(_WIN32) && defined(FT_REQUEST_DISCRETE)
extern "C"
{
    __declspec(dllexport) DWORD NvOptimusEnablement = 1U;
    __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
#endif

static int32_t run_visual_tester()
{
#ifdef _WIN32
    SetProcessDPIAware();
#endif
#ifdef FT_REQUEST_DISCRETE
    std::unique_ptr<ft_gpu_window> window(ft_gpu_window::create());
#else
    std::unique_ptr<ft_gpu_window> window(ft_gpu_window::create_for_canvas());
#endif
    if (!window)
        return (1);
#ifdef _WIN32
    if (!window->initialize("Libft visual tester", 960, 540, FT_FALSE))
        return (6);
    visual_report("Renderer %s, OpenGL %s\n", glGetString(GL_RENDERER), glGetString(GL_VERSION));
    int32_t result;
#ifndef FT_REQUEST_DISCRETE
    if (window->uses_composition())
        result = play_composed(*window);
    else
#endif
        result = play_stage(*window, 0, 120);
    if (window->destroy())
        return (7);
    return (result);
#else
    int32_t stage = 0;
    while (stage < 3)
    {
        const ft_bool fullscreen = stage == 1;
        if (!window->initialize("Libft visual tester", 960, 540, fullscreen))
            return (6);
        const int32_t result = play_stage(*window, stage * 40, (stage + 1) * 40);
        if (window->destroy())
            return (7);
        if (result)
        {
            visual_report("Visual stage %d stopped with status %d\n", stage + 1, result);
            return (result);
        }
        ++stage;
    }
    return (0);
#endif
}

int main()
{
#if defined(_WIN32) && !defined(FT_REQUEST_DISCRETE)
    wchar_t path[32768];
    const DWORD length = GetModuleFileNameW(nullptr, path, 32768U);
    if (length && length < 32768U)
    {
        wchar_t *name = std::wcsrchr(path, L'\\');
        if (name && name - path < 32768 - 40)
        {
            std::wcscpy(name + 1, L"build_logs");
            CreateDirectoryW(path, nullptr);
            std::wcscpy(name + 1, L"build_logs\\visual_tester.exe.log");
            visual_log = _wfopen(path, L"w");
        }
    }
#endif
    const int32_t result = run_visual_tester();
    visual_report("Visual tester exit status %d\n", result);
    if (visual_log)
        std::fclose(visual_log);
    return (result);
}
