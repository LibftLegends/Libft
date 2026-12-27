#include "../test_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/HTML/html_parser.hpp"
#include "../../Modules/HTML/html_writer_test_hooks.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include <cstdio>
#include <cstring>
#include <cerrno>
#include <string>
#include <filesystem>
#include <unistd.h>

namespace
{
struct string_output
{
    test_cma_failure_controller control{};
    char *result = ft_nullptr;

    int32_t begin()
    {
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_begin(control) == FT_ERR_SUCCESS);
    }

    ~string_output()
    {
        if (control.active)
        {
            cma_free(result);
            (void)test_cma_failure_controller_end(control);
        }
    }
};

struct file_output
{
    inline static thread_local file_output *active = ft_nullptr;
    char path[1024]{};
    int32_t opens = 0;
    int32_t writes = 0;
    int32_t closes = 0;
    int32_t deny = 0;
    int32_t writer = -1;
    ft_size_t sizes[3]{};
    ft_bool valid = FT_TRUE;
    ft_bool reject_close = FT_FALSE;
    int32_t real_close = FT_ERR_INTERNAL;

    int32_t prepare()
    {
        const auto fd = test_create_temp_file_from_template(path, sizeof(path), "htmlXXXXXX");
        if (fd < 0)
            return (0);
        const auto written = write(fd, "old", 3);
        return (close(fd) == 0 && written == 3);
    }

    static void opened(const char *)
    {
        ++active->opens;
    }

    static int64_t write_bytes(int32_t fd, const void *data, ft_size_t size)
    {
        auto &fixture = *active;
        if (fixture.writes < 3)
            fixture.sizes[fixture.writes] = size;
        if (fixture.writes == 0)
            fixture.writer = fd;
        ++fixture.writes;
        if (fd != fixture.writer)
            fixture.valid = FT_FALSE;
        if (fixture.writes == fixture.deny)
        {
            errno = EBADF;
            return (-1);
        }
        return (write(fd, data, static_cast<uint32_t>(size)));
    }

    static int32_t close_file(int32_t fd)
    {
        auto &fixture = *active;
        ++fixture.closes;
        if (fixture.writes && fixture.writer != fd)
            fixture.valid = FT_FALSE;
        fixture.real_close = su_close(fd);
        if (fixture.reject_close)
            return (FT_ERR_IO);
        return (fixture.real_close);
    }

    int32_t run(const char *target, html_node *node)
    {
        const auto previous_open = html_writer_open_for_test;
        const auto previous_close = html_writer_close_for_test;
        active = this;
        html_writer_open_for_test = opened;
        html_writer_close_for_test = close_file;
        su_set_write_syscall_hook(write_bytes);
        const auto status = html_write_to_file(target, node);
        su_reset_write_syscall_hook();
        html_writer_close_for_test = previous_close;
        html_writer_open_for_test = previous_open;
        active = ft_nullptr;
        return (status);
    }

    int32_t verify(const char *expected)
    {
        if (opens != 1 || closes != 1 || real_close != FT_ERR_SUCCESS || !valid)
            return (0);
        FILE *file = std::fopen(path, "rb");
        if (!file)
            return (0);
        char bytes[128]{};
        const auto count = std::fread(bytes, 1, sizeof(bytes), file);
        return (std::fclose(file) == 0 && count == std::strlen(expected)
            && std::memcmp(bytes, expected, count) == 0);
    }

    ~file_output()
    {
        if (path[0])
            (void)unlink(path);
    }
};
}

// HTML-WR-01
FT_TEST(test_html_writer_empty_string)
{
    string_output fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    fixture.result = html_write_to_string(ft_nullptr);
    FT_ASSERT(fixture.result != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp("", fixture.result));
    FT_ASSERT_EQ(1U, fixture.control.allocation_slots);
    return (1);
}

// HTML-WR-02
FT_TEST(test_html_writer_first_growth_denied)
{
    std::string text(65, 'x');
    const std::string expected = "<p>" + text + "</p>\n";
    char tag[] = "p";
    html_node node{tag, text.data(), ft_nullptr, ft_nullptr, ft_nullptr};
    string_output fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    auto &control = fixture.control;
    const auto armed = test_cma_failure_controller_fail_on_call(control,
        TEST_CMA_FAILURE_REALLOCATE, 1U);
    fixture.result = html_write_to_string(&node);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT(!fixture.result);
    FT_ASSERT_EQ(1U, control.allocation_attempts);
    FT_ASSERT_EQ(1U, control.reallocation_attempts);
    FT_ASSERT_EQ(128U, control.denied_size);
    FT_ASSERT_EQ(0U, control.allocation_slots);
    fixture.result = html_write_to_string(&node);
    FT_ASSERT(fixture.result != ft_nullptr);
    FT_ASSERT(expected == fixture.result);
    return (1);
}

// HTML-WR-04
FT_TEST(test_html_writer_second_growth_denied)
{
    std::string text(123, 'x');
    const std::string expected = "<p>" + text + "</p>\n";
    char tag[] = "p";
    html_node node{tag, text.data(), ft_nullptr, ft_nullptr, ft_nullptr};
    string_output fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    auto &control = fixture.control;
    const auto armed = test_cma_failure_controller_fail_on_call(control,
        TEST_CMA_FAILURE_REALLOCATE, 2U);
    fixture.result = html_write_to_string(&node);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT(!fixture.result);
    FT_ASSERT_EQ(1U, control.allocation_attempts);
    FT_ASSERT_EQ(2U, control.reallocation_attempts);
    FT_ASSERT_EQ(256U, control.denied_size);
    FT_ASSERT_EQ(0U, control.allocation_slots);
    fixture.result = html_write_to_string(&node);
    FT_ASSERT(fixture.result != ft_nullptr);
    FT_ASSERT(expected == fixture.result);
    return (1);
}

// HTML-WR-13
FT_TEST(test_html_writer_growth)
{
    std::string text(65, 'x');
    const std::string expected = "<p>" + text + "</p>\n";
    char tag[] = "p";
    html_node node{tag, text.data(), ft_nullptr, ft_nullptr, ft_nullptr};
    string_output fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    auto &control = fixture.control;
    fixture.result = html_write_to_string(&node);
    FT_ASSERT(fixture.result != ft_nullptr);
    FT_ASSERT(expected == fixture.result);
    FT_ASSERT_EQ(1U, control.allocation_attempts);
    FT_ASSERT_EQ(1U, control.reallocation_attempts);
    FT_ASSERT_EQ(128U, control.allocations[0].size);
    return (1);
}

// HTML-WR-14
FT_TEST(test_html_writer_exact_fit)
{
    std::string text(55, 'x');
    const std::string expected = "<p>" + text + "</p>\n";
    char tag[] = "p";
    html_node node{tag, text.data(), ft_nullptr, ft_nullptr, ft_nullptr};
    string_output fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    auto &control = fixture.control;
    fixture.result = html_write_to_string(&node);
    FT_ASSERT(fixture.result != ft_nullptr);
    FT_ASSERT(expected == fixture.result);
    FT_ASSERT_EQ(1U, control.allocation_attempts);
    FT_ASSERT_EQ(0U, control.reallocation_attempts);
    FT_ASSERT_EQ(64U, control.allocations[0].size);
    return (1);
}

// HTML-WR-05
FT_TEST(test_html_writer_siblings)
{
    char tag[] = "p";
    char text[] = "body";
    html_node node{tag, text, ft_nullptr, ft_nullptr, ft_nullptr};
    char child_tag[] = "b";
    char child_text[] = "bold";
    html_node child{child_tag, child_text, ft_nullptr, ft_nullptr, ft_nullptr};
    node.next = &child;
    string_output fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    fixture.result = html_write_to_string(&node);
    FT_ASSERT(fixture.result != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp("<p>body</p>\n<b>bold</b>\n", fixture.result));
    return (1);
}

// HTML-WR-06
FT_TEST(test_html_writer_mixed)
{
    char tag[] = "p";
    char text[] = "body";
    html_node node{tag, text, ft_nullptr, ft_nullptr, ft_nullptr};
    char child_tag[] = "b";
    char child_text[] = "bold";
    html_node child{child_tag, child_text, ft_nullptr, ft_nullptr, ft_nullptr};
    node.children = &child;
    string_output fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    fixture.result = html_write_to_string(&node);
    FT_ASSERT(fixture.result != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp("<p>body\n  <b>bold</b>\n</p>\n", fixture.result));
    return (1);
}

// HTML-WR-07
FT_TEST(test_html_writer_empty_text)
{
    char tag[] = "p";
    char text[] = "";
    html_node node{tag, text, ft_nullptr, ft_nullptr, ft_nullptr};
    string_output fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    fixture.result = html_write_to_string(&node);
    FT_ASSERT(fixture.result != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp("<p></p>\n", fixture.result));
    return (1);
}

// HTML-WR-15
FT_TEST(test_html_writer_skip_incomplete)
{
    char tag[] = "p";
    char text[] = "body";
    html_node node{tag, text, ft_nullptr, ft_nullptr, ft_nullptr};
    char key[] = "id";
    char value[] = "ok";
    html_attr complete{key, value, ft_nullptr};
    html_attr incomplete{key, ft_nullptr, &complete};
    node.attributes = &incomplete;
    string_output fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    fixture.result = html_write_to_string(&node);
    FT_ASSERT(fixture.result != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp("<p id=\"ok\">body</p>\n", fixture.result));
    return (1);
}

// HTML-WR-03
FT_TEST(test_html_writer_null_path)
{
    char tag[] = "p";
    char text[] = "body";
    html_node node{tag, text, ft_nullptr, ft_nullptr, ft_nullptr};
    file_output file;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, file.run(ft_nullptr, &node));
    FT_ASSERT_EQ(0, file.opens);
    FT_ASSERT_EQ(0, file.writes);
    FT_ASSERT_EQ(0, file.closes);
    return (1);
}

// HTML-WR-08
FT_TEST(test_html_writer_missing_parent)
{
    char tag[] = "p";
    char text[] = "body";
    html_node node{tag, text, ft_nullptr, ft_nullptr, ft_nullptr};
    file_output file;
    FT_ASSERT_EQ(1, file.prepare());
    const std::string folder = std::string(file.path) + ".dir";
    FT_ASSERT_EQ(true, std::filesystem::create_directory(folder));
    const std::string missing = folder + "/missing/output.html";
    const int32_t result = file.run(missing.c_str(), &node);
    FT_ASSERT_EQ(true, std::filesystem::remove(folder));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    FT_ASSERT_EQ(1, file.opens);
    FT_ASSERT_EQ(0, file.writes);
    FT_ASSERT_EQ(0, file.closes);
    return (1);
}

// HTML-WR-09
FT_TEST(test_html_writer_empty_file)
{
    file_output file;
    FT_ASSERT_EQ(1, file.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file.run(file.path, ft_nullptr));
    FT_ASSERT_EQ(0, file.writes);
    FT_ASSERT_EQ(1, file.verify(""));
    return (1);
}

// HTML-WR-10
FT_TEST(test_html_writer_final_flush_failure)
{
    char tag[] = "p";
    char text[] = "body";
    html_node node{tag, text, ft_nullptr, ft_nullptr, ft_nullptr};
    file_output file;
    FT_ASSERT_EQ(1, file.prepare());
    file.deny = 1;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, file.run(file.path, &node));
    FT_ASSERT_EQ(1, file.writes);
    FT_ASSERT_EQ(1, file.verify(""));
    FT_ASSERT_EQ(12U, file.sizes[0]);
    return (1);
}

// HTML-WR-11
FT_TEST(test_html_writer_direct_span_failure)
{
    char tag[] = "p";
    std::string text(20000, 'x');
    html_node node{tag, text.data(), ft_nullptr, ft_nullptr, ft_nullptr};
    file_output file;
    FT_ASSERT_EQ(1, file.prepare());
    file.deny = 2;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, file.run(file.path, &node));
    FT_ASSERT_EQ(2, file.writes);
    FT_ASSERT_EQ(1, file.verify("<p>"));
    FT_ASSERT_EQ(3U, file.sizes[0]);
    FT_ASSERT_EQ(20000U, file.sizes[1]);
    return (1);
}

// HTML-WR-12
FT_TEST(test_html_writer_close_failure)
{
    char tag[] = "p";
    char text[] = "body";
    html_node node{tag, text, ft_nullptr, ft_nullptr, ft_nullptr};
    file_output file;
    FT_ASSERT_EQ(1, file.prepare());
    file.reject_close = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, file.run(file.path, &node));
    FT_ASSERT_EQ(1, file.writes);
    FT_ASSERT_EQ(1, file.verify("<p>body</p>\n"));
    return (1);
}
