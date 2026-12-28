#include "errno.hpp"
#include "../../System/Compatebility/compatebility_internal.hpp"
#include "../Basic/class_nullptr.hpp"

typedef struct s_ft_error_string
{
    int32_t error_code;
    const char *error_message;
}   t_ft_error_string;

static constexpr int32_t FIRST_DENSE_ERROR = FT_ERR_SSL_SYSCALL_ERROR;
static constexpr int32_t LAST_DENSE_ERROR = FT_ERR_RWLOCK_READER_CAPACITY;

static constexpr t_ft_error_string DENSE_ERROR_STRINGS[] =
{
    {FT_ERR_SUCCESS, "Success"},
    {FT_ERR_NO_MEMORY, "Memory allocation failed"},
    {FT_ERR_FILE_OPEN_FAILED, "File open failed"},
    {FT_ERR_INVALID_ARGUMENT, "Invalid argument"},
    {FT_ERR_INVALID_POINTER, "Invalid pointer"},
    {FT_ERR_INVALID_HANDLE, "Invalid handle"},
    {FT_ERR_INVALID_OPERATION, "Invalid operation"},
    {FT_ERR_INVALID_STATE, "Invalid state"},
    {FT_ERR_NOT_FOUND, "Object not found"},
    {FT_ERR_ALREADY_EXISTS, "Resource already exists"},
    {FT_ERR_OUT_OF_RANGE, "Index out of range"},
    {FT_ERR_EMPTY, "Container is empty"},
    {FT_ERR_FULL, "Container is full"},
    {FT_ERR_IO, "I/O error"},
    {FT_ERR_SYSTEM, "System error encountered"},
    {FT_ERR_OVERLAP, "Memory regions overlap"},
    {FT_ERR_TERMINATED, "Operation terminated"},
    {FT_ERR_INTERNAL, "Internal error"},
    {FT_ERR_CONFIGURATION, "Invalid configuration"},
    {FT_ERR_UNSUPPORTED_TYPE, "Unsupported type"},
    {FT_ERR_ALREADY_INITIALISED, "Already initialised"},
    {FT_ERR_INITIALIZATION_FAILED, "Initialization failed"},
    {FT_ERR_END_OF_FILE, "End of file reached"},
    {FT_ERR_DIVIDE_BY_ZERO, "Division by zero"},
    {FT_ERR_BROKEN_PROMISE, "Associated promise was destroyed"},
    {FT_ERR_SOCKET_CREATION_FAILED, "Failed to create socket"},
    {FT_ERR_SOCKET_BIND_FAILED, "Failed to bind socket"},
    {FT_ERR_SOCKET_LISTEN_FAILED, "Failed to listen on socket"},
    {FT_ERR_SOCKET_CONNECT_FAILED, "Failed to connect to server"},
    {FT_ERR_NETWORK_CONNECT_FAILED, "Network connection failed"},
    {FT_ERR_INVALID_IP_FORMAT, "Invalid IP address format"},
    {FT_ERR_SOCKET_ACCEPT_FAILED, "Failed to accept connection"},
    {FT_ERR_SOCKET_SEND_FAILED, "Failed to send data through socket"},
    {FT_ERR_SOCKET_RECEIVE_FAILED, "Failed to receive data from socket"},
    {FT_ERR_SOCKET_CLOSE_FAILED, "Failed to close socket"},
    {FT_ERR_SOCKET_JOIN_GROUP_FAILED, "Socket: Join multicast group failed"},
    {FT_ERR_SOCKET_RESOLVE_FAILED, "Failed to resolve host name"},
    {FT_ERR_SOCKET_RESOLVE_BAD_FLAGS, "Invalid flags provided to resolver"},
    {FT_ERR_SOCKET_RESOLVE_AGAIN, "Temporary failure in name resolution"},
    {FT_ERR_SOCKET_RESOLVE_FAIL, "Non-recoverable failure in name resolution"},
    {FT_ERR_SOCKET_RESOLVE_FAMILY, "Address family not supported for name"},
    {FT_ERR_SOCKET_RESOLVE_SOCKTYPE, "Socket type not supported for requested address"},
    {FT_ERR_SOCKET_RESOLVE_SERVICE, "Service not supported for socket type"},
    {FT_ERR_SOCKET_RESOLVE_MEMORY, "Memory allocation failure during name resolution"},
    {FT_ERR_SOCKET_RESOLVE_NO_NAME, "Name or service not known"},
    {FT_ERR_SOCKET_RESOLVE_OVERFLOW, "Resolver result too large"},
    {FT_ERR_GAME_GENERAL_ERROR, "General Ingame Error"},
    {FT_ERR_GAME_INVALID_MOVE, "Invalid Move"},
    {FT_ERR_THREAD_BUSY, "Thread is currently busy"},
    {FT_ERR_MUTEX_NOT_OWNER, "Thread is not the owner of the mutex"},
    {FT_ERR_MUTEX_ALREADY_LOCKED, "Mutex already locked"},
    {FT_ERR_SSL_WANT_READ, "SSL wants to read"},
    {FT_ERR_SSL_WANT_WRITE, "SSL wants to write"},
    {FT_ERR_SSL_ZERO_RETURN, "SSL connection closed"},
    {FT_ERR_BITSET_NO_MEMORY, "Bitset memory allocation failed"},
    {FT_ERR_PRIORITY_QUEUE_EMPTY, "Priority queue is empty"},
    {FT_ERR_PRIORITY_QUEUE_NO_MEMORY, "Priority queue memory allocation failed"},
    {FT_ERR_CRYPTO_INVALID_PADDING, "Invalid cryptographic padding"},
    {FT_ERR_DATABASE_UNAVAILABLE, "Database unavailable"},
    {FT_ERR_TIMEOUT, "Operation timed out"},
    {FT_ERR_SYS_NO_MEMORY, "System memory allocation failed"},
    {FT_ERR_SYS_INVALID_STATE, "Invalid internal state"},
    {FT_ERR_SYS_MUTEX_LOCK_FAILED, "Mutex lock failed"},
    {FT_ERR_SYS_MUTEX_ALREADY_LOCKED, "Mutex already locked"},
    {FT_ERR_SYS_MUTEX_NOT_OWNER, "Thread is not the owner of the mutex"},
    {FT_ERR_SYS_MUTEX_UNLOCK_FAILED, "Mutex unlock failed"},
    {FT_ERR_SYS_INTERNAL, "Internal system error"},
    {FT_ERR_NOT_INITIALISED, "Object not initialised"},
    {FT_ERR_PERMISSION_DENIED, "Permission denied"},
    {FT_ERR_NOT_DIRECTORY, "Not a directory"},
    {FT_ERR_IS_DIRECTORY, "Is a directory"},
    {FT_ERR_PATH_TOO_LONG, "Path too long"},
    {FT_ERR_INVALID_PATH, "Invalid path"},
    {FT_ERR_DISK_FULL, "Disk full"},
    {FT_ERR_RWLOCK_READER_CAPACITY, "RW-lock reader ownership capacity reached"},
    {FT_ERR_SSL_SYSCALL_ERROR, "SSL system call error"}
};

struct errno_message_table
{
    const char *messages[LAST_DENSE_ERROR - FIRST_DENSE_ERROR + 1];
};

static constexpr errno_message_table errno_make_message_table()
{
    errno_message_table table{};
    ft_size_t error_index = 0U;
    while (error_index < sizeof(DENSE_ERROR_STRINGS) / sizeof(DENSE_ERROR_STRINGS[0]))
    {
        const t_ft_error_string &entry = DENSE_ERROR_STRINGS[error_index++];
        table.messages[entry.error_code - FIRST_DENSE_ERROR] = entry.error_message;
    }
    return (table);
}

static constexpr errno_message_table DENSE_ERROR_MESSAGES = errno_make_message_table();

static const char *ft_find_custom_error(int32_t error_code)
{
    if (error_code >= FIRST_DENSE_ERROR && error_code <= LAST_DENSE_ERROR)
        return (DENSE_ERROR_MESSAGES.messages[error_code - FIRST_DENSE_ERROR]);
    if (error_code == FT_ERR_HTTP_PROTOCOL_MISMATCH)
        return ("HTTP protocol mismatch");
    if (error_code == FT_ERR_API_CIRCUIT_OPEN)
        return ("API circuit breaker is open");
    return (ft_nullptr);
}

const char* ft_strerror(int32_t error_code)
{
    const char *custom_message;
    const char *system_message;
    const char *error_message;

    custom_message = ft_find_custom_error(error_code);
    if (custom_message != ft_nullptr)
        error_message = custom_message;
    else
    {
        system_message = cmp_system_strerror(error_code);
        if (system_message != ft_nullptr)
            error_message = system_message;
        else
            error_message = "Unrecognized error code";
    }
    return (error_message);
}
