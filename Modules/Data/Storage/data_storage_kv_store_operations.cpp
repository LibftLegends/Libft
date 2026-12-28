#include "kv_store.hpp"
#include "storage_backend_test_hooks.hpp"

#include <algorithm>
#include <cstddef>
#include <charconv>
#include <string_view>
#include <type_traits>
#include <cerrno>
#include <climits>
#include <cstdio>
#include <new>

#include "../../System/Compatebility/sqlite_support.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "../../Core/Template/algorithm.hpp"
#include "../../Core/Template/map.hpp"
#include "../../Core/Template/unordered_map.hpp"
#include "../../Core/Template/pair.hpp"
#include "../../Core/Template/vector.hpp"
#if SQLITE3_AVAILABLE
# include <sqlite3.h>
#endif

#include "../../Core/Basic/basic.hpp"
#include "../../System/Compatebility/compatebility_internal.hpp"
#include "../../Core/Errno/errno_internal.hpp"
#include "../../Concurrency/PThread/pthread_internal.hpp"
#include "../../Core/Template/move.hpp"
#include "../../System/Time/time.hpp"
#include "../../Concurrency/Threading/concurrency.hpp"
#include "../../IO/File/file_internal.hpp"
#include "../../Formats/JSon/json_internal.hpp"

const char *g_kv_store_ttl_prefix = "__ttl__";

static void kv_store_finalize_lock(pt_recursive_mutex *mutex_pointer, ft_bool lock_acquired) noexcept
{
    if (lock_acquired)
        (void)pt_recursive_mutex_unlock_if_not_null(mutex_pointer);
    return ;
}

static int32_t storage_kv_move_string_error(ft_string &value) noexcept
{
    if (value.c_str() == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    return (FT_ERR_SUCCESS);
}

static int64_t storage_kv_parse_long_long(const char *value_string, char **end_pointer, int32_t numeric_base) noexcept
{
    int64_t parsed_value = ft_strtol(value_string, end_pointer, numeric_base);
    return (parsed_value);
}

int32_t kv_store::get_active_encryption_algorithm_name(ft_string &algorithm_name) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "kv_store::get_active_encryption_algorithm_name");
    const int32_t destroy_error = algorithm_name.destroy();
    if (destroy_error != FT_ERR_SUCCESS)
        return (destroy_error);
    if (this->_encryption_algorithm_name.empty() == FT_TRUE)
        return (algorithm_name.initialize("aes-128-ecb-base64"));
    return (algorithm_name.initialize(this->_encryption_algorithm_name));
}

int32_t kv_store::lock_replication(ft_bool *lock_acquired) const noexcept
{
    ft_bool has_mutex;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::lock_replication");
    if (lock_acquired == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    *lock_acquired = FT_FALSE;
    has_mutex = (this->_replication_mutex != ft_nullptr);
    int32_t lock_error = pt_recursive_mutex_lock_if_not_null(this->_replication_mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (lock_error);
    *lock_acquired = has_mutex;
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::dispatch_snapshot_to_sink(kv_store_replication_snapshot_callback snapshot_callback, void *user_data) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::dispatch_snapshot_to_sink");
    ft_vector<kv_store_snapshot_entry> snapshot_entries;
    int32_t initialize_error;
    int32_t callback_error;

    if (snapshot_callback == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    initialize_error = snapshot_entries.initialize();
    if (initialize_error != FT_ERR_SUCCESS)
        return (initialize_error);
    snapshot_entries.clear();
    if (snapshot_entries.get_error() != FT_ERR_SUCCESS)
        return (snapshot_entries.get_error());
    if (const_cast<kv_store *>(this)->export_snapshot(snapshot_entries) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    callback_error = snapshot_callback(snapshot_entries, user_data);
    if (callback_error != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::notify_replication_listeners(const ft_vector<kv_store_operation> &operations) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::notify_replication_listeners");
    if (this->_replication_operation_count.load(std::memory_order_acquire) == 0)
        return (FT_ERR_SUCCESS);
    const ft_size_t operation_count = operations.size();
    if (operations.get_error() != FT_ERR_SUCCESS)
        return (operations.get_error());
    if (operation_count == 0)
        return (FT_ERR_SUCCESS);

    ft_bool lock_acquired = FT_FALSE;
    int32_t result = this->lock_replication(&lock_acquired);
    if (result != FT_ERR_SUCCESS)
        return (result);
    const ft_size_t listener_count = this->_replication_operation_count.load(std::memory_order_relaxed);
    if (listener_count == 0)
    {
        kv_store_finalize_lock(this->_replication_mutex, lock_acquired);
        return (FT_ERR_SUCCESS);
    }

    constexpr ft_size_t INLINE_LISTENER_COUNT = 8;
    kv_store_replication_sink inline_listeners[INLINE_LISTENER_COUNT];
    ft_vector<kv_store_replication_sink> overflow_listeners;
    const ft_bool use_inline = listener_count <= INLINE_LISTENER_COUNT;
    if (!use_inline)
    {
        result = overflow_listeners.initialize();
        if (result == FT_ERR_SUCCESS)
        {
            overflow_listeners.reserve(listener_count);
            result = overflow_listeners.get_error();
        }
    }

    ft_size_t captured = 0;
    if (result == FT_ERR_SUCCESS)
    {
        const ft_size_t sink_count = this->_replication_sinks.size();
        result = this->_replication_sinks.get_error();
        if (result == FT_ERR_SUCCESS && sink_count != 0)
        {
            const auto *sink = this->_replication_sinks.begin();
            result = this->_replication_sinks.get_error();
            const auto *const end = sink + sink_count;
            while (result == FT_ERR_SUCCESS && sink != end && captured < listener_count)
            {
                if (sink->_operations_callback != ft_nullptr)
                {
                    if (use_inline)
                        inline_listeners[captured] = *sink;
                    else
                        result = overflow_listeners.push_back(*sink);
                    ++captured;
                }
                ++sink;
            }
        }
    }
    kv_store_finalize_lock(this->_replication_mutex, lock_acquired);
    if (result != FT_ERR_SUCCESS)
        return (result);

    const kv_store_replication_sink *listener = inline_listeners;
    if (!use_inline)
        listener = overflow_listeners.begin();
    const auto *const end = listener + captured;
    while (listener != end)
    {
        if (listener->_operations_callback(operations, listener->_user_data) != FT_ERR_SUCCESS)
            return (FT_ERR_INVALID_OPERATION);
        ++listener;
    }
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::register_replication_sink(kv_store_replication_operations_callback operations_callback,
        kv_store_replication_snapshot_callback snapshot_callback, void *user_data,
        ft_bool ship_initial_snapshot)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::register_replication_sink");
    ft_bool lock_acquired = FT_FALSE;
    kv_store_replication_sink sink_entry;
    ft_size_t listener_count;
    ft_size_t listener_index;
    int32_t lock_error;

    if (operations_callback == ft_nullptr && snapshot_callback == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    lock_error = this->lock_replication(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
    {
        kv_store_finalize_lock(this->_replication_mutex, lock_acquired);
        return (lock_error);
    }
    listener_count = this->_replication_sinks.size();
    if (this->_replication_sinks.get_error() != FT_ERR_SUCCESS)
    {
        kv_store_finalize_lock(this->_replication_mutex, lock_acquired);
        return (this->_replication_sinks.get_error());
    }
    listener_index = 0;
    while (listener_index < listener_count)
    {
        const kv_store_replication_sink &existing = this->_replication_sinks[listener_index];

        if (this->_replication_sinks.get_error() != FT_ERR_SUCCESS)
        {
            kv_store_finalize_lock(this->_replication_mutex, lock_acquired);
            return (this->_replication_sinks.get_error());
        }
        if (existing._operations_callback == operations_callback
            && existing._snapshot_callback == snapshot_callback
            && existing._user_data == user_data)
        {
            kv_store_finalize_lock(this->_replication_mutex, lock_acquired);
            return (FT_ERR_INVALID_OPERATION);
        }
        listener_index++;
    }
    sink_entry._operations_callback = operations_callback;
    sink_entry._snapshot_callback = snapshot_callback;
    sink_entry._user_data = user_data;
    this->_replication_sinks.push_back(sink_entry);
    if (this->_replication_sinks.get_error() != FT_ERR_SUCCESS)
    {
        kv_store_finalize_lock(this->_replication_mutex, lock_acquired);
        return (this->_replication_sinks.get_error());
    }
    if (operations_callback != ft_nullptr)
        this->_replication_operation_count.fetch_add(1, std::memory_order_release);
    kv_store_finalize_lock(this->_replication_mutex, lock_acquired);
    if (ship_initial_snapshot && snapshot_callback != ft_nullptr)
    {
        const int32_t status = this->dispatch_snapshot_to_sink(snapshot_callback, user_data);
        if (status != FT_ERR_SUCCESS)
            (void)this->unregister_replication_sink(operations_callback, snapshot_callback, user_data);
        return (status);
    }
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::unregister_replication_sink(kv_store_replication_operations_callback operations_callback,
        kv_store_replication_snapshot_callback snapshot_callback, void *user_data)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::unregister_replication_sink");
    ft_bool lock_acquired = FT_FALSE;
    ft_size_t listener_count;
    ft_size_t listener_index;
    ft_bool removed;
    int32_t lock_error;

    lock_error = this->lock_replication(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
    {
        kv_store_finalize_lock(this->_replication_mutex, lock_acquired);
        return (lock_error);
    }
    listener_count = this->_replication_sinks.size();
    if (this->_replication_sinks.get_error() != FT_ERR_SUCCESS)
    {
        kv_store_finalize_lock(this->_replication_mutex, lock_acquired);
        return (this->_replication_sinks.get_error());
    }
    listener_index = 0;
    removed = FT_FALSE;
    while (listener_index < listener_count)
    {
        const kv_store_replication_sink &existing = this->_replication_sinks[listener_index];

        if (this->_replication_sinks.get_error() != FT_ERR_SUCCESS)
        {
            kv_store_finalize_lock(this->_replication_mutex, lock_acquired);
            return (this->_replication_sinks.get_error());
        }
        if (existing._operations_callback == operations_callback
            && existing._snapshot_callback == snapshot_callback
            && existing._user_data == user_data)
        {
            this->_replication_sinks.erase(this->_replication_sinks.begin() + static_cast<ptrdiff_t>(listener_index));
            if (this->_replication_sinks.get_error() != FT_ERR_SUCCESS)
            {
                kv_store_finalize_lock(this->_replication_mutex, lock_acquired);
                return (this->_replication_sinks.get_error());
            }
            if (operations_callback != ft_nullptr)
                this->_replication_operation_count.fetch_sub(1, std::memory_order_release);
            removed = FT_TRUE;
            break ;
        }
        listener_index++;
    }
    kv_store_finalize_lock(this->_replication_mutex, lock_acquired);
    if (removed == FT_FALSE)
        return (FT_ERR_INVALID_OPERATION);
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::ship_replication_snapshot(kv_store_replication_snapshot_callback snapshot_callback, void *user_data) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::ship_replication_snapshot");
    return (this->dispatch_snapshot_to_sink(snapshot_callback, user_data));
}

int32_t kv_store::assign_backend_location(const char *location)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::assign_backend_location");
    if (location == ft_nullptr)
    {
        this->_file_path.clear();
        return (FT_ERR_SUCCESS);
    }
    this->_file_path = location;
    return (FT_ERR_SUCCESS);
}

static int32_t storage_kv_take_json_string(ft_string &destination, char *&source)
{
    if (source == ft_nullptr)
        return (destination.initialize());
    const int32_t error_code = ft_string_take_owned_buffer(destination, source,
        ft_strlen_size_t(source));
    if (error_code == FT_ERR_SUCCESS)
        source = ft_nullptr;
    return (error_code);
}

int32_t kv_store::parse_json_groups(json_group *group_head, ft_vector<kv_store_snapshot_entry> &out_entries)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::parse_json_groups");
    if (group_head == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    json_group *group = json_find_group(group_head, "kv_store");
    if (group == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_size_t ttl_prefix_length = ft_strlen_size_t(g_kv_store_ttl_prefix);
    ft_size_t value_count = 0;
    ft_size_t ttl_count = 0;
    json_item *item = group->items;
    while (item != ft_nullptr)
    {
        if (ttl_prefix_length != 0
            && ft_strncmp(item->key, g_kv_store_ttl_prefix, ttl_prefix_length) == 0)
            ++ttl_count;
        else if (ft_strcmp(item->key, "__encryption__") != 0)
            ++value_count;
        item = item->next;
    }
    out_entries.reserve(value_count);
    int32_t error_code = out_entries.get_error();
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    ft_unordered_map<std::string_view, int64_t> ttl_metadata(ttl_count * 2);
    if (ttl_count != 0)
    {
        error_code = ttl_metadata.initialize();
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);
    }
    item = group->items;
    while (item != ft_nullptr)
    {
        if (ft_strcmp(item->key, "__encryption__") == 0)
        {
            ft_string active_algorithm;
            if (this->_encryption_enabled == FT_FALSE)
                return (FT_ERR_INVALID_ARGUMENT);
            error_code = this->get_active_encryption_algorithm_name(active_algorithm);
            if (error_code != FT_ERR_SUCCESS)
                return (error_code);
            if (ft_strcmp(item->value, active_algorithm.c_str()) != 0)
                return (FT_ERR_INVALID_ARGUMENT);
        }
        else if (ttl_prefix_length != 0
            && ft_strncmp(item->key, g_kv_store_ttl_prefix, ttl_prefix_length) == 0)
        {
            int64_t timestamp;
            if (this->parse_expiration_timestamp(item->value, timestamp) != FT_ERR_SUCCESS)
                return (FT_ERR_INVALID_ARGUMENT);
            ttl_metadata.insert(std::string_view(item->key + ttl_prefix_length), timestamp);
            error_code = ttl_metadata.get_error();
        }
        else
        {
            kv_store_snapshot_entry entry;
            entry.has_expiration = FT_FALSE;
            entry.expiration_timestamp = 0;
            error_code = storage_kv_take_json_string(entry.key, item->key);
            if (error_code != FT_ERR_SUCCESS)
                return (error_code);
            if (this->_encryption_enabled == FT_TRUE)
            {
                ft_string encoded;
                error_code = storage_kv_take_json_string(encoded, item->value);
                if (error_code == FT_ERR_SUCCESS)
                    error_code = entry.value.initialize();
                if (error_code != FT_ERR_SUCCESS)
                    return (error_code);
                if (this->decrypt_value(encoded, entry.value) != FT_ERR_SUCCESS)
                    return (FT_ERR_INVALID_ARGUMENT);
            }
            else
                error_code = storage_kv_take_json_string(entry.value, item->value);
            if (error_code == FT_ERR_SUCCESS)
                error_code = out_entries.push_back(ft_move(entry));
        }
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);
        item = item->next;
    }

    if (ttl_metadata.is_initialised() == FT_CLASS_STATE_INITIALISED)
    {
        auto *entry = out_entries.begin();
        const auto *end = out_entries.end();
        const auto ttl_end = ttl_metadata.end();
        while (entry != end)
        {
            const std::string_view key(entry->key.c_str(), entry->key.size());
            const auto ttl = ttl_metadata.find(key);
            if (ttl != ttl_end)
            {
                entry->has_expiration = FT_TRUE;
                entry->expiration_timestamp = ttl->second;
            }
            ++entry;
        }
    }
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::load_json_entries(const char *location, ft_vector<kv_store_snapshot_entry> &out_entries)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::load_json_entries");
    json_group *group_head;

    if (location == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    out_entries.clear();
    if (out_entries.get_error() != FT_ERR_SUCCESS)
        return (out_entries.get_error());
    group_head = json_read_from_file(location);
    if (group_head == ft_nullptr)
    {
        return (FT_ERR_INVALID_OPERATION);
    }
    if (this->parse_json_groups(group_head, out_entries) != 0)
    {
        json_free_groups(group_head);
        return (FT_ERR_INVALID_OPERATION);
    }
    json_free_groups(group_head);
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::prepare_json_snapshot(ft_vector<kv_store_snapshot_entry> &entries,
    ft_string &algorithm) const
{
    if (this->_encryption_enabled == FT_FALSE)
        return (algorithm.initialize());
    int32_t result = this->get_active_encryption_algorithm_name(algorithm);
    ft_string encrypted;
    if (result == FT_ERR_SUCCESS)
        result = encrypted.initialize();
    auto *entry = entries.begin();
    const auto *const end = entries.end();
    while (result == FT_ERR_SUCCESS && entry != end)
    {
        result = this->encrypt_value(entry->value, encrypted);
        if (result == FT_ERR_SUCCESS)
            result = entry->value.move(encrypted);
        ++entry;
    }
    return (result);
}

struct storage_kv_lines_output
{
    int32_t descriptor;
    ft_size_t used;
    char buffer[16384];
};

static int32_t storage_kv_flush_line_buffer(storage_kv_lines_output &output)
{
    const int32_t error_code = file_write_all_to_descriptor(output.descriptor,
        output.buffer, output.used);
    output.used = 0;
    return (error_code);
}

static ft_size_t storage_kv_buffer_line_bytes(void *context, const char *data, ft_size_t size)
{
    auto &output = *static_cast<storage_kv_lines_output *>(context);
    if (size > sizeof(output.buffer) - output.used
        && storage_kv_flush_line_buffer(output) != FT_ERR_SUCCESS)
        return (0);
    if (size > sizeof(output.buffer))
    {
        if (file_write_all_to_descriptor(output.descriptor, data, size) != FT_ERR_SUCCESS)
            return (0);
    }
    else if (size != 0)
    {
        ft_memcpy(output.buffer + output.used, data, size);
        output.used += size;
    }
    return (size);
}

static int32_t storage_kv_json_event(json_stream_writer &writer, json_stream_event_type type,
    const char *text = ft_nullptr)
{
    json_stream_event event{};
    event.type = type;
    event.value.data = text;
    if (text != ft_nullptr)
        event.value.length = ft_strlen_size_t(text);
    if (json_stream_writer_process(&writer, &event) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (FT_ERR_SUCCESS);
}

static int32_t storage_kv_json_field_write(json_stream_writer &writer,
    const char *key, const char *value)
{
    const int32_t result = storage_kv_json_event(writer, JSON_STREAM_EVENT_KEY, key);
    if (result != FT_ERR_SUCCESS)
        return (result);
    return (storage_kv_json_event(writer, JSON_STREAM_EVENT_STRING, value));
}

static int32_t storage_kv_json_write_expiration(json_stream_writer &writer,
    const kv_store_snapshot_entry &entry, ft_string &ttl_key)
{
    char timestamp[32];
    const auto conversion = std::to_chars(timestamp, timestamp + sizeof(timestamp) - 1,
        entry.expiration_timestamp);
    if (conversion.ec != std::errc{})
        return (FT_ERR_OUT_OF_RANGE);
    *conversion.ptr = '\0';
    int32_t result = FT_ERR_SUCCESS;
    if (ttl_key.is_initialised() != FT_CLASS_STATE_INITIALISED)
        result = ttl_key.initialize();
    if (result == FT_ERR_SUCCESS)
        result = ttl_key.assign(g_kv_store_ttl_prefix, ft_strlen_size_t(g_kv_store_ttl_prefix));
    if (result == FT_ERR_SUCCESS)
        result = ttl_key.append(entry.key);
    if (result != FT_ERR_SUCCESS)
        return (result);
    return (storage_kv_json_field_write(writer, ttl_key.c_str(), timestamp));
}

struct storage_kv_json_snapshot
{
    const ft_vector<kv_store_snapshot_entry> &entries;
    const ft_string &algorithm;
};

static int32_t storage_kv_serialize_json_snapshot(const storage_kv_json_snapshot &snapshot,
    json_stream_write_callback write_bytes, void *context)
{
    json_stream_writer writer;
    int32_t result = json_stream_writer_init(&writer, write_bytes, context);
    if (result != FT_ERR_SUCCESS)
        return (result);
    if (storage_kv_json_event(writer, JSON_STREAM_EVENT_BEGIN_DOCUMENT) != FT_ERR_SUCCESS
        || storage_kv_json_event(writer, JSON_STREAM_EVENT_BEGIN_OBJECT) != FT_ERR_SUCCESS
        || storage_kv_json_event(writer, JSON_STREAM_EVENT_KEY, "kv_store") != FT_ERR_SUCCESS
        || storage_kv_json_event(writer, JSON_STREAM_EVENT_BEGIN_OBJECT) != FT_ERR_SUCCESS)
        result = FT_ERR_INVALID_OPERATION;
    if (result == FT_ERR_SUCCESS && !snapshot.algorithm.empty())
        result = storage_kv_json_field_write(writer, "__encryption__", snapshot.algorithm.c_str());

    ft_string ttl_key;
    const auto *entry = snapshot.entries.begin();
    const auto *const end = snapshot.entries.end();
    while (result == FT_ERR_SUCCESS && entry != end)
    {
        result = storage_kv_json_field_write(writer, entry->key.c_str(), entry->value.c_str());
        if (result == FT_ERR_SUCCESS && entry->has_expiration == FT_TRUE)
            result = storage_kv_json_write_expiration(writer, *entry, ttl_key);
        ++entry;
    }
    if (result == FT_ERR_SUCCESS
        && (storage_kv_json_event(writer, JSON_STREAM_EVENT_END_OBJECT) != FT_ERR_SUCCESS
            || storage_kv_json_event(writer, JSON_STREAM_EVENT_END_OBJECT) != FT_ERR_SUCCESS
            || storage_kv_json_event(writer, JSON_STREAM_EVENT_END_DOCUMENT) != FT_ERR_SUCCESS
            || json_stream_writer_finish(&writer) != FT_ERR_SUCCESS
            || write_bytes(context, "\n", 1) != 1))
        result = FT_ERR_INVALID_OPERATION;
    json_stream_writer_destroy(&writer);
    return (result);
}

static ft_size_t storage_kv_append_snapshot_bytes(void *context, const char *data, ft_size_t size)
{
    auto &output = *static_cast<ft_string *>(context);
    if (output.append(data, size) != FT_ERR_SUCCESS)
        return (0);
    return (size);
}

static int32_t storage_kv_write_json_snapshot(int32_t descriptor, void *context)
{
    const auto &snapshot = *static_cast<const storage_kv_json_snapshot *>(context);
    storage_kv_lines_output output;
    output.descriptor = descriptor;
    output.used = 0;
    const int32_t result = storage_kv_serialize_json_snapshot(snapshot, storage_kv_buffer_line_bytes, &output);
    if (result != FT_ERR_SUCCESS)
        return (result);
    return (storage_kv_flush_line_buffer(output));
}

struct storage_kv_json_field
{
    const char *name;
    const char *value;
};

static int32_t storage_kv_write_line(json_stream_writer &writer, storage_kv_lines_output &output, const char *group,
    const storage_kv_json_field *fields, ft_size_t count)
{
    int32_t error_code = json_stream_writer_reset(&writer);
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    error_code = storage_kv_json_event(writer, JSON_STREAM_EVENT_BEGIN_DOCUMENT);
    if (error_code == FT_ERR_SUCCESS)
        error_code = storage_kv_json_event(writer, JSON_STREAM_EVENT_BEGIN_OBJECT);
    if (error_code == FT_ERR_SUCCESS)
        error_code = storage_kv_json_event(writer, JSON_STREAM_EVENT_KEY, group);
    if (error_code == FT_ERR_SUCCESS)
        error_code = storage_kv_json_event(writer, JSON_STREAM_EVENT_BEGIN_OBJECT);
    ft_size_t index = 0;
    while (error_code == FT_ERR_SUCCESS && index < count)
    {
        error_code = storage_kv_json_field_write(writer, fields[index].name, fields[index].value);
        ++index;
    }
    if (error_code == FT_ERR_SUCCESS)
        error_code = storage_kv_json_event(writer, JSON_STREAM_EVENT_END_OBJECT);
    if (error_code == FT_ERR_SUCCESS)
        error_code = storage_kv_json_event(writer, JSON_STREAM_EVENT_END_OBJECT);
    if (error_code == FT_ERR_SUCCESS)
        error_code = storage_kv_json_event(writer, JSON_STREAM_EVENT_END_DOCUMENT);
    if (error_code == FT_ERR_SUCCESS && storage_kv_buffer_line_bytes(&output, "\n", 1) != 1)
        error_code = FT_ERR_IO;
    return (error_code);
}

int32_t kv_store::write_json_lines_descriptor(int32_t descriptor,
    const ft_vector<kv_store_snapshot_entry> &entries) const
{
    storage_kv_lines_output output;
    output.descriptor = descriptor;
    output.used = 0;
    json_stream_writer writer;
    int32_t error_code = json_stream_writer_init(&writer, storage_kv_buffer_line_bytes, &output);
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    if (this->_encryption_enabled == FT_TRUE)
    {
        ft_string algorithm;
        error_code = this->get_active_encryption_algorithm_name(algorithm);
        if (error_code == FT_ERR_SUCCESS)
        {
            const storage_kv_json_field metadata{"encryption", algorithm.c_str()};
            if (storage_kv_write_line(writer, output, "metadata", &metadata, 1) != FT_ERR_SUCCESS)
                error_code = FT_ERR_INVALID_OPERATION;
        }
    }

    const auto *cursor = entries.begin();
    const auto *end = entries.end();
    ft_string encrypted;
    if (error_code == FT_ERR_SUCCESS && this->_encryption_enabled == FT_TRUE
        && encrypted.initialize() != FT_ERR_SUCCESS)
        error_code = FT_ERR_NO_MEMORY;
    while (error_code == FT_ERR_SUCCESS && cursor != end)
    {
        const char *value = cursor->value.c_str();
        if (this->_encryption_enabled == FT_TRUE)
        {
            error_code = this->encrypt_value(cursor->value, encrypted);
            if (error_code != FT_ERR_SUCCESS)
                break ;
            value = encrypted.c_str();
        }
        char timestamp[32] = {};
        const char *flag = "FT_FALSE";
        if (cursor->has_expiration == FT_TRUE)
        {
            const auto result = std::to_chars(timestamp, timestamp + sizeof(timestamp) - 1,
                cursor->expiration_timestamp);
            if (result.ec != std::errc{})
            {
                error_code = FT_ERR_OUT_OF_RANGE;
                break ;
            }
            *result.ptr = '\0';
            flag = "FT_TRUE";
        }
        const storage_kv_json_field fields[] = {
            {"key", cursor->key.c_str()}, {"value", value},
            {"has_expiration", flag}, {"expiration", timestamp}
        };
        error_code = storage_kv_write_line(writer, output, "entry",
            fields, sizeof(fields) / sizeof(fields[0]));
        ++cursor;
    }
    json_stream_writer_destroy(&writer);
    if (error_code == FT_ERR_SUCCESS)
        error_code = storage_kv_flush_line_buffer(output);
    return (error_code);
}

int32_t kv_store::flush_json_lines_entries(const ft_vector<kv_store_snapshot_entry> &entries) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::flush_json_lines_entries");
    struct writer_context
    {
        const kv_store *store;
        const ft_vector<kv_store_snapshot_entry> *entries;
    };
    writer_context context{this, &entries};
    const int32_t error_code = file_replace_stream(this->_file_path.c_str(), FT_FALSE,
        [](int32_t descriptor, void *opaque) -> int32_t
        {
            const auto &state = *static_cast<writer_context *>(opaque);
            return (state.store->write_json_lines_descriptor(descriptor, *state.entries));
        }, &context);
    if (error_code != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::parse_json_line_record(const char *record,
    ft_vector<kv_store_snapshot_entry> &out_entries) const
{
    json_group *groups = json_read_from_string(record);
    if (groups == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    json_group *metadata = json_find_group(groups, "metadata");
    int32_t result = FT_ERR_SUCCESS;
    if (metadata != ft_nullptr)
    {
        const json_item *item = json_find_item(metadata, "encryption");
        if (item != ft_nullptr)
        {
            ft_string active_algorithm;
            result = this->get_active_encryption_algorithm_name(active_algorithm);
            if (result == FT_ERR_SUCCESS && (this->_encryption_enabled == FT_FALSE
                    || ft_strcmp(item->value, active_algorithm.c_str()) != 0))
                result = FT_ERR_INVALID_ARGUMENT;
        }
    }
    else
    {
        json_group *entry_group = json_find_group(groups, "entry");
        json_item *key = json_find_item(entry_group, "key");
        json_item *value = json_find_item(entry_group, "value");
        if (key == ft_nullptr || value == ft_nullptr)
            result = FT_ERR_INVALID_ARGUMENT;
        else
        {
            kv_store_snapshot_entry entry;
            const json_item *flag = json_find_item(entry_group, "has_expiration");
            entry.has_expiration = flag != ft_nullptr && ft_strcmp(flag->value, "FT_TRUE") == 0;
            entry.expiration_timestamp = 0;
            if (entry.has_expiration == FT_TRUE)
            {
                const json_item *timestamp = json_find_item(entry_group, "expiration");
                if (timestamp == ft_nullptr)
                    result = FT_ERR_INVALID_ARGUMENT;
                else
                    result = this->parse_expiration_timestamp(timestamp->value, entry.expiration_timestamp);
            }
            if (result == FT_ERR_SUCCESS)
                result = storage_kv_take_json_string(entry.key, key->value);
            if (result == FT_ERR_SUCCESS && this->_encryption_enabled == FT_TRUE)
            {
                ft_string encoded;
                result = storage_kv_take_json_string(encoded, value->value);
                if (result == FT_ERR_SUCCESS)
                    result = entry.value.initialize();
                if (result == FT_ERR_SUCCESS)
                    result = this->decrypt_value(encoded, entry.value);
            }
            else if (result == FT_ERR_SUCCESS)
                result = storage_kv_take_json_string(entry.value, value->value);
            if (result == FT_ERR_SUCCESS)
                result = out_entries.push_back(ft_move(entry));
        }
    }
    json_free_groups(groups);
    return (result);
}

struct storage_kv_record_scan
{
    ft_size_t depth = 0;
    ft_bool in_string = FT_FALSE;
    ft_bool escaped = FT_FALSE;
};

static void storage_kv_scan_record_byte(storage_kv_record_scan &scan, char byte_value)
{
    if (scan.in_string == FT_TRUE)
    {
        if (scan.escaped == FT_TRUE)
            scan.escaped = FT_FALSE;
        else if (byte_value == '\\')
            scan.escaped = FT_TRUE;
        else if (byte_value == '"')
            scan.in_string = FT_FALSE;
    }
    else if (byte_value == '"')
        scan.in_string = FT_TRUE;
    else if (byte_value == '{')
        ++scan.depth;
    else if (byte_value == '}')
        --scan.depth;
    return ;
}

int32_t kv_store::load_json_lines_entries(const char *location, ft_vector<kv_store_snapshot_entry> &out_entries)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::load_json_lines_entries");
#ifdef LIBFT_TEST_BUILD
    if (storage_backend_test::reject && storage_backend_test::reject(location, FT_TRUE))
        return (FT_ERR_IO);
#endif
    FILE *file = ft_fopen(location, "rb");
    if (file == ft_nullptr)
        return (FT_ERR_FILE_OPEN_FAILED);
    ft_string record;
    int32_t result = record.initialize();
    storage_kv_record_scan scan;
    ft_bool has_partial_record = FT_FALSE;
    char block[16384 + 1];
    ft_size_t size = 0;
    // Balanced root objects also support snapshots written by the old pretty writer.
    while (result == FT_ERR_SUCCESS && (size = std::fread(block, 1, sizeof(block) - 1, file)) != 0)
    {
        block[size] = '\0';
        ft_size_t start = 0;
        ft_size_t offset = 0;
        while (result == FT_ERR_SUCCESS && offset < size)
        {
            const char byte_value = block[offset];
            if (scan.depth == 0)
            {
                if (byte_value == ' ' || byte_value == '\t' || byte_value == '\r' || byte_value == '\n')
                {
                    ++offset;
                    continue ;
                }
                if (byte_value != '{')
                {
                    result = FT_ERR_INVALID_ARGUMENT;
                    break ;
                }
                start = offset;
            }
            storage_kv_scan_record_byte(scan, byte_value);
            ++offset;
            if (scan.depth == 0)
            {
                if (!has_partial_record)
                {
                    // Parse directly when the entire record is in this block.
                    const char next = block[offset];
                    block[offset] = '\0';
                    result = this->parse_json_line_record(block + start, out_entries);
                    block[offset] = next;
                }
                else
                {
                    result = record.append(block + start, offset - start);
                    if (result == FT_ERR_SUCCESS)
                        result = this->parse_json_line_record(record.c_str(), out_entries);
                    if (result == FT_ERR_SUCCESS)
                        result = record.clear();
                    has_partial_record = FT_FALSE;
                }
            }
        }
        if (result == FT_ERR_SUCCESS && scan.depth != 0)
        {
            result = record.append(block + start, size - start);
            has_partial_record = FT_TRUE;
        }
    }
    if (result == FT_ERR_SUCCESS && (scan.depth != 0 || std::ferror(file) != 0))
        result = FT_ERR_INVALID_OPERATION;
    const int32_t close_error = ft_fclose(file);
    if (result == FT_ERR_SUCCESS)
        result = close_error;
    if (result != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (FT_ERR_SUCCESS);
}

#if SQLITE3_AVAILABLE
static constexpr char STORAGE_KV_SQLITE_SCHEMA[] =
    "CREATE TABLE IF NOT EXISTS kv_store_entries (key TEXT PRIMARY KEY, value TEXT NOT NULL, "
    "has_expiration INTEGER NOT NULL, expiration INTEGER NOT NULL);"
    "CREATE TABLE IF NOT EXISTS kv_store_metadata (id INTEGER PRIMARY KEY CHECK(id=1), "
    "encryption INTEGER NOT NULL);";

static int32_t storage_kv_bind_sqlite_text(sqlite3_stmt *statement, int32_t column, const ft_string &text)
{
    return (sqlite3_bind_text64(statement, column, text.c_str(), text.size(), SQLITE_STATIC, SQLITE_UTF8));
}

static int32_t storage_kv_assign_sqlite_text(sqlite3_stmt *statement, int32_t column, ft_string &text)
{
    const auto *bytes = reinterpret_cast<const char *>(sqlite3_column_text(statement, column));
    if (bytes == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    return (text.assign(bytes, static_cast<ft_size_t>(sqlite3_column_bytes(statement, column))));
}

int32_t kv_store::flush_sqlite_entries(const ft_vector<kv_store_snapshot_entry> &entries) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::flush_sqlite_entries");
    const ft_bool encrypted = this->_encryption_enabled;
    ft_string encoded_value;
    if (encrypted && encoded_value.initialize() != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    sqlite3 *database_handle = ft_nullptr;
    sqlite3_stmt *statement = ft_nullptr;
    ft_bool success = sqlite3_open(this->_file_path.c_str(), &database_handle) == SQLITE_OK;
    if (success)
        success = sqlite3_exec(database_handle, "BEGIN IMMEDIATE;", ft_nullptr, ft_nullptr, ft_nullptr) == SQLITE_OK
            && sqlite3_exec(database_handle, STORAGE_KV_SQLITE_SCHEMA, ft_nullptr, ft_nullptr, ft_nullptr) == SQLITE_OK
            && sqlite3_exec(database_handle, "DELETE FROM kv_store_entries;", ft_nullptr, ft_nullptr, ft_nullptr) == SQLITE_OK
            && sqlite3_prepare_v2(database_handle,
                "INSERT INTO kv_store_metadata (id, encryption) VALUES (1, ?) "
                "ON CONFLICT(id) DO UPDATE SET encryption=excluded.encryption;",
                -1, &statement, ft_nullptr) == SQLITE_OK
            && sqlite3_bind_int(statement, 1, encrypted != FT_FALSE) == SQLITE_OK
            && sqlite3_step(statement) == SQLITE_DONE;
    sqlite3_finalize(statement);
    statement = ft_nullptr;
    if (success)
        success = sqlite3_prepare_v2(database_handle, "INSERT INTO kv_store_entries "
            "(key, value, has_expiration, expiration) VALUES (?, ?, ?, ?);",
            -1, &statement, ft_nullptr) == SQLITE_OK;
    const kv_store_snapshot_entry *entry_cursor = entries.begin();
    const kv_store_snapshot_entry *entry_end = entries.end();
    while (success && entry_cursor != entry_end)
    {
        const ft_string *value = &entry_cursor->value;
        if (encrypted)
        {
            if (this->encrypt_value(entry_cursor->value, encoded_value) != FT_ERR_SUCCESS)
            {
                success = FT_FALSE;
                break ;
            }
            value = &encoded_value;
        }
        success = storage_kv_bind_sqlite_text(statement, 1, entry_cursor->key) == SQLITE_OK
            && storage_kv_bind_sqlite_text(statement, 2, *value) == SQLITE_OK
            && sqlite3_bind_int(statement, 3, entry_cursor->has_expiration != FT_FALSE) == SQLITE_OK
            && sqlite3_bind_int64(statement, 4, entry_cursor->expiration_timestamp) == SQLITE_OK
            && sqlite3_step(statement) == SQLITE_DONE
            && sqlite3_reset(statement) == SQLITE_OK;
        // Drop the borrowed ciphertext before reusing its buffer for the next row.
        if (success && encrypted)
            success = sqlite3_clear_bindings(statement) == SQLITE_OK;
        ++entry_cursor;
    }
    sqlite3_finalize(statement);
    if (success)
        success = sqlite3_exec(database_handle, "COMMIT;", ft_nullptr, ft_nullptr, ft_nullptr) == SQLITE_OK;
    // Closing rolls back any transaction that did not commit.
    if (database_handle != ft_nullptr)
        sqlite3_close(database_handle);
    if (success == FT_FALSE)
        return (FT_ERR_INVALID_OPERATION);
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::load_sqlite_entries(const char *location, ft_vector<kv_store_snapshot_entry> &out_entries)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::load_sqlite_entries");
    sqlite3 *database_handle = ft_nullptr;
    sqlite3_stmt *statement = ft_nullptr;
    const ft_bool encrypted = this->_encryption_enabled;
    ft_string encoded_value;
    if (encrypted && encoded_value.initialize() != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    ft_bool success = sqlite3_open(location, &database_handle) == SQLITE_OK;
    if (success)
        success = sqlite3_exec(database_handle, STORAGE_KV_SQLITE_SCHEMA, ft_nullptr, ft_nullptr, ft_nullptr) == SQLITE_OK
            && sqlite3_exec(database_handle, "BEGIN;", ft_nullptr, ft_nullptr, ft_nullptr) == SQLITE_OK
            && sqlite3_prepare_v2(database_handle, "SELECT encryption FROM kv_store_metadata WHERE id = 1;",
                -1, &statement, ft_nullptr) == SQLITE_OK;
    if (success)
    {
        const int32_t step_result = sqlite3_step(statement);
        success = step_result == SQLITE_DONE || (step_result == SQLITE_ROW
            && (sqlite3_column_int(statement, 0) != 0) == (encrypted != FT_FALSE));
    }
    sqlite3_finalize(statement);
    statement = ft_nullptr;
    if (success)
        success = sqlite3_prepare_v2(database_handle, "SELECT key, value, has_expiration, expiration FROM kv_store_entries;",
            -1, &statement, ft_nullptr) == SQLITE_OK;
    out_entries.clear();
    while (success)
    {
        const int32_t step_result = sqlite3_step(statement);
        if (step_result == SQLITE_DONE)
            break ;
        if (step_result != SQLITE_ROW)
        {
            success = FT_FALSE;
            break ;
        }
        kv_store_snapshot_entry entry;
        success = entry.key.initialize() == FT_ERR_SUCCESS
            && storage_kv_assign_sqlite_text(statement, 0, entry.key) == FT_ERR_SUCCESS
            && entry.value.initialize() == FT_ERR_SUCCESS;
        if (success && encrypted)
            success = storage_kv_assign_sqlite_text(statement, 1, encoded_value) == FT_ERR_SUCCESS
                && this->decrypt_value(encoded_value, entry.value) == FT_ERR_SUCCESS;
        else if (success)
            success = storage_kv_assign_sqlite_text(statement, 1, entry.value) == FT_ERR_SUCCESS;
        if (success)
        {
            entry.has_expiration = sqlite3_column_int(statement, 2) != 0;
            entry.expiration_timestamp = sqlite3_column_int64(statement, 3);
            success = out_entries.push_back(ft_move(entry)) == FT_ERR_SUCCESS;
        }
    }
    sqlite3_finalize(statement);
    if (database_handle != ft_nullptr)
        sqlite3_close(database_handle);
    if (success == FT_FALSE)
        return (FT_ERR_INVALID_OPERATION);
    return (FT_ERR_SUCCESS);
}
#endif

int32_t kv_store::flush_memory_mapped_entries(ft_vector<kv_store_snapshot_entry> &entries) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::flush_memory_mapped_entries");
    ft_string algorithm;
    ft_string serialized;
    if (this->prepare_json_snapshot(entries, algorithm) != FT_ERR_SUCCESS
        || serialized.initialize() != FT_ERR_SUCCESS
        || storage_kv_serialize_json_snapshot({entries, algorithm},
            storage_kv_append_snapshot_bytes, &serialized) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (file_replace_stream(this->_file_path.c_str(), FT_TRUE,
        [](int32_t descriptor, void *context) -> int32_t
        {
            const auto &data = *static_cast<const ft_string *>(context);
            return (cmp_storage_write_memory_mapped_descriptor(descriptor, data.c_str(), data.size()));
        }, &serialized));
}

struct storage_kv_mapped_input
{
    const char *cursor;
    ft_size_t remaining;
};

static ft_size_t storage_kv_read_mapped_bytes(void *context, char *output, ft_size_t capacity)
{
    auto &input = *static_cast<storage_kv_mapped_input *>(context);
    ft_size_t count = input.remaining;
    if (count > capacity)
        count = capacity;
    if (count != 0)
    {
        ft_memcpy(output, input.cursor, count);
        input.cursor += count;
        input.remaining -= count;
    }
    return (count);
}

int32_t kv_store::load_memory_mapped_entries(const char *location, ft_vector<kv_store_snapshot_entry> &out_entries)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::load_memory_mapped_entries");
    struct loader_context
    {
        kv_store *store;
        ft_vector<kv_store_snapshot_entry> *entries;
    };
    loader_context context{this, &out_entries};
    return (cmp_storage_read_memory_mapped_file(location,
        [](const char *bytes, ft_size_t length, void *opaque) -> int32_t
        {
            auto &state = *static_cast<loader_context *>(opaque);
            storage_kv_mapped_input input{bytes, length};
            json_group *groups = json_read_from_stream(storage_kv_read_mapped_bytes, &input, 16384);
            if (groups == ft_nullptr)
                return (FT_ERR_INVALID_OPERATION);
            const int32_t result = state.store->parse_json_groups(groups, *state.entries);
            json_free_groups(groups);
            return (result);
        }, &context));
}

int32_t kv_store::flush_backend_entries(ft_vector<kv_store_snapshot_entry> &entries) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::flush_backend_entries");
    if (this->_backend_type == KV_STORE_BACKEND_JSON_LINES)
        return (this->flush_json_lines_entries(entries));
#if SQLITE3_AVAILABLE
    if (this->_backend_type == KV_STORE_BACKEND_SQLITE)
        return (this->flush_sqlite_entries(entries));
#endif
    if (this->_backend_type == KV_STORE_BACKEND_MEMORY_MAPPED)
        return (this->flush_memory_mapped_entries(entries));
    return (FT_ERR_INVALID_OPERATION);
}

int32_t kv_store::load_backend_entries(kv_store_backend_type backend_type, const char *location, ft_vector<kv_store_snapshot_entry> &out_entries)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::load_backend_entries");
    if (backend_type == KV_STORE_BACKEND_JSON)
        return (this->load_json_entries(location, out_entries));
    if (backend_type == KV_STORE_BACKEND_JSON_LINES)
        return (this->load_json_lines_entries(location, out_entries));
#if SQLITE3_AVAILABLE
    if (backend_type == KV_STORE_BACKEND_SQLITE)
        return (this->load_sqlite_entries(location, out_entries));
#endif
    if (backend_type == KV_STORE_BACKEND_MEMORY_MAPPED)
        return (this->load_memory_mapped_entries(location, out_entries));
    return (FT_ERR_INVALID_OPERATION);
}

static ft_bool storage_kv_backend_is_supported(kv_store_backend_type type) noexcept
{
#if SQLITE3_AVAILABLE
    if (type == KV_STORE_BACKEND_SQLITE)
        return (FT_TRUE);
#endif
    return (type == KV_STORE_BACKEND_JSON || type == KV_STORE_BACKEND_JSON_LINES
        || type == KV_STORE_BACKEND_MEMORY_MAPPED);
}

int32_t kv_store::set_backend(kv_store_backend_type backend_type, const char *location)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::set_backend");
    if (location == ft_nullptr || location[0] == '\0'
        || storage_kv_backend_is_supported(backend_type) == FT_FALSE)
        return (FT_ERR_INVALID_OPERATION);

    ft_string destination;
    if (destination.initialize(location) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    ft_vector<kv_store_snapshot_entry> loaded_entries;
    if (loaded_entries.initialize() != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    ft_bool lock_acquired = FT_FALSE;
    int32_t result = this->lock_store(&lock_acquired);
    file_type destination_type = FILE_TYPE_UNKNOWN;
#ifdef LIBFT_TEST_BUILD
    if (result == FT_ERR_SUCCESS && storage_backend_test::reject
        && storage_backend_test::reject(destination.c_str(), FT_FALSE))
        result = FT_ERR_IO;
#endif
    if (result == FT_ERR_SUCCESS)
        result = cmp_file_get_type(destination.c_str(), &destination_type, ft_nullptr);
    if (result == FT_ERR_SUCCESS && destination_type != FILE_TYPE_MISSING)
        result = this->load_backend_entries(backend_type, destination.c_str(), loaded_entries);

    ft_string previous_path;
    ft_bool path_staged = FT_FALSE;
    if (result == FT_ERR_SUCCESS)
    {
        result = previous_path.move(this->_file_path);
        if (result == FT_ERR_SUCCESS)
        {
            path_staged = FT_TRUE;
            result = this->_file_path.move(destination);
        }
    }
    if (result == FT_ERR_SUCCESS && destination_type != FILE_TYPE_MISSING)
        result = this->apply_loaded_snapshot_locked(loaded_entries);
    if (result == FT_ERR_SUCCESS)
        this->_backend_type = backend_type;
    else if (path_staged == FT_TRUE)
        (void)this->_file_path.move(previous_path);
    this->unlock_store_guard(lock_acquired, result);
    if (result != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (FT_ERR_SUCCESS);
}

kv_store_backend_type kv_store::get_backend() const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::get_backend");
    return (this->_backend_type);
}

int32_t kv_store::write_snapshot(ft_document_sink &sink) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::write_snapshot");
    ft_vector<kv_store_snapshot_entry> entries;
    ft_string algorithm;
    ft_bool lock_acquired = FT_FALSE;
    int32_t error_code = this->lock_store(&lock_acquired);
    if (error_code == FT_ERR_SUCCESS)
        error_code = this->export_snapshot_locked(entries);
    if (error_code == FT_ERR_SUCCESS)
        error_code = this->prepare_json_snapshot(entries, algorithm);
    this->unlock_store_guard(lock_acquired, error_code);
    if (error_code != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    ft_string serialized;
    if (serialized.initialize() != FT_ERR_SUCCESS
        || storage_kv_serialize_json_snapshot({entries, algorithm},
            storage_kv_append_snapshot_bytes, &serialized) != FT_ERR_SUCCESS
        || sink.write_all(serialized.c_str(), serialized.size()) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::read_snapshot(ft_document_source &source)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::read_snapshot");
    ft_string content;
    if (content.initialize() != FT_ERR_SUCCESS || source.read_all(content) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    json_group *group = json_read_from_string(content.c_str());
    if (group == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    ft_vector<kv_store_snapshot_entry> entries;
    int32_t result = entries.initialize();
    ft_bool lock_acquired = FT_FALSE;
    if (result == FT_ERR_SUCCESS)
        result = this->lock_store(&lock_acquired);
    if (result == FT_ERR_SUCCESS)
        result = this->parse_json_groups(group, entries);
    json_free_groups(group);
    if (result == FT_ERR_SUCCESS)
        result = this->apply_loaded_snapshot_locked(entries);
    this->unlock_store_guard(lock_acquired, result);
    if (result != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (FT_ERR_SUCCESS);
}

int32_t kv_store_init_set_operation(kv_store_operation &operation, const char *key_string,
    const char *value_string, int64_t ttl_seconds)
{
    if (key_string == ft_nullptr || value_string == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    if (operation._key.initialize(key_string) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    if (operation._value.initialize(value_string) != FT_ERR_SUCCESS)
    {
        (void)operation._key.destroy();
        return (FT_ERR_INVALID_OPERATION);
    }
    operation._type = KV_STORE_OPERATION_TYPE_SET;
    operation._has_value = FT_TRUE;
    operation._has_ttl = ttl_seconds >= 0;
    operation._ttl_seconds = -1;
    if (operation._has_ttl == FT_TRUE)
        operation._ttl_seconds = ttl_seconds;
    return (FT_ERR_SUCCESS);
}

int32_t kv_store_init_delete_operation(kv_store_operation &operation, const char *key_string)
{
    int32_t key_initialize_error;
    int32_t value_initialize_error;

    if (key_string == ft_nullptr)
    {
        return (FT_ERR_INVALID_OPERATION);
    }
    key_initialize_error = operation._key.initialize();
    if (key_initialize_error != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    value_initialize_error = operation._value.initialize();
    if (value_initialize_error != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    operation._type = KV_STORE_OPERATION_TYPE_DELETE;
    operation._key = key_string;
    if (storage_kv_move_string_error(operation._key) != FT_ERR_SUCCESS)
    {
        return (FT_ERR_INVALID_OPERATION);
    }
    operation._value.clear();
    operation._has_value = FT_FALSE;
    operation._has_ttl = FT_FALSE;
    operation._ttl_seconds = -1;
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::lock_store(ft_bool *lock_acquired) const noexcept
{
    ft_bool has_mutex;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::lock_store");
    if (lock_acquired == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    *lock_acquired = FT_FALSE;
#ifdef LIBFT_TEST_BUILD
    if (storage_backend_test::lock_error)
    {
        const auto failure = storage_backend_test::lock_error(this);
        if (failure != FT_ERR_SUCCESS)
            return (failure);
    }
#endif
    has_mutex = (this->_mutex != ft_nullptr);
    int32_t lock_error = pt_recursive_mutex_lock_if_not_null(this->_mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (lock_error);
    *lock_acquired = has_mutex;
    return (FT_ERR_SUCCESS);
}

void kv_store::unlock_store_guard(ft_bool lock_acquired, int32_t) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::unlock_store_guard");
    if (lock_acquired)
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    return ;
}

int64_t kv_store::current_time_seconds() const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::current_time_seconds");
    t_time current_time;

    current_time = time_now();
    return (current_time);
}

int32_t kv_store::compute_expiration(int64_t ttl_seconds, ft_bool &has_expiration, int64_t &expiration_timestamp) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::compute_expiration");
    int64_t current_time;

    has_expiration = FT_FALSE;
    expiration_timestamp = 0;
    if (ttl_seconds < 0)
        return (FT_ERR_SUCCESS);
    current_time = this->current_time_seconds();
    if (current_time < 0)
    {
        return (FT_ERR_INVALID_OPERATION);
    }
    has_expiration = FT_TRUE;
    if (ttl_seconds > LLONG_MAX - current_time)
        expiration_timestamp = LLONG_MAX;
    else
        expiration_timestamp = current_time + ttl_seconds;
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::parse_expiration_timestamp(const char *value_string, int64_t &expiration_timestamp) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::parse_expiration_timestamp");
    char *end_pointer;
    int64_t parsed_value;

    if (value_string == ft_nullptr)
    {
        return (FT_ERR_INVALID_OPERATION);
    }
    errno = 0;
    parsed_value = storage_kv_parse_long_long(value_string, &end_pointer, 10);
    if (errno != 0 || end_pointer == value_string || *end_pointer != '\0')
    {
        return (FT_ERR_INVALID_OPERATION);
    }
    expiration_timestamp = parsed_value;
    return (FT_ERR_SUCCESS);
}

void kv_store::record_set_operation() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::record_set_operation");
    this->_metrics_set_operations = this->_metrics_set_operations + 1;
    return ;
}

void kv_store::record_delete_operation() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::record_delete_operation");
    this->_metrics_delete_operations = this->_metrics_delete_operations + 1;
    return ;
}

void kv_store::record_get_hit() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::record_get_hit");
    this->_metrics_get_hits = this->_metrics_get_hits + 1;
    return ;
}

void kv_store::record_get_miss() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::record_get_miss");
    this->_metrics_get_misses = this->_metrics_get_misses + 1;
    return ;
}

void kv_store::record_prune_metrics(int64_t removed_entries, int64_t duration_ms) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::record_prune_metrics");
    int64_t normalized_duration;

    normalized_duration = duration_ms;
    if (normalized_duration < 0)
        normalized_duration = 0;
    this->_metrics_prune_operations = this->_metrics_prune_operations + 1;
    this->_metrics_pruned_entries = this->_metrics_pruned_entries + removed_entries;
    this->_metrics_last_prune_duration_ms = normalized_duration;
    this->_metrics_total_prune_duration_ms = this->_metrics_total_prune_duration_ms + normalized_duration;
    return ;
}

int32_t kv_store::start_background_thread_locked(uint32_t interval_milliseconds) noexcept
{
    if (this->_background_wake != ft_nullptr)
    {
        this->_background_interval_milliseconds.store(interval_milliseconds, std::memory_order_relaxed);
        return (FT_ERR_SUCCESS);
    }

#ifdef LIBFT_TEST_BUILD
    auto *probe = thread_probe::current;
    if (probe && probe->fail_wake)
        return (FT_ERR_NO_MEMORY);
#endif
    ft_countdown_latch *wake = new (std::nothrow) ft_countdown_latch();
    if (wake == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    int32_t result = wake->initialize(1);
    if (result == FT_ERR_SUCCESS)
    {
        this->_background_interval_milliseconds.store(interval_milliseconds, std::memory_order_relaxed);
        try
        {
#ifdef LIBFT_TEST_BUILD
            if (probe && probe->target == &this->_background_thread)
                thread_probe::watched_latch.store(wake);
#endif
            ft_thread worker(&kv_store::background_compaction_worker, this, wake);
            if (worker.get_lifecycle_state() == FT_CLASS_STATE_INITIALISED
                && worker.joinable())
            {
                this->_background_thread = ft_move(worker);
                this->_background_wake = wake;
                return (FT_ERR_SUCCESS);
            }
            result = FT_ERR_INVALID_OPERATION;
        }
        catch (const std::bad_alloc &)
        {
            result = FT_ERR_NO_MEMORY;
        }
    }
    delete wake;
#ifdef LIBFT_TEST_BUILD
    if (probe)
    {
        ++probe->wakes_freed;
        thread_probe::watched_latch.store(ft_nullptr);
    }
#endif
    return (result);
}

void kv_store::background_compaction_worker(kv_store *store, ft_countdown_latch *wake) noexcept
{
    while (wake->wait_for(store->_background_interval_milliseconds.load(std::memory_order_relaxed))
            == FT_ERR_TIMEOUT)
    {
        (void)store->prune_expired();
    }
    return ;
}

int32_t kv_store::prune_expired()
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::prune_expired");
    ft_bool lock_acquired = FT_FALSE;
    int32_t lock_error;
    int32_t prune_result;

    lock_error = this->lock_store(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
    {
        return (FT_ERR_INVALID_OPERATION);
    }
    prune_result = this->prune_expired_locked();
    if (lock_acquired)
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    if (prune_result == 0)
        return (prune_result);
    return (FT_ERR_INVALID_OPERATION);
}

static constexpr int64_t storage_kv_earlier_expiration(int64_t pending, int64_t timestamp) noexcept
{
    // Negative timestamps in imported snapshots are already due.
    if (timestamp < 0)
        timestamp = 0;
    if (pending < 0 || timestamp < pending)
        return (timestamp);
    return (pending);
}

static void storage_kv_relocate_entry(Pair<ft_string, kv_store_entry> &destination,
    Pair<ft_string, kv_store_entry> &source) noexcept
{
    // Store-owned keys and entries have no independent locks or allocation on move.
    (void)destination.key.move(source.key);
    (void)destination.value.move(source.value);
    return ;
}

static int32_t storage_kv_erase_entry(ft_map<ft_string, kv_store_entry> &data,
    const Pair<ft_string, kv_store_entry> *entry, const Pair<ft_string, kv_store_entry> *end)
{
    const ft_size_t size = data.size();
    if (data.get_error() != FT_ERR_SUCCESS)
        return (data.get_error());
    return (data.erase_at(size - static_cast<ft_size_t>(end - entry), storage_kv_relocate_entry));
}

int32_t kv_store::prune_expired_locked(ft_size_t *lookup_index)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::prune_expired_locked");
    const ft_size_t size = this->_data.size();
    if (this->_data.get_error() != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    if (size == 0)
    {
        this->_next_expiration = -1;
        return (FT_ERR_SUCCESS);
    }
    if (this->_next_expiration < 0)
    {
        this->record_prune_metrics(0, 0);
        return (FT_ERR_SUCCESS);
    }
    const int64_t current_time = this->current_time_seconds();
    if (current_time < 0)
        return (FT_ERR_INVALID_OPERATION);
    if (current_time < this->_next_expiration)
    {
        this->record_prune_metrics(0, 0);
        return (FT_ERR_SUCCESS);
    }
    const t_monotonic_time_point start_time = time_monotonic_point_now();
    int64_t removed_entries = 0;
    int64_t next_expiration = -1;
    ft_size_t original_lookup_index = ft_string::npos;
    if (lookup_index != ft_nullptr)
        original_lookup_index = *lookup_index;
    const int32_t result = this->_data.erase_if(
        [&](const Pair<ft_string, kv_store_entry> &entry, ft_size_t index) noexcept -> ft_bool
        {
            const ft_bool expired = entry.value._has_expiration && entry.value._expiration_timestamp <= current_time;
            if (lookup_index != ft_nullptr && index == original_lookup_index)
            {
                if (expired)
                    *lookup_index = ft_string::npos;
                else
                    *lookup_index = index - static_cast<ft_size_t>(removed_entries);
            }
            if (expired)
                ++removed_entries;
            else if (entry.value._has_expiration)
                next_expiration = storage_kv_earlier_expiration(next_expiration, entry.value._expiration_timestamp);
            return (expired);
        }, storage_kv_relocate_entry);
    if (result != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    this->_next_expiration = next_expiration;
    this->record_prune_metrics(removed_entries,
        time_monotonic_point_diff_ms(start_time, time_monotonic_point_now()));
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::kv_set(const char *key_string, const char *value_string, int64_t ttl_seconds)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::kv_set");
    ft_vector<kv_store_operation> operations;
    kv_store_operation operation;
    int32_t operations_initialize_error;
    int32_t operations_error;

    if (key_string == ft_nullptr || value_string == ft_nullptr)
    {
        return (FT_ERR_INVALID_OPERATION);
    }
    operations_initialize_error = operations.initialize();
    if (operations_initialize_error != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    if (kv_store_init_set_operation(operation, key_string, value_string, ttl_seconds) != 0)
    {
        return (FT_ERR_INVALID_OPERATION);
    }
    operations_error = operations.push_back(ft_move(operation));
    if (operations_error != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (this->apply_operations(operations, &operations[0]._value));
}

int32_t kv_store::kv_insert_if_absent(ft_string &&key, ft_string &&value)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "kv_store::kv_insert_if_absent");
    (void)value.size();
    if (&key == &value || key.empty())
        return (FT_ERR_INVALID_ARGUMENT);
    ft_bool lock_acquired = FT_FALSE;
    int32_t result = this->lock_store(&lock_acquired);
    if (result != FT_ERR_SUCCESS)
        return (result);
    result = this->prune_expired_locked();

    ft_vector<kv_store_operation> operations;
    const ft_bool notify = this->_replication_operation_count.load(std::memory_order_acquire) != 0;
    if (result == FT_ERR_SUCCESS && notify)
    {
        const auto *end = this->_data.end();
        const auto *existing = this->_data.find(key);
        result = this->_data.get_error();
        if (result == FT_ERR_SUCCESS && existing != end)
            result = FT_ERR_ALREADY_EXISTS;
        if (result == FT_ERR_SUCCESS)
            result = operations.initialize();
        kv_store_operation operation;
        if (result == FT_ERR_SUCCESS)
            result = kv_store_init_set_operation(operation, key.c_str(), value.c_str());
        if (result == FT_ERR_SUCCESS)
            result = operations.push_back(ft_move(operation));
    }

    Pair<ft_string, kv_store_entry> entry;
    if (result == FT_ERR_SUCCESS)
        result = entry.key.move(key);
    if (result == FT_ERR_SUCCESS)
        result = entry.value.initialize();
    if (result == FT_ERR_SUCCESS)
        result = entry.value.commit_value(value, FT_TRUE, FT_FALSE, 0);
    if (result == FT_ERR_SUCCESS)
        result = this->_data.insert_unique(entry, storage_kv_relocate_entry);
    if (result == FT_ERR_SUCCESS)
        this->record_set_operation();
    this->unlock_store_guard(lock_acquired, result);
    if (result == FT_ERR_SUCCESS && notify)
        return (this->notify_replication_listeners(operations));
    return (result);
}

const char *kv_store::kv_get(const char *key_string) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::kv_get");
    const char *value = ft_nullptr;
    if (this->kv_lookup(key_string, value) != FT_ERR_SUCCESS)
        return (ft_nullptr);
    return (value);
}

int32_t kv_store::kv_lookup(const char *key_string, const char *&value) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::kv_lookup");
    if (key_string == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_size_t key_length = ft_strlen_size_t(key_string);
    ft_bool lock_acquired = FT_FALSE;
    const int32_t lock_error = this->lock_store(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
        return (lock_error);
    kv_store *mutable_this = const_cast<kv_store *>(this);
    const ft_size_t size = this->_data.size();
    const auto *end = this->_data.end();
    const auto *begin = end;
    if (size != 0)
        begin = end - size;
    const auto *cursor = begin;
    ft_size_t lookup_index = ft_string::npos;
    while (cursor != end)
    {
        if (cursor->key.size() == key_length
            && ft_memcmp(cursor->key.c_str(), key_string, key_length) == 0)
        {
            lookup_index = static_cast<ft_size_t>(cursor - begin);
            break ;
        }
        ++cursor;
    }
    // The lookup key may borrow storage that pruning is about to remove.
    if (mutable_this->prune_expired_locked(&lookup_index) != FT_ERR_SUCCESS)
    {
        this->unlock_store_guard(lock_acquired, FT_ERR_INVALID_OPERATION);
        return (FT_ERR_INVALID_OPERATION);
    }
    if (lookup_index == ft_string::npos)
    {
        mutable_this->record_get_miss();
        this->unlock_store_guard(lock_acquired, FT_ERR_NOT_FOUND);
        return (FT_ERR_NOT_FOUND);
    }
    cursor = begin + lookup_index;
    const char *value_pointer = ft_nullptr;
    if (cursor->value.get_value_pointer(&value_pointer) != FT_ERR_SUCCESS)
    {
        this->unlock_store_guard(lock_acquired, FT_ERR_INVALID_OPERATION);
        return (FT_ERR_INVALID_OPERATION);
    }
    mutable_this->record_get_hit();
    this->unlock_store_guard(lock_acquired, FT_ERR_SUCCESS);
    value = value_pointer;
    return (FT_ERR_SUCCESS);
}

ft_bool kv_store::kv_contains(const char *key_string) const
{
    if (key_string == ft_nullptr)
        return (FT_FALSE);
    if (this->kv_get(key_string) == ft_nullptr)
        return (FT_FALSE);
    return (FT_TRUE);
}

int32_t kv_store::kv_delete(const char *key_string)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::kv_delete");
    return (this->delete_value(key_string, ft_nullptr));
}

int32_t kv_store::kv_delete_if_value_matches(const char *key_string, const char *expected_value)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "kv_store::kv_delete_if_value_matches");
    if (expected_value == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    return (this->delete_value(key_string, expected_value));
}

int32_t kv_store::delete_value(const char *key_string, const char *expected_value)
{
    if (key_string == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    const ft_bool conditional = (expected_value != ft_nullptr);
    const ft_size_t key_length = ft_strlen_size_t(key_string);
    ft_bool lock_acquired = FT_FALSE;
    int32_t result = this->lock_store(&lock_acquired);
    if (result != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    ft_size_t lookup_index = ft_string::npos;
    ft_bool matched_value = FT_FALSE;
    const ft_size_t count = this->_data.size();
    result = this->_data.get_error();
    if (result == FT_ERR_SUCCESS && count != 0)
    {
        const auto *end = this->_data.end();
        result = this->_data.get_error();
        if (result == FT_ERR_SUCCESS)
        {
            const auto *begin = end - count;
            const auto *entry = begin;
            while (entry != end)
            {
                if (entry->key.size() == key_length
                    && ft_memcmp(entry->key.c_str(), key_string, key_length) == 0)
                {
                    lookup_index = static_cast<ft_size_t>(entry - begin);
                    if (conditional)
                    {
                        // The comparison input may borrow storage that pruning frees.
                        const char *stored_value = ft_nullptr;
                        result = entry->value.get_value_pointer(&stored_value);
                        if (result == FT_ERR_SUCCESS)
                        {
                            const ft_size_t stored_size = ft_strlen_size_t(stored_value);
                            matched_value = (stored_size == ft_strlen_size_t(expected_value)
                                && ft_constant_time_equal(stored_value, expected_value, stored_size));
                        }
                    }
                    break ;
                }
                ++entry;
            }
        }
    }
    if (result != FT_ERR_SUCCESS || (!conditional && lookup_index == ft_string::npos))
    {
        this->unlock_store_guard(lock_acquired, result);
        if (result != FT_ERR_SUCCESS)
            return (FT_ERR_INVALID_OPERATION);
        return (FT_ERR_SUCCESS);
    }

    result = this->prune_expired_locked(&lookup_index);
    if (result != FT_ERR_SUCCESS)
    {
        this->unlock_store_guard(lock_acquired, result);
        return (FT_ERR_INVALID_OPERATION);
    }
    if (lookup_index == ft_string::npos)
    {
        if (conditional)
        {
            this->record_get_miss();
            this->unlock_store_guard(lock_acquired, FT_ERR_NOT_FOUND);
            return (FT_ERR_NOT_FOUND);
        }
        this->unlock_store_guard(lock_acquired, result);
        return (FT_ERR_INVALID_OPERATION);
    }
    if (conditional)
    {
        this->record_get_hit();
        if (matched_value == FT_FALSE)
        {
            this->unlock_store_guard(lock_acquired, FT_ERR_PERMISSION_DENIED);
            return (FT_ERR_PERMISSION_DENIED);
        }
    }
    const ft_size_t live_count = this->_data.size();
    if (this->_data.get_error() != FT_ERR_SUCCESS || lookup_index >= live_count)
    {
        this->unlock_store_guard(lock_acquired, FT_ERR_INVALID_OPERATION);
        return (FT_ERR_INVALID_OPERATION);
    }
    auto *live_end = this->_data.end();
    if (this->_data.get_error() != FT_ERR_SUCCESS)
    {
        this->unlock_store_guard(lock_acquired, FT_ERR_INVALID_OPERATION);
        return (FT_ERR_INVALID_OPERATION);
    }
    auto *entry = live_end - live_count + lookup_index;
    // A listener registered afterward can snapshot the committed store under its lock.
    const ft_bool notify_listeners =
        (this->_replication_operation_count.load(std::memory_order_acquire) != 0);
    ft_vector<kv_store_operation> operations;
    if (notify_listeners == FT_TRUE)
    {
        kv_store_operation operation;
        result = operations.initialize();
        if (result == FT_ERR_SUCCESS)
            result = kv_store_init_delete_operation(operation, entry->key.c_str());
        if (result == FT_ERR_SUCCESS)
            result = operations.push_back(ft_move(operation));
    }
    if (result == FT_ERR_SUCCESS)
        result = this->_data.erase_at(lookup_index, storage_kv_relocate_entry);
    if (result == FT_ERR_SUCCESS)
        this->record_delete_operation();
    this->unlock_store_guard(lock_acquired, result);
    if (result != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    if (notify_listeners == FT_TRUE)
        return (this->notify_replication_listeners(operations));
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::kv_delete_unreplicated_keys_by_suffix(const std::string_view *prefixes,
    ft_size_t prefix_count, std::string_view suffix, ft_bool exact)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "kv_store::kv_delete_unreplicated_keys_by_suffix");
    if (prefix_count == 0)
        return (FT_ERR_SUCCESS);
    if (prefixes == ft_nullptr || suffix.empty())
        return (FT_ERR_INVALID_ARGUMENT);
    ft_bool lock_acquired = FT_FALSE;
    int32_t result = this->lock_store(&lock_acquired);
    if (result != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    // Preserve individual delete callbacks when the caller has operation listeners.
    if (this->_replication_operation_count.load(std::memory_order_acquire) != 0)
    {
        this->unlock_store_guard(lock_acquired, FT_ERR_UNSUPPORTED_TYPE);
        return (FT_ERR_UNSUPPORTED_TYPE);
    }
    result = this->prune_expired_locked();
    ft_size_t removed = 0;
    if (result == FT_ERR_SUCCESS)
    {
        result = this->_data.erase_if(
            [&](const Pair<ft_string, kv_store_entry> &entry, ft_size_t) noexcept -> ft_bool
            {
                const ft_size_t key_size = entry.key.size();
                if (key_size < suffix.size())
                    return (FT_FALSE);
                const ft_size_t prefix_size = key_size - suffix.size();
                const char *key = entry.key.c_str();
                if (ft_memcmp(key + prefix_size, suffix.data(), suffix.size()) != 0)
                    return (FT_FALSE);
                ft_size_t index = 0;
                while (index < prefix_count)
                {
                    const std::string_view prefix = prefixes[index];
                    if (prefix.size() <= prefix_size && (!exact || prefix.size() == prefix_size)
                        && (prefix.empty() || ft_memcmp(key, prefix.data(), prefix.size()) == 0))
                    {
                        ++removed;
                        return (FT_TRUE);
                    }
                    ++index;
                }
                return (FT_FALSE);
            }, storage_kv_relocate_entry);
    }
    if (result == FT_ERR_SUCCESS)
    {
        while (removed != 0)
        {
            this->record_delete_operation();
            --removed;
        }
    }
    this->unlock_store_guard(lock_acquired, result);
    if (result != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::kv_flush() const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::kv_flush");
    ft_vector<kv_store_snapshot_entry> entries;
    ft_bool lock_acquired = FT_FALSE;
    int32_t error_code = this->lock_store(&lock_acquired);
    if (error_code == FT_ERR_SUCCESS)
        error_code = this->export_snapshot_locked(entries);
    if (error_code != FT_ERR_SUCCESS)
    {
        this->unlock_store_guard(lock_acquired, error_code);
        return (FT_ERR_INVALID_OPERATION);
    }
    if (this->_backend_type != KV_STORE_BACKEND_JSON)
    {
        error_code = this->flush_backend_entries(entries);
        this->unlock_store_guard(lock_acquired, error_code);
        return (error_code);
    }

    ft_string path;
    ft_string algorithm;
    error_code = path.initialize(this->_file_path);
    if (error_code == FT_ERR_SUCCESS)
        error_code = this->prepare_json_snapshot(entries, algorithm);
    this->unlock_store_guard(lock_acquired, error_code);
    if (error_code != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    storage_kv_json_snapshot snapshot{entries, algorithm};
    error_code = file_replace_stream(path.c_str(), FT_FALSE, storage_kv_write_json_snapshot, &snapshot);
    if (error_code != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::get_metrics(kv_store_metrics &out_metrics) const
{
    kv_store *mutable_this;
    ft_bool lock_acquired;
    int32_t lock_error;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::get_metrics");
    mutable_this = const_cast<kv_store *>(this);
    lock_acquired = FT_FALSE;
    lock_error = mutable_this->lock_store(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    out_metrics.set_operations = this->_metrics_set_operations;
    out_metrics.delete_operations = this->_metrics_delete_operations;
    out_metrics.get_hits = this->_metrics_get_hits;
    out_metrics.get_misses = this->_metrics_get_misses;
    out_metrics.prune_operations = this->_metrics_prune_operations;
    out_metrics.pruned_entries = this->_metrics_pruned_entries;
    out_metrics.total_prune_duration_ms = this->_metrics_total_prune_duration_ms;
    out_metrics.last_prune_duration_ms = this->_metrics_last_prune_duration_ms;
    mutable_this->unlock_store_guard(lock_acquired, FT_ERR_SUCCESS);
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::export_snapshot_locked(ft_vector<kv_store_snapshot_entry> &out_entries) const
{
    int32_t error_code = FT_ERR_SUCCESS;
    if (out_entries.is_initialised() != FT_CLASS_STATE_INITIALISED)
        error_code = out_entries.initialize();
    if (error_code == FT_ERR_SUCCESS)
        error_code = const_cast<kv_store *>(this)->prune_expired_locked();
    const Pair<ft_string, kv_store_entry> *cursor = ft_nullptr;
    const Pair<ft_string, kv_store_entry> *end = ft_nullptr;
    if (error_code == FT_ERR_SUCCESS)
    {
        const ft_size_t count = this->_data.size();
        error_code = this->_data.get_error();
        if (error_code == FT_ERR_SUCCESS)
        {
            out_entries.reserve(count);
            error_code = out_entries.get_error();
        }
        if (error_code == FT_ERR_SUCCESS)
        {
            out_entries.clear();
            error_code = out_entries.get_error();
        }
        if (error_code == FT_ERR_SUCCESS && count != 0)
        {
            end = this->_data.end();
            error_code = this->_data.get_error();
            if (error_code == FT_ERR_SUCCESS)
                cursor = end - count;
        }
    }
    while (error_code == FT_ERR_SUCCESS && cursor != end)
    {
        kv_store_snapshot_entry entry;
        error_code = entry.key.initialize(cursor->key);
        if (error_code == FT_ERR_SUCCESS)
            error_code = cursor->value.copy_value(entry.value);
        if (error_code == FT_ERR_SUCCESS)
            error_code = cursor->value.has_expiration(entry.has_expiration);
        entry.expiration_timestamp = 0;
        if (error_code == FT_ERR_SUCCESS && entry.has_expiration == FT_TRUE)
            error_code = cursor->value.get_expiration(entry.expiration_timestamp);
        if (error_code == FT_ERR_SUCCESS)
            error_code = out_entries.push_back(ft_move(entry));
        ++cursor;
    }
    return (error_code);
}

int32_t kv_store::export_snapshot(ft_vector<kv_store_snapshot_entry> &out_entries) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::export_snapshot");
    ft_vector<kv_store_snapshot_entry> pending;
    ft_bool lock_acquired = FT_FALSE;
    int32_t result = this->lock_store(&lock_acquired);
    if (result == FT_ERR_SUCCESS)
        result = this->export_snapshot_locked(pending);
    this->unlock_store_guard(lock_acquired, result);
    if (result == FT_ERR_SUCCESS && out_entries.is_initialised() != FT_CLASS_STATE_INITIALISED)
        result = out_entries.initialize();
    if (result == FT_ERR_SUCCESS)
    {
        result = out_entries.replace_from(ft_move(pending),
            [](kv_store_snapshot_entry &destination, kv_store_snapshot_entry &source) noexcept
            {
                (void)destination.initialize(ft_move(source));
                return ;
            });
    }
    if (result != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (FT_ERR_SUCCESS);
}

static ft_bool storage_kv_has_key_suffix(const ft_string &key, const char *prefix, ft_size_t prefix_length)
{
    return (key.size() > prefix_length && ft_memcmp(key.c_str(), prefix, prefix_length) == 0);
}

int32_t kv_store::export_key_suffixes(const char *prefix,
    ft_vector<ft_string> &out_suffixes) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::export_key_suffixes");
    if (prefix == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    (void)out_suffixes.size();
    const int32_t output_error = out_suffixes.get_error();
    if (output_error != FT_ERR_SUCCESS)
        return (output_error);
    const ft_size_t prefix_length = ft_strlen_size_t(prefix);
    ft_vector<ft_string> suffixes;
    int32_t result = suffixes.initialize();
    if (result != FT_ERR_SUCCESS)
        return (result);

    ft_bool lock_acquired = FT_FALSE;
    result = this->lock_store(&lock_acquired);
    if (result == FT_ERR_SUCCESS)
        result = const_cast<kv_store *>(this)->prune_expired_locked();
    if (result == FT_ERR_SUCCESS)
    {
        const ft_size_t count = this->_data.size();
        result = this->_data.get_error();
        if (result == FT_ERR_SUCCESS && count != 0)
        {
            const auto *end = this->_data.end();
            result = this->_data.get_error();
            if (result == FT_ERR_SUCCESS)
            {
                ft_size_t capacity = suffixes.capacity();
                ft_size_t staged_count = 0;
                const auto *entry = end - count;
                while (result == FT_ERR_SUCCESS && entry != end)
                {
                    if (storage_kv_has_key_suffix(entry->key, prefix, prefix_length))
                    {
                        if (staged_count == capacity)
                        {
                            // Count only after outgrowing the inline storage. Small results scan once.
                            ++capacity;
                            const auto *remaining = entry + 1;
                            while (remaining != end)
                            {
                                capacity += storage_kv_has_key_suffix(remaining->key, prefix, prefix_length);
                                ++remaining;
                            }
                            suffixes.reserve(capacity);
                            result = suffixes.get_error();
                            if (result != FT_ERR_SUCCESS)
                                break ;
                        }
                        ft_string suffix;
                        result = suffix.initialize(entry->key.c_str() + prefix_length);
                        if (result == FT_ERR_SUCCESS)
                            result = suffixes.push_back(ft_move(suffix));
                        ++staged_count;
                    }
                    ++entry;
                }
            }
        }
    }
    this->unlock_store_guard(lock_acquired, result);
    if (result != FT_ERR_SUCCESS)
        return (result);

    return (out_suffixes.replace_from(ft_move(suffixes),
        [](ft_string &destination, ft_string &source) noexcept
        {
            (void)destination.move(source);
            return ;
        }));
}

int32_t kv_store::export_snapshot_to_file(const char *file_path) const
{
    ft_file_document_sink file_sink;
    int32_t initialize_error;
    int32_t write_error;
    int32_t destroy_error;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::export_snapshot_to_file");
    if (file_path == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    initialize_error = file_sink.initialize();
    if (initialize_error != FT_ERR_SUCCESS)
        return (initialize_error);
    file_sink.set_path(file_path);
    write_error = this->write_snapshot(file_sink);
    destroy_error = file_sink.destroy();
    if (write_error != FT_ERR_SUCCESS)
        return (write_error);
    return (destroy_error);
}

int32_t kv_store::apply_set_operation_locked(ft_map<ft_string, kv_store_entry> &data,
    const kv_store_operation &operation,
    kv_store_entry *existing_entry, ft_string *owned_value)
{
    if (operation._has_value == FT_FALSE || operation._value.is_initialised() == FT_FALSE)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_bool has_expiration = FT_FALSE;
    int64_t expiration_timestamp = 0;
    if (operation._has_ttl == FT_TRUE
        && this->compute_expiration(operation._ttl_seconds, has_expiration, expiration_timestamp) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_string copied_value;
    int32_t error_code = FT_ERR_SUCCESS;
    if (owned_value == ft_nullptr)
    {
        error_code = copied_value.initialize(operation._value);
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);
        owned_value = &copied_value;
    }
    if (existing_entry != ft_nullptr)
        error_code = existing_entry->commit_value(*owned_value, operation._has_ttl,
            has_expiration, expiration_timestamp);
    else
    {
        Pair<ft_string, kv_store_entry> entry;
        error_code = entry.key.initialize(operation._key);
        if (error_code == FT_ERR_SUCCESS)
            error_code = entry.value.initialize();
        if (error_code == FT_ERR_SUCCESS)
            error_code = entry.value.commit_value(*owned_value, FT_TRUE, has_expiration, expiration_timestamp);
        if (error_code == FT_ERR_SUCCESS)
            error_code = data.insert_unique(entry, storage_kv_relocate_entry);
    }
    if (error_code == FT_ERR_SUCCESS)
    {
        if (has_expiration)
            this->_next_expiration = storage_kv_earlier_expiration(this->_next_expiration, expiration_timestamp);
        this->record_set_operation();
    }
    return (error_code);
}

static int32_t storage_kv_erase_sorted_indices(ft_map<ft_string, kv_store_entry> &data,
    const ft_size_t *next_index, const ft_size_t *indices_end)
{
    return (data.erase_if(
        [&next_index, indices_end](const Pair<ft_string, kv_store_entry> &, ft_size_t index) noexcept -> ft_bool
        {
            if (next_index == indices_end || *next_index != index)
                return (FT_FALSE);
            ++next_index;
            return (FT_TRUE);
        }, storage_kv_relocate_entry));
}

struct storage_kv_staged_update
{
    ft_size_t entry_index;
    ft_bool update_expiration;
    ft_bool has_expiration;
    int64_t expiration_timestamp;
    ft_string value;

    int32_t initialize(storage_kv_staged_update &&other) noexcept;
};

int32_t storage_kv_staged_update::initialize(storage_kv_staged_update &&other) noexcept
{
    this->entry_index = other.entry_index;
    this->update_expiration = other.update_expiration;
    this->has_expiration = other.has_expiration;
    this->expiration_timestamp = other.expiration_timestamp;
    return (this->value.initialize(ft_move(other.value)));
}

static kv_store_snapshot_entry *storage_kv_find_addition(ft_vector<kv_store_snapshot_entry> &additions,
    const ft_string &key)
{
    auto *const end = additions.end();
    auto *entry = additions.begin();
    while (entry != end && entry->key != key)
        ++entry;
    if (entry == end)
        return (ft_nullptr);
    return (entry);
}

static int32_t storage_kv_stage_addition(ft_vector<kv_store_snapshot_entry> &additions,
    kv_store_snapshot_entry *entry, const kv_store_operation &operation,
    ft_bool has_expiration, int64_t expiration_timestamp, ft_string *owned_value)
{
    if (entry != ft_nullptr)
    {
        const int32_t result = entry->value.assign(operation._value);
        if (result == FT_ERR_SUCCESS && operation._has_ttl == FT_TRUE)
        {
            entry->has_expiration = has_expiration;
            entry->expiration_timestamp = expiration_timestamp;
        }
        return (result);
    }
    kv_store_snapshot_entry staged;
    staged.has_expiration = has_expiration;
    staged.expiration_timestamp = expiration_timestamp;
    int32_t result = staged.key.initialize(operation._key);
    if (result == FT_ERR_SUCCESS)
    {
        if (owned_value != ft_nullptr)
            result = staged.value.move(*owned_value);
        else
            result = staged.value.initialize(operation._value);
    }
    if (result == FT_ERR_SUCCESS)
        result = additions.push_back(ft_move(staged));
    return (result);
}

static int32_t storage_kv_stage_increment(const kv_store_entry *entry,
    kv_store_operation &counter)
{
    int64_t value = 0;
    if (entry != ft_nullptr)
    {
        const char *stored = ft_nullptr;
        const int32_t error = entry->get_value_pointer(&stored);
        if (error != FT_ERR_SUCCESS)
            return (error);
        if (stored == ft_nullptr || *stored == '\0')
            return (FT_ERR_INVALID_ARGUMENT);
        const char *end = stored + ft_strlen_size_t(stored);
        const auto conversion = std::from_chars(stored, end, value);
        if (conversion.ec == std::errc::result_out_of_range)
        {
            if (*stored == '-')
                return (FT_ERR_INVALID_ARGUMENT);
            return (FT_ERR_OUT_OF_RANGE);
        }
        if (conversion.ec != std::errc{} || conversion.ptr != end)
            return (FT_ERR_CONFIGURATION);
        if (value == INT64_MAX)
            return (FT_ERR_OUT_OF_RANGE);
    }
    char buffer[21];
    const auto formatted = std::to_chars(buffer, buffer + sizeof(buffer), value + 1);
    if (formatted.ec != std::errc())
        return (FT_ERR_INVALID_OPERATION);
    const int32_t error = counter._value.assign(buffer,
        static_cast<ft_size_t>(formatted.ptr - buffer));
    if (error == FT_ERR_SUCCESS)
        counter._has_value = FT_TRUE;
    return (error);
}

int32_t kv_store::apply_staged_operations_locked(const ft_vector<kv_store_operation> &operations,
    ft_size_t operation_count, kv_store_operation *counters, ft_size_t counter_count,
    ft_bool retain_counter_values)
{
    const ft_size_t entry_count = this->_data.size();
    if (this->_data.get_error() != FT_ERR_SUCCESS)
        return (this->_data.get_error());
    auto *const entries_end = this->_data.end();
    if (this->_data.get_error() != FT_ERR_SUCCESS)
        return (this->_data.get_error());
    auto *entries_begin = entries_end;
    if (entry_count != 0)
        entries_begin -= entry_count;

    ft_vector<storage_kv_staged_update> updates;
    ft_vector<ft_size_t> deletions;
    ft_vector<kv_store_snapshot_entry> additions;
    int32_t result = updates.initialize();
    if (result == FT_ERR_SUCCESS)
        result = deletions.initialize();
    if (result == FT_ERR_SUCCESS)
        result = additions.initialize();
    if (result != FT_ERR_SUCCESS)
        return (result);
    ft_size_t index = 0;
    ft_size_t addition_count = 0;
    ft_size_t staged_insert_operations = 0;
    ft_size_t staged_delete_operations = 0;
    int64_t next_addition_expiration = -1;
    while (index < operation_count)
    {
        const kv_store_operation &operation = operations[index++];
        if (operation._type != KV_STORE_OPERATION_TYPE_SET
            && operation._type != KV_STORE_OPERATION_TYPE_DELETE)
            return (FT_ERR_UNSUPPORTED_TYPE);
        if (operation._key.is_initialised() == FT_FALSE || operation._key.empty())
            return (FT_ERR_INVALID_ARGUMENT);
        auto *entry = this->_data.find(operation._key);
        if (this->_data.get_error() != FT_ERR_SUCCESS)
            return (this->_data.get_error());
        ft_size_t entry_index = entry_count;
        if (entry != entries_end)
        {
            entry_index = static_cast<ft_size_t>(entry - entries_begin);
            auto *const deletions_end = deletions.end();
            if (std::find(deletions.begin(), deletions_end, entry_index) != deletions_end)
                entry_index = entry_count;
        }
        ft_string *owned_value = ft_nullptr;
        if (index <= counter_count)
        {
            kv_store_operation &counter = counters[index - 1U];
            const kv_store_entry *previous = ft_nullptr;
            if (entry_index != entry_count)
                previous = &entry->value;
            result = storage_kv_stage_increment(previous, counter);
            if (result != FT_ERR_SUCCESS)
                return (result);
            if (!retain_counter_values)
                owned_value = &counter._value;
        }
        if (entry_index == entry_count)
        {
            auto *staged = storage_kv_find_addition(additions, operation._key);
            if (operation._type == KV_STORE_OPERATION_TYPE_DELETE)
            {
                if (staged == ft_nullptr)
                    return (FT_ERR_NOT_FOUND);
                // An empty staged key marks a cancelled insertion. Reinsertions append at the tail.
                result = staged->key.clear();
                if (result != FT_ERR_SUCCESS)
                    return (result);
                --addition_count;
                ++staged_delete_operations;
                continue ;
            }
            if (operation._has_value == FT_FALSE || operation._value.is_initialised() == FT_FALSE)
                return (FT_ERR_INVALID_ARGUMENT);
            ft_bool has_expiration = FT_FALSE;
            int64_t expiration_timestamp = 0;
            if (operation._has_ttl == FT_TRUE)
                result = this->compute_expiration(operation._ttl_seconds, has_expiration, expiration_timestamp);
            if (result == FT_ERR_SUCCESS)
                result = storage_kv_stage_addition(additions, staged, operation,
                    has_expiration, expiration_timestamp, owned_value);
            if (result != FT_ERR_SUCCESS)
                return (result);
            if (staged == ft_nullptr)
                ++addition_count;
            if (has_expiration)
                next_addition_expiration = storage_kv_earlier_expiration(next_addition_expiration, expiration_timestamp);
            ++staged_insert_operations;
            continue ;
        }
        if (operation._type == KV_STORE_OPERATION_TYPE_DELETE)
        {
            result = deletions.push_back(entry_index);
            if (result != FT_ERR_SUCCESS)
                return (result);
            continue ;
        }
        if (operation._has_value == FT_FALSE || operation._value.is_initialised() == FT_FALSE)
            return (FT_ERR_INVALID_ARGUMENT);
        if (updates.empty())
        {
            updates.reserve(operation_count);
            if (updates.get_error() != FT_ERR_SUCCESS)
                return (updates.get_error());
        }
        storage_kv_staged_update update{entry_index, operation._has_ttl, FT_FALSE, 0, {}};
        if (update.update_expiration)
            result = this->compute_expiration(operation._ttl_seconds, update.has_expiration, update.expiration_timestamp);
        if (result == FT_ERR_SUCCESS)
        {
            if (owned_value != ft_nullptr)
                result = update.value.move(*owned_value);
            else
                result = update.value.initialize(operation._value);
        }
        if (result == FT_ERR_SUCCESS)
            result = updates.push_back(ft_move(update));
        if (result != FT_ERR_SUCCESS)
            return (result);
    }

    if (addition_count != 0)
    {
        const ft_size_t retained_count = entry_count - deletions.size();
        if (addition_count > this->_data.MAXIMUM_CAPACITY - retained_count)
            return (FT_ERR_NO_MEMORY);
        const ft_size_t required_capacity = retained_count + addition_count;
        if (required_capacity > this->_data.capacity())
        {
            const ft_size_t capacity = std::max(required_capacity, this->_data.next_insert_capacity());
            result = this->_data.reserve_relocated_unlocked(capacity, storage_kv_relocate_entry);
            if (result != FT_ERR_SUCCESS)
                return (result);
            entries_begin = this->_data.end() - entry_count;
        }
    }

    auto *const sorted_begin = deletions.begin();
    auto *const sorted_end = deletions.end();
    if (sorted_begin != sorted_end)
    {
        ft_sort(sorted_begin, sorted_end);
        result = storage_kv_erase_sorted_indices(this->_data, sorted_begin, sorted_end);
        if (result != FT_ERR_SUCCESS)
            return (result);
        const auto *deleted = sorted_begin;
        while (deleted != sorted_end)
        {
            this->record_delete_operation();
            ++deleted;
        }
    }

    // Erasure keeps the map's backing storage. Commit transfers buffers into surviving entries.
    auto *update = updates.begin();
    const auto *const updates_end = updates.end();
    while (update != updates_end)
    {
        const auto *first_not_deleted = std::lower_bound(sorted_begin, sorted_end, update->entry_index);
        if (first_not_deleted == sorted_end || *first_not_deleted != update->entry_index)
        {
            const ft_size_t shifted = update->entry_index - static_cast<ft_size_t>(first_not_deleted - sorted_begin);
            (void)entries_begin[shifted].value.commit_value(update->value, update->update_expiration,
                update->has_expiration, update->expiration_timestamp);
        }
        if (update->has_expiration)
            this->_next_expiration = storage_kv_earlier_expiration(this->_next_expiration, update->expiration_timestamp);
        this->record_set_operation();
        ++update;
    }
    auto *addition = additions.begin();
    const auto *const additions_end = additions.end();
    while (addition != additions_end)
    {
        if (addition->key.empty())
        {
            ++addition;
            continue ;
        }
        // Capacity is reserved. Store-owned keys and values transfer without allocation.
        Pair<ft_string, kv_store_entry> prepared;
        (void)prepared.key.move(addition->key);
        (void)prepared.value.initialize();
        (void)prepared.value.commit_value(addition->value, FT_TRUE,
            addition->has_expiration, addition->expiration_timestamp);
        (void)this->_data.append_prepared_unlocked(prepared, storage_kv_relocate_entry);
        ++addition;
    }
    if (next_addition_expiration >= 0)
        this->_next_expiration = storage_kv_earlier_expiration(this->_next_expiration, next_addition_expiration);
    while (staged_insert_operations != 0)
    {
        this->record_set_operation();
        --staged_insert_operations;
    }
    while (staged_delete_operations != 0)
    {
        this->record_delete_operation();
        --staged_delete_operations;
    }
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::apply_deletions_locked(const ft_vector<kv_store_operation> &operations,
    ft_size_t operation_count)
{
    const auto *operation = operations.begin();
    if (operations.get_error() != FT_ERR_SUCCESS)
        return (operations.get_error());
    const auto *const operations_end = operation + operation_count;
    const auto *const operations_begin = operation;
    while (operation != operations_end)
    {
        if (operation->_type != KV_STORE_OPERATION_TYPE_DELETE)
            return (FT_ERR_UNSUPPORTED_TYPE);
        ++operation;
    }
    const ft_size_t size = this->_data.size();
    if (this->_data.get_error() != FT_ERR_SUCCESS)
        return (this->_data.get_error());
    if (operation_count > size)
        return (FT_ERR_NOT_FOUND);
    const auto *const entries_end = this->_data.end();
    if (this->_data.get_error() != FT_ERR_SUCCESS)
        return (this->_data.get_error());
    const auto *const entries_begin = entries_end - size;

    ft_vector<ft_size_t> indices;
    int32_t result = indices.initialize();
    if (result != FT_ERR_SUCCESS)
        return (result);
    indices.reserve(operation_count);
    result = indices.get_error();
    if (result != FT_ERR_SUCCESS)
        return (result);
    operation = operations_begin;
    while (operation != operations_end)
    {
        if (operation->_key.is_initialised() == FT_FALSE || operation->_key.empty())
            return (FT_ERR_INVALID_ARGUMENT);
        const auto *entry = this->_data.find(operation->_key);
        if (this->_data.get_error() != FT_ERR_SUCCESS)
            return (this->_data.get_error());
        if (entry == entries_end)
            return (FT_ERR_NOT_FOUND);
        result = indices.push_back(static_cast<ft_size_t>(entry - entries_begin));
        if (result != FT_ERR_SUCCESS)
            return (result);
        ++operation;
    }
    auto *const sorted_indices = indices.begin();
    auto *const sorted_end = sorted_indices + operation_count;
    ft_sort(sorted_indices, sorted_end);
    const auto *next_index = sorted_indices + 1;
    while (next_index != sorted_end)
    {
        if (next_index[0] == next_index[-1])
            return (FT_ERR_NOT_FOUND);
        ++next_index;
    }
    result = storage_kv_erase_sorted_indices(this->_data, sorted_indices, sorted_end);
    if (result != FT_ERR_SUCCESS)
        return (result);
    while (operation_count != 0)
    {
        this->record_delete_operation();
        --operation_count;
    }
    return (FT_ERR_SUCCESS);
}

static int32_t storage_validate_operations(const ft_vector<kv_store_operation> &operations)
{
    const ft_size_t count = operations.size();
    if (operations.get_error() != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    const kv_store_operation *records = operations.begin();
    if (operations.get_error() != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    ft_size_t index = 0;
    while (index < count)
    {
        const kv_store_operation &record = records[index];

        if (record._type == KV_STORE_OPERATION_TYPE_SET
            || record._type == KV_STORE_OPERATION_TYPE_DELETE)
        {
            (void)record._key.size();
            if (record._type == KV_STORE_OPERATION_TYPE_SET && record._has_value)
                (void)record._value.size();
        }
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

ft_bool kv_store::has_operation_listeners() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::has_operation_listeners");
    return (this->_replication_operation_count.load(std::memory_order_acquire) != 0U);
}

int32_t kv_store::kv_apply(const ft_vector<kv_store_operation> &operations)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::kv_apply");
    const int32_t validation = storage_validate_operations(operations);
    if (validation != FT_ERR_SUCCESS)
        return (validation);
    return (this->apply_operations(operations, ft_nullptr));
}

int32_t kv_store::kv_apply_incrementing(ft_vector<kv_store_operation> &operations,
    ft_size_t counter_count)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "kv_store::kv_apply_incrementing");
    if (counter_count == 0)
        return (this->kv_apply(operations));
    const ft_size_t operation_count = operations.size();
    if (operations.get_error() != FT_ERR_SUCCESS || counter_count > operation_count)
        return (FT_ERR_INVALID_ARGUMENT);
    const int32_t validation = storage_validate_operations(operations);
    if (validation != FT_ERR_SUCCESS)
        return (validation);
    auto *const counters = operations.begin();
    if (operations.get_error() != FT_ERR_SUCCESS)
        return (operations.get_error());
    ft_size_t index = 0;
    while (index < counter_count)
    {
        const kv_store_operation &counter = counters[index];
        if (counter._type != KV_STORE_OPERATION_TYPE_SET || !counter._key.is_initialised()
            || counter._key.empty() || !counter._value.is_initialised())
            return (FT_ERR_INVALID_ARGUMENT);
        ft_size_t previous = 0;
        while (previous < index)
        {
            if (counters[previous]._key == counter._key)
                return (FT_ERR_INVALID_ARGUMENT);
            ++previous;
        }
        ++index;
    }
    ft_bool lock_acquired = FT_FALSE;
    int32_t result = this->lock_store(&lock_acquired);
    if (result == FT_ERR_SUCCESS)
        result = this->prune_expired_locked();
    const ft_bool notify = this->_replication_operation_count.load(std::memory_order_acquire) != 0;
    if (result == FT_ERR_SUCCESS)
        result = this->apply_staged_operations_locked(operations, operation_count,
            counters, counter_count, notify);
    this->unlock_store_guard(lock_acquired, result);
    if (result == FT_ERR_SUCCESS && notify)
        return (this->notify_replication_listeners(operations));
    return (result);
}

int32_t kv_store::apply_operations(const ft_vector<kv_store_operation> &operations,
    ft_string *owned_set_value)
{
    const ft_size_t operation_count = operations.size();
    ft_bool lock_acquired = FT_FALSE;
    int32_t error_code = this->lock_store(&lock_acquired);
    if (error_code == FT_ERR_SUCCESS)
        error_code = this->prune_expired_locked();
    if (error_code != FT_ERR_SUCCESS || operation_count == 0)
    {
        this->unlock_store_guard(lock_acquired, error_code);
        if (error_code != FT_ERR_SUCCESS)
            return (FT_ERR_INVALID_OPERATION);
        return (FT_ERR_SUCCESS);
    }
    if (operation_count == 1 && operations[0]._type == KV_STORE_OPERATION_TYPE_SET
        && operations[0]._key.is_initialised() == FT_TRUE && !operations[0]._key.empty())
    {
        const kv_store_operation &operation = operations[0];
        auto *end = this->_data.end();
        auto *entry = this->_data.find(operation._key);
        kv_store_entry *existing = ft_nullptr;
        if (entry != end)
            existing = &entry->value;
        // A listener registered after this check can snapshot the committed store.
        if (owned_set_value != ft_nullptr
            && this->_replication_operation_count.load(std::memory_order_acquire) != 0)
            owned_set_value = ft_nullptr;
        error_code = this->apply_set_operation_locked(this->_data, operation, existing, owned_set_value);
        this->unlock_store_guard(lock_acquired, error_code);
        if (error_code != FT_ERR_SUCCESS)
            return (FT_ERR_INVALID_OPERATION);
        if (owned_set_value != ft_nullptr)
            return (FT_ERR_SUCCESS);
        return (this->notify_replication_listeners(operations));
    }
    if (operation_count == 1 && operations[0]._type == KV_STORE_OPERATION_TYPE_DELETE
        && operations[0]._key.is_initialised() == FT_TRUE && !operations[0]._key.empty())
    {
        auto *const end = this->_data.end();
        auto *entry = this->_data.find(operations[0]._key);
        if (entry == end)
            error_code = FT_ERR_NOT_FOUND;
        else
        {
            error_code = storage_kv_erase_entry(this->_data, entry, end);
            if (error_code == FT_ERR_SUCCESS)
                this->record_delete_operation();
        }
        this->unlock_store_guard(lock_acquired, error_code);
        if (error_code != FT_ERR_SUCCESS)
            return (FT_ERR_INVALID_OPERATION);
        return (this->notify_replication_listeners(operations));
    }
    if (operation_count > 1)
    {
        if (operations[0]._type == KV_STORE_OPERATION_TYPE_DELETE)
            error_code = this->apply_deletions_locked(operations, operation_count);
        else
            error_code = FT_ERR_UNSUPPORTED_TYPE;
        if (error_code == FT_ERR_UNSUPPORTED_TYPE)
            error_code = this->apply_staged_operations_locked(operations, operation_count);
        if (error_code != FT_ERR_UNSUPPORTED_TYPE)
        {
            this->unlock_store_guard(lock_acquired, error_code);
            if (error_code != FT_ERR_SUCCESS)
                return (FT_ERR_INVALID_OPERATION);
            return (this->notify_replication_listeners(operations));
        }
    }

    ft_map<ft_string, kv_store_entry> replacement;
    error_code = replacement.copy_from(this->_data);
    if (error_code != FT_ERR_SUCCESS)
    {
        this->unlock_store_guard(lock_acquired, error_code);
        return (FT_ERR_INVALID_OPERATION);
    }
    const int64_t set_operations = this->_metrics_set_operations;
    const int64_t delete_operations = this->_metrics_delete_operations;
    const int64_t next_expiration = this->_next_expiration;
    ft_size_t operation_index = 0;
    while (operation_index < operation_count)
    {
        const kv_store_operation &operation = operations[operation_index];
        if (operation._key.is_initialised() == FT_FALSE || operation._key.empty())
        {
            error_code = FT_ERR_INVALID_ARGUMENT;
            break ;
        }
        auto *end = replacement.end();
        auto *entry = replacement.find(operation._key);
        if (operation._type == KV_STORE_OPERATION_TYPE_DELETE)
        {
            if (entry == end)
            {
                error_code = FT_ERR_NOT_FOUND;
                break ;
            }
            error_code = storage_kv_erase_entry(replacement, entry, end);
            if (error_code == FT_ERR_SUCCESS)
                this->record_delete_operation();
        }
        else
        {
            kv_store_entry *existing = ft_nullptr;
            if (entry != end)
                existing = &entry->value;
            error_code = this->apply_set_operation_locked(replacement, operation, existing);
        }
        if (error_code != FT_ERR_SUCCESS)
            break ;
        ++operation_index;
    }
    if (error_code == FT_ERR_SUCCESS)
        error_code = this->_data.move_from(replacement);
    if (error_code != FT_ERR_SUCCESS)
    {
        this->_metrics_set_operations = set_operations;
        this->_metrics_delete_operations = delete_operations;
        this->_next_expiration = next_expiration;
        this->unlock_store_guard(lock_acquired, error_code);
        return (FT_ERR_INVALID_OPERATION);
    }
    this->unlock_store_guard(lock_acquired, FT_ERR_SUCCESS);
    return (this->notify_replication_listeners(operations));
}

int32_t kv_store::kv_compare_and_swap(const char *key_string, const char *expected_value, const char *new_value, int64_t ttl_seconds)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::kv_compare_and_swap");
    if (key_string == ft_nullptr || expected_value == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    ft_bool lock_acquired = FT_FALSE;
    int32_t result = this->lock_store(&lock_acquired);
    if (result != FT_ERR_SUCCESS)
    {
        this->unlock_store_guard(lock_acquired, result);
        return (FT_ERR_INVALID_OPERATION);
    }
    const ft_size_t size = this->_data.size();
    auto *const map_end = this->_data.end();
    auto *entry = this->_data.find_as(key_string);
    result = this->_data.get_error();
    auto *map_begin = map_end;
    ft_size_t lookup_index = ft_string::npos;
    const ft_bool replace_value = (new_value != ft_nullptr);
    ft_string replacement;
    if (result == FT_ERR_SUCCESS && entry != map_end)
    {
        map_begin = map_end - size;
        lookup_index = static_cast<ft_size_t>(entry - map_begin);
        const char *current_value = ft_nullptr;
        result = entry->value.get_value_pointer(&current_value);
        if (result == FT_ERR_SUCCESS && ft_strcmp(current_value, expected_value) != 0)
            result = FT_ERR_INVALID_OPERATION;
        // The caller may borrow any of the input strings from an entry that pruning removes.
        if (result == FT_ERR_SUCCESS && replace_value == FT_TRUE)
            result = replacement.initialize(new_value);
    }
    const int32_t prune_result = this->prune_expired_locked(&lookup_index);
    if (result != FT_ERR_SUCCESS || prune_result != FT_ERR_SUCCESS || lookup_index == ft_string::npos)
    {
        this->unlock_store_guard(lock_acquired, FT_ERR_INVALID_OPERATION);
        return (FT_ERR_INVALID_OPERATION);
    }

    if (replace_value == FT_FALSE)
    {
        result = this->_data.erase_at(lookup_index, storage_kv_relocate_entry);
        if (result == FT_ERR_SUCCESS)
            this->record_delete_operation();
    }
    else
    {
        ft_bool has_expiration = FT_FALSE;
        int64_t expiration_timestamp = 0;
        result = this->compute_expiration(ttl_seconds, has_expiration, expiration_timestamp);
        if (result == FT_ERR_SUCCESS)
        {
            // Pruning compacts the existing backing array in place.
            entry = map_begin + lookup_index;
            result = entry->value.commit_value(replacement, FT_TRUE, has_expiration, expiration_timestamp);
        }
        if (result == FT_ERR_SUCCESS)
        {
            if (has_expiration)
                this->_next_expiration = storage_kv_earlier_expiration(this->_next_expiration, expiration_timestamp);
            this->record_set_operation();
        }
    }
    this->unlock_store_guard(lock_acquired, result);
    if (result != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::apply_snapshot_locked(const ft_vector<kv_store_snapshot_entry> &entries)
{
    const ft_size_t count = entries.size();
    if (entries.get_error() != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (this->apply_snapshot_entries_locked(entries.begin(), count));
}

int32_t kv_store::apply_loaded_snapshot_locked(ft_vector<kv_store_snapshot_entry> &entries)
{
    const ft_size_t count = entries.size();
    if (entries.get_error() != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    return (this->apply_snapshot_entries_locked(entries.begin(), count));
}

template <typename Entry>
int32_t kv_store::apply_snapshot_entries_locked(Entry *cursor, ft_size_t count)
{
    if (count != 0 && cursor == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    ft_map<ft_string, kv_store_entry> replacement(count);
    if (replacement.initialize() != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    constexpr ft_size_t INDEX_THRESHOLD = 64;
    ft_unordered_map<std::string_view, kv_store_entry *> key_index(count * 2);
    ft_bool use_index = count >= INDEX_THRESHOLD && key_index.initialize() == FT_ERR_SUCCESS;
    if (use_index)
        (void)key_index.disable_thread_safety();

    ft_size_t remaining = count;
    int64_t next_expiration = -1;
    while (remaining != 0)
    {
        (void)cursor->key.size();
        (void)cursor->value.size();
        kv_store_entry *value = ft_nullptr;
        if (use_index)
        {
            const std::string_view key(cursor->key.c_str(), cursor->key.size());
            const auto match = key_index.find(key);
            if (key_index.get_error() != FT_ERR_SUCCESS)
                use_index = FT_FALSE;
            else if (match != key_index.end())
                value = match->second;
        }
        if (!use_index)
        {
            const auto *const end = replacement.end();
            auto *const match = replacement.find(cursor->key);
            if (match != end)
                value = &match->value;
        }

        Pair<ft_string, kv_store_entry> prepared;
        if (value == ft_nullptr)
        {
            int32_t result;
            if constexpr (std::is_const<Entry>::value)
                result = prepared.key.initialize(cursor->key);
            else
                result = prepared.key.initialize(ft_move(cursor->key));
            if (result != FT_ERR_SUCCESS || prepared.value.initialize() != FT_ERR_SUCCESS)
                return (FT_ERR_INVALID_OPERATION);
            value = &prepared.value;
        }
        int64_t expiration_timestamp = 0;
        if (cursor->has_expiration == FT_TRUE)
        {
            expiration_timestamp = cursor->expiration_timestamp;
            next_expiration = storage_kv_earlier_expiration(next_expiration, expiration_timestamp);
        }
        if constexpr (std::is_const<Entry>::value)
        {
            if (value->set_value(cursor->value) != FT_ERR_SUCCESS
                || value->configure_expiration(cursor->has_expiration, expiration_timestamp) != FT_ERR_SUCCESS)
                return (FT_ERR_INVALID_OPERATION);
        }
        else if (value->commit_value(cursor->value, FT_TRUE, cursor->has_expiration,
                     expiration_timestamp) != FT_ERR_SUCCESS)
            return (FT_ERR_INVALID_OPERATION);
        if (value == &prepared.value)
        {
            // The local map has capacity for every input row. Its keys stay fixed until commit.
            auto &inserted = replacement.append_prepared_unlocked(prepared, storage_kv_relocate_entry);
            if (use_index)
            {
                const std::string_view key(inserted.key.c_str(), inserted.key.size());
                key_index.insert(key, &inserted.value);
                if (key_index.get_error() != FT_ERR_SUCCESS)
                    use_index = FT_FALSE;
            }
        }
        ++cursor;
        --remaining;
    }
    if (this->_data.move_from(replacement) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_OPERATION);
    this->_next_expiration = next_expiration;
    this->_metrics_set_operations = 0;
    this->_metrics_delete_operations = 0;
    this->_metrics_get_hits = 0;
    this->_metrics_get_misses = 0;
    this->_metrics_prune_operations = 0;
    this->_metrics_pruned_entries = 0;
    this->_metrics_total_prune_duration_ms = 0;
    this->_metrics_last_prune_duration_ms = 0;
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::import_snapshot(const ft_vector<kv_store_snapshot_entry> &entries)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::import_snapshot");
    ft_bool lock_acquired = FT_FALSE;
    int32_t lock_error;
    int32_t operation_error;

    lock_error = this->lock_store(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
    {
        this->unlock_store_guard(lock_acquired, lock_error);
        return (FT_ERR_INVALID_OPERATION);
    }
    if (this->apply_snapshot_locked(entries) != 0)
    {
        operation_error = FT_ERR_SUCCESS;
        this->unlock_store_guard(lock_acquired, operation_error);
        return (FT_ERR_INVALID_OPERATION);
    }
    this->unlock_store_guard(lock_acquired, FT_ERR_SUCCESS);
    return (FT_ERR_SUCCESS);
}

int32_t kv_store::start_background_compaction(int64_t interval_seconds)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::start_background_compaction");
    if (interval_seconds <= 0 || this->_mutex == ft_nullptr || this->_background_mutex == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    constexpr uint32_t MILLISECONDS_PER_SECOND = 1000U;
    uint32_t interval_milliseconds = UINT32_MAX;
    if (interval_seconds <= UINT32_MAX / MILLISECONDS_PER_SECOND)
        interval_milliseconds = static_cast<uint32_t>(interval_seconds) * MILLISECONDS_PER_SECOND;
    int32_t result = pt_recursive_mutex_lock_if_not_null(this->_background_mutex);
    if (result != FT_ERR_SUCCESS)
        return (result);
    result = this->start_background_thread_locked(interval_milliseconds);
    (void)pt_recursive_mutex_unlock_if_not_null(this->_background_mutex);
    return (result);
}

int32_t kv_store::stop_background_compaction()
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "kv_store::stop_background_compaction");
    int32_t result = pt_recursive_mutex_lock_if_not_null(this->_background_mutex);
    if (result != FT_ERR_SUCCESS)
        return (result);
    if (this->_background_wake != ft_nullptr)
    {
        result = this->_background_wake->count_down();
        if (result == FT_ERR_SUCCESS)
        {
            this->_background_thread.join();
            if (this->_background_thread.joinable())
                result = FT_ERR_INVALID_OPERATION;
            else
            {
                delete this->_background_wake;
                this->_background_wake = ft_nullptr;
            }
        }
    }
    (void)pt_recursive_mutex_unlock_if_not_null(this->_background_mutex);
    return (result);
}
