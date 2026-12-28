#include "pthread.hpp"
#include "../../Core/Errno/errno.hpp"

pt_thread_id_type pt_thread_self()
{
    pt_thread_id_type thread_id;

    thread_id = pt_thread_id;
    return (thread_id);
}
