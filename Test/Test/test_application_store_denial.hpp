#pragma once
#include "test_application_service_fixture.hpp"
#include "../../Modules/Storage/storage_backend_test_hooks.hpp"
namespace
{
struct store_denial
{
    inline static thread_local store_denial *current{};
    const void *store;
    int32_t ordinal;
    int32_t calls = 0;

    store_denial(const kv_store &owner, int32_t position) : store(&owner), ordinal(position)
    {
        current = this;
        storage_backend_test::lock_error = [](const void *target) -> int32_t
        {
            if (target == current->store && ++current->calls == current->ordinal)
                return (FT_ERR_SYS_MUTEX_LOCK_FAILED);
            return (FT_ERR_SUCCESS);
        };
    }

    ~store_denial()
    {
        storage_backend_test::lock_error = ft_nullptr;
        current = ft_nullptr;
    }
};
}
