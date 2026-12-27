#pragma once
#include "../../Modules/Application/application_service_test_hooks.hpp"

struct application_scratch
{
    inline static thread_local application_scratch *current{};
    int32_t small{};
    int32_t digest{};

    application_scratch()
    {
        current = this;
        application_service_test::entropy_calls = 0;
        application_service_test::wipe = [](ft_size_t size)
        {
            if (size == 16)
                ++current->small;
            if (size == 32)
                ++current->digest;
            return ;
        };
    }

    ~application_scratch()
    {
        current = ft_nullptr;
        application_service_test::wipe = ft_nullptr;
        application_service_test::fail_entropy = FT_FALSE;
    }
};
