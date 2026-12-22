#include "yaml.hpp"
#include "yaml_file_operations.hpp"
#include "../System_utils/system_utils.hpp"
#include "../Basic/basic.hpp"
#include "../Errno/errno.hpp"
#include <memory>
#include <new>

struct yaml_reader_span
{
    const char *data;
    ft_size_t size;
};

struct yaml_reader_cursor
{
    yaml_reader_span remaining;
    yaml_reader_span line;
    ft_size_t indent;
};

static yaml_reader_span yaml_reader_trim(yaml_reader_span text) noexcept
{
    while (text.size != 0 && ft_isspace(static_cast<unsigned char>(*text.data)))
    {
        ++text.data;
        --text.size;
    }
    while (text.size != 0 && ft_isspace(static_cast<unsigned char>(text.data[text.size - 1])))
        --text.size;
    return (text);
}

static void yaml_reader_next_line(yaml_reader_cursor &cursor) noexcept
{
    if (cursor.remaining.size == 0)
    {
        cursor.line = {ft_nullptr, 0};
        return ;
    }
    const char *line_start = cursor.remaining.data;
    const char *line_end = static_cast<const char *>(
        ft_memchr(line_start, '\n', cursor.remaining.size));
    ft_size_t line_length = cursor.remaining.size;
    if (line_end != ft_nullptr)
    {
        line_length = static_cast<ft_size_t>(line_end - line_start);
        cursor.remaining.data = line_end + 1;
        cursor.remaining.size -= line_length + 1;
    }
    else
        cursor.remaining.size = 0;

    cursor.indent = 0;
    while (cursor.indent < line_length && line_start[cursor.indent] == ' ')
        ++cursor.indent;
    cursor.line = yaml_reader_trim({line_start + cursor.indent, line_length - cursor.indent});
    return ;
}

static ft_bool yaml_reader_at_indent(const yaml_reader_cursor &cursor, ft_size_t indent) noexcept
{
    return (cursor.line.data != ft_nullptr && cursor.indent == indent);
}

static yaml_value *yaml_reader_create_value(yaml_type type) noexcept
{
    yaml_value *result = new (std::nothrow) yaml_value();
    if (result == ft_nullptr)
        return (ft_nullptr);
    if (result->initialize() != FT_ERR_SUCCESS)
    {
        delete result;
        return (ft_nullptr);
    }
    result->set_type(type);
    return (result);
}

static ft_bool yaml_reader_list_marker(yaml_reader_span text) noexcept
{
    return (text.size != 0 && text.data[0] == '-'
        && (text.size == 1 || ft_isspace(static_cast<unsigned char>(text.data[1]))));
}

static ft_bool yaml_reader_inline_map(yaml_reader_span text) noexcept
{
    ft_size_t index = 0;
    while (index < text.size)
    {
        if (text.data[index] == ':' && (index + 1 == text.size
            || ft_isspace(static_cast<unsigned char>(text.data[index + 1]))))
            return (FT_TRUE);
        ++index;
    }
    return (FT_FALSE);
}

static yaml_value *yaml_reader_create_scalar(yaml_reader_span text) noexcept
{
    if (text.size == 2 && text.data[0] == '\'' && text.data[1] == '\'')
        text.size = 0;
    std::unique_ptr<yaml_value> scalar(yaml_reader_create_value(YAML_SCALAR));
    if (!scalar || scalar->assign_scalar(text.data, text.size) != FT_ERR_SUCCESS)
        return (ft_nullptr);
    return (scalar.release());
}

static yaml_value *yaml_reader_parse_value(yaml_reader_cursor &cursor, ft_size_t indent) noexcept;

static yaml_value *yaml_reader_parse_list(yaml_reader_cursor &cursor, ft_size_t indent) noexcept
{
    std::unique_ptr<yaml_value> list(yaml_reader_create_value(YAML_LIST));
    if (!list)
        return (ft_nullptr);

    while (yaml_reader_at_indent(cursor, indent) && yaml_reader_list_marker(cursor.line))
    {
        const yaml_reader_span item = yaml_reader_trim({cursor.line.data + 1, cursor.line.size - 1});
        if (yaml_reader_inline_map(item))
            return (ft_nullptr);
        yaml_reader_next_line(cursor);
        std::unique_ptr<yaml_value> child;
        if (item.size == 0)
            child.reset(yaml_reader_parse_value(cursor, indent + 2));
        else
            child.reset(yaml_reader_create_scalar(item));
        if (!child || list->try_add_list_item(child.get()) != FT_ERR_SUCCESS)
            return (ft_nullptr);
        (void)child.release();
    }
    return (list.release());
}

static yaml_value *yaml_reader_parse_map(yaml_reader_cursor &cursor, ft_size_t indent,
    const char *colon) noexcept
{
    std::unique_ptr<yaml_value> map(yaml_reader_create_value(YAML_MAP));
    if (!map)
        return (ft_nullptr);

    while (colon != ft_nullptr)
    {
        const ft_size_t key_length = static_cast<ft_size_t>(colon - cursor.line.data);
        const yaml_reader_span key_text = yaml_reader_trim({cursor.line.data, key_length});
        const yaml_reader_span value_text = yaml_reader_trim(
            {colon + 1, cursor.line.size - key_length - 1});
        ft_string key;
        if (key.initialize() != FT_ERR_SUCCESS)
            return (ft_nullptr);
        if (key_text.size != 0 && key.assign(key_text.data, key_text.size) != FT_ERR_SUCCESS)
            return (ft_nullptr);

        yaml_reader_next_line(cursor);
        std::unique_ptr<yaml_value> child;
        if (value_text.size == 0)
            child.reset(yaml_reader_parse_value(cursor, indent + 2));
        else
            child.reset(yaml_reader_create_scalar(value_text));
        if (!child || map->try_add_map_item(key, child.get()) != FT_ERR_SUCCESS)
            return (ft_nullptr);
        (void)child.release();
        if (!yaml_reader_at_indent(cursor, indent))
            break ;
        colon = static_cast<const char *>(ft_memchr(cursor.line.data, ':', cursor.line.size));
    }
    return (map.release());
}

static yaml_value *yaml_reader_parse_value(yaml_reader_cursor &cursor, ft_size_t indent) noexcept
{
    if (!yaml_reader_at_indent(cursor, indent))
        return (ft_nullptr);
    const yaml_reader_span text = cursor.line;
    if (yaml_reader_list_marker(text))
        return (yaml_reader_parse_list(cursor, indent));
    const char *colon = static_cast<const char *>(ft_memchr(text.data, ':', text.size));
    if (colon != ft_nullptr)
        return (yaml_reader_parse_map(cursor, indent, colon));
    yaml_reader_next_line(cursor);
    return (yaml_reader_create_scalar(text));
}

yaml_value *yaml_read_from_string(const ft_string &content) noexcept
{
    if (content.is_initialised() == FT_FALSE || content.get_error() != FT_ERR_SUCCESS)
        return (ft_nullptr);
    yaml_reader_cursor cursor = {{content.c_str(), content.size()}, {ft_nullptr, 0}, 0};
    yaml_reader_next_line(cursor);
    return (yaml_reader_parse_value(cursor, 0));
}

yaml_value *yaml_read_from_file(const char *file_path) noexcept
{
    if (file_path == ft_nullptr)
        return (ft_nullptr);
    const int32_t file_descriptor = su_open(file_path);
    if (file_descriptor < 0)
        return (ft_nullptr);

    ft_string content;
    int32_t status = content.initialize();
    char buffer[4096];
    while (status == FT_ERR_SUCCESS)
    {
        const int64_t read_count = g_yaml_file_operations.read(file_descriptor, buffer, sizeof(buffer));
        if (read_count < 0)
            status = FT_ERR_IO;
        if (read_count <= 0)
            break ;
        status = content.append(buffer, static_cast<ft_size_t>(read_count));
    }
    if (g_yaml_file_operations.close(file_descriptor) != 0 || status != FT_ERR_SUCCESS)
        return (ft_nullptr);
    return (yaml_read_from_string(content));
}

yaml_value *yaml_read_from_backend(ft_document_source &source) noexcept
{
    ft_string content;
    if (content.initialize() != FT_ERR_SUCCESS
        || source.read_all(content) != FT_ERR_SUCCESS)
        return (ft_nullptr);
    return (yaml_read_from_string(content));
}

void yaml_free(yaml_value *value) noexcept
{
    delete value;
    return ;
}
