#include "../test_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/JSon/document.hpp"
#include "../../Modules/CPP_class/class_big_number.hpp"
#include "../../Modules/Parser/document_backend.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstdio>
#include <cstring>
#include <string>
#include <unistd.h>
#include <fcntl.h>
#include "../../Modules/System_utils/system_utils.hpp"

namespace
{
constexpr char CONTENT[] = "{\"next\":{\"key\":\"new\"}}";
constexpr char SERIALIZED[] = "{\n  \"sample\": {\n    \"key\": \"value\"\n  }\n}\n";

struct counting_source : ft_document_source
{
    int32_t calls = 0;
    int32_t status = FT_ERR_SUCCESS;

    int32_t read_all(ft_string &output) override
    {
        ++calls;
        if (status != FT_ERR_SUCCESS)
            return (status);
        return (output.assign(CONTENT, sizeof(CONTENT) - 1U));
    }
};

struct counting_sink : ft_document_sink
{
    int32_t calls = 0;
    int32_t status = FT_ERR_SUCCESS;
    std::string bytes;

    int32_t write_all(const char *data, ft_size_t length) override
    {
        ++calls;
        bytes.assign(data, length);
        return (status);
    }
};

struct document_io
{
    json_document doc;
    json_group *group = ft_nullptr;
    json_item *item = ft_nullptr;
    json_item *extra = ft_nullptr;
    json_group *detached = ft_nullptr;
    test_cma_failure_controller control{};
    char path[1024]{};

    int32_t setup()
    {
        if (doc.initialize() != FT_ERR_SUCCESS || doc.enable_thread_safety() != FT_ERR_SUCCESS)
            return (0);
        group = doc.create_group("sample");
        if (!group)
            return (0);
        doc.append_group(group);
        item = doc.create_item("key", "value");
        if (!item)
            return (0);
        doc.add_item(group, item);
        return (intact());
    }

    int32_t intact() const
    {
        return (doc.get_groups() == group && !group->next && group->items == item
            && !item->next && !item->is_big_number && std::strcmp(item->value, "value") == 0);
    }

    int32_t prepare(const char *text)
    {
        const auto fd = test_create_temp_file_from_template(path, sizeof(path), "jdocXXXXXX");
        if (fd < 0)
            return (0);
        const auto written = write(fd, text, static_cast<uint32_t>(std::strlen(text)));
        return (close(fd) == 0 && written >= 0 && static_cast<ft_size_t>(written) == std::strlen(text));
    }

    int32_t contains(const char *expected)
    {
        auto *input = std::fopen(path, "rb");
        if (!input)
            return (0);
        char bytes[128]{};
        const auto size = std::fread(bytes, 1, sizeof(bytes), input);
        return (std::fclose(input) == 0 && size == std::strlen(expected)
            && std::memcmp(bytes, expected, size) == 0);
    }

    int32_t track()
    {
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_begin(control) == FT_ERR_SUCCESS);
    }

    ~document_io()
    {
        if (control.active)
            (void)test_cma_failure_controller_end(control);
        if (extra)
            json_free_items(extra);
        if (detached)
            json_free_groups(detached);
        if (path[0])
            (void)unlink(path);
    }
};
}

// JLK-01
FT_TEST(test_json_doc_lock_create_group)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    FT_ASSERT_EQ(1, f.track());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.create_group("other");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    const auto attempts = f.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(f.control));
    FT_ASSERT_EQ(0U, attempts);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    auto *created = doc.create_group("other");
    FT_ASSERT(created);
    json_free_groups(created);
    return (1);
}

// JLK-02
FT_TEST(test_json_doc_lock_create_item_string)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    FT_ASSERT_EQ(1, f.track());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.create_item("other", "replacement");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    const auto attempts = f.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(f.control));
    FT_ASSERT_EQ(0U, attempts);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    auto *created = doc.create_item("other", "replacement");
    FT_ASSERT(created);
    json_free_items(created);
    return (1);
}

// JLK-03
FT_TEST(test_json_doc_lock_create_item_big)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    ft_big_number number;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, number.initialize());
    number.assign("47");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, number.get_error());
    FT_ASSERT_EQ(1, f.track());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.create_item("other", number);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    const auto attempts = f.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(f.control));
    FT_ASSERT_EQ(0U, attempts);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    FT_ASSERT_STR_EQ("47", number.c_str());
    auto *created = doc.create_item("other", number);
    FT_ASSERT(created);
    json_free_items(created);
    return (1);
}

// JLK-04
FT_TEST(test_json_doc_lock_create_item_int)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    FT_ASSERT_EQ(1, f.track());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.create_item("other", 42);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    const auto attempts = f.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(f.control));
    FT_ASSERT_EQ(0U, attempts);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    auto *created = doc.create_item("other", 42);
    FT_ASSERT(created);
    json_free_items(created);
    return (1);
}

// JLK-05
FT_TEST(test_json_doc_lock_create_item_bool)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    FT_ASSERT_EQ(1, f.track());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.create_item("other", FT_TRUE);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    const auto attempts = f.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(f.control));
    FT_ASSERT_EQ(0U, attempts);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    auto *created = doc.create_item("other", FT_TRUE);
    FT_ASSERT(created);
    json_free_items(created);
    return (1);
}

// JLK-06
FT_TEST(test_json_doc_lock_add_item)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    f.extra = doc.create_item("more", "detached");
    FT_ASSERT(f.extra);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.add_item(f.group, f.extra);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(1, f.intact());
    doc.add_item(f.group, f.extra);
    FT_ASSERT(f.item->next == f.extra);
    f.extra = ft_nullptr;
    return (1);
}

// JLK-07
FT_TEST(test_json_doc_lock_append_group)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    f.detached = doc.create_group("detached");
    FT_ASSERT(f.detached);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.append_group(f.detached);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(1, f.intact());
    doc.append_group(f.detached);
    FT_ASSERT(f.group->next == f.detached);
    f.detached = ft_nullptr;
    return (1);
}

// JLK-08
FT_TEST(test_json_doc_lock_write_to_file)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    FT_ASSERT_EQ(1, f.prepare(CONTENT));
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.write_to_file(f.path);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, f.intact());
    FT_ASSERT_EQ(1, f.contains(CONTENT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.write_to_file(f.path));
    FT_ASSERT_EQ(1, f.contains(SERIALIZED));
    return (1);
}

// JLK-09
FT_TEST(test_json_doc_lock_write_to_backend)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    counting_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.write_to_backend(sink);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, f.intact());
    FT_ASSERT(!sink.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.write_to_backend(sink));
    FT_ASSERT(sink.calls == 1 && sink.bytes == SERIALIZED);
    return (1);
}

// JLK-10
FT_TEST(test_json_doc_lock_write_to_string)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    FT_ASSERT_EQ(1, f.track());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.write_to_string();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    const auto attempts = f.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(f.control));
    FT_ASSERT_EQ(0U, attempts);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    auto *bytes = doc.write_to_string();
    FT_ASSERT(bytes);
    const ft_bool exact = std::strcmp(bytes, SERIALIZED) == 0;
    cma_free(bytes);
    FT_ASSERT(exact);
    return (1);
}

// JLK-11
FT_TEST(test_json_doc_lock_read_from_file)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    FT_ASSERT_EQ(1, f.prepare(CONTENT));
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.read_from_file(f.path);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, f.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_file(f.path));
    FT_ASSERT_STR_EQ("new", doc.get_value_by_pointer("/next/key"));
    return (1);
}

// JLK-12
FT_TEST(test_json_doc_lock_read_from_file_streaming)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    FT_ASSERT_EQ(1, f.prepare(CONTENT));
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.read_from_file_streaming(f.path, 7U);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, f.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_file_streaming(f.path, 7U));
    FT_ASSERT_STR_EQ("new", doc.get_value_by_pointer("/next/key"));
    return (1);
}

// JLK-13
FT_TEST(test_json_doc_lock_read_from_backend)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    counting_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.read_from_backend(source);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, f.intact());
    FT_ASSERT(!source.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_backend(source));
    FT_ASSERT_STR_EQ("new", doc.get_value_by_pointer("/next/key"));
    return (1);
}

// JLK-14
FT_TEST(test_json_doc_lock_read_from_string)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.read_from_string(CONTENT);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, f.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_string(CONTENT));
    FT_ASSERT_STR_EQ("new", doc.get_value_by_pointer("/next/key"));
    return (1);
}

// JLK-15
FT_TEST(test_json_doc_lock_find_group)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.find_group("sample");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    FT_ASSERT(doc.find_group("sample") == f.group);
    return (1);
}

// JLK-16
FT_TEST(test_json_doc_lock_find_item)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.find_item(f.group, "key");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    FT_ASSERT(doc.find_item(f.group, "key") == f.item);
    return (1);
}

// JLK-17
FT_TEST(test_json_doc_lock_find_item_by_pointer)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.find_item_by_pointer("/sample/key");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    FT_ASSERT(doc.find_item_by_pointer("/sample/key") == f.item);
    return (1);
}

// JLK-18
FT_TEST(test_json_doc_lock_get_value_by_pointer)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.get_value_by_pointer("/sample/key");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    FT_ASSERT(doc.get_value_by_pointer("/sample/key") == f.item->value);
    return (1);
}

// JLK-19
FT_TEST(test_json_doc_lock_remove_group)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.remove_group("sample");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(1, f.intact());
    doc.remove_group("sample");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(!doc.get_groups());
    return (1);
}

// JLK-20
FT_TEST(test_json_doc_lock_remove_item)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.remove_item(f.group, "key");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(1, f.intact());
    doc.remove_item(f.group, "key");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(!f.group->items);
    return (1);
}

// JLK-21
FT_TEST(test_json_doc_lock_update_item_string)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.update_item(f.group, "key", "replacement");
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(1, f.intact());
    doc.update_item(f.group, "key", "replacement");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT_STR_EQ("replacement", doc.get_value_by_pointer("/sample/key"));
    return (1);
}

// JLK-22
FT_TEST(test_json_doc_lock_update_item_big)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    ft_big_number number;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, number.initialize());
    number.assign("47");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, number.get_error());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.update_item(f.group, "key", number);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(1, f.intact());
    FT_ASSERT_STR_EQ("47", number.c_str());
    doc.update_item(f.group, "key", number);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT_STR_EQ("47", doc.get_value_by_pointer("/sample/key"));
    return (1);
}

// JLK-23
FT_TEST(test_json_doc_lock_update_item_int)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.update_item(f.group, "key", 42);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(1, f.intact());
    doc.update_item(f.group, "key", 42);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT_STR_EQ("42", doc.get_value_by_pointer("/sample/key"));
    return (1);
}

// JLK-24
FT_TEST(test_json_doc_lock_update_item_bool)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.update_item(f.group, "key", FT_TRUE);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(1, f.intact());
    doc.update_item(f.group, "key", FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT_STR_EQ("true", doc.get_value_by_pointer("/sample/key"));
    return (1);
}

// JLK-25
FT_TEST(test_json_doc_lock_clear)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    doc.clear();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(1, f.intact());
    doc.clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(!doc.get_groups());
    return (1);
}

// JLK-26
FT_TEST(test_json_doc_lock_get_groups)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.get_groups();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(1, f.intact());
    FT_ASSERT(doc.get_groups() == f.group);
    return (1);
}

// JLK-27
FT_TEST(test_json_doc_lock_get_error)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    doc.set_manual_error(FT_ERR_IO);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.get_error();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_IO, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// JLK-28
FT_TEST(test_json_doc_lock_get_error_str)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    doc.set_manual_error(FT_ERR_IO);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = doc.get_error_str();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_IO, diagnostic);
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_SYS_MUTEX_LOCK_FAILED), result);
    FT_ASSERT_EQ(1, f.intact());
    return (1);
}

// JDI-01
FT_TEST(test_json_doc_free_memory_source)
{
    ft_memory_document_source input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    input.set_data(CONTENT, sizeof(CONTENT) - 1U);
    auto *groups = json_read_from_backend(input);
    FT_ASSERT(groups);
    const ft_bool valid = !groups->next && std::strcmp(groups->name, "next") == 0
        && groups->items && std::strcmp(groups->items->key, "key") == 0
        && std::strcmp(groups->items->value, "new") == 0;
    json_free_groups(groups);
    FT_ASSERT(valid);
    return (1);
}

// JDI-02
FT_TEST(test_json_doc_memory_source)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    ft_memory_document_source input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    input.set_data(CONTENT, sizeof(CONTENT) - 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_backend(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT_STR_EQ("new", doc.get_value_by_pointer("/next/key"));
    return (1);
}

// JDI-03
FT_TEST(test_json_doc_empty_string)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_string("{}"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(!doc.get_groups());
    return (1);
}

// JDI-04
FT_TEST(test_json_doc_empty_file)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    FT_ASSERT_EQ(1, f.prepare("{}"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_file(f.path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(!doc.get_groups());
    return (1);
}

// JDI-05
FT_TEST(test_json_doc_empty_stream)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    FT_ASSERT_EQ(1, f.prepare("{}"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_file_streaming(f.path, 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(!doc.get_groups());
    return (1);
}

// JDI-06
FT_TEST(test_json_doc_empty_backend)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    ft_memory_document_source input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    input.set_data("{}", 2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_backend(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    FT_ASSERT(!doc.get_groups());
    return (1);
}

// JDI-07
FT_TEST(test_json_doc_source_error)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    counting_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, doc.read_from_backend(source));
    FT_ASSERT_EQ(FT_ERR_IO, doc.get_error());
    FT_ASSERT_EQ(1, source.calls);
    return (1);
}

// JDI-08
FT_TEST(test_json_doc_absent_file)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    FT_ASSERT_EQ(1, f.prepare(CONTENT));
    FT_ASSERT_EQ(0, unlink(f.path));
    int32_t fd = -1;
    int32_t error = FT_ERR_SUCCESS;
    const auto status = su_open_with_error(f.path, O_RDONLY, 0, &fd, &error);
    FT_ASSERT(status != FT_ERR_SUCCESS && fd == -1);
    FT_ASSERT_EQ(error, doc.read_from_file(f.path));
    FT_ASSERT_EQ(error, doc.get_error());
    return (1);
}

// JDI-09
FT_TEST(test_json_doc_parser_denial)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    doc.clear();
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, 1U));
    const auto result = doc.read_from_string(CONTENT);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, diagnostic);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(f.control.denied_size > 0U);
    FT_ASSERT_EQ(1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(f.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_string(CONTENT));
    FT_ASSERT_STR_EQ("new", doc.get_value_by_pointer("/next/key"));
    return (1);
}

// JDI-10
FT_TEST(test_json_doc_sink_error)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    counting_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.bytes.reserve(sizeof(SERIALIZED));
    FT_ASSERT_EQ(1, f.track());
    sink.status = FT_ERR_IO;
    const auto result = doc.write_to_backend(sink);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(FT_ERR_IO, diagnostic);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(f.control));
    FT_ASSERT(sink.calls == 1 && sink.bytes == SERIALIZED);
    return (1);
}

// JDI-11
FT_TEST(test_json_doc_serialization_denial)
{
    document_io f;
    FT_ASSERT_EQ(1, f.setup());
    auto &doc = f.doc;
    counting_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    FT_ASSERT_EQ(1, f.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, 1U));
    const auto result = doc.write_to_backend(sink);
    const auto diagnostic = doc.get_error();
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, diagnostic);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(f.control.denied_size > 0U);
    FT_ASSERT_EQ(1U, f.control.allocation_attempts);
    FT_ASSERT(!sink.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(f.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.write_to_backend(sink));
    FT_ASSERT(sink.calls == 1 && sink.bytes == SERIALIZED);
    return (1);
}
