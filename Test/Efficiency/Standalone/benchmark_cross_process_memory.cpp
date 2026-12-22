#include "../../../Modules/CrossProcess/cross_process.hpp"
#include "../../../Modules/Errno/errno.hpp"

#if defined(_WIN32)
# include <windows.h>
# include <chrono>
# include <cstdio>
# include <vector>

int main()
{
    constexpr DWORD MAPPING_SIZE = 256U * 1024U + 64U;
    constexpr uint32_t ITERATIONS = 512U;
    cross_process_message message{};
    message.stack_base_address = 0x1000U;
    message.shared_mutex_address = message.stack_base_address;
    message.remote_memory_address = message.stack_base_address + 64U;
    message.remote_memory_size = MAPPING_SIZE;
    std::snprintf(message.shared_memory_name, sizeof(message.shared_memory_name),
        "LibftCrossProcessMemoryBench_%u", static_cast<uint32_t>(GetCurrentProcessId()));
    const HANDLE mapping = CreateFileMappingA(INVALID_HANDLE_VALUE, ft_nullptr, PAGE_READWRITE,
        0, MAPPING_SIZE, message.shared_memory_name);
    const HANDLE mutex = CreateMutexA(ft_nullptr, FALSE, ft_nullptr);
    if (mapping == ft_nullptr || mutex == ft_nullptr)
        return (1);
    auto *view = static_cast<unsigned char *>(MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS, 0, 0, MAPPING_SIZE));
    if (view == ft_nullptr)
        return (1);
    (void)ft_memcpy(view, &mutex, sizeof(mutex));
    const std::vector<uint8_t> payload(MAPPING_SIZE - 64U, 0xa5U);
    uint32_t index = 0;
    const auto start = std::chrono::steady_clock::now();
    while (index < ITERATIONS)
    {
        if (cp_write_memory(message, payload.data(), payload.size(), 0) != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    const int32_t match = ft_memcmp(view + 64U, payload.data(), payload.size());
    UnmapViewOfFile(view);
    CloseHandle(mutex);
    CloseHandle(mapping);
    if (match != 0)
        return (1);
    std::printf("write=%.3f us\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS);
    return (0);
}
#else
int main()
{
    return (1);
}
#endif
