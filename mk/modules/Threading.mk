Threading_TARGET := Threading.a
Threading_DEBUG_TARGET := Threading_debug.a

Threading_SOURCES := concurrency_threading_thread.cpp \
        concurrency_threading_compile_cancellation.cpp \
        concurrency_threading_cancellation.cpp \
        concurrency_threading_compile_thread_pool.cpp \
        concurrency_threading_thread_pool.cpp \
        concurrency_threading_concurrency.cpp \
        concurrency_threading_task_scheduler.cpp \
        concurrency_threading_task_scheduler_tracing.cpp

Threading_HEADERS := thread.hpp cancellation.hpp thread_pool.hpp concurrency.hpp task_scheduler.hpp task_scheduler_tracing.hpp lock_guard.hpp unique_lock.hpp errno_guard.hpp
