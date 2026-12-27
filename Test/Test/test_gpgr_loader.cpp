#include "../test_internal.hpp"
#include "../../Modules/GPGR/gpgr_gl_funcs.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#if !defined(__APPLE__)

static void gpgr_test_set_stale_function_pointers(void)
{
    glGenVertexArrays_ptr = reinterpret_cast<decltype(glGenVertexArrays_ptr)>(static_cast<uintptr_t>(1U));
    glBindVertexArray_ptr = reinterpret_cast<decltype(glBindVertexArray_ptr)>(static_cast<uintptr_t>(1U));
    glDeleteVertexArrays_ptr = reinterpret_cast<decltype(glDeleteVertexArrays_ptr)>(static_cast<uintptr_t>(1U));
    glGenBuffers_ptr = reinterpret_cast<decltype(glGenBuffers_ptr)>(static_cast<uintptr_t>(1U));
    glBindBuffer_ptr = reinterpret_cast<decltype(glBindBuffer_ptr)>(static_cast<uintptr_t>(1U));
    glBufferData_ptr = reinterpret_cast<decltype(glBufferData_ptr)>(static_cast<uintptr_t>(1U));
    glDeleteBuffers_ptr = reinterpret_cast<decltype(glDeleteBuffers_ptr)>(static_cast<uintptr_t>(1U));
    glVertexAttribIPointer_ptr = reinterpret_cast<decltype(glVertexAttribIPointer_ptr)>(static_cast<uintptr_t>(1U));
    glEnableVertexAttribArray_ptr = reinterpret_cast<decltype(glEnableVertexAttribArray_ptr)>(static_cast<uintptr_t>(1U));
    glCreateShader_ptr = reinterpret_cast<decltype(glCreateShader_ptr)>(static_cast<uintptr_t>(1U));
    glShaderSource_ptr = reinterpret_cast<decltype(glShaderSource_ptr)>(static_cast<uintptr_t>(1U));
    glCompileShader_ptr = reinterpret_cast<decltype(glCompileShader_ptr)>(static_cast<uintptr_t>(1U));
    glGetShaderiv_ptr = reinterpret_cast<decltype(glGetShaderiv_ptr)>(static_cast<uintptr_t>(1U));
    glGetShaderInfoLog_ptr = reinterpret_cast<decltype(glGetShaderInfoLog_ptr)>(static_cast<uintptr_t>(1U));
    glDeleteShader_ptr = reinterpret_cast<decltype(glDeleteShader_ptr)>(static_cast<uintptr_t>(1U));
    glCreateProgram_ptr = reinterpret_cast<decltype(glCreateProgram_ptr)>(static_cast<uintptr_t>(1U));
    glAttachShader_ptr = reinterpret_cast<decltype(glAttachShader_ptr)>(static_cast<uintptr_t>(1U));
    glLinkProgram_ptr = reinterpret_cast<decltype(glLinkProgram_ptr)>(static_cast<uintptr_t>(1U));
    glGetProgramiv_ptr = reinterpret_cast<decltype(glGetProgramiv_ptr)>(static_cast<uintptr_t>(1U));
    glGetProgramInfoLog_ptr = reinterpret_cast<decltype(glGetProgramInfoLog_ptr)>(static_cast<uintptr_t>(1U));
    glUseProgram_ptr = reinterpret_cast<decltype(glUseProgram_ptr)>(static_cast<uintptr_t>(1U));
    glDeleteProgram_ptr = reinterpret_cast<decltype(glDeleteProgram_ptr)>(static_cast<uintptr_t>(1U));
    glGetUniformLocation_ptr = reinterpret_cast<decltype(glGetUniformLocation_ptr)>(static_cast<uintptr_t>(1U));
    glUniformMatrix4fv_ptr = reinterpret_cast<decltype(glUniformMatrix4fv_ptr)>(static_cast<uintptr_t>(1U));
    glUniform1i_ptr = reinterpret_cast<decltype(glUniform1i_ptr)>(static_cast<uintptr_t>(1U));
    glGenFramebuffers_ptr = reinterpret_cast<decltype(glGenFramebuffers_ptr)>(static_cast<uintptr_t>(1U));
    glBindFramebuffer_ptr = reinterpret_cast<decltype(glBindFramebuffer_ptr)>(static_cast<uintptr_t>(1U));
    glFramebufferTexture2D_ptr = reinterpret_cast<decltype(glFramebufferTexture2D_ptr)>(static_cast<uintptr_t>(1U));
    glCheckFramebufferStatus_ptr = reinterpret_cast<decltype(glCheckFramebufferStatus_ptr)>(static_cast<uintptr_t>(1U));
    glDeleteFramebuffers_ptr = reinterpret_cast<decltype(glDeleteFramebuffers_ptr)>(static_cast<uintptr_t>(1U));
    glUniform2fv_ptr = reinterpret_cast<decltype(glUniform2fv_ptr)>(static_cast<uintptr_t>(1U));
    glUniform3f_ptr = reinterpret_cast<decltype(glUniform3f_ptr)>(static_cast<uintptr_t>(1U));
    glUniform3fv_ptr = reinterpret_cast<decltype(glUniform3fv_ptr)>(static_cast<uintptr_t>(1U));
    glUniform4fv_ptr = reinterpret_cast<decltype(glUniform4fv_ptr)>(static_cast<uintptr_t>(1U));
    glUniform4f_ptr = reinterpret_cast<decltype(glUniform4f_ptr)>(static_cast<uintptr_t>(1U));
    glUniform2f_ptr = reinterpret_cast<decltype(glUniform2f_ptr)>(static_cast<uintptr_t>(1U));
    glUniform1f_ptr = reinterpret_cast<decltype(glUniform1f_ptr)>(static_cast<uintptr_t>(1U));
    glGenerateMipmap_ptr = reinterpret_cast<decltype(glGenerateMipmap_ptr)>(static_cast<uintptr_t>(1U));
    glBufferSubData_ptr = reinterpret_cast<decltype(glBufferSubData_ptr)>(static_cast<uintptr_t>(1U));
    glVertexAttribPointer_ptr = reinterpret_cast<decltype(glVertexAttribPointer_ptr)>(static_cast<uintptr_t>(1U));
    glActiveTexture_ptr = reinterpret_cast<decltype(glActiveTexture_ptr)>(static_cast<uintptr_t>(1U));
    return ;
}

static ft_bool gpgr_test_bindings_match(uintptr_t expected)
{
    return (reinterpret_cast<uintptr_t>(glGenVertexArrays_ptr) == expected
        && reinterpret_cast<uintptr_t>(glBindVertexArray_ptr) == expected
        && reinterpret_cast<uintptr_t>(glDeleteVertexArrays_ptr) == expected
        && reinterpret_cast<uintptr_t>(glGenBuffers_ptr) == expected
        && reinterpret_cast<uintptr_t>(glBindBuffer_ptr) == expected
        && reinterpret_cast<uintptr_t>(glBufferData_ptr) == expected
        && reinterpret_cast<uintptr_t>(glDeleteBuffers_ptr) == expected
        && reinterpret_cast<uintptr_t>(glVertexAttribIPointer_ptr) == expected
        && reinterpret_cast<uintptr_t>(glEnableVertexAttribArray_ptr) == expected
        && reinterpret_cast<uintptr_t>(glCreateShader_ptr) == expected
        && reinterpret_cast<uintptr_t>(glShaderSource_ptr) == expected
        && reinterpret_cast<uintptr_t>(glCompileShader_ptr) == expected
        && reinterpret_cast<uintptr_t>(glGetShaderiv_ptr) == expected
        && reinterpret_cast<uintptr_t>(glGetShaderInfoLog_ptr) == expected
        && reinterpret_cast<uintptr_t>(glDeleteShader_ptr) == expected
        && reinterpret_cast<uintptr_t>(glCreateProgram_ptr) == expected
        && reinterpret_cast<uintptr_t>(glAttachShader_ptr) == expected
        && reinterpret_cast<uintptr_t>(glLinkProgram_ptr) == expected
        && reinterpret_cast<uintptr_t>(glGetProgramiv_ptr) == expected
        && reinterpret_cast<uintptr_t>(glGetProgramInfoLog_ptr) == expected
        && reinterpret_cast<uintptr_t>(glUseProgram_ptr) == expected
        && reinterpret_cast<uintptr_t>(glDeleteProgram_ptr) == expected
        && reinterpret_cast<uintptr_t>(glGetUniformLocation_ptr) == expected
        && reinterpret_cast<uintptr_t>(glUniformMatrix4fv_ptr) == expected
        && reinterpret_cast<uintptr_t>(glUniform1i_ptr) == expected
        && reinterpret_cast<uintptr_t>(glGenFramebuffers_ptr) == expected
        && reinterpret_cast<uintptr_t>(glBindFramebuffer_ptr) == expected
        && reinterpret_cast<uintptr_t>(glFramebufferTexture2D_ptr) == expected
        && reinterpret_cast<uintptr_t>(glCheckFramebufferStatus_ptr) == expected
        && reinterpret_cast<uintptr_t>(glDeleteFramebuffers_ptr) == expected
        && reinterpret_cast<uintptr_t>(glUniform2fv_ptr) == expected
        && reinterpret_cast<uintptr_t>(glUniform3f_ptr) == expected
        && reinterpret_cast<uintptr_t>(glUniform3fv_ptr) == expected
        && reinterpret_cast<uintptr_t>(glUniform4fv_ptr) == expected
        && reinterpret_cast<uintptr_t>(glUniform4f_ptr) == expected
        && reinterpret_cast<uintptr_t>(glUniform2f_ptr) == expected
        && reinterpret_cast<uintptr_t>(glUniform1f_ptr) == expected
        && reinterpret_cast<uintptr_t>(glGenerateMipmap_ptr) == expected
        && reinterpret_cast<uintptr_t>(glBufferSubData_ptr) == expected
        && reinterpret_cast<uintptr_t>(glVertexAttribPointer_ptr) == expected
        && reinterpret_cast<uintptr_t>(glActiveTexture_ptr) == expected);
}

FT_TEST(test_gpgr_loader_rejects_missing_current_context)
{
    ft_bool loaded;

    glGenVertexArrays_ptr = nullptr;
    glCreateShader_ptr = nullptr;
    glActiveTexture_ptr = nullptr;
    loaded = gpgr_load_gl_functions();
    FT_ASSERT_EQ(FT_FALSE, loaded);
    return (1);
}

FT_TEST(test_gpgr_loader_clears_partial_load_after_failure)
{
    gpgr_test_set_stale_function_pointers();
    FT_ASSERT_EQ(FT_FALSE, gpgr_load_gl_functions());
    FT_ASSERT_EQ(FT_TRUE, gpgr_test_bindings_match(0));
    return (1);
}

FT_TEST(test_gpgr_loader_is_retryable_after_failure)
{
    FT_ASSERT_EQ(FT_FALSE, gpgr_load_gl_functions());
    FT_ASSERT(glCreateProgram_ptr == nullptr);
    FT_ASSERT(glDeleteProgram_ptr == nullptr);
    FT_ASSERT(glGetUniformLocation_ptr == nullptr);
    return (1);
}

#ifdef LIBFT_TEST_BUILD
static void *gpgr_test_resolve_except_last_symbol(const char *name)
{
    if (ft_strcmp(name, "glActiveTexture") == 0)
        return (nullptr);
    return (reinterpret_cast<void *>(static_cast<uintptr_t>(0x1000U)));
}

static void *gpgr_test_resolve_all_gl_symbols(const char *name)
{
    (void)name;
    return (reinterpret_cast<void *>(static_cast<uintptr_t>(0x2000U)));
}

static uint32_t g_gpgr_resolve_count;
static const char *g_gpgr_missing_symbol;

static void *gpgr_test_missing_symbol(const char *name)
{
    ++g_gpgr_resolve_count;
    if (ft_strcmp(name, g_gpgr_missing_symbol) == 0)
        return (ft_nullptr);
    return (gpgr_test_resolve_all_gl_symbols(name));
}

// GPS-07
FT_TEST(test_gpgr_loader_missing_first_symbol)
{
    gpgr_test_set_stale_function_pointers();
    g_gpgr_resolve_count = 0;
    g_gpgr_missing_symbol = "glGenVertexArrays";
    FT_ASSERT_EQ(FT_FALSE, gpgr_test_load_gl_functions(gpgr_test_missing_symbol));
    FT_ASSERT_EQ(1U, g_gpgr_resolve_count);
    FT_ASSERT_EQ(FT_TRUE, gpgr_test_bindings_match(0));
    return (1);
}

// GPS-08
FT_TEST(test_gpgr_loader_missing_middle_symbol)
{
    gpgr_test_set_stale_function_pointers();
    g_gpgr_resolve_count = 0;
    g_gpgr_missing_symbol = "glUseProgram";
    FT_ASSERT_EQ(FT_FALSE, gpgr_test_load_gl_functions(gpgr_test_missing_symbol));
    FT_ASSERT_EQ(21U, g_gpgr_resolve_count);
    FT_ASSERT_EQ(FT_TRUE, gpgr_test_bindings_match(0));
    return (1);
}

FT_TEST(test_gpgr_loader_clears_late_failure_and_can_reload)
{
    const ft_bool failed = gpgr_test_load_gl_functions(gpgr_test_resolve_except_last_symbol);
    const ft_bool cleared = gpgr_test_bindings_match(0);
    const ft_bool loaded = gpgr_test_load_gl_functions(gpgr_test_resolve_all_gl_symbols);
    const ft_bool complete = gpgr_test_bindings_match(0x2000U);
    (void)gpgr_test_load_gl_functions(gpgr_test_resolve_except_last_symbol);
    FT_ASSERT_EQ(FT_FALSE, failed);
    FT_ASSERT_EQ(FT_TRUE, cleared);
    FT_ASSERT_EQ(FT_TRUE, loaded);
    FT_ASSERT_EQ(FT_TRUE, complete);
    return (1);
}
#endif

#endif
