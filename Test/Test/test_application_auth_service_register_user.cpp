#include "../test_internal.hpp"
#include "../../Modules/Application/application_auth_service.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Filesystem/filesystem.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <atomic>
#include <thread>

FT_TEST(test_application_auth_service_registration_keeps_the_first_credential)
{
    constexpr char DATABASE[] = "{\"kv_store\":{}}";
    ft_string path;
    ft_string root;
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path("libft_register_first", "json", &path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_split_path(path.c_str(), &root, &name));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path.c_str(), DATABASE, sizeof(DATABASE) - 1U));
    application_auth_service service;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.initialize(root.c_str(), name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service._credential_store.enable_thread_safety());

    std::atomic<ft_bool> start{FT_FALSE};
    int32_t worker_status = FT_ERR_IO;
    std::thread worker([&]()
    {
        while (!start.load(std::memory_order_acquire))
            std::this_thread::yield();
        worker_status = service.register_user("same-user", "worker-password");
        return ;
    });
    start.store(FT_TRUE, std::memory_order_release);
    const int32_t status = service.register_user("same-user", "caller-password");
    worker.join();
    FT_ASSERT((status == FT_ERR_SUCCESS && worker_status == FT_ERR_ALREADY_EXISTS)
        || (worker_status == FT_ERR_SUCCESS && status == FT_ERR_ALREADY_EXISTS));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, service.register_user("same-user", ft_nullptr));
    const char *winner_password = "caller-password";
    const char *loser_password = "worker-password";
    if (worker_status == FT_ERR_SUCCESS)
    {
        winner_password = "worker-password";
        loser_password = "caller-password";
    }
    ft_bool authenticated = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.authenticate_user("same-user", winner_password, authenticated));
    FT_ASSERT_EQ(FT_TRUE, authenticated);
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, service.authenticate_user("same-user", loser_password, authenticated));
    FT_ASSERT_EQ(FT_FALSE, authenticated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path.c_str()));
    return (1);
}
