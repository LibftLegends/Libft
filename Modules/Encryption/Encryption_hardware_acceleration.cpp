#include "encryption.hpp"
#include "../Basic/class_nullptr.hpp"
#include "../Errno/errno.hpp"
#include "../CPP_class/class_string.hpp"
#include "../PThread/mutex.hpp"
#include "../PThread/pthread.hpp"

#include <atomic>
#include <memory>
#include "../CMA/CMA.hpp"
#include "../Basic/basic.hpp"
#include <new>
#include <stdexcept>
#include <string>
#include "../Basic/limits.hpp"
#include "../PThread/recursive_mutex.hpp"

static std::atomic<t_encryption_block_function> g_block_encrypt_hook{nullptr};
static std::atomic<t_encryption_block_function> g_block_decrypt_hook{nullptr};
static pt_mutex g_block_registry_mutex;
#ifdef LIBFT_TEST_BUILD
const pt_mutex *encryption_registry_mutex_for_test()
{
    return (&g_block_registry_mutex);
}
#endif
static std::atomic<uint8_t> g_block_registry_mutex_state(
    static_cast<uint8_t>(0U));
using cipher_name_owner = std::unique_ptr<char, decltype(&cma_free)>;
static cipher_name_owner g_block_cipher_name(ft_nullptr, cma_free);

static constexpr char g_default_block_cipher_name[] = "aes-128-ecb-base64";
static constexpr uint8_t BLOCK_REGISTRY_MUTEX_UNINITIALISED = 0U;
static constexpr uint8_t BLOCK_REGISTRY_MUTEX_INITIALISING = 1U;
static constexpr uint8_t BLOCK_REGISTRY_MUTEX_INITIALISED = 2U;

static int32_t encryption_ensure_block_registry_mutex(void)
{
    uint8_t expected_state;
    uint8_t current_state;

    while (FT_TRUE)
    {
        current_state = g_block_registry_mutex_state.load(std::memory_order_acquire);
        if (current_state == BLOCK_REGISTRY_MUTEX_INITIALISED)
            return (FT_ERR_SUCCESS);
        if (current_state == BLOCK_REGISTRY_MUTEX_UNINITIALISED)
        {
            expected_state = BLOCK_REGISTRY_MUTEX_UNINITIALISED;
            if (g_block_registry_mutex_state.compare_exchange_strong(
                    expected_state,
                    BLOCK_REGISTRY_MUTEX_INITIALISING,
                    std::memory_order_acq_rel,
                    std::memory_order_acquire))
            {
                int32_t initialize_error;

                initialize_error = g_block_registry_mutex.initialize();
                if (initialize_error != FT_ERR_SUCCESS)
                {
                    g_block_registry_mutex_state.store(
                        BLOCK_REGISTRY_MUTEX_UNINITIALISED,
                        std::memory_order_release);
                    return (initialize_error);
                }
                g_block_registry_mutex_state.store(
                    BLOCK_REGISTRY_MUTEX_INITIALISED,
                    std::memory_order_release);
                return (FT_ERR_SUCCESS);
            }
            continue ;
        }
        (void)pt_thread_yield();
    }
}

static int32_t encryption_lock_block_registry(void)
{
    const int32_t mutex_error = encryption_ensure_block_registry_mutex();
    if (mutex_error != FT_ERR_SUCCESS)
        return (mutex_error);
    return (g_block_registry_mutex.lock());
}

int32_t encryption_register_block_hooks(const s_encryption_block_hooks &hooks,
    const char *algorithm_name)
{
    const int32_t mutex_error = encryption_lock_block_registry();
    if (mutex_error != FT_ERR_SUCCESS)
        return (mutex_error);

    cipher_name_owner pending(ft_nullptr, cma_free);
    if (algorithm_name != ft_nullptr && algorithm_name[0] != '\0')
    {
        const ft_size_t length = ft_strlen_size_t(algorithm_name);
        pending.reset(static_cast<char *>(cma_malloc(length + 1U)));
        if (!pending)
        {
            (void)g_block_registry_mutex.unlock();
            return (FT_ERR_NO_MEMORY);
        }
        ft_memcpy(pending.get(), algorithm_name, length + 1U);
    }
    g_block_cipher_name.swap(pending);
    g_block_encrypt_hook.store(hooks.encrypt, std::memory_order_release);
    g_block_decrypt_hook.store(hooks.decrypt, std::memory_order_release);
    (void)g_block_registry_mutex.unlock();
    return (FT_ERR_SUCCESS);
}

void encryption_clear_block_hooks(void)
{
    // A cold registry already has empty hooks and the default name.
    if (g_block_registry_mutex_state.load(std::memory_order_acquire)
        == BLOCK_REGISTRY_MUTEX_UNINITIALISED)
        return ;
    if (encryption_lock_block_registry() != FT_ERR_SUCCESS)
        return ;
    g_block_encrypt_hook.store(ft_nullptr, std::memory_order_release);
    g_block_decrypt_hook.store(ft_nullptr, std::memory_order_release);
    cipher_name_owner previous(g_block_cipher_name.release(), cma_free);
    (void)g_block_registry_mutex.unlock();
    return ;
}

void encryption_get_block_hooks(s_encryption_block_hooks &out_hooks)
{
    if (encryption_lock_block_registry() != FT_ERR_SUCCESS)
    {
        out_hooks.encrypt = ft_nullptr;
        out_hooks.decrypt = ft_nullptr;
        return ;
    }
    out_hooks.encrypt = g_block_encrypt_hook.load(std::memory_order_relaxed);
    out_hooks.decrypt = g_block_decrypt_hook.load(std::memory_order_relaxed);
    (void)g_block_registry_mutex.unlock();
    return ;
}

int32_t encryption_get_block_cipher_name(ft_string &algorithm_name_output)
{
    const int32_t mutex_error = encryption_lock_block_registry();
    if (mutex_error != FT_ERR_SUCCESS)
        return (mutex_error);

    std::string snapshot;
    try
    {
        if (g_block_cipher_name)
            snapshot = g_block_cipher_name.get();
    }
    catch (const std::bad_alloc &)
    {
        (void)g_block_registry_mutex.unlock();
        return (FT_ERR_NO_MEMORY);
    }
    (void)g_block_registry_mutex.unlock();
    if (snapshot.empty())
        return (algorithm_name_output.assign(g_default_block_cipher_name,
            sizeof(g_default_block_cipher_name) - 1U));
    return (algorithm_name_output.assign(snapshot.c_str(), snapshot.size()));
}

ft_bool encryption_try_block_encrypt(uint8_t *block,
    const uint8_t *key)
{
    t_encryption_block_function hook;

    hook = g_block_encrypt_hook.load(std::memory_order_acquire);
    if (hook == ft_nullptr)
        return (FT_FALSE);
    hook(block, key);
    return (FT_TRUE);
}

ft_bool encryption_try_block_decrypt(uint8_t *block,
    const uint8_t *key)
{
    t_encryption_block_function hook;

    hook = g_block_decrypt_hook.load(std::memory_order_acquire);
    if (hook == ft_nullptr)
        return (FT_FALSE);
    hook(block, key);
    return (FT_TRUE);
}

int32_t encryption_register_hardware_hooks(
    const s_encryption_hardware_hooks &hooks,
    const char *algorithm_name)
{
    return (encryption_register_block_hooks(hooks, algorithm_name));
}

void encryption_clear_hardware_hooks(void)
{
    encryption_clear_block_hooks();
    return ;
}

void encryption_get_hardware_hooks(s_encryption_hardware_hooks &out_hooks)
{
    encryption_get_block_hooks(out_hooks);
    return ;
}

ft_bool encryption_try_hardware_aes_encrypt(uint8_t *block,
    const uint8_t *key)
{
    return (encryption_try_block_encrypt(block, key));
}

ft_bool encryption_try_hardware_aes_decrypt(uint8_t *block,
    const uint8_t *key)
{
    return (encryption_try_block_decrypt(block, key));
}
