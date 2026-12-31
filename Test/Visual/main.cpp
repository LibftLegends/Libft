#include "stages.hpp"

#if defined(_WIN32) && defined(FT_REQUEST_DISCRETE)
extern "C"
{
    __declspec(dllexport) DWORD NvOptimusEnablement = 1U;
    __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
#endif

int main()
{
#ifdef _WIN32
    SetProcessDPIAware();
#endif
    std::unique_ptr<ft_gpu_window> window(ft_gpu_window::create());
    if (!window)
        return (1);
#ifdef _WIN32
    if (!window->initialize("Libft visual tester", 960, 540, FT_FALSE))
        return (6);
    const int32_t result = play_stage(*window, 0, 120);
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
            std::printf("Visual stage %d stopped with status %d\n", stage + 1, result);
            return (result);
        }
        ++stage;
    }
    return (0);
#endif
}
