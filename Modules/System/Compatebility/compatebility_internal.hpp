#ifndef COMPATEBILITY_INTERNAL_HPP
#define COMPATEBILITY_INTERNAL_HPP


#ifndef LIBFT_INTERNAL_HEADERS
# error "This is a libft internal header. Define LIBFT_INTERNAL_HEADERS only when building libft internals."
#endif
#include "../../Core/Basic/basic.hpp"
#include "../../IO/File/open_dir.hpp"
#include "../../IO/File/file_utils.hpp"
#include "../Time/time.hpp"
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <pthread.h>
#include "../../Concurrency/PThread/mutex.hpp"
#include <sys/types.h>
#include <ctime>

#if defined(_WIN32) || defined(_WIN64)
# include <BaseTsd.h>
# include <sys/stat.h>
# include <winsock2.h>
# include <windows.h>
# include <ws2tcpip.h>
# define CMP_SHUTDOWN_SEND_MODE SD_SEND
# ifndef _TIMEVAL_DEFINED
struct timeval
{
    int64_t tv_sec;
    int64_t tv_usec;
};
#  define _TIMEVAL_DEFINED
# endif
# ifndef O_DIRECTORY
#  define O_DIRECTORY 0
# endif
struct file_dir
{
    intptr_t file_descriptor;
    WIN32_FIND_DATAA w_find_data;
    ft_bool first_read;
    pt_mutex mutex;
    ft_bool mutex_initialised;
    file_dirent entry;
    ft_bool closed;
};
HANDLE cmp_retrieve_handle(int32_t file_descriptor);
# ifdef LIBFT_TEST_BUILD
void cmp_force_rng_windows_acquire_failure(uint32_t last_error);
void cmp_force_rng_windows_generate_failure(uint32_t last_error);
void cmp_force_rng_windows_release_failure(uint32_t last_error);
void cmp_clear_force_rng_windows_failures(void);
# endif
off_t cmp_lseek(int32_t file_descriptor, off_t offset, int32_t whence);
int32_t cmp_open(const char *path_name);
int32_t cmp_open(const char *path_name, int32_t flags);
int32_t cmp_open(const char *path_name, int32_t flags, int32_t mode);
#else
# include <fcntl.h>
# include <unistd.h>
# include <arpa/inet.h>
# include <netinet/in.h>
# include <sys/socket.h>
# include <sys/stat.h>
# include <sys/time.h>
# define CMP_SHUTDOWN_SEND_MODE SHUT_WR
struct file_dir
{
    intptr_t file_descriptor;
    char *buffer;
    ft_size_t buffer_size;
    int64_t buffer_used;
    ft_size_t buffer_offset;
    pt_mutex mutex;
    ft_bool mutex_initialised;
    file_dirent entry;
    ft_bool closed;
};
int32_t cmp_open(const char *path_name);
int32_t cmp_open(const char *path_name, int32_t flags);
int32_t cmp_open(const char *path_name, int32_t flags, mode_t mode);
#endif
int32_t cmp_read(int32_t file_descriptor, void *buffer, ft_size_t count,
    int64_t *bytes_read_out);
int32_t cmp_write(int32_t file_descriptor, const void *buffer, ft_size_t count,
    int64_t *bytes_written_out);
// Return the CRT errno for syscall failures, or zero for local validation errors.
int32_t cmp_read(int32_t file_descriptor, void *buffer, ft_size_t count,
    int64_t *bytes_read_out, int32_t *system_error_out);
int32_t cmp_write(int32_t file_descriptor, const void *buffer, ft_size_t count,
    int64_t *bytes_written_out, int32_t *system_error_out);
int32_t cmp_get_last_open_error(void);
int32_t cmp_get_last_open_error_code(void);
off_t cmp_lseek(int32_t file_descriptor, off_t offset, int32_t whence);
int32_t cmp_close(int32_t file_descriptor);
void cmp_initialize_standard_file_descriptors();

file_dir *cmp_dir_open(const char *directory_path, int32_t *error_code_out);
file_dirent *cmp_dir_read(file_dir *directory_stream, int32_t *error_code_out);
file_type cmp_dir_entry_type(const file_dirent &entry) noexcept;
int32_t cmp_dir_close(file_dir *directory_stream, int32_t *error_code_out);
int32_t cmp_directory_exists(const char *path, int32_t *exists_out,
    int32_t *error_code_out);
char cmp_path_separator(void);
void cmp_normalize_slashes(char *data);
int32_t cmp_translate_path_to_native(const char *path, char **output_path);
int32_t cmp_translate_path_to_portable(const char *path, char **output_path);
int32_t cmp_get_temp_directory(char **output_path);
ft_bool cmp_path_equal(const char *path_left, const char *path_right) noexcept;
int32_t cmp_file_error_to_errno(int32_t system_error) noexcept;
int32_t cmp_file_exists(const char *path, int32_t *exists_out,
    int32_t *error_code_out);
int32_t cmp_file_delete(const char *path, int32_t *error_code_out);
int32_t cmp_file_replace_atomic(const char *source_path, const char *destination_path);
int32_t cmp_file_move(const char *source_path, const char *destination_path, int32_t *error_code_out);
int32_t cmp_file_copy(const char *source_path, const char *destination_path, int32_t *error_code_out);
int32_t cmp_file_create_directory(const char *path, mode_t mode, int32_t *error_code_out);
int32_t cmp_file_remove_directory(const char *path) noexcept;
int32_t cmp_file_get_type(const char *path, file_type *type_out, int32_t *error_code_out);
struct cmp_file_metadata
{
    file_type type;
    ft_size_t size;
    mode_t permissions;
    int32_t details_error;
};
int32_t cmp_file_read_metadata(const char *path, cmp_file_metadata &metadata);
int32_t cmp_file_get_size(const char *path, ft_size_t *size_out, int32_t *error_code_out);
// Query the open file without changing the stream position.
int32_t cmp_prepare_file_copy_destination(int32_t source, int32_t destination,
    ft_bool &regular_file_pair) noexcept;
int32_t cmp_file_descriptor_size(int32_t descriptor, ft_size_t *size_out) noexcept;
int32_t cmp_file_stream_size(FILE *stream, ft_size_t *size_out) noexcept;
int32_t cmp_file_stream_seek_absolute(FILE *stream, ft_size_t position) noexcept;
int64_t cmp_file_seek(int32_t file_descriptor, int64_t offset, int32_t origin) noexcept;
int32_t cmp_file_get_size_and_mtime(const char *path, ft_size_t *size_out,
    t_time *modification_time_out, int32_t *error_code_out);
int32_t cmp_file_get_modification_time(const char *path, t_time *modification_time_out,
    int32_t *error_code_out);
int32_t cmp_file_get_permissions(const char *path, mode_t *mode_out, int32_t *error_code_out);
int32_t cmp_file_set_permissions(const char *path, int32_t owner_permissions,
    int32_t group_permissions, int32_t other_permissions, int32_t *error_code_out);
int32_t cmp_file_sync(int32_t file_descriptor, int32_t *error_code_out);
int32_t cmp_file_sync_directory(const char *path, int32_t *error_code_out);
#if defined(LIBFT_TEST_BUILD)
void cmp_test_set_file_sync_failure(int32_t error_code);
void cmp_test_set_directory_sync_failure(int32_t error_code);
void cmp_test_clear_sync_failures(void);
#endif
int32_t cmp_path_canonical(const char *path, char **output_path);
int32_t cmp_storage_write_memory_mapped_descriptor(int32_t descriptor,
    const char *buffer, ft_size_t length);
typedef int32_t (*cmp_storage_read_mapped_callback)(const char *data,
    ft_size_t length, void *context);
int32_t cmp_storage_read_memory_mapped_file(const char *location,
    cmp_storage_read_mapped_callback read_mapping, void *context);

int32_t cmp_thread_equal(pthread_t thread1, pthread_t thread2);
int32_t cmp_thread_cancel(pthread_t thread);
int32_t cmp_thread_yield(void);
int32_t cmp_thread_sleep(uint32_t milliseconds);
int32_t cmp_thread_wait_uint32(std::atomic<uint32_t> *address, uint32_t expected_value);
int32_t cmp_thread_wait_uint32_timed(std::atomic<uint32_t> *address,
    uint32_t expected_value, uint64_t timeout_ms);
int32_t cmp_thread_wake_one_uint32(std::atomic<uint32_t> *address);
int32_t cmp_thread_wake_all_uint32(std::atomic<uint32_t> *address);

int32_t cmp_readline_enable_raw_mode(ft_bool *activated);
int32_t cmp_readline_disable_raw_mode(void);
int32_t cmp_readline_terminal_width(int32_t *width_out);

int32_t cmp_rng_secure_bytes(unsigned char *buffer, ft_size_t length);

int32_t cmp_secure_memzero(void *buffer, ft_size_t length);

int32_t cmp_setenv(const char *name, const char *value, int32_t overwrite);
int32_t cmp_unsetenv(const char *name);
int32_t cmp_putenv(char *string);
char **cmp_get_environ_entries(void);
const char *cmp_system_strerror(int32_t error_code);
int32_t cmp_map_system_error_to_ft(int32_t error_code);
int32_t cmp_decode_errno_offset_error(int32_t error_code);
char *cmp_get_home_directory(void);
uint32_t cmp_get_cpu_count(void);
int32_t cmp_get_total_memory(uint64_t *total_memory);
std::time_t cmp_timegm(std::tm *time_pointer);
int32_t cmp_gmtime(const std::time_t *time_value, std::tm *output);
int32_t cmp_localtime(const std::time_t *time_value, std::tm *output);
int32_t cmp_time_get_time_of_day(struct timeval *time_value);
int32_t cmp_high_resolution_time(int64_t *nanoseconds_out);
int32_t cmp_active_clock_now_microseconds(uint64_t *microseconds_out);
const char *cmp_service_null_device_path(void);
int32_t cmp_service_format_pid_line(char *buffer, ft_size_t buffer_size, ft_size_t *length_out);
uint64_t cmp_get_process_id(void) noexcept;
typedef void (*t_cmp_service_signal_handler)(int32_t signal_number,
    void *user_context);
int32_t cmp_service_set_working_directory(const char *working_directory);
int32_t cmp_service_detach_process(ft_bool force_no_fork);
int32_t cmp_service_release_console(void);
int32_t cmp_service_install_signal_handlers(t_cmp_service_signal_handler handler,
    void *user_context);
void cmp_service_clear_signal_handlers(void);

int32_t cmp_su_write(int32_t file_descriptor, const char *buffer,
    ft_size_t length, int64_t *bytes_written_out);
#if defined(_WIN32) || defined(_WIN64)
struct fd_set;
void cmp_winsock_build_unique_fd_set(fd_set &set, const int32_t *descriptors,
    int32_t count) noexcept;
#endif
int32_t cmp_socket_set_io_timeout(intptr_t socket_handle, int32_t milliseconds);
int32_t cmp_socket_send_all(intptr_t socket_handle, const void *buffer,
                            ft_size_t length, int32_t flags,
                            int64_t *bytes_sent_out);

// The Logger registry lock serializes configuration and teardown.
int32_t cmp_syslog_open(const char *identifier);
void cmp_syslog_write(const char *message);
void cmp_syslog_close(void);

class ft_sound_device;
ft_sound_device *cmp_create_sound_device(void);

#endif
