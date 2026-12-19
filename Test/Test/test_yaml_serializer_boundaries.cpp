#include "../test_internal.hpp"
#include "../../Modules/YAML/yaml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Template/pair.hpp"
#include <cstring>
#include <memory>
#include "test_cma_failure_injection.hpp"
#include "../../Modules/CMA/cma_internal.hpp"

class yaml_test_source : public ft_memory_document_source
{
    public:
        ft_size_t calls;
        ft_bool initialized_output;
        int32_t result;

        yaml_test_source() noexcept;
        ~yaml_test_source() override;
        yaml_test_source(const yaml_test_source &) = delete;
        yaml_test_source(yaml_test_source &&) = delete;
        yaml_test_source &operator=(const yaml_test_source &) = delete;
        yaml_test_source &operator=(yaml_test_source &&) = delete;
        int32_t read_all(ft_string &output) override;
};

yaml_test_source::yaml_test_source() noexcept
    : calls(0), initialized_output(FT_FALSE), result(FT_ERR_SUCCESS)
{
    return ;
}

yaml_test_source::~yaml_test_source()
{
    return ;
}

int32_t yaml_test_source::read_all(ft_string &output)
{
    ++this->calls;
    this->initialized_output = output.is_initialised();
    if (this->result != FT_ERR_SUCCESS)
        return (this->result);
    if (!this->initialized_output)
        return (FT_ERR_INVALID_STATE);
    return (ft_memory_document_source::read_all(output));
}

class yaml_test_sink : public ft_memory_document_sink
{
    public:
        ft_size_t calls;

        yaml_test_sink() noexcept;
        ~yaml_test_sink() override;
        yaml_test_sink(const yaml_test_sink &) = delete;
        yaml_test_sink(yaml_test_sink &&) = delete;
        yaml_test_sink &operator=(const yaml_test_sink &) = delete;
        yaml_test_sink &operator=(yaml_test_sink &&) = delete;
        int32_t write_all(const char *data, ft_size_t size) override;
};

yaml_test_sink::yaml_test_sink() noexcept : calls(0)
{
    return ;
}

yaml_test_sink::~yaml_test_sink()
{
    return ;
}

int32_t yaml_test_sink::write_all(const char *data, ft_size_t size)
{
    ++this->calls;
    return (ft_memory_document_sink::write_all(data, size));
}

struct yaml_callback_state
{
    ft_size_t calls;
    int32_t result;
    ft_bool observed;
};

static int32_t build_yaml(yaml_value &root, void *data) noexcept
{
    yaml_callback_state &state = *static_cast<yaml_callback_state *>(data);

    ++state.calls;
    if (state.result != FT_ERR_SUCCESS)
        return (state.result);
    return (root.assign_scalar("hello", 5));
}

static int32_t inspect_yaml(const yaml_value &root, void *data) noexcept
{
    yaml_callback_state &state = *static_cast<yaml_callback_state *>(data);
    ft_string key;

    ++state.calls;
    if (root.get_type() != YAML_MAP || key.initialize("name") != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_ARGUMENT);
    const yaml_value *value = root.get_map().at(key);
    state.observed = value && value->get_type() == YAML_SCALAR
        && std::strcmp(value->get_scalar().c_str(), "Ada") == 0;
    return (state.result);
}

FT_TEST(test_yaml_serialize_backend_success)
{
    yaml_test_sink sink;
    ft_string output;
    yaml_callback_state state = {0, FT_ERR_SUCCESS, FT_FALSE};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_storage(&output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        yaml_serialize_to_backend(build_yaml, &state, sink));
    FT_ASSERT_EQ(1U, state.calls);
    FT_ASSERT_EQ(1U, sink.calls);
    FT_ASSERT_EQ(0, std::strcmp("hello\n", output.c_str()));
    return (1);
}

FT_TEST(test_yaml_serialize_backend_callback_error)
{
    yaml_test_sink sink;
    ft_string output;
    yaml_callback_state state = {0, FT_ERR_NOT_FOUND, FT_FALSE};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_storage(&output);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND,
        yaml_serialize_to_backend(build_yaml, &state, sink));
    FT_ASSERT_EQ(1U, state.calls);
    FT_ASSERT_EQ(0U, sink.calls);
    FT_ASSERT_EQ(0, std::strcmp("old", output.c_str()));
    return (1);
}

FT_TEST(test_yaml_serialize_backend_null_callback)
{
    yaml_test_sink sink;
    ft_string output;
    yaml_callback_state state = {0, FT_ERR_SUCCESS, FT_FALSE};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_storage(&output);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        yaml_serialize_to_backend(ft_nullptr, &state, sink));
    FT_ASSERT_EQ(0U, state.calls);
    FT_ASSERT_EQ(0U, sink.calls);
    FT_ASSERT_EQ(0, std::strcmp("old", output.c_str()));
    return (1);
}

FT_TEST(test_yaml_serialize_backend_sink_error)
{
    yaml_test_sink sink;
    ft_string output;
    yaml_callback_state state = {0, FT_ERR_SUCCESS, FT_FALSE};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE,
        yaml_serialize_to_backend(build_yaml, &state, sink));
    FT_ASSERT_EQ(1U, state.calls);
    FT_ASSERT_EQ(1U, sink.calls);
    FT_ASSERT_EQ(0, std::strcmp("old", output.c_str()));
    return (1);
}

FT_TEST(test_yaml_deserialize_backend_success)
{
    yaml_callback_state state = {0, FT_ERR_SUCCESS, FT_FALSE};
    yaml_test_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("name: Ada\n", 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        yaml_deserialize_from_backend(source, inspect_yaml, &state));
    FT_ASSERT_EQ(1U, source.calls);
    FT_ASSERT_EQ(1U, state.calls);
    FT_ASSERT_EQ(FT_TRUE, state.observed);
    return (1);
}

FT_TEST(test_yaml_deserialize_backend_callback_error)
{
    yaml_callback_state state = {0, FT_ERR_NOT_FOUND, FT_FALSE};
    yaml_test_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("name: Ada\n", 10);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND,
        yaml_deserialize_from_backend(source, inspect_yaml, &state));
    FT_ASSERT_EQ(1U, source.calls);
    FT_ASSERT_EQ(1U, state.calls);
    FT_ASSERT_EQ(FT_TRUE, state.observed);
    return (1);
}

FT_TEST(test_yaml_deserialize_backend_null_callback)
{
    yaml_callback_state state = {0, FT_ERR_SUCCESS, FT_FALSE};
    yaml_test_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("name: Ada\n", 10);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        yaml_deserialize_from_backend(source, ft_nullptr, &state));
    FT_ASSERT_EQ(0U, source.calls);
    FT_ASSERT_EQ(0U, state.calls);
    FT_ASSERT_EQ(FT_FALSE, state.observed);
    return (1);
}

FT_TEST(test_yaml_deserialize_backend_source_error)
{
    yaml_callback_state state = {0, FT_ERR_SUCCESS, FT_FALSE};
    yaml_test_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("name: Ada\n", 10);
    source.result = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        yaml_deserialize_from_backend(source, inspect_yaml, &state));
    FT_ASSERT_EQ(1U, source.calls);
    FT_ASSERT_EQ(0U, state.calls);
    FT_ASSERT_EQ(FT_FALSE, state.observed);
    return (1);
}

FT_TEST(test_yaml_deserialize_string_callback_error)
{
    ft_string content;
    yaml_callback_state state = {0, FT_ERR_NOT_FOUND, FT_FALSE};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, content.initialize("name: Ada\n"));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND,
        yaml_deserialize_from_string(content, inspect_yaml, &state));
    FT_ASSERT_EQ(1U, state.calls);
    FT_ASSERT_EQ(FT_TRUE, state.observed);
    return (1);
}

FT_TEST(test_yaml_backend_initialized_output)
{
    yaml_test_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("name: Ada\n", 10);
    const std::unique_ptr<yaml_value> root(yaml_read_from_backend(source));
    FT_ASSERT_EQ(1U, source.calls);
    FT_ASSERT(source.initialized_output);
    FT_ASSERT(root && root->get_type() == YAML_MAP);
    FT_ASSERT_EQ(1U, root->get_map_keys().size());
    yaml_callback_state state = {0, FT_ERR_SUCCESS, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inspect_yaml(*root, &state));
    FT_ASSERT_EQ(FT_TRUE, state.observed);
    return (1);
}

FT_TEST(test_yaml_backend_read_error_skips_parse)
{
    yaml_test_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("name: Ada\n", 10);
    source.result = FT_ERR_IO;
    test_cma_failure_controller controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    yaml_value *result = yaml_read_from_backend(source);
    const ft_bool missing = result == ft_nullptr;
    yaml_free(result);
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, controller.allocation_attempts);
    FT_ASSERT_EQ(1U, source.calls);
    FT_ASSERT_EQ(FT_TRUE, missing);
    return (1);
}

FT_TEST(test_yaml_writer_heap_output_denial)
{
    yaml_value root;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.assign_scalar("hello", 5));
    test_cma_failure_controller controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    g_cma_malloc_failure_for_test = {};
    ft_string *output = yaml_write_to_string(&root);
    const ft_bool missing = output == ft_nullptr;
    delete output;
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT_EQ(sizeof(ft_string), failure.size);
    FT_ASSERT_EQ(FT_TRUE, missing);
    return (1);
}

FT_TEST(test_yaml_deserialize_parser_denial)
{
    ft_string content;
    yaml_callback_state state = {0, FT_ERR_SUCCESS, FT_FALSE};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, content.initialize("name: Ada\n"));
    test_cma_failure_controller controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    g_cma_malloc_failure_for_test = {};
    const int32_t status = yaml_deserialize_from_string(content, inspect_yaml, &state);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT_EQ(sizeof(yaml_value), failure.size);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(0U, state.calls);
    return (1);
}
