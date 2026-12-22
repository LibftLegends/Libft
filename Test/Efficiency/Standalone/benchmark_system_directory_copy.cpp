#include "../../../Modules/Basic/basic.hpp"
#include "../../../Modules/File/file_utils.hpp"
#include "../../../Modules/Filesystem/filesystem.hpp"
#include "../../../Modules/System_utils/system_utils.hpp"
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <string>
#include <vector>

namespace fs = std::filesystem;
static constexpr char TREE_PAYLOAD[] = "fixture\0binary";

static ft_bool create_tree_fixture(const fs::path &source,
    std::vector<fs::path> &directories, std::vector<fs::path> &files,
    uint32_t groups, ft_bool with_files)
{
    std::error_code error;
    if (!fs::create_directory(source, error) || error)
        return (FT_FALSE);
    for (uint32_t group = 0U; group < groups; ++group)
    {
        const fs::path parent = "group-" + std::to_string(group);
        directories.push_back(parent);
        for (uint32_t leaf = 0U; leaf < 4U; ++leaf)
        {
            const fs::path child = parent / ("leaf-" + std::to_string(leaf));
            directories.push_back(child);
            if (with_files)
                files.push_back(child / "content.bin");
        }
    }
    for (const fs::path &name : directories)
    {
        if (!fs::create_directory(source / name, error) || error)
            return (FT_FALSE);
    }
    for (const fs::path &name : files)
    {
        if (file_write_all((source / name).string().c_str(), TREE_PAYLOAD,
                sizeof(TREE_PAYLOAD) - 1U) != FT_ERR_SUCCESS)
            return (FT_FALSE);
    }
    return (FT_TRUE);
}

static ft_bool check_tree_fixture(const fs::path &destination,
    const std::vector<fs::path> &directories, const std::vector<fs::path> &files)
{
    std::error_code error;
    for (const fs::path &name : directories)
    {
        if (!fs::is_directory(destination / name, error) || error)
            return (FT_FALSE);
    }
    ft_string content;
    if (content.initialize() != FT_ERR_SUCCESS)
        return (FT_FALSE);
    for (const fs::path &name : files)
    {
        if (file_read_all((destination / name).string().c_str(), content) != FT_ERR_SUCCESS
            || content.size() != sizeof(TREE_PAYLOAD) - 1U
            || ft_memcmp(content.c_str(), TREE_PAYLOAD, sizeof(TREE_PAYLOAD) - 1U) != 0)
            return (FT_FALSE);
    }
    return (FT_TRUE);
}

static ft_bool remove_tree_fixture(const fs::path &root,
    const std::vector<fs::path> &directories, const std::vector<fs::path> &files)
{
    std::error_code error;
    for (const fs::path &name : files)
    {
        if (!fs::remove(root / name, error) || error)
            return (FT_FALSE);
    }
    for (auto directory = directories.rbegin(); directory != directories.rend(); ++directory)
    {
        if (!fs::remove(root / *directory, error) || error)
            return (FT_FALSE);
    }
    return (fs::remove(root, error) && !error);
}

static int32_t measure_recursive_copy(const char *fixture, uint32_t groups,
    ft_bool with_files, ft_bool existing,
    int32_t (*copy_directory)(const char *, const char *))
{
    constexpr uint32_t PASSES = 5U;
    ft_string source_name;
    ft_string destination_name;
    if (source_name.initialize() != FT_ERR_SUCCESS || destination_name.initialize() != FT_ERR_SUCCESS
        || filesystem_temp_path("libft_recursive_source", "dir", &source_name) != FT_ERR_SUCCESS
        || filesystem_temp_path("libft_recursive_target", "dir", &destination_name) != FT_ERR_SUCCESS)
        return (1);
    const fs::path source(source_name.c_str());
    const fs::path destination(destination_name.c_str());
    std::vector<fs::path> directories;
    std::vector<fs::path> files;
    if (!create_tree_fixture(source, directories, files, groups, with_files))
        return (1);
    if (existing && copy_directory(source_name.c_str(), destination_name.c_str()) != 0)
        return (1);

    std::chrono::steady_clock::duration elapsed{};
    for (uint32_t pass = 0U; pass < PASSES; ++pass)
    {
        const auto start = std::chrono::steady_clock::now();
        const int32_t result = copy_directory(source_name.c_str(), destination_name.c_str());
        elapsed += std::chrono::steady_clock::now() - start;
        if (result != 0 || !check_tree_fixture(destination, directories, files))
            return (1);
        if (!existing && !remove_tree_fixture(destination, directories, files))
            return (1);
    }
    if ((existing && !remove_tree_fixture(destination, directories, files))
        || !remove_tree_fixture(source, directories, files))
        return (1);

    const ft_size_t verified_entries = (directories.size() + files.size()) * PASSES;
    std::printf("%s ms=%.3f verified=%" FT_PRIu64 "\n", fixture,
        std::chrono::duration<double, std::milli>(elapsed).count() / PASSES,
        verified_entries);
    return (0);
}

int main(int argument_count, char **arguments)
{
    auto copy_directory = su_copy_directory_recursive;
    if (argument_count == 2 && ft_strcmp(arguments[1], "--file-api") == 0)
        copy_directory = file_copy_directory;
    else if (argument_count != 1)
        return (1);
    if (measure_recursive_copy("fresh-directories", 16U, FT_FALSE, FT_FALSE, copy_directory) != 0
        || measure_recursive_copy("fresh-files", 8U, FT_TRUE, FT_FALSE, copy_directory) != 0)
        return (1);
    return (measure_recursive_copy("existing-files", 8U, FT_TRUE, FT_TRUE, copy_directory));
}
