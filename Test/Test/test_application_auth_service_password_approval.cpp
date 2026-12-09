#include "../test_internal.hpp"
#include "../../Modules/Application/application_auth_service.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Filesystem/filesystem.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_application_auth_service_password_login_checks_approval_once)
{
    constexpr char DATABASE[] = "{\"kv_store\":{}}";
    constexpr char USERNAME[] = "fixture-user";
    constexpr char PASSWORD[] = "fixture-password";
    ft_string path;
    ft_string root;
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path("libft_password_approval", "json", &path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_split_path(path.c_str(), &root, &name));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path.c_str(), DATABASE, sizeof(DATABASE) - 1U));
    application_auth_service service;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.initialize(root.c_str(), name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.register_user(USERNAME, PASSWORD));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.set_login_approval_required_for_user(USERNAME, FT_TRUE));
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior output"));
    ft_bool authenticated = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, service.authenticate_user(USERNAME, PASSWORD, authenticated));
    FT_ASSERT_EQ(FT_FALSE, authenticated);
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED,
        service.login_user(USERNAME, PASSWORD, "192.0.2.10", token, authenticated));
    FT_ASSERT_EQ(FT_FALSE, authenticated);
    FT_ASSERT(token == "prior output");
    ft_bool logged_in = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.is_user_logged_in(USERNAME, logged_in));
    FT_ASSERT_EQ(FT_FALSE, logged_in);
    int64_t failures = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.get_failed_login_count(USERNAME, failures));
    FT_ASSERT_EQ(1, failures);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.approve_login(USERNAME));
    kv_store_metrics before = {};
    kv_store_metrics after = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service._credential_store.get_metrics(before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.login_user(USERNAME, PASSWORD, "192.0.2.10", token, authenticated));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service._credential_store.get_metrics(after));
    FT_ASSERT_EQ(4, after.get_hits - before.get_hits);
    FT_ASSERT_EQ(before.get_misses, after.get_misses);
    FT_ASSERT_EQ(FT_TRUE, authenticated);
    FT_ASSERT_EQ(32U, token.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.end_user_session(USERNAME));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.revoke_login_approval(USERNAME));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.set_login_approval_required_for_user(USERNAME, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED,
        service.login_user(USERNAME, PASSWORD, "192.0.2.20", token, authenticated));
    FT_ASSERT_EQ(FT_FALSE, authenticated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.is_user_logged_in(USERNAME, logged_in));
    FT_ASSERT_EQ(FT_FALSE, logged_in);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.get_failed_login_count(USERNAME, failures));
    FT_ASSERT_EQ(2, failures);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.approve_login(USERNAME));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service._credential_store.get_metrics(before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.login_user(USERNAME, PASSWORD, "192.0.2.20", token, authenticated));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service._credential_store.get_metrics(after));
    FT_ASSERT_EQ(3, after.get_hits - before.get_hits);
    FT_ASSERT_EQ(before.get_misses, after.get_misses);
    FT_ASSERT_EQ(FT_TRUE, authenticated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path.c_str()));
    return (1);
}
