CrossProcess_TARGET := CrossProcess.a
CrossProcess_DEBUG_TARGET := CrossProcess_debug.a

CrossProcess_SOURCES := concurrency_CrossProcess_send_descriptor.cpp \
        concurrency_CrossProcess_receive_descriptor.cpp \
        concurrency_CrossProcess_receive_memory.cpp \
        concurrency_CrossProcess_write_memory.cpp

CrossProcess_HEADERS := cross_process.hpp
