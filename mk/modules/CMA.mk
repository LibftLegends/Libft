CMA_TARGET         := CustomMemoryAllocator.a
CMA_DEBUG_TARGET   := CustomMemoryAllocator_debug.a

CMA_SOURCES := memory_cma_backend.cpp \
        memory_cma_arena.cpp \
        memory_cma_malloc.cpp \
        memory_cma_free.cpp \
        memory_cma_bzero_and_free.cpp \
        memory_cma_free_checked.cpp \
        memory_cma_realloc.cpp \
        memory_cma_aligned_alloc.cpp \
        memory_cma_alloc_size.cpp \
        memory_cma_free_double.cpp \
        memory_cma_globals.cpp \
        memory_cma_allocator_lock.cpp \
        memory_cma_metadata.cpp \
        memory_cma_debug.cpp \
        memory_cma_utils.cpp \
        memory_cma_global_overloads.cpp \
        memory_cma_set_alloc_limit.cpp \
        memory_cma_set_thread_safety.cpp

CMA_HEADERS := CMA.hpp \
           cma_internal.hpp
