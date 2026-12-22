#include "../../../Modules/Basic/basic.hpp"
#include "../../../Modules/File/file_utils.hpp"
#include "../../../Modules/Filesystem/filesystem.hpp"
#include "../../../Modules/Storage/kv_store.hpp"
#include <chrono>
#include <cstdio>
#include <string>

int main(int argument_count, char **arguments)
{
    if (argument_count != 2)
        return (1);
    const ft_bool conditional = ft_strcmp(arguments[1], "--conditional") == 0;
    if (!conditional && ft_strcmp(arguments[1], "--separate") != 0)
        return (1);
    constexpr char KEY[] = "login-code";
    constexpr char HASH[] = "0248f56577e62962fd6ae2f4d93b4ae9323f4976469d53ffa6953d3bd0f1664d";
    constexpr uint32_t ITERATIONS = 3000U;
    std::string database = "{\"kv_store\":{";
    uint32_t entry = 0;
    while (entry < 512U)
    {
        if (entry != 0)
            database += ',';
        database += "\"key-" + std::to_string(entry) + "\":\"value\"";
        ++entry;
    }
    database += "}}";
    ft_string path;
    if (path.initialize() != FT_ERR_SUCCESS
        || filesystem_temp_path("libft_conditional_delete", "json", &path) != FT_ERR_SUCCESS
        || file_write_all(path.c_str(), database.data(), database.size()) != FT_ERR_SUCCESS)
        return (1);
    kv_store store;
    if (store.initialize(path.c_str()) != FT_ERR_SUCCESS || store.enable_thread_safety() != FT_ERR_SUCCESS)
        return (1);
    std::chrono::steady_clock::duration elapsed = {};
    uint32_t iteration = 0;
    while (iteration < ITERATIONS)
    {
        if (store.kv_set(KEY, HASH) != FT_ERR_SUCCESS)
            return (1);
        const auto start = std::chrono::steady_clock::now();
        int32_t result = FT_ERR_NOT_FOUND;
        if (conditional)
            result = store.kv_delete_if_value_matches(KEY, HASH);
        else
        {
            const char *stored = store.kv_get(KEY);
            if (stored != ft_nullptr && ft_strcmp(stored, HASH) == 0)
                result = store.kv_delete(KEY);
        }
        elapsed += std::chrono::steady_clock::now() - start;
        if (result != FT_ERR_SUCCESS)
            return (1);
        ++iteration;
    }
    if (store.kv_contains(KEY) || store.destroy() != FT_ERR_SUCCESS
        || file_delete(path.c_str()) != FT_ERR_SUCCESS)
        return (1);
    std::printf("%s %.3f us/consume\n", arguments[1],
        std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS);
    return (0);
}
