#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <inttypes.h>
#include "../Basic/basic.hpp"
#include "../File/file_utils.hpp"
#include "../Printf/printf.hpp"
#include "compatebility_stack_trace.hpp"
#include "compatebility_diagnostic_test_hooks.hpp"

#if defined(_WIN32)
# include <windows.h>
# include <dbghelp.h>
#endif

#if defined(__linux__) || defined(__APPLE__)
# include <execinfo.h>
#endif

#if defined(__linux__) || defined(__APPLE__)
# include <dlfcn.h>
#endif

#if defined(__linux__)
# include <algorithm>
# include <cerrno>
# include <charconv>
# include <climits>
# include <elf.h>
# include <fcntl.h>
# include <spawn.h>
# include <sys/wait.h>
# include <unistd.h>
#endif

#if defined(__linux__) || defined(_WIN32)
static void    cmp_stack_trace_strip_line_ending(char *line)
{
    ft_size_t    line_length;

    if (line == NULL)
        return ;
    line_length = ft_strlen_size_t(line);
    while (line_length > 0
        && (line[line_length - 1] == '\n'
            || line[line_length - 1] == '\r'))
    {
        line[line_length - 1] = '\0';
        line_length -= 1;
    }
    return ;
}
#endif

#if defined(__linux__) || defined(__APPLE__) || defined(_WIN32)
static int32_t cmp_stack_trace_copy_text(char *destination, ft_size_t capacity, const char *source)
{
    ft_size_t length = ft_strnlen(source, capacity);
    int32_t status = FT_ERR_SUCCESS;
    if (length == capacity)
    {
        --length;
        status = FT_ERR_OUT_OF_RANGE;
    }
    (void)ft_memcpy(destination, source, length);
    destination[length] = '\0';
    return (status);
}
#endif

#if defined(__linux__)
struct cmp_linux_stack_frame
{
    const char *module_path;
    uintptr_t module_base;
    uintptr_t address;
    int32_t status;
    char symbol[1024];
    char location[1024];
};

static void cmp_stack_trace_lookup_linux(const void *address, cmp_linux_stack_frame &frame)
{
    frame.module_path = ft_nullptr;
    frame.status = FT_ERR_NOT_FOUND;
    Dl_info info{};
    if (address != ft_nullptr && CMP_DIAG(dladdr)(address, &info) != 0 && info.dli_fname != ft_nullptr)
    {
        frame.module_path = info.dli_fname;
        frame.module_base = reinterpret_cast<uintptr_t>(info.dli_fbase);
        frame.address = reinterpret_cast<uintptr_t>(address);
    }
    return ;
}

static ft_bool cmp_stack_trace_linux_executable(const char *path)
{
    FILE *file = std::fopen(path, "rb");
    if (file == ft_nullptr)
        return (FT_FALSE);
    unsigned char identifier[EI_NIDENT];
    uint16_t type = 0;
    const ft_bool is_executable = std::fread(identifier, sizeof(identifier), 1, file) == 1
        && ft_memcmp(identifier, ELFMAG, SELFMAG) == 0
        && std::fread(&type, sizeof(type), 1, file) == 1
        && type == ET_EXEC;
    std::fclose(file);
    return (is_executable);
}

static int32_t cmp_stack_trace_read_linux_line(FILE *stream, char *buffer, ft_size_t capacity)
{
    if (ft_fgets(buffer, static_cast<int32_t>(capacity), stream) == ft_nullptr)
        return (FT_ERR_NOT_FOUND);
    const ft_size_t length = ft_strlen_size_t(buffer);
    if (length == capacity - 1U && buffer[length - 1U] != '\n')
    {
        int32_t next = std::fgetc(stream);
        if (next != '\n' && next != EOF)
        {
            while (next != '\n' && next != EOF)
                next = std::fgetc(stream);
            return (FT_ERR_OUT_OF_RANGE);
        }
    }
    cmp_stack_trace_strip_line_ending(buffer);
    return (FT_ERR_SUCCESS);
}

static int32_t cmp_stack_trace_spawn_linux(char *const *arguments, FILE *&output, pid_t &child)
{
    int32_t descriptors[2];
    if (CMP_DIAG(pipe2)(descriptors, O_CLOEXEC) != 0)
        return (FT_ERR_SYSTEM);
    if (descriptors[1] == STDOUT_FILENO)
    {
        const int32_t replacement = fcntl(descriptors[1], F_DUPFD_CLOEXEC, STDERR_FILENO + 1);
        CMP_DIAG(close)(descriptors[1]);
        if (replacement < 0)
        {
            CMP_DIAG(close)(descriptors[0]);
            return (FT_ERR_SYSTEM);
        }
        descriptors[1] = replacement;
    }
    output = CMP_DIAG(fdopen)(descriptors[0], "r");
    if (output == ft_nullptr)
    {
        CMP_DIAG(close)(descriptors[0]);
        CMP_DIAG(close)(descriptors[1]);
        return (FT_ERR_SYSTEM);
    }

    posix_spawn_file_actions_t actions;
    const int32_t init_status = CMP_DIAG(posix_spawn_file_actions_init)(&actions);
    int32_t status = init_status;
    if (status == 0)
        status = posix_spawn_file_actions_addclose(&actions, descriptors[0]);
    if (status == 0)
        status = CMP_DIAG(posix_spawn_file_actions_adddup2)(&actions, descriptors[1], STDOUT_FILENO);
    if (status == 0)
        status = posix_spawn_file_actions_addclose(&actions, descriptors[1]);
    if (status == 0)
        status = posix_spawn_file_actions_addopen(&actions, STDERR_FILENO, "/dev/null", O_WRONLY, 0);
    if (status == 0)
        status = CMP_DIAG(posix_spawnp)(&child, arguments[0], &actions, ft_nullptr, arguments, environ);
    if (init_status == 0)
        CMP_DIAG(posix_spawn_file_actions_destroy)(&actions);
    CMP_DIAG(close)(descriptors[1]);
    if (status != 0)
    {
        CMP_DIAG(fclose)(output);
        if (status == ENOENT)
            return (FT_ERR_NOT_FOUND);
        return (FT_ERR_SYSTEM);
    }
    return (FT_ERR_SUCCESS);
}

static void cmp_stack_trace_resolve_linux(cmp_linux_stack_frame *const *frames, ft_size_t count)
{
    const char *path = frames[0]->module_path;
    char relative_path[PATH_MAX + 2U];
    if (*path == '@')
    {
        const ft_size_t length = ft_strnlen(path, sizeof(relative_path) - 2U);
        if (length >= sizeof(relative_path) - 2U)
            return ;
        relative_path[0] = '.';
        relative_path[1] = '/';
        (void)ft_memcpy(relative_path + 2, path, length + 1U);
        path = relative_path;
    }
    const ft_bool absolute_addresses = cmp_stack_trace_linux_executable(path);
    char address_text[CMP_STACK_TRACE_MAX_FRAMES][2U + sizeof(uintptr_t) * 2U + 1U];
    char *arguments[6U + CMP_STACK_TRACE_MAX_FRAMES] = {
        const_cast<char *>("addr2line"), const_cast<char *>("-f"), const_cast<char *>("-C"),
        const_cast<char *>("-e"), const_cast<char *>(path)
    };
    ft_size_t index = 0;
    while (index < count)
    {
        uintptr_t address = frames[index]->address;
        if (absolute_addresses == FT_FALSE && address >= frames[index]->module_base)
            address -= frames[index]->module_base;
        char *text = address_text[index];
        text[0] = '0';
        text[1] = 'x';
        const auto converted = std::to_chars(text + 2, text + sizeof(address_text[0]) - 1, address, 16);
        *converted.ptr = '\0';
        arguments[5U + index] = text;
        ++index;
    }
    arguments[5U + count] = ft_nullptr;

    FILE *output = ft_nullptr;
    pid_t child;
    const int32_t spawn_status = cmp_stack_trace_spawn_linux(arguments, output, child);
    if (spawn_status != FT_ERR_SUCCESS)
    {
        index = 0;
        while (index < count)
            frames[index++]->status = spawn_status;
        return ;
    }

    index = 0;
    while (index < count)
    {
        auto &frame = *frames[index++];
        const int32_t symbol_status = cmp_stack_trace_read_linux_line(output, frame.symbol, sizeof(frame.symbol));
        if (symbol_status == FT_ERR_NOT_FOUND)
            break ;
        const int32_t location_status = cmp_stack_trace_read_linux_line(output, frame.location, sizeof(frame.location));
        if (location_status == FT_ERR_NOT_FOUND)
            break ;
        if (symbol_status != FT_ERR_SUCCESS || location_status != FT_ERR_SUCCESS)
            frame.status = FT_ERR_OUT_OF_RANGE;
        else if (std::strcmp(frame.symbol, "??") != 0 || std::strcmp(frame.location, "??:0") != 0)
            frame.status = FT_ERR_SUCCESS;
    }
    CMP_DIAG(fclose)(output);
    while (CMP_DIAG(waitpid)(child, ft_nullptr, 0) < 0 && errno == EINTR)
    {
    }
    return ;
}

static int32_t cmp_stack_trace_symbolize_linux(const void *address,
    char *symbol, ft_size_t symbol_size, char *location, ft_size_t location_size)
{
    if (address == ft_nullptr || symbol == ft_nullptr || location == ft_nullptr
        || symbol_size == 0 || location_size == 0)
        return (FT_ERR_INVALID_ARGUMENT);
    symbol[0] = '\0';
    location[0] = '\0';

    cmp_linux_stack_frame frame;
    cmp_stack_trace_lookup_linux(address, frame);
    if (frame.module_path == ft_nullptr)
        return (FT_ERR_NOT_FOUND);
    cmp_linux_stack_frame *group[] = {&frame};
    cmp_stack_trace_resolve_linux(group, 1);
    if (frame.status != FT_ERR_SUCCESS)
        return (frame.status);
    const int32_t symbol_status = cmp_stack_trace_copy_text(symbol, symbol_size, frame.symbol);
    if (symbol_status != FT_ERR_SUCCESS)
        return (symbol_status);
    return (cmp_stack_trace_copy_text(location, location_size, frame.location));
}

static void cmp_stack_trace_print_linux(FILE *output, void *const *addresses, ft_size_t count)
{
    ft_size_t offset = 0;
    while (offset < count)
    {
        const ft_size_t batch_size = (std::min)(count - offset,
            static_cast<ft_size_t>(CMP_STACK_TRACE_MAX_FRAMES));
        cmp_linux_stack_frame frames[CMP_STACK_TRACE_MAX_FRAMES];
        ft_size_t index = 0;
        while (index < batch_size)
        {
            cmp_stack_trace_lookup_linux(addresses[offset + index], frames[index]);
            ++index;
        }

        index = 0;
        while (index < batch_size)
        {
            const char *module = frames[index].module_path;
            if (module != ft_nullptr)
            {
                cmp_linux_stack_frame *group[CMP_STACK_TRACE_MAX_FRAMES];
                ft_size_t members = 0;
                ft_size_t candidate = index;
                while (candidate < batch_size)
                {
                    auto &frame = frames[candidate++];
                    if (frame.module_path != ft_nullptr && frame.module_base == frames[index].module_base
                        && std::strcmp(frame.module_path, module) == 0)
                        group[members++] = &frame;
                }
                cmp_stack_trace_resolve_linux(group, members);
                while (members != 0)
                    group[--members]->module_path = ft_nullptr;
            }
            ++index;
        }

        index = 0;
        while (index < batch_size)
        {
            const auto &frame = frames[index];
            const uint64_t frame_number = offset + index;
            if (frame.status == FT_ERR_SUCCESS)
                ft_fprintf(output, "    #%" PRIu64 " %s\n       %s\n",
                    frame_number, frame.symbol, frame.location);
            else
                ft_fprintf(output, "    #%" PRIu64 " %p\n",
                    frame_number, addresses[offset + index]);
            ++index;
        }
        offset += batch_size;
    }
    return ;
}
#endif

#if defined(_WIN32)
static INIT_ONCE    g_cmp_stack_trace_windows_symbols_once = {};
static ft_bool      g_cmp_stack_trace_windows_symbols_ready = FT_FALSE;

static SRWLOCK g_cmp_stack_trace_dbghelp_lock = {};
static SRWLOCK g_cmp_stack_trace_cache_lock = {};
static constexpr ft_size_t STACK_TRACE_CACHE_CAPACITY = 32U;

struct cmp_stack_trace_cached_frame
{
    const void *address;
    char symbol[1024];
    char location[1024];
};

static cmp_stack_trace_cached_frame g_cmp_stack_trace_cache[STACK_TRACE_CACHE_CAPACITY];

static cmp_stack_trace_cached_frame &cmp_stack_trace_cache_entry(const void *address)
{
    const uintptr_t value = reinterpret_cast<uintptr_t>(address);
    return (g_cmp_stack_trace_cache[(value ^ (value >> 5U)) & (STACK_TRACE_CACHE_CAPACITY - 1U)]);
}

static int32_t cmp_stack_trace_copy_frame(const cmp_stack_trace_cached_frame &frame,
    char *symbol, ft_size_t symbol_size, char *location, ft_size_t location_size)
{
    const int32_t symbol_status = cmp_stack_trace_copy_text(symbol, symbol_size, frame.symbol);
    const int32_t location_status = cmp_stack_trace_copy_text(location, location_size, frame.location);
    if (symbol_status != FT_ERR_SUCCESS)
        return (symbol_status);
    return (location_status);
}

struct cmp_stack_trace_executable
{
    HMODULE module;
    DWORD64 preferred_base;
    char path[MAX_PATH];
};

static const cmp_stack_trace_executable &cmp_stack_trace_main_executable()
{
    static const cmp_stack_trace_executable executable = []()
    {
        cmp_stack_trace_executable result{};
        result.module = GetModuleHandleA(NULL);
        if (result.module == NULL)
            return (result);
        const DWORD path_length = GetModuleFileNameA(result.module, result.path, MAX_PATH);
        if (path_length == 0 || path_length >= MAX_PATH)
            return (result);
        FILE *file = std::fopen(result.path, "rb");
        if (file == NULL)
            return (result);

        // The loader can rewrite ImageBase in memory. addr2line uses the on-disk base.
        IMAGE_DOS_HEADER header;
        IMAGE_NT_HEADERS image;
        if (std::fread(&header, sizeof(header), 1, file) == 1
            && header.e_magic == IMAGE_DOS_SIGNATURE && header.e_lfanew > 0
            && std::fseek(file, header.e_lfanew, SEEK_SET) == 0
            && std::fread(&image, sizeof(image), 1, file) == 1
            && image.Signature == IMAGE_NT_SIGNATURE
            && image.OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR_MAGIC)
            result.preferred_base = image.OptionalHeader.ImageBase;
        std::fclose(file);
        return (result);
    }();
    return (executable);
}

static int32_t cmp_stack_trace_symbolize_windows_addr2line(const void *address,
    cmp_stack_trace_cached_frame &frame)
{
    const auto &executable = cmp_stack_trace_main_executable();
    HMODULE frame_module = NULL;
    if (executable.preferred_base == 0 || !GetModuleHandleExA(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        static_cast<LPCSTR>(address), &frame_module) || frame_module != executable.module)
        return (FT_ERR_NOT_FOUND);
    const DWORD64 relative_address = reinterpret_cast<DWORD64>(address)
        - reinterpret_cast<DWORD64>(executable.module) + executable.preferred_base;
    char command[1280];
    const int32_t formatted_length = pf_snprintf(command, sizeof(command),
        "addr2line -f -C -e \"%s\" 0x%" PRIx64 " 2>NUL",
        executable.path, static_cast<uint64_t>(relative_address));
    if (formatted_length < 0 || static_cast<ft_size_t>(formatted_length) >= sizeof(command))
        return (FT_ERR_SYSTEM);
    FILE *pipe_file = CMP_DIAG(popen)(command, "r");
    if (pipe_file == NULL)
        return (FT_ERR_NOT_FOUND);
    char *symbol_line = ft_fgets(frame.symbol, sizeof(frame.symbol), pipe_file);
    char *location_line = ft_fgets(frame.location, sizeof(frame.location), pipe_file);
    CMP_DIAG(pclose)(pipe_file);
    if (symbol_line == NULL || location_line == NULL)
        return (FT_ERR_NOT_FOUND);
    cmp_stack_trace_strip_line_ending(frame.symbol);
    cmp_stack_trace_strip_line_ending(frame.location);
    if (frame.symbol[0] == '\0' || std::strcmp(frame.symbol, "??") == 0)
        return (FT_ERR_NOT_FOUND);
    return (FT_ERR_SUCCESS);
}

static BOOL CALLBACK    cmp_stack_trace_initialize_windows_symbols(
        PINIT_ONCE, PVOID, PVOID *)
{
    HANDLE    process_handle;

    process_handle = GetCurrentProcess();
    CMP_DIAG(SymSetOptions)(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
    if (CMP_DIAG(SymInitialize)(process_handle, NULL, TRUE) == FALSE)
        g_cmp_stack_trace_windows_symbols_ready = FT_FALSE;
    else
        g_cmp_stack_trace_windows_symbols_ready = FT_TRUE;
    return (TRUE);
}

static ft_bool    cmp_stack_trace_windows_symbols_are_ready(void)
{
    if (InitOnceExecuteOnce(&g_cmp_stack_trace_windows_symbols_once,
            cmp_stack_trace_initialize_windows_symbols, NULL, NULL) == FALSE)
        return (FT_FALSE);
    return (g_cmp_stack_trace_windows_symbols_ready);
}

static ft_size_t    cmp_stack_trace_capture_windows(void **frames,
        ft_size_t capacity, ft_size_t skip_count)
{
    USHORT    captured_count;
    ULONG     capture_capacity;

    if (frames == NULL || capacity == 0)
        return (0);
    if (capacity > static_cast<ft_size_t>(USHRT_MAX))
        capture_capacity = static_cast<ULONG>(USHRT_MAX);
    else
        capture_capacity = static_cast<ULONG>(capacity);
    if (skip_count > static_cast<ft_size_t>(ULONG_MAX))
        skip_count = static_cast<ft_size_t>(ULONG_MAX);
    captured_count = CMP_DIAG(RtlCaptureStackBackTrace)(static_cast<ULONG>(skip_count),
            capture_capacity, reinterpret_cast<PVOID *>(frames), NULL);
    return (static_cast<ft_size_t>(captured_count));
}

static int32_t    cmp_stack_trace_symbolize_dbghelp(const void *address,
        char *symbol_buffer, ft_size_t symbol_buffer_size,
        char *location_buffer, ft_size_t location_buffer_size)
{
    HANDLE            process_handle;
    DWORD64           frame_address;
    DWORD64           symbol_displacement;
    DWORD             line_displacement;
    IMAGEHLP_LINE64   line_information;
    alignas(SYMBOL_INFO) unsigned char symbol_storage[sizeof(SYMBOL_INFO)
                        + MAX_SYM_NAME * sizeof(char)];
    PSYMBOL_INFO      symbol_information;
    int32_t           formatted_length;

    if (cmp_stack_trace_windows_symbols_are_ready() == FT_FALSE)
        return (FT_ERR_NOT_FOUND);
    process_handle = GetCurrentProcess();
    frame_address = reinterpret_cast<DWORD64>(address);
    ZeroMemory(symbol_storage, sizeof(symbol_storage));
    symbol_information = reinterpret_cast<PSYMBOL_INFO>(symbol_storage);
    symbol_information->SizeOfStruct = sizeof(SYMBOL_INFO);
    symbol_information->MaxNameLen = MAX_SYM_NAME;
    symbol_displacement = 0;
    if (CMP_DIAG(SymFromAddr)(process_handle, frame_address, &symbol_displacement,
            symbol_information) == FALSE)
        symbol_information = NULL;
    if (symbol_information != NULL)
    {
        if (symbol_displacement > 0)
        {
            formatted_length = pf_snprintf(symbol_buffer, symbol_buffer_size,
                    "%s + 0x%" PRIx64, symbol_information->Name,
                    static_cast<uint64_t>(symbol_displacement));
        }
        else
        {
            formatted_length = pf_snprintf(symbol_buffer, symbol_buffer_size,
                    "%s", symbol_information->Name);
        }
        if (formatted_length < 0
            || static_cast<ft_size_t>(formatted_length) >= symbol_buffer_size)
            return (FT_ERR_OUT_OF_RANGE);
    }
    else
    {
        formatted_length = pf_snprintf(symbol_buffer, symbol_buffer_size,
                "%p", address);
        if (formatted_length < 0
            || static_cast<ft_size_t>(formatted_length) >= symbol_buffer_size)
            return (FT_ERR_OUT_OF_RANGE);
    }
    ZeroMemory(&line_information, sizeof(line_information));
    line_information.SizeOfStruct = sizeof(line_information);
    line_displacement = 0;
    if (CMP_DIAG(SymGetLineFromAddr64)(process_handle, frame_address, &line_displacement,
            &line_information) != FALSE && line_information.FileName != NULL)
    {
        if (line_information.LineNumber > 0)
        {
            formatted_length = pf_snprintf(location_buffer,
                    location_buffer_size, "%s:%lu",
                    line_information.FileName,
                    static_cast<unsigned long>(line_information.LineNumber));
        }
        else
        {
            formatted_length = pf_snprintf(location_buffer,
                    location_buffer_size, "%s", line_information.FileName);
        }
        if (formatted_length < 0
            || static_cast<ft_size_t>(formatted_length) >= location_buffer_size)
            return (FT_ERR_OUT_OF_RANGE);
    }
    return (FT_ERR_SUCCESS);
}
static int32_t cmp_stack_trace_symbolize_windows(const void *address,
    char *symbol, ft_size_t symbol_size, char *location, ft_size_t location_size)
{
    if (address == NULL || symbol == NULL || location == NULL || symbol_size == 0 || location_size == 0)
        return (FT_ERR_INVALID_ARGUMENT);
    symbol[0] = '\0';
    location[0] = '\0';

    auto &entry = cmp_stack_trace_cache_entry(address);
    AcquireSRWLockShared(&g_cmp_stack_trace_cache_lock);
    if (entry.address == address)
    {
        const int32_t status = cmp_stack_trace_copy_frame(entry, symbol, symbol_size, location, location_size);
        ReleaseSRWLockShared(&g_cmp_stack_trace_cache_lock);
        return (status);
    }
    ReleaseSRWLockShared(&g_cmp_stack_trace_cache_lock);

    cmp_stack_trace_cached_frame resolved{};
    if (cmp_stack_trace_symbolize_windows_addr2line(address, resolved) == FT_ERR_SUCCESS)
    {
        resolved.address = address;
        AcquireSRWLockExclusive(&g_cmp_stack_trace_cache_lock);
        entry = resolved;
        ReleaseSRWLockExclusive(&g_cmp_stack_trace_cache_lock);
        return (cmp_stack_trace_copy_frame(resolved, symbol, symbol_size, location, location_size));
    }

    // DbgHelp reuses internal storage and requires serialized calls.
    AcquireSRWLockExclusive(&g_cmp_stack_trace_dbghelp_lock);
    const int32_t status = cmp_stack_trace_symbolize_dbghelp(address, symbol, symbol_size, location, location_size);
    ReleaseSRWLockExclusive(&g_cmp_stack_trace_dbghelp_lock);
    return (status);
}

#endif

#if defined(__APPLE__)
static int32_t    cmp_stack_trace_symbolize_macos(const void *address,
        char *symbol_buffer, ft_size_t symbol_buffer_size,
        char *location_buffer, ft_size_t location_buffer_size)
{
    Dl_info info;
    const char *symbol_name;

    if (address == NULL || symbol_buffer == NULL || location_buffer == NULL
        || symbol_buffer_size == 0 || location_buffer_size == 0)
        return (FT_ERR_INVALID_ARGUMENT);
    symbol_buffer[0] = '\0';
    location_buffer[0] = '\0';
    if (CMP_DIAG(dladdr)(address, &info) == 0 || info.dli_sname == NULL)
        return (FT_ERR_NOT_FOUND);
    symbol_name = info.dli_sname;
    if (symbol_name[0] == '_')
        symbol_name += 1;
    return (cmp_stack_trace_copy_text(symbol_buffer, symbol_buffer_size, symbol_name));
}
#endif

ft_size_t    cmp_stack_trace_capture(void **frames, ft_size_t capacity,
        ft_size_t skip_count)
{
#if defined(__linux__) || defined(__APPLE__)
    void    *captured_frames[CMP_STACK_TRACE_MAX_FRAMES + 8];
    ft_size_t    capture_capacity;
    int32_t    captured_count;

    constexpr ft_size_t CAPTURE_LIMIT = CMP_STACK_TRACE_MAX_FRAMES + 8U;
    if (frames == NULL || capacity == 0 || skip_count >= CAPTURE_LIMIT)
        return (0);
    if (capacity > CAPTURE_LIMIT - skip_count)
        capacity = CAPTURE_LIMIT - skip_count;
    capture_capacity = capacity + skip_count;
    captured_count = CMP_DIAG(backtrace)(captured_frames, static_cast<int32_t>(capture_capacity));
    if (captured_count <= 0 || static_cast<ft_size_t>(captured_count) <= skip_count)
        return (0);
    const ft_size_t copied = static_cast<ft_size_t>(captured_count) - skip_count;
    (void)ft_memcpy(frames, captured_frames + skip_count, copied * sizeof(*frames));
    return (copied);
#elif defined(_WIN32)
    return (cmp_stack_trace_capture_windows(frames, capacity, skip_count));
#else
    (void)frames;
    (void)capacity;
    (void)skip_count;
    return (0);
#endif
}

void    cmp_stack_trace_print(FILE *output_file, void *const *frames,
        ft_size_t frame_count)
{
#if defined(__linux__)
    if (output_file == ft_nullptr || frames == ft_nullptr || frame_count == 0)
        return ;
    cmp_stack_trace_print_linux(output_file, frames, frame_count);
#elif defined(__APPLE__)
    char    **symbols;
    ft_size_t    frame_index;

    if (output_file == NULL || frames == NULL || frame_count == 0)
        return ;
    symbols = CMP_DIAG(backtrace_symbols)(const_cast<void *const *>(frames),
            static_cast<int>(frame_count));
    if (symbols == NULL)
    {
        frame_index = 0;
        while (frame_index < frame_count)
        {
            ft_fprintf(output_file, "    #%" PRIu64 " %p\n",
                static_cast<uint64_t>(frame_index),
                frames[frame_index]);
            frame_index += 1;
        }
        return ;
    }
    frame_index = 0;
    while (frame_index < frame_count)
    {
        ft_fprintf(output_file, "    #%" PRIu64 " %s\n",
            static_cast<uint64_t>(frame_index),
            symbols[frame_index]);
        frame_index += 1;
    }
    CMP_DIAG(free)(symbols);
#elif defined(_WIN32)
    char         symbol_buffer[1024];
    char         location_buffer[1024];
    ft_size_t    frame_index;

    if (output_file == NULL || frames == NULL || frame_count == 0)
        return ;
    frame_index = 0;
    while (frame_index < frame_count)
    {
        if (CMP_DIAG(cmp_stack_trace_symbolize_address)(frames[frame_index],
                symbol_buffer, sizeof(symbol_buffer), location_buffer,
                sizeof(location_buffer)) != FT_ERR_SUCCESS)
        {
            ft_fprintf(output_file, "    #%" PRIu64 " %p\n",
                static_cast<uint64_t>(frame_index), frames[frame_index]);
        }
        else if (location_buffer[0] != '\0')
        {
            ft_fprintf(output_file, "    #%" PRIu64 " %s\n       %s\n",
                static_cast<uint64_t>(frame_index), symbol_buffer,
                location_buffer);
        }
        else
        {
            ft_fprintf(output_file, "    #%" PRIu64 " %s\n",
                static_cast<uint64_t>(frame_index), symbol_buffer);
        }
        frame_index += 1;
    }
#else
    ft_size_t    frame_index;

    if (output_file == NULL || frames == NULL || frame_count == 0)
        return ;
    frame_index = 0;
    while (frame_index < frame_count)
    {
        ft_fprintf(output_file, "    #%" PRIu64 " %p\n",
            static_cast<uint64_t>(frame_index),
            frames[frame_index]);
        frame_index += 1;
    }
#endif
    return ;
}

int32_t    cmp_stack_trace_symbolize_address(const void *address,
        char *symbol_buffer, ft_size_t symbol_buffer_size,
        char *location_buffer, ft_size_t location_buffer_size)
{
#if defined(__linux__)
    if (address == NULL || symbol_buffer == NULL || location_buffer == NULL
        || symbol_buffer_size == 0 || location_buffer_size == 0)
        return (FT_ERR_INVALID_ARGUMENT);
    return (cmp_stack_trace_symbolize_linux(address, symbol_buffer,
        symbol_buffer_size, location_buffer, location_buffer_size));
#elif defined(_WIN32)
    return (cmp_stack_trace_symbolize_windows(address, symbol_buffer,
        symbol_buffer_size, location_buffer, location_buffer_size));
#elif defined(__APPLE__)
    return (cmp_stack_trace_symbolize_macos(address, symbol_buffer,
        symbol_buffer_size, location_buffer, location_buffer_size));
#else
    (void)address;
    if (symbol_buffer != NULL && symbol_buffer_size > 0)
        symbol_buffer[0] = '\0';
    if (location_buffer != NULL && location_buffer_size > 0)
        location_buffer[0] = '\0';
    return (FT_ERR_INVALID_OPERATION);
#endif
}
