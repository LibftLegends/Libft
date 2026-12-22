#include "system_utils.hpp"
#include "../Compatebility/compatebility_internal.hpp"
#include "../Basic/class_nullptr.hpp"
#include "../CPP_class/class_string.hpp"
#include "../Errno/errno.hpp"
#include "../File/open_dir.hpp"
#include <fcntl.h>
#include <filesystem>
#include <utility>
#include "../Basic/limits.hpp"

static ft_bool su_should_skip_directory_entry(const char *entry_name)
{
    if (entry_name == ft_nullptr)
        return (FT_TRUE);
    if (entry_name[0] == '.' && entry_name[1] == '\0')
        return (FT_TRUE);
    if (entry_name[0] == '.' && entry_name[1] == '.' && entry_name[2] == '\0')
        return (FT_TRUE);
    return (FT_FALSE);
}

static int32_t su_initialize_child_path(const char *parent, char separator, ft_string &path)
{
    const int32_t string_error = path.initialize(parent);
    if (string_error != FT_ERR_SUCCESS)
        return (string_error);
    const ft_size_t length = path.size();
    if (length != 0U && path.c_str()[length - 1U] != separator)
        return (path.append(separator));
    return (FT_ERR_SUCCESS);
}

static int32_t su_set_child_path(ft_string &path, ft_size_t prefix_length, const char *name)
{
    const int32_t string_error = path.resize_length(prefix_length);
    if (string_error != FT_ERR_SUCCESS)
        return (string_error);
    return (path.append(name));
}

template <ft_size_t BufferSize>
static int32_t su_copy_file_descriptors(int32_t source, int32_t destination)
{
    char buffer[BufferSize];
    while (1)
    {
        const int64_t bytes_read = su_read(source, buffer, sizeof(buffer));
        if (bytes_read == 0)
            return (0);
        if (bytes_read < 0)
            return (-1);
        if (su_write(destination, buffer, static_cast<ft_size_t>(bytes_read)) != bytes_read)
            return (-1);
    }
}

int32_t su_copy_file(const char *source_path, const char *destination_path)
{
    if (source_path == ft_nullptr || destination_path == ft_nullptr)
        return (-1);
    const int32_t source = su_open(source_path, O_RDONLY);
    if (source < 0)
        return (-1);
    const int32_t destination = su_open(destination_path, O_WRONLY | O_CREAT, 0644);
    if (destination < 0)
    {
        (void)su_close(source);
        return (-1);
    }
    ft_bool regular_file_pair = FT_FALSE;
    int32_t result = cmp_prepare_file_copy_destination(source, destination, regular_file_pair);
    if (result == 0)
    {
        if (regular_file_pair)
            result = su_copy_file_descriptors<128U * 1024U>(source, destination);
        else
            result = su_copy_file_descriptors<32U * 1024U>(source, destination);
    }
    if (su_close(source) != 0)
        result = -1;
    if (su_close(destination) != 0)
        result = -1;
    return (result);
}

static int32_t su_ensure_directory_exists(const char *path, ft_bool parent_created,
    ft_bool &created)
{
    created = FT_FALSE;
    int32_t error_code;
    // A directory created by this copy usually has no existing children.
    if (parent_created && cmp_file_create_directory(path, 0755, &error_code) == FT_ERR_SUCCESS)
    {
        created = FT_TRUE;
        return (0);
    }

    int32_t exists = 0;
    if (cmp_directory_exists(path, &exists, &error_code) == FT_ERR_SUCCESS && exists == 1)
        return (0);
    if (parent_created || cmp_file_create_directory(path, 0755, &error_code) != FT_ERR_SUCCESS)
        return (-1);
    created = FT_TRUE;
    return (0);
}

static int32_t su_copy_directory_contents(const char *source_path, const char *destination_path,
    ft_bool destination_created)
{
    file_dirent  *directory_entry;
    int32_t          error_code;
    ft_string source_child;
    ft_string destination_child;

    const char separator = cmp_path_separator();
    if (su_initialize_child_path(source_path, separator, source_child) != FT_ERR_SUCCESS
        || su_initialize_child_path(destination_path, separator, destination_child) != FT_ERR_SUCCESS)
        return (-1);
    const ft_size_t source_prefix = source_child.size();
    const ft_size_t destination_prefix = destination_child.size();
    file_dir *directory_stream = cmp_dir_open(source_path, &error_code);
    if (directory_stream == ft_nullptr)
        return (-1);
    while (1)
    {
        directory_entry = cmp_dir_read(directory_stream, &error_code);
        if (directory_entry == ft_nullptr)
            break ;
        if (su_should_skip_directory_entry(directory_entry->d_name))
            continue ;
        if (su_set_child_path(source_child, source_prefix, directory_entry->d_name) != FT_ERR_SUCCESS
            || su_set_child_path(destination_child, destination_prefix,
                directory_entry->d_name) != FT_ERR_SUCCESS)
            break ;
        const file_type child_type = cmp_dir_entry_type(*directory_entry);
        int32_t child_is_directory = 0;
        if (child_type == FILE_TYPE_DIRECTORY)
            child_is_directory = 1;
        else if (child_type != FILE_TYPE_REGULAR
            && cmp_directory_exists(source_child.c_str(), &child_is_directory, &error_code) != FT_ERR_SUCCESS)
            break ;
        if (child_is_directory == 1)
        {
            ft_bool child_created;
            if (su_ensure_directory_exists(destination_child.c_str(), destination_created, child_created) != 0)
                break ;
            if (su_copy_directory_contents(source_child.c_str(), destination_child.c_str(), child_created) != 0)
                break ;
        }
        else
        {
            if (su_copy_file(source_child.c_str(), destination_child.c_str()) != 0)
                break ;
        }
    }
    if (directory_entry == ft_nullptr && error_code == FT_ERR_SUCCESS)
    {
        if (cmp_dir_close(directory_stream, &error_code) != 0)
            return (-1);
        return (0);
    }
    (void)cmp_dir_close(directory_stream, &error_code);
    return (-1);
}

static ft_bool su_valid_copy_tree_destination(const char *source, const char *destination)
{
    namespace fs = std::filesystem;
    try
    {
        std::error_code error;
        const fs::path source_path(source);
        const fs::path absolute_destination = fs::absolute(destination, error);
        if (error)
            return (FT_FALSE);
        fs::path ancestor = fs::weakly_canonical(absolute_destination, error);
        if (error)
            return (FT_FALSE);
        while (!ancestor.empty())
        {
            const auto ancestor_status = fs::status(ancestor, error);
            if (error && ancestor_status.type() != fs::file_type::not_found)
                return (FT_FALSE);
            if (fs::exists(ancestor_status))
            {
                if (fs::equivalent(source_path, ancestor, error) || error)
                    return (FT_FALSE);
            }
            fs::path parent = ancestor.parent_path();
            if (parent == ancestor)
                break ;
            ancestor = std::move(parent);
        }
        return (FT_TRUE);
    }
    catch (...)
    {
        return (FT_FALSE);
    }
}

int32_t su_copy_directory_recursive(const char *source_path, const char *destination_path)
{
    if (source_path == ft_nullptr || destination_path == ft_nullptr)
        return (-1);
    int32_t source_is_directory = 0;
    int32_t error_code;
    const int32_t source_status = cmp_directory_exists(source_path, &source_is_directory, &error_code);
    if (source_status != FT_ERR_SUCCESS || source_is_directory != 1)
        return (-1);
    if (su_valid_copy_tree_destination(source_path, destination_path) == FT_FALSE)
        return (-1);
    ft_bool destination_created;
    if (su_ensure_directory_exists(destination_path, FT_FALSE, destination_created) != 0)
        return (-1);
    if (su_copy_directory_contents(source_path, destination_path, destination_created) != 0)
        return (-1);
    return (0);
}

int32_t su_inspect_permissions(const char *path, mode_t *permissions_out)
{
    mode_t  permissions;
    int32_t     error_code;

    if (path == ft_nullptr || permissions_out == ft_nullptr)
        return (-1);
    if (cmp_file_get_permissions(path, &permissions, &error_code) != 0)
        return (-1);
    *permissions_out = permissions;
    return (0);
}

int32_t su_chmod(const char *path, int32_t owner_permissions, int32_t group_permissions,
    int32_t other_permissions)
{
    int32_t error_code;

    if (path == ft_nullptr)
        return (-1);
    if (cmp_file_set_permissions(path, owner_permissions, group_permissions,
            other_permissions, &error_code) != FT_ERR_SUCCESS)
        return (-1);
    return (0);
}
