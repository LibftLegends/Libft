#ifndef COMPATEBILITY_FILE_WATCH_TEST_HOOKS_HPP
# define COMPATEBILITY_FILE_WATCH_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  if defined(_WIN32)
#   include <windows.h>
#  elif defined(__linux__)
#   include <poll.h>
#   include <sys/eventfd.h>
#   include <sys/inotify.h>
#   include <unistd.h>
#  elif defined(__APPLE__) || defined(__FreeBSD__)
#   include <fcntl.h>
#   include <sys/event.h>
#   include <unistd.h>
#  endif

struct cmp_watch_native_calls
{
#  if defined(_WIN32)
    decltype(&::CreateFileA) call_CreateFileA = &::CreateFileA;
    decltype(&::CreateEventW) call_CreateEventW = &::CreateEventW;
    decltype(&::ReadDirectoryChangesW) call_ReadDirectoryChangesW = &::ReadDirectoryChangesW;
    decltype(&::WaitForMultipleObjects) call_WaitForMultipleObjects = &::WaitForMultipleObjects;
    decltype(&::GetOverlappedResult) call_GetOverlappedResult = &::GetOverlappedResult;
    decltype(&::CancelIoEx) call_CancelIoEx = &::CancelIoEx;
    decltype(&::CloseHandle) call_CloseHandle = &::CloseHandle;
#  elif defined(__linux__)
    decltype(&::inotify_init1) call_inotify_init1 = &::inotify_init1;
    decltype(&::eventfd) call_eventfd = &::eventfd;
    decltype(&::inotify_add_watch) call_inotify_add_watch = &::inotify_add_watch;
    decltype(&::poll) call_poll = &::poll;
    decltype(&::read) call_read = &::read;
    decltype(&::write) call_write = &::write;
    decltype(&::close) call_close = &::close;
#  elif defined(__APPLE__) || defined(__FreeBSD__)
    decltype(&::open) call_open = &::open;
    decltype(&::kqueue) call_kqueue = &::kqueue;
    decltype(&::kevent) call_kevent = &::kevent;
    decltype(&::close) call_close = &::close;
#  endif
};

inline thread_local cmp_watch_native_calls g_cmp_watch_native;
# endif
#endif
