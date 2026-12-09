#include "../../../Modules/GPGR/ft_gpu_shader.hpp"
#include "../../../Modules/Errno/errno.hpp"
#include <chrono>
#include <cstdio>

#if !defined(__APPLE__)
# if defined(_WIN32)
#  define GPGR_BENCH_APIENTRY APIENTRY
# else
#  define GPGR_BENCH_APIENTRY
# endif

static GLuint g_bound_program = 0;

static GLuint GPGR_BENCH_APIENTRY create_shader(GLenum)
{
    return (1U);
}

static GLuint GPGR_BENCH_APIENTRY create_program()
{
    return (2U);
}

static void GPGR_BENCH_APIENTRY shader_source(GLuint, GLsizei,
    const GLchar *const *, const GLint *)
{
    return ;
}

static void GPGR_BENCH_APIENTRY ignore_handle(GLuint)
{
    return ;
}

static void GPGR_BENCH_APIENTRY attach_shader(GLuint, GLuint)
{
    return ;
}

static void GPGR_BENCH_APIENTRY report_success(GLuint, GLenum, GLint *status)
{
    *status = GL_TRUE;
    return ;
}

static void GPGR_BENCH_APIENTRY use_program(GLuint program)
{
    g_bound_program = program;
    return ;
}
#endif

int main()
{
#if !defined(__APPLE__)
    glCreateShader_ptr = create_shader;
    glShaderSource_ptr = shader_source;
    glCompileShader_ptr = ignore_handle;
    glGetShaderiv_ptr = report_success;
    glDeleteShader_ptr = ignore_handle;
    glCreateProgram_ptr = create_program;
    glAttachShader_ptr = attach_shader;
    glLinkProgram_ptr = ignore_handle;
    glGetProgramiv_ptr = report_success;
    glDeleteProgram_ptr = ignore_handle;
    glUseProgram_ptr = use_program;
    ft_gpu_shader shader;
    if (shader.initialize("vertex", "fragment") != FT_ERR_SUCCESS)
        return (1);

    constexpr uint32_t CALLS = 30000000U;
    uint32_t index = 0;
    const auto start = std::chrono::steady_clock::now();
    while (index < CALLS)
    {
        shader.use();
        ++index;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    if (g_bound_program != 2U)
        return (1);
    std::printf("Shader use wrapper %.3f ns/call\n",
        std::chrono::duration<double, std::nano>(elapsed).count() / CALLS);
    return (0);
#else
    std::fprintf(stderr, "This benchmark needs replaceable GL function pointers.\n");
    return (1);
#endif
}
