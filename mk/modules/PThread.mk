PThread_TARGET := PThread.a
PThread_DEBUG_TARGET := PThread_debug.a

PThread_SOURCES := concurrency_pthread_lock_mutex.cpp \
        concurrency_pthread_unlock_mutex.cpp \
        concurrency_pthread_try_lock_mutex.cpp \
        concurrency_pthread_thread_join.cpp \
        concurrency_pthread_thread_create.cpp \
        concurrency_pthread_thread_detach.cpp \
        concurrency_pthread_thread_cancel.cpp \
        concurrency_pthread_thread_sleep.cpp \
        concurrency_pthread_thread_yield.cpp \
        concurrency_pthread_thread_wait.cpp \
        concurrency_pthread_this_thread.cpp \
        concurrency_pthread_thread_self.cpp \
        concurrency_pthread_thread_equal.cpp \
        concurrency_pthread_mutex.cpp \
        concurrency_pthread_recursive_mutex.cpp \
        concurrency_pthread_recursive_lock_mutex.cpp \
        concurrency_pthread_recursive_try_lock_mutex.cpp \
        concurrency_pthread_recursive_unlock_mutex.cpp \
        concurrency_pthread_atomic_load.cpp \
        concurrency_pthread_atomic_store.cpp \
        concurrency_pthread_atomic_fetch_add.cpp \
        concurrency_pthread_atomic_compare_exchange.cpp \
        concurrency_pthread_condition.cpp \
        concurrency_pthread_condition_variable.cpp \
        concurrency_pthread_rwlock.cpp \
        concurrency_pthread_lock_tracking.cpp \

PThread_HEADERS := pthread.hpp mutex.hpp condition.hpp pthread_lock_tracking.hpp recursive_mutex.hpp recursive_mutex_helpers.hpp
