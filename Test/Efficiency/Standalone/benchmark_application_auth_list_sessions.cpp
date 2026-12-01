#include "../../../Modules/Application/application_auth_service.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include "../../../Modules/File/file_utils.hpp"
#include "../../../Modules/Filesystem/filesystem.hpp"
#include "../../../Modules/System_utils/system_utils.hpp"
#include "../../../Modules/Template/move.hpp"
#include "../../../Modules/Template/vector.hpp"
#include <chrono>
#include <cstdio>
#include <string>

static int64_t check_signal_record(int32_t, const void *buffer, ft_size_t count)
{
    const char expected[] = "fixture-user: fixture-code\n";
    if (count != sizeof(expected) - 1 || ft_memcmp(buffer, expected, count) != 0)
        return (-1);
    return (static_cast<int64_t>(count));
}

int main(int argument_count, char **arguments)
{
    constexpr ft_size_t RECORD_COUNT = 64;
    constexpr ft_size_t ITERATIONS = 32;
    application_auth_service service;
    ft_string path;
    ft_string root;
    ft_string name;
    if (path.initialize() != FT_ERR_SUCCESS
        || filesystem_temp_path("libft_session_listing_benchmark", "json", &path) != FT_ERR_SUCCESS
        || filesystem_split_path(path.c_str(), &root, &name) != FT_ERR_SUCCESS)
        return (1);
    const char empty_database[] = "{\"kv_store\":{}}";
    if (file_write_all(path.c_str(), empty_database, sizeof(empty_database) - 1)
        != FT_ERR_SUCCESS)
        return (2);
    const int32_t service_error = service.initialize(root.c_str(), name.c_str());
    (void)file_delete(path.c_str());
    if (service_error != FT_ERR_SUCCESS)
        return (3);

    const ft_bool populated_login = argument_count == 2
        && ft_strcmp(arguments[1], "--login-approved-populated") == 0;
    if (populated_login || (argument_count == 2 && ft_strcmp(arguments[1], "--login-approved") == 0))
    {
        constexpr ft_size_t LOGIN_ITERATIONS = 512;
        constexpr char USERNAME[] = "fixture-user";
        constexpr char PASSWORD[] = "fixture-password";
        if (populated_login)
        {
            ft_size_t entry = 0;
            while (entry < 512)
            {
                const std::string key = "fixture/unrelated/" + std::to_string(entry);
                if (service._credential_store.kv_set(key.c_str(), "keep") != FT_ERR_SUCCESS)
                    return (33);
                ++entry;
            }
        }
        if (service.register_user(USERNAME, PASSWORD) != FT_ERR_SUCCESS
            || service.set_login_approval_required_for_user(USERNAME, FT_TRUE) != FT_ERR_SUCCESS
            || service.approve_login(USERNAME) != FT_ERR_SUCCESS)
            return (33);
        kv_store_metrics before = {};
        kv_store_metrics after = {};
        if (service._credential_store.get_metrics(before) != FT_ERR_SUCCESS)
            return (34);
        ft_string token;
        ft_size_t index = 0;
        const auto start = std::chrono::steady_clock::now();
        while (index < LOGIN_ITERATIONS)
        {
            ft_bool authenticated = FT_FALSE;
            if (service.login_user(USERNAME, PASSWORD, "192.0.2.11", token, authenticated)
                != FT_ERR_SUCCESS || !authenticated)
                return (35);
            ++index;
        }
        const auto elapsed = std::chrono::steady_clock::now() - start;
        if (token.size() != 32 || service._credential_store.get_metrics(after) != FT_ERR_SUCCESS)
            return (36);
        std::printf("%.3f us/operation, %.3f store reads/operation\n",
            std::chrono::duration<double, std::micro>(elapsed).count() / LOGIN_ITERATIONS,
            static_cast<double>(after.get_hits + after.get_misses - before.get_hits - before.get_misses)
                / LOGIN_ITERATIONS);
        return (0);
    }

    if (argument_count == 2 && ft_strcmp(arguments[1], "--register") == 0)
    {
        constexpr ft_size_t REGISTRATION_ITERATIONS = 512;
        constexpr char USERNAME[] = "fixture-user";
        constexpr char PASSWORD[] = "fixture-password";
        if (service.register_user(USERNAME, PASSWORD) != FT_ERR_SUCCESS
            || service.remove_user(USERNAME) != FT_ERR_SUCCESS)
            return (25);
        ft_size_t allocation_count = 0;
        ft_size_t index = 0;
        std::chrono::steady_clock::duration elapsed = {};
        while (index < REGISTRATION_ITERATIONS)
        {
            ft_size_t before = 0;
            ft_size_t after = 0;
            if (cma_get_stats(&before, ft_nullptr) != FT_ERR_SUCCESS)
                return (26);
            const auto start = std::chrono::steady_clock::now();
            const int32_t registered = service.register_user(USERNAME, PASSWORD);
            elapsed += std::chrono::steady_clock::now() - start;
            if (registered != FT_ERR_SUCCESS
                || cma_get_stats(&after, ft_nullptr) != FT_ERR_SUCCESS)
                return (27);
            allocation_count += after - before;
            ++index;
            if (index != REGISTRATION_ITERATIONS && service.remove_user(USERNAME) != FT_ERR_SUCCESS)
                return (28);
        }
        ft_bool authenticated = FT_FALSE;
        if (service.authenticate_user(USERNAME, PASSWORD, authenticated) != FT_ERR_SUCCESS || !authenticated)
            return (29);
        std::printf("%.3f us/operation, %.3f allocations/operation\n",
            std::chrono::duration<double, std::micro>(elapsed).count() / REGISTRATION_ITERATIONS,
            static_cast<double>(allocation_count) / REGISTRATION_ITERATIONS);
        return (0);
    }

    if (argument_count == 2 && ft_strcmp(arguments[1], "--session") == 0)
    {
        constexpr ft_size_t SESSION_ITERATIONS = 512;
        if (service.register_user("fixture-user", "fixture-password") != FT_ERR_SUCCESS)
            return (22);
        ft_string token;
        ft_size_t index = 0;
        const auto start = std::chrono::steady_clock::now();
        while (index < SESSION_ITERATIONS)
        {
            if (service.begin_user_session("fixture-user", "192.0.2.11", token) != FT_ERR_SUCCESS)
                return (23);
            ++index;
        }
        const auto elapsed = std::chrono::steady_clock::now() - start;
        const char *record = service._credential_store.kv_get("application/auth/sessions/fixture-user");
        if (token.size() != 32 || record == ft_nullptr || ft_memcmp(record, token.c_str(), 32) != 0)
            return (24);
        std::printf("%.3f us/operation\n",
            std::chrono::duration<double, std::micro>(elapsed).count() / SESSION_ITERATIONS);
        return (0);
    }

    if (argument_count == 2 && ft_strcmp(arguments[1], "--signal") == 0)
    {
        ft_size_t index = 0;
        su_set_write_syscall_hook(check_signal_record);
        const auto signal_start = std::chrono::steady_clock::now();
        while (index < ITERATIONS)
        {
            if (service.write_login_signal_one_time_password("fixture-user", "fixture-code")
                != FT_ERR_SUCCESS)
                break ;
            ++index;
        }
        const std::chrono::duration<double, std::micro> signal_elapsed =
            std::chrono::steady_clock::now() - signal_start;
        su_reset_write_syscall_hook();
        if (index != ITERATIONS)
            return (21);
        std::printf("%.3f us/operation\n", signal_elapsed.count() / ITERATIONS);
        return (0);
    }

    const ft_bool populated_removal = argument_count == 2
        && ft_strcmp(arguments[1], "--remove-populated") == 0;
    if (populated_removal || (argument_count == 2 && ft_strcmp(arguments[1], "--remove") == 0))
    {
        if (populated_removal)
        {
            ft_size_t entry = 0;
            while (entry < 512)
            {
                const std::string key = "fixture/unrelated/" + std::to_string(entry);
                if (service._credential_store.kv_set(key.c_str(), "keep") != FT_ERR_SUCCESS)
                    return (18);
                ++entry;
            }
        }
        constexpr const char *OPTIONAL_KEYS[] = {
            "application/auth/approvals/fixture-user",
            "application/auth/sessions/fixture-user",
            "application/auth/audit/failed_count/fixture-user"
        };
        std::chrono::duration<double, std::micro> removal_time{};
        ft_size_t index = 0;
        while (index < ITERATIONS)
        {
            if (service.register_user("fixture-user", "fixture-password") != FT_ERR_SUCCESS)
                return (18);
            if (populated_removal)
            {
                ft_size_t optional_index = 0;
                while (optional_index < sizeof(OPTIONAL_KEYS) / sizeof(OPTIONAL_KEYS[0]))
                {
                    if (service._credential_store.kv_set(OPTIONAL_KEYS[optional_index], "value") != FT_ERR_SUCCESS)
                        return (18);
                    ++optional_index;
                }
            }
            const auto start = std::chrono::steady_clock::now();
            if (service.remove_user("fixture-user") != FT_ERR_SUCCESS)
                return (19);
            removal_time += std::chrono::steady_clock::now() - start;
            if (populated_removal)
            {
                ft_size_t optional_index = 0;
                while (optional_index < sizeof(OPTIONAL_KEYS) / sizeof(OPTIONAL_KEYS[0]))
                {
                    if (service._credential_store.kv_contains(OPTIONAL_KEYS[optional_index]))
                        return (20);
                    ++optional_index;
                }
            }
            ++index;
        }
        ft_bool exists = FT_TRUE;
        if (service.user_exists("fixture-user", exists) != FT_ERR_SUCCESS || exists == FT_TRUE)
            return (20);
        if (populated_removal && !service._credential_store.kv_contains("fixture/unrelated/511"))
            return (20);
        std::printf("%.3f us/operation\n", removal_time.count() / ITERATIONS);
        return (0);
    }

    if (argument_count == 2 && ft_strcmp(arguments[1], "--record") == 0)
    {
        ft_string record;
        ft_size_t index = 0;
        const auto record_start = std::chrono::steady_clock::now();
        while (index < ITERATIONS)
        {
            if (service.build_credential_record("fixture-password", record) != FT_ERR_SUCCESS)
                return (16);
            ++index;
        }
        const std::chrono::duration<double, std::micro> record_elapsed =
            std::chrono::steady_clock::now() - record_start;
        if (record.size() != 97 || record.c_str()[32] != '|')
            return (17);
        std::printf("%.3f us/operation\n", record_elapsed.count() / ITERATIONS);
        return (0);
    }

    if (argument_count == 2 && ft_strcmp(arguments[1], "--verify") == 0)
    {
        if (service.register_user("fixture-user", "fixture-password") != FT_ERR_SUCCESS)
            return (14);
        ft_size_t index = 0;
        const auto verify_start = std::chrono::steady_clock::now();
        while (index < ITERATIONS)
        {
            ft_bool authenticated = FT_FALSE;
            if (service.authenticate_user("fixture-user", "fixture-password", authenticated)
                != FT_ERR_SUCCESS || authenticated != FT_TRUE)
                return (15);
            ++index;
        }
        const std::chrono::duration<double, std::micro> verify_elapsed =
            std::chrono::steady_clock::now() - verify_start;
        std::printf("%.3f us/operation\n", verify_elapsed.count() / ITERATIONS);
        return (0);
    }

    if (argument_count == 2 && ft_strcmp(arguments[1], "--audit-failed") == 0)
    {
        constexpr uint32_t FAILED_AUDIT_ITERATIONS = 1024;
        if (service._credential_store.enable_thread_safety() != FT_ERR_SUCCESS)
            return (30);
        uint32_t index = 0;
        ft_size_t allocation_count = 0;
        std::chrono::steady_clock::duration elapsed = {};
        while (index < FAILED_AUDIT_ITERATIONS)
        {
            ft_size_t before = 0;
            ft_size_t after = 0;
            if (cma_get_stats(&before, ft_nullptr) != FT_ERR_SUCCESS)
                return (31);
            const auto start = std::chrono::steady_clock::now();
            const int32_t recorded = service.record_login_failure("fixture-user", "192.0.2.1");
            elapsed += std::chrono::steady_clock::now() - start;
            if (recorded != FT_ERR_SUCCESS || cma_get_stats(&after, ft_nullptr) != FT_ERR_SUCCESS)
                return (31);
            allocation_count += after - before;
            ++index;
        }
        int64_t total = 0;
        int64_t consecutive = 0;
        if (service.get_failed_login_count("fixture-user", total) != FT_ERR_SUCCESS
            || service.get_consecutive_failed_login_count("fixture-user", consecutive) != FT_ERR_SUCCESS
            || total != FAILED_AUDIT_ITERATIONS || consecutive != total)
            return (32);
        std::printf("%.3f us/operation, %.3f allocations/operation\n",
            std::chrono::duration<double, std::micro>(elapsed).count() / FAILED_AUDIT_ITERATIONS,
            static_cast<double>(allocation_count) / FAILED_AUDIT_ITERATIONS);
        return (0);
    }

    if (argument_count == 2 && ft_strcmp(arguments[1], "--audit") == 0)
    {
        ft_size_t index = 0;
        const auto audit_start = std::chrono::steady_clock::now();
        while (index < ITERATIONS)
        {
            if (service.record_login_failure("fixture-user", "192.0.2.1") != FT_ERR_SUCCESS
                || service.record_login_success("fixture-user", "192.0.2.2") != FT_ERR_SUCCESS)
                return (12);
            ++index;
        }
        const std::chrono::duration<double, std::micro> audit_elapsed =
            std::chrono::steady_clock::now() - audit_start;
        int64_t failures = 0;
        if (service.get_failed_login_count("fixture-user", failures) != FT_ERR_SUCCESS
            || failures != static_cast<int64_t>(ITERATIONS))
            return (13);
        std::printf("%.3f us/operation\n", audit_elapsed.count() / (2 * ITERATIONS));
        return (0);
    }

    ft_vector<kv_store_snapshot_entry> entries;
    if (entries.initialize() != FT_ERR_SUCCESS)
        return (4);
    ft_size_t index = 0;
    while (index < RECORD_COUNT)
    {
        char key[64];
        std::snprintf(key, sizeof(key), "fixture/%u", static_cast<uint32_t>(index));
        if (index == 0 || index == RECORD_COUNT - 1)
            std::snprintf(key, sizeof(key), "application/auth/sessions/user-%u",
                static_cast<uint32_t>(index));
        kv_store_snapshot_entry entry;
        entry.has_expiration = FT_FALSE;
        entry.expiration_timestamp = 0;
        if (entry.key.initialize(key) != FT_ERR_SUCCESS
            || entry.value.initialize(8192, 'x') != FT_ERR_SUCCESS
            || entries.push_back(ft_move(entry)) != FT_ERR_SUCCESS)
            return (5);
        ++index;
    }
    if (service._credential_store.import_snapshot(entries) != FT_ERR_SUCCESS)
        return (6);
    if (argument_count == 2 && ft_strcmp(arguments[1], "--move") == 0)
    {
        application_auth_service destination;
        index = 0;
        const auto move_start = std::chrono::steady_clock::now();
        while (index < ITERATIONS)
        {
            if (destination.move(service) != FT_ERR_SUCCESS
                || service.move(destination) != FT_ERR_SUCCESS)
                return (10);
            ++index;
        }
        const std::chrono::duration<double, std::micro> move_elapsed =
            std::chrono::steady_clock::now() - move_start;
        ft_vector<ft_string> moved_usernames;
        if (moved_usernames.initialize() != FT_ERR_SUCCESS
            || service.get_logged_in_usernames(moved_usernames) != FT_ERR_SUCCESS
            || moved_usernames.size() != 2 || moved_usernames[0] != "user-0"
            || moved_usernames[1] != "user-63")
            return (11);
        std::printf("%.3f us/operation\n", move_elapsed.count() / (2 * ITERATIONS));
        return (0);
    }
    ft_vector<ft_string> usernames;
    if (usernames.initialize() != FT_ERR_SUCCESS)
        return (7);
    index = 0;
    const auto start = std::chrono::steady_clock::now();
    while (index < ITERATIONS)
    {
        if (service.get_logged_in_usernames(usernames) != FT_ERR_SUCCESS)
            return (8);
        ++index;
    }
    const std::chrono::duration<double, std::micro> elapsed =
        std::chrono::steady_clock::now() - start;
    if (usernames.size() != 2 || usernames[0] != "user-0" || usernames[1] != "user-63")
        return (9);
    std::printf("%.3f us/operation\n", elapsed.count() / ITERATIONS);
    return (0);
}
