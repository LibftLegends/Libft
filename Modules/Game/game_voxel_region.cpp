#include "game_voxel_region.hpp"
#include "../Core/Basic/basic.hpp"
#include "../Memory/Buffer/buffer_endian.hpp"
#include "../Memory/CMA/CMA.hpp"
#include "../System/Compatebility/compatebility_internal.hpp"
#include "../Core/Errno/errno_internal.hpp"
#include "../IO/File/file_internal.hpp"
#include "../System/System_utils/system_utils.hpp"
#include <charconv>
#include <climits>
#include <cstdio>
#include <new>

#include "../Core/Basic/limits.hpp"
#include "../Concurrency/PThread/mutex.hpp"
#include "../Concurrency/PThread/recursive_mutex.hpp"
static constexpr uint32_t GAME_VOXEL_REGION_MAGIC = 0x474D5247U;
static constexpr uint32_t GAME_VOXEL_REGION_VERSION = 1U;
static constexpr ft_size_t GAME_VOXEL_REGION_HEADER_PREFIX_SIZE = 4U * sizeof(uint32_t);
static constexpr ft_size_t GAME_VOXEL_REGION_TABLE_ENTRY_SIZE = sizeof(uint64_t) + sizeof(uint32_t);
static constexpr ft_size_t GAME_VOXEL_REGION_HEADER_SIZE = GAME_VOXEL_REGION_HEADER_PREFIX_SIZE
    + GAME_VOXEL_REGION_TABLE_ENTRY_SIZE * GAME_VOXEL_REGION_CHUNK_COUNT;
static constexpr char GAME_VOXEL_REGION_FILE_PREFIX[] = "region_";
static constexpr char GAME_VOXEL_REGION_FILE_EXTENSION[] = ".dat";
static constexpr ft_size_t GAME_VOXEL_REGION_COORDINATE_DIGITS = sizeof("2147483648") - 1U;
static constexpr ft_size_t GAME_VOXEL_REGION_FILE_NAME_SIZE =
    sizeof(GAME_VOXEL_REGION_FILE_PREFIX) - 1U + 2U * (1U + GAME_VOXEL_REGION_COORDINATE_DIGITS)
    + sizeof(GAME_VOXEL_REGION_FILE_EXTENSION) - 1U;

thread_local int32_t game_voxel_region::_last_error = FT_ERR_SUCCESS;

typedef struct s_game_voxel_region_table_entry
{
    uint64_t offset;
    uint32_t size;
    uint16_t slot;
}   t_game_voxel_region_table_entry;

static int32_t game_voxel_floor_mod(int32_t value, int32_t divisor) noexcept
{
    int32_t result;

    result = value % divisor;
    if (result < 0)
        result += divisor;
    return (result);
}

int32_t game_voxel_region_start_coordinate(int32_t coordinate) noexcept
{
    int32_t remainder;

    remainder = game_voxel_floor_mod(coordinate,
        GAME_VOXEL_REGION_BLOCK_WIDTH);
    return (coordinate - remainder);
}

static char *game_voxel_format_signed_coordinate(char *target,
    int32_t coordinate) noexcept
{
    char sign = 'P';
    uint32_t absolute_value = static_cast<uint32_t>(coordinate);
    if (coordinate < 0)
    {
        sign = 'N';
        absolute_value = static_cast<uint32_t>(-static_cast<int64_t>(coordinate));
    }
    *target++ = sign;
    return (std::to_chars(target, target + GAME_VOXEL_REGION_COORDINATE_DIGITS,
        absolute_value).ptr);
}

static ft_size_t game_voxel_format_region_file_name(char *target,
    int32_t region_start_x, int32_t region_start_z) noexcept
{
    constexpr ft_size_t PREFIX_SIZE = sizeof(GAME_VOXEL_REGION_FILE_PREFIX) - 1U;
    constexpr ft_size_t EXTENSION_SIZE = sizeof(GAME_VOXEL_REGION_FILE_EXTENSION) - 1U;
    ft_memcpy_fixed<PREFIX_SIZE>(target, GAME_VOXEL_REGION_FILE_PREFIX);
    char *end = game_voxel_format_signed_coordinate(target + PREFIX_SIZE, region_start_x);
    end = game_voxel_format_signed_coordinate(end, region_start_z);
    ft_memcpy_fixed<EXTENSION_SIZE>(end, GAME_VOXEL_REGION_FILE_EXTENSION);
    return (static_cast<ft_size_t>(end - target) + EXTENSION_SIZE);
}

int32_t game_voxel_region_file_name_from_start(int32_t region_start_x,
    int32_t region_start_z, ft_string &file_name) noexcept
{
    if (file_name.is_initialised() == FT_FALSE)
    {
        const int32_t error_code = file_name.initialize();
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);
    }
    char formatted[GAME_VOXEL_REGION_FILE_NAME_SIZE];
    const ft_size_t length = game_voxel_format_region_file_name(formatted,
        region_start_x, region_start_z);
    return (file_name.assign(formatted, length));
}

int32_t game_voxel_region_file_name(int32_t world_x, int32_t world_z,
    ft_string &file_name) noexcept
{
    return (game_voxel_region_file_name_from_start(
        game_voxel_region_start_coordinate(world_x),
        game_voxel_region_start_coordinate(world_z), file_name));
}

static int32_t game_voxel_write_file(int32_t descriptor, const void *data,
    ft_size_t size) noexcept
{
    int32_t status;
    if (su_write_with_error(descriptor, data, size, &status) == static_cast<int64_t>(size))
        return (FT_ERR_SUCCESS);
    if (status == FT_ERR_SUCCESS)
        return (FT_ERR_IO);
    return (status);
}

static int32_t game_voxel_read_file(FILE *file, uint8_t *data, ft_size_t size) noexcept
{
    if (std::fread(data, 1U, FT_UINT64_TO_NATIVE_SIZE_CAST(size), file) != size)
        return (FT_ERR_IO);
    return (FT_ERR_SUCCESS);
}

static int32_t game_voxel_read_region_header(FILE *file, int32_t start_x,
    int32_t start_z, t_game_voxel_region_table_entry *table, uint16_t &entry_count) noexcept
{
    uint8_t bytes[GAME_VOXEL_REGION_HEADER_SIZE];
    if (game_voxel_read_file(file, bytes, sizeof(bytes)) != FT_ERR_SUCCESS)
        return (FT_ERR_IO);
    if (buffer_load_le<uint32_t>(bytes) != GAME_VOXEL_REGION_MAGIC
        || buffer_load_le<uint32_t>(bytes + 4U) != GAME_VOXEL_REGION_VERSION
        || buffer_load_le<uint32_t>(bytes + 8U) != static_cast<uint32_t>(start_x)
        || buffer_load_le<uint32_t>(bytes + 12U) != static_cast<uint32_t>(start_z))
        return (FT_ERR_IO);
    ft_size_t file_size;
    if (cmp_file_stream_size(file, &file_size) != FT_ERR_SUCCESS
        || file_size < GAME_VOXEL_REGION_HEADER_SIZE)
        return (FT_ERR_IO);
    entry_count = 0U;
    const uint8_t *entry = bytes + GAME_VOXEL_REGION_HEADER_PREFIX_SIZE;
    uint16_t slot = 0U;
    while (slot < GAME_VOXEL_REGION_CHUNK_COUNT)
    {
        const uint32_t size = buffer_load_le<uint32_t>(entry + sizeof(uint64_t));
        if (size != 0U)
        {
            const uint64_t offset = buffer_load_le<uint64_t>(entry);
            if (offset < GAME_VOXEL_REGION_HEADER_SIZE || offset > file_size
                || size > file_size - offset || offset > static_cast<uint64_t>(LONG_MAX))
                return (FT_ERR_IO);
            table[entry_count++] = {offset, size, slot};
        }
        entry += GAME_VOXEL_REGION_TABLE_ENTRY_SIZE;
        ++slot;
    }
    return (FT_ERR_SUCCESS);
}

int32_t game_voxel_region::set_error(int32_t error_code) noexcept
{
    game_voxel_region::_last_error = error_code;
    return (error_code);
}

game_voxel_region::game_voxel_region() noexcept
    : _chunks(), _storage_path(), _region_start_x(0), _region_start_z(0),
    _dirty(FT_FALSE), _initialised_state(FT_CLASS_STATE_UNINITIALISED)
{
    uint16_t slot;

    slot = 0;
    while (slot < GAME_VOXEL_REGION_CHUNK_COUNT)
    {
        this->_chunks[slot] = ft_nullptr;
        slot += 1;
    }
    this->set_error(FT_ERR_SUCCESS);
    return ;
}

game_voxel_region::~game_voxel_region() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        (void)this->destroy();
    return ;
}

int32_t game_voxel_region::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        errno_abort_lifecycle(this->_initialised_state,
            "game_voxel_region::initialize",
            "called while object is already initialised");
        return (FT_ERR_INVALID_STATE);
    }
    if (this->_storage_path.is_initialised() == FT_FALSE
        && this->_storage_path.initialize() != FT_ERR_SUCCESS)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (this->set_error(FT_ERR_NO_MEMORY));
    }
    this->_region_start_x = 0;
    this->_region_start_z = 0;
    this->_dirty = FT_FALSE;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (this->set_error(FT_ERR_SUCCESS));
}

int32_t game_voxel_region::initialize(int32_t world_x, int32_t world_z,
    const char *storage_path) noexcept
{
    int32_t error_code;

    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        error_code = this->destroy();
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);
    }
    error_code = this->initialize();
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    error_code = this->set_region_storage_path(storage_path);
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    this->_region_start_x = game_voxel_region_start_coordinate(world_x);
    this->_region_start_z = game_voxel_region_start_coordinate(world_z);
    return (this->set_error(FT_ERR_SUCCESS));
}

int32_t game_voxel_region::clear_chunks() noexcept
{
    uint16_t slot;
    int32_t first_error;
    int32_t destroy_error;

    first_error = FT_ERR_SUCCESS;
    slot = 0;
    while (slot < GAME_VOXEL_REGION_CHUNK_COUNT)
    {
        if (this->_chunks[slot] != ft_nullptr)
        {
            destroy_error = this->_chunks[slot]->destroy();
            if (first_error == FT_ERR_SUCCESS
                && destroy_error != FT_ERR_SUCCESS)
                first_error = destroy_error;
            delete this->_chunks[slot];
            this->_chunks[slot] = ft_nullptr;
        }
        slot += 1;
    }
    return (first_error);
}

int32_t game_voxel_region::destroy() noexcept
{
    int32_t error_code;

    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        this->set_error(FT_ERR_SUCCESS);
        return (FT_ERR_SUCCESS);
    }
    error_code = this->clear_chunks();
    if (this->_storage_path.is_initialised() == FT_TRUE)
        (void)this->_storage_path.clear();
    this->_region_start_x = 0;
    this->_region_start_z = 0;
    this->_dirty = FT_FALSE;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    if (error_code != FT_ERR_SUCCESS)
        return (this->set_error(error_code));
    return (this->set_error(FT_ERR_SUCCESS));
}

int32_t game_voxel_region::move(game_voxel_region &other) noexcept
{
    uint16_t slot;
    int32_t error_code;
    ft_string storage_path_copy;

    if (&other == this)
        return (this->set_error(FT_ERR_SUCCESS));
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
    {
        errno_abort_lifecycle(other._initialised_state,
            "game_voxel_region::move", "source object is uninitialised");
        return (this->set_error(FT_ERR_INVALID_STATE));
    }
    if (other._initialised_state == FT_CLASS_STATE_DESTROYED)
    {
        if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
            (void)this->destroy();
        this->_region_start_x = 0;
        this->_region_start_z = 0;
        this->_dirty = FT_FALSE;
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (this->set_error(FT_ERR_SUCCESS));
    }
    error_code = storage_path_copy.initialize(other._storage_path);
    if (error_code != FT_ERR_SUCCESS)
    {
        (void)storage_path_copy.destroy();
        if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
            (void)this->destroy();
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (this->set_error(error_code));
    }
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        (void)this->destroy();
    if (this->_storage_path.is_initialised() == FT_FALSE)
    {
        error_code = this->_storage_path.initialize();
        if (error_code != FT_ERR_SUCCESS)
        {
            (void)storage_path_copy.destroy();
            this->_initialised_state = FT_CLASS_STATE_DESTROYED;
            return (this->set_error(error_code));
        }
    }
    error_code = this->_storage_path.move(storage_path_copy);
    if (error_code != FT_ERR_SUCCESS)
    {
        (void)storage_path_copy.destroy();
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (error_code);
    }
    this->_region_start_x = other._region_start_x;
    this->_region_start_z = other._region_start_z;
    this->_dirty = other._dirty;
    slot = 0;
    while (slot < GAME_VOXEL_REGION_CHUNK_COUNT)
    {
        this->_chunks[slot] = other._chunks[slot];
        other._chunks[slot] = ft_nullptr;
        slot += 1;
    }
    other._dirty = FT_FALSE;
    other._initialised_state = FT_CLASS_STATE_DESTROYED;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (this->set_error(FT_ERR_SUCCESS));
}

int32_t game_voxel_region::set_region_storage_path(
    const char *storage_path) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "game_voxel_region::set_region_storage_path");
    if (storage_path == ft_nullptr)
        return (this->set_error(FT_ERR_INVALID_ARGUMENT));
    if (this->_storage_path.is_initialised() == FT_FALSE
        && this->_storage_path.initialize() != FT_ERR_SUCCESS)
        return (this->set_error(FT_ERR_NO_MEMORY));
    this->_storage_path = storage_path;
    if (this->_storage_path.get_error() != FT_ERR_SUCCESS)
        return (this->set_error(this->_storage_path.get_error()));
    return (this->set_error(FT_ERR_SUCCESS));
}

uint16_t game_voxel_region::chunk_slot_from_local(uint32_t local_chunk_x,
    uint32_t local_chunk_z) noexcept
{
    return (static_cast<uint16_t>(local_chunk_x
        + (local_chunk_z * GAME_VOXEL_REGION_CHUNKS_X)));
}

int32_t game_voxel_region::build_file_path(ft_string &file_path) const noexcept
{
    if (file_path.is_initialised() == FT_FALSE)
    {
        const int32_t error_code = file_path.initialize();
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);
    }
    char suffix[1U + GAME_VOXEL_REGION_FILE_NAME_SIZE];
    char *file_name = suffix;
    const ft_size_t storage_path_length = this->_storage_path.size();
    if (storage_path_length != 0U && this->_storage_path[storage_path_length - 1U] != '/')
        *file_name++ = '/';
    const ft_size_t file_name_length = game_voxel_format_region_file_name(file_name,
        this->_region_start_x, this->_region_start_z);
    const int32_t error_code = file_path.assign(this->_storage_path);
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    return (file_path.append(suffix, static_cast<ft_size_t>(file_name - suffix)
        + file_name_length));
}

int32_t game_voxel_region::ensure_chunk(uint16_t slot,
    game_voxel_chunk **chunk_out) noexcept
{
    int32_t error_code;

    if (slot >= GAME_VOXEL_REGION_CHUNK_COUNT || chunk_out == ft_nullptr)
        return (this->set_error(FT_ERR_INVALID_ARGUMENT));
    if (this->_chunks[slot] == ft_nullptr)
    {
        this->_chunks[slot] = new (std::nothrow) game_voxel_chunk();
        if (this->_chunks[slot] == ft_nullptr)
            return (this->set_error(FT_ERR_NO_MEMORY));
        error_code = this->_chunks[slot]->initialize();
        if (error_code != FT_ERR_SUCCESS)
        {
            delete this->_chunks[slot];
            this->_chunks[slot] = ft_nullptr;
            return (this->set_error(error_code));
        }
    }
    *chunk_out = this->_chunks[slot];
    return (this->set_error(FT_ERR_SUCCESS));
}

int32_t game_voxel_region::load_region(int32_t world_x,
    int32_t world_z) noexcept
{
    ft_string file_path;
    FILE *file;
    t_game_voxel_region_table_entry table[GAME_VOXEL_REGION_CHUNK_COUNT];
    uint16_t entry_count;
    int32_t error_code;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "game_voxel_region::load_region");
    error_code = this->clear_chunks();
    if (error_code != FT_ERR_SUCCESS)
        return (this->set_error(error_code));
    this->_region_start_x = game_voxel_region_start_coordinate(world_x);
    this->_region_start_z = game_voxel_region_start_coordinate(world_z);
    error_code = file_path.initialize();
    if (error_code != FT_ERR_SUCCESS)
        return (this->set_error(error_code));
    error_code = this->build_file_path(file_path);
    if (error_code != FT_ERR_SUCCESS)
    {
        (void)file_path.destroy();
        return (this->set_error(error_code));
    }
    file = std::fopen(file_path.c_str(), "rb");
    (void)file_path.destroy();
    if (file == ft_nullptr)
    {
        this->_dirty = FT_FALSE;
        return (this->set_error(FT_ERR_SUCCESS));
    }
    error_code = game_voxel_read_region_header(file, this->_region_start_x,
        this->_region_start_z, table, entry_count);
    if (error_code != FT_ERR_SUCCESS)
    {
        (void)std::fclose(file);
        (void)this->clear_chunks();
        return (this->set_error(FT_ERR_IO));
    }
    uint64_t current_position = GAME_VOXEL_REGION_HEADER_SIZE;
    uint8_t *payload = ft_nullptr;
    ft_size_t payload_capacity = 0U;
    uint16_t index = 0U;
    while (index < entry_count)
    {
        const t_game_voxel_region_table_entry &entry = table[index++];
        const ft_size_t size = entry.size;
        if (entry.offset != current_position && std::fseek(file,
                static_cast<decltype(std::ftell(file))>(entry.offset), SEEK_SET) != 0)
        {
            error_code = FT_ERR_IO;
            break ;
        }
        if (size > payload_capacity)
        {
            cma_free(payload);
            payload = static_cast<uint8_t *>(cma_malloc(size));
            if (payload == ft_nullptr)
            {
                error_code = FT_ERR_NO_MEMORY;
                break ;
            }
            payload_capacity = size;
        }
        error_code = game_voxel_read_file(file, payload, size);
        if (error_code != FT_ERR_SUCCESS)
            break ;
        game_voxel_chunk *chunk = new (std::nothrow) game_voxel_chunk();
        if (chunk == ft_nullptr)
        {
            error_code = FT_ERR_NO_MEMORY;
            break ;
        }
        // The slot stays empty until the newly constructed chunk is decoded.
        error_code = chunk->initialize_from_serialized_view(payload, size);
        if (error_code != FT_ERR_SUCCESS)
        {
            delete chunk;
            break ;
        }
        this->_chunks[entry.slot] = chunk;
        current_position = entry.offset + size;
    }
    cma_free(payload);
    if (std::fclose(file) != 0 && error_code == FT_ERR_SUCCESS)
        error_code = FT_ERR_IO;
    if (error_code != FT_ERR_SUCCESS)
    {
        (void)this->clear_chunks();
        return (this->set_error(error_code));
    }
    this->_dirty = FT_FALSE;
    return (this->set_error(FT_ERR_SUCCESS));
}

struct s_game_voxel_region_save_context
{
    game_voxel_chunk *const *chunks;
    int32_t start_x;
    int32_t start_z;
    ft_bool started;
};

int32_t game_voxel_region::stage_region(int32_t descriptor, void *context) noexcept
{
    auto *region = static_cast<s_game_voxel_region_save_context *>(context);
    region->started = FT_TRUE;
    constexpr off_t payload_start = static_cast<off_t>(GAME_VOXEL_REGION_HEADER_SIZE);
    if (su_lseek(descriptor, payload_start, SEEK_SET) != payload_start)
        return (FT_ERR_IO);
    ft_byte_buffer payload;
    int32_t status = payload.initialize();
    if (status != FT_ERR_SUCCESS)
        return (status);
    uint8_t header[GAME_VOXEL_REGION_HEADER_SIZE]{};
    buffer_store_le(header, GAME_VOXEL_REGION_MAGIC);
    buffer_store_le(header + 4U, GAME_VOXEL_REGION_VERSION);
    buffer_store_le(header + 8U, static_cast<uint32_t>(region->start_x));
    buffer_store_le(header + 12U, static_cast<uint32_t>(region->start_z));
    uint64_t offset = GAME_VOXEL_REGION_HEADER_SIZE;
    uint16_t slot = 0U;
    while (slot < GAME_VOXEL_REGION_CHUNK_COUNT)
    {
        if (region->chunks[slot] != ft_nullptr)
        {
            status = payload.clear();
            if (status == FT_ERR_SUCCESS)
                status = region->chunks[slot]->serialize_locked(payload);
            if (status != FT_ERR_SUCCESS)
                return (status);
            const ft_size_t size = payload.size();
            if (size > UINT32_MAX)
                return (FT_ERR_OUT_OF_RANGE);
            status = game_voxel_write_file(descriptor, payload.data(), size);
            if (status != FT_ERR_SUCCESS)
                return (status);
            uint8_t *entry = header + GAME_VOXEL_REGION_HEADER_PREFIX_SIZE
                + slot * GAME_VOXEL_REGION_TABLE_ENTRY_SIZE;
            buffer_store_le(entry, offset);
            buffer_store_le(entry + sizeof(uint64_t), static_cast<uint32_t>(size));
            offset += size;
        }
        ++slot;
    }
    if (su_lseek(descriptor, 0, SEEK_SET) != 0)
        return (FT_ERR_IO);
    return (game_voxel_write_file(descriptor, header, sizeof(header)));
}

int32_t game_voxel_region::save_region() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "game_voxel_region::save_region");
    ft_string file_path;
    int32_t status = file_path.initialize();
    if (status == FT_ERR_SUCCESS)
        status = this->build_file_path(file_path);
    if (status != FT_ERR_SUCCESS)
        return (this->set_error(status));

    s_game_voxel_region_save_context context{
        this->_chunks, this->_region_start_x, this->_region_start_z, FT_FALSE};
    status = file_replace_stream(file_path.c_str(), FT_FALSE, stage_region, &context);
    if (status != FT_ERR_SUCCESS)
    {
        if (context.started == FT_FALSE && status != FT_ERR_NO_MEMORY)
            return (this->set_error(FT_ERR_FILE_OPEN_FAILED));
        return (this->set_error(status));
    }

    uint16_t slot = 0U;
    while (slot < GAME_VOXEL_REGION_CHUNK_COUNT)
    {
        if (this->_chunks[slot] != ft_nullptr)
            this->_chunks[slot]->clear_dirty();
        ++slot;
    }
    this->_dirty = FT_FALSE;
    return (this->set_error(FT_ERR_SUCCESS));
}

int32_t game_voxel_region::load_chunk(int32_t world_chunk_x,
    int32_t world_chunk_z, game_voxel_chunk **chunk_out) noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
            "game_voxel_region::load_chunk");
    if (chunk_out == ft_nullptr)
        return (this->set_error(FT_ERR_INVALID_ARGUMENT));
    const uint32_t local_chunk_x = static_cast<uint32_t>(world_chunk_x)
        - static_cast<uint32_t>(this->_region_start_x / GAME_VOXEL_CHUNK_WIDTH);
    const uint32_t local_chunk_z = static_cast<uint32_t>(world_chunk_z)
        - static_cast<uint32_t>(this->_region_start_z / GAME_VOXEL_CHUNK_DEPTH);
    if (local_chunk_x >= GAME_VOXEL_REGION_CHUNKS_X
        || local_chunk_z >= GAME_VOXEL_REGION_CHUNKS_Z)
        return (this->set_error(FT_ERR_OUT_OF_RANGE));
    return (this->ensure_chunk(this->chunk_slot_from_local(local_chunk_x,
            local_chunk_z), chunk_out));
}

int32_t game_voxel_region::save_chunk(int32_t world_chunk_x,
    int32_t world_chunk_z, const game_voxel_chunk &chunk) noexcept
{
    game_voxel_chunk *destination;
    game_voxel_chunk staged;
    int32_t error_code;

    error_code = this->load_chunk(world_chunk_x, world_chunk_z, &destination);
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    error_code = staged.initialize(chunk);
    if (error_code != FT_ERR_SUCCESS)
        return (this->set_error(error_code));
    if (staged._initialised_state != FT_CLASS_STATE_INITIALISED)
        return (this->set_error(FT_ERR_INVALID_STATE));
    // Match the persistent snapshot: dirty state and request replay are transient.
    staged._dirty = FT_FALSE;
    staged._last_request_valid = FT_FALSE;
    error_code = destination->move(staged);
    if (error_code != FT_ERR_SUCCESS)
        return (this->set_error(error_code));
    this->_dirty = FT_TRUE;
    return (this->set_error(FT_ERR_SUCCESS));
}

int32_t game_voxel_region::read_block(int32_t world_x, int32_t world_y,
    int32_t world_z, uint32_t *block_id) const noexcept
{

    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
            "game_voxel_region::read_block");
    if (block_id == ft_nullptr)
        return (game_voxel_region::set_error(FT_ERR_INVALID_ARGUMENT));
    if (static_cast<uint32_t>(world_y) >= GAME_VOXEL_CHUNK_HEIGHT)
        return (game_voxel_region::set_error(FT_ERR_OUT_OF_RANGE));
    const uint32_t local_x = static_cast<uint32_t>(world_x)
        - static_cast<uint32_t>(this->_region_start_x);
    const uint32_t local_z = static_cast<uint32_t>(world_z)
        - static_cast<uint32_t>(this->_region_start_z);
    if (local_x >= GAME_VOXEL_REGION_BLOCK_WIDTH
        || local_z >= GAME_VOXEL_REGION_BLOCK_WIDTH)
        return (game_voxel_region::set_error(FT_ERR_OUT_OF_RANGE));
    const uint16_t slot = game_voxel_region::chunk_slot_from_local(
        local_x / GAME_VOXEL_CHUNK_WIDTH, local_z / GAME_VOXEL_CHUNK_DEPTH);
    const game_voxel_chunk *chunk = this->_chunks[slot];
    if (chunk == ft_nullptr)
    {
        *block_id = GAME_VOXEL_AIR_BLOCK;
        return (game_voxel_region::set_error(FT_ERR_SUCCESS));
    }
    return (this->set_error(chunk->read_block(
            static_cast<int32_t>(local_x % GAME_VOXEL_CHUNK_WIDTH), world_y,
            static_cast<int32_t>(local_z % GAME_VOXEL_CHUNK_DEPTH), block_id)));
}

int32_t game_voxel_region::write_block(int32_t world_x, int32_t world_y,
    int32_t world_z, uint32_t block_id) noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
            "game_voxel_region::write_block");
    if (static_cast<uint32_t>(world_y) >= GAME_VOXEL_CHUNK_HEIGHT)
        return (this->set_error(FT_ERR_OUT_OF_RANGE));
    const uint32_t local_x = static_cast<uint32_t>(world_x)
        - static_cast<uint32_t>(this->_region_start_x);
    const uint32_t local_z = static_cast<uint32_t>(world_z)
        - static_cast<uint32_t>(this->_region_start_z);
    if (local_x >= GAME_VOXEL_REGION_BLOCK_WIDTH
        || local_z >= GAME_VOXEL_REGION_BLOCK_WIDTH)
        return (this->set_error(FT_ERR_OUT_OF_RANGE));
    const uint16_t slot = game_voxel_region::chunk_slot_from_local(
        local_x / GAME_VOXEL_CHUNK_WIDTH, local_z / GAME_VOXEL_CHUNK_DEPTH);
    game_voxel_chunk *chunk = this->_chunks[slot];
    if (chunk == ft_nullptr)
    {
        if (block_id == GAME_VOXEL_AIR_BLOCK)
            return (this->set_error(FT_ERR_SUCCESS));
        const int32_t error_code = this->ensure_chunk(slot, &chunk);
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);
    }
    game_block_edit_op edit;
    edit.world_x = world_x;
    edit.world_y = world_y;
    edit.world_z = world_z;
    edit.block_type = block_id;
    edit.tick = 0U;
    const int32_t error_code = chunk->apply_block_edit(
        static_cast<int32_t>(local_x % GAME_VOXEL_CHUNK_WIDTH), world_y,
        static_cast<int32_t>(local_z % GAME_VOXEL_CHUNK_DEPTH), edit);
    if (error_code != FT_ERR_SUCCESS)
        return (this->set_error(error_code));
    this->_dirty = FT_TRUE;
    return (this->set_error(FT_ERR_SUCCESS));
}

int32_t game_voxel_region::write_generated_block(int32_t world_x,
    int32_t world_y, int32_t world_z, uint32_t block_id) noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
            "game_voxel_region::write_generated_block");
    if (static_cast<uint32_t>(world_y) >= GAME_VOXEL_CHUNK_HEIGHT)
        return (this->set_error(FT_ERR_OUT_OF_RANGE));
    const uint32_t local_x = static_cast<uint32_t>(world_x)
        - static_cast<uint32_t>(this->_region_start_x);
    const uint32_t local_z = static_cast<uint32_t>(world_z)
        - static_cast<uint32_t>(this->_region_start_z);
    if (local_x >= GAME_VOXEL_REGION_BLOCK_WIDTH
        || local_z >= GAME_VOXEL_REGION_BLOCK_WIDTH)
        return (this->set_error(FT_ERR_OUT_OF_RANGE));
    const uint16_t slot = game_voxel_region::chunk_slot_from_local(
        local_x / GAME_VOXEL_CHUNK_WIDTH, local_z / GAME_VOXEL_CHUNK_DEPTH);
    game_voxel_chunk *chunk = this->_chunks[slot];
    if (chunk == ft_nullptr)
    {
        if (block_id == GAME_VOXEL_AIR_BLOCK)
            return (this->set_error(FT_ERR_SUCCESS));
        const int32_t error_code = this->ensure_chunk(slot, &chunk);
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);
    }
    const int32_t error_code = chunk->write_generated_block(
        static_cast<int32_t>(local_x % GAME_VOXEL_CHUNK_WIDTH), world_y,
        static_cast<int32_t>(local_z % GAME_VOXEL_CHUNK_DEPTH), block_id);
    if (error_code != FT_ERR_SUCCESS)
        return (this->set_error(error_code));
    this->_dirty = FT_TRUE;
    return (this->set_error(FT_ERR_SUCCESS));
}

ft_bool game_voxel_region::has_chunk(int32_t world_chunk_x,
    int32_t world_chunk_z) const noexcept
{
    return (this->is_chunk_loaded(world_chunk_x, world_chunk_z));
}

ft_bool game_voxel_region::is_chunk_loaded(int32_t world_chunk_x,
    int32_t world_chunk_z) const noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_FALSE);
    const uint32_t local_chunk_x = static_cast<uint32_t>(world_chunk_x)
        - static_cast<uint32_t>(this->_region_start_x / GAME_VOXEL_CHUNK_WIDTH);
    const uint32_t local_chunk_z = static_cast<uint32_t>(world_chunk_z)
        - static_cast<uint32_t>(this->_region_start_z / GAME_VOXEL_CHUNK_DEPTH);
    if (local_chunk_x >= GAME_VOXEL_REGION_CHUNKS_X
        || local_chunk_z >= GAME_VOXEL_REGION_CHUNKS_Z)
        return (FT_FALSE);
    if (this->_chunks[this->chunk_slot_from_local(local_chunk_x,
            local_chunk_z)] == ft_nullptr)
        return (FT_FALSE);
    return (FT_TRUE);
}

ft_bool game_voxel_region::is_chunk_visible(int32_t world_chunk_x,
    int32_t world_chunk_z, const geometry_frustum &frustum) const noexcept
{
    geometry_aabb3 chunk_box;
    if (this->is_chunk_loaded(world_chunk_x, world_chunk_z) == FT_FALSE)
        return (FT_FALSE);
    const double chunk_origin_x = static_cast<double>(world_chunk_x) * GAME_VOXEL_CHUNK_WIDTH;
    const double chunk_origin_z = static_cast<double>(world_chunk_z) * GAME_VOXEL_CHUNK_DEPTH;
    if (chunk_box.minimum.initialize(chunk_origin_x, 0.0, chunk_origin_z) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    if (chunk_box.maximum.initialize(chunk_origin_x + GAME_VOXEL_CHUNK_WIDTH,
            GAME_VOXEL_CHUNK_HEIGHT, chunk_origin_z + GAME_VOXEL_CHUNK_DEPTH) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    return (geometry_frustum_intersect_aabb3(frustum, chunk_box));
}

int32_t game_voxel_region::get_region_start_x() const noexcept
{
    return (this->_region_start_x);
}

int32_t game_voxel_region::get_region_start_z() const noexcept
{
    return (this->_region_start_z);
}

int32_t game_voxel_region::get_error() const noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
            "game_voxel_region::get_error");
    return (game_voxel_region::_last_error);
}

const char *game_voxel_region::get_error_str() const noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
            "game_voxel_region::get_error_str");
    return (ft_strerror(game_voxel_region::_last_error));
}
