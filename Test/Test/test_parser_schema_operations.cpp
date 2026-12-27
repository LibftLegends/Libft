#include "test_parser_dom_fixture.hpp"

// PSF-01
FT_TEST(test_parser_schema_public_lock_failure)
{
    ft_dom_schema schema;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    int32_t result;
    int32_t diagnostic;
    {
        parser_lock_error fault;
        result = schema.lock(&acquired);
        diagnostic = schema.get_error();
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(!acquired);
    return (1);
}

// PSF-05
FT_TEST(test_parser_report_public_lock_failure)
{
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    int32_t result;
    int32_t diagnostic;
    {
        parser_lock_error fault;
        result = report.lock(&acquired);
        diagnostic = report.get_error();
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(!acquired);
    return (1);
}

// PSF-02
FT_TEST(test_parser_schema_rule_lock_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_schema schema;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.enable_thread_safety());
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    int32_t result;
    int32_t diagnostic;
    {
        parser_lock_error fault;
        result = schema.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE);
        diagnostic = schema.get_error();
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(0U, schema._rules.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE));
    FT_ASSERT_EQ(1U, schema._rules.size());
    return (1);
}

// PSF-10
FT_TEST(test_parser_report_error_lock_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.enable_thread_safety());
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    int32_t result;
    int32_t diagnostic;
    {
        parser_lock_error fault;
        result = report.add_error(path, message);
        diagnostic = report.get_error();
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(0U, report.errors().size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.add_error(path, message));
    FT_ASSERT_EQ(1U, report.errors().size());
    return (1);
}

// PSF-03
FT_TEST(test_parser_validate_failed_schema_lock)
{
    ft_dom_schema schema;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.initialize());
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.add_error(path, message));
    report.mark_invalid();
    parser_tree tree;
    FT_ASSERT_EQ(1, tree.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.add_rule(path, FT_DOM_NODE_ELEMENT, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.enable_thread_safety());
    int32_t result;
    int32_t diagnostic;
    {
        parser_lock_error fault;
        result = schema.validate(tree.doc, report);
        diagnostic = schema.get_error();
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(report.valid());
    FT_ASSERT_EQ(0U, report.errors().size());
    return (1);
}

// PSF-04
FT_TEST(test_parser_validate_failed_report_lock)
{
    ft_dom_schema schema;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.initialize());
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.add_error(path, message));
    report.mark_invalid();
    parser_tree tree;
    FT_ASSERT_EQ(1, tree.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.add_rule(path, FT_DOM_NODE_ELEMENT, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.enable_thread_safety());
    int32_t result;
    int32_t diagnostic;
    {
        parser_lock_error fault;
        result = schema.validate(tree.doc, report);
        diagnostic = schema.get_error();
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(!report.valid());
    FT_ASSERT_EQ(1U, report.errors().size());
    FT_ASSERT_EQ(0, ft_strcmp("child", report.errors()[0].path.c_str()));
    FT_ASSERT_EQ(0, ft_strcmp("invalid", report.errors()[0].message.c_str()));
    return (1);
}

// PSF-06
FT_TEST(test_parser_report_lock_failure_reset)
{
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.add_error(path, message));
    report.mark_invalid();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.enable_thread_safety());
    int32_t result;
    int32_t diagnostic;
    {
        parser_lock_error fault;
        result = report.reset();
        diagnostic = report.get_error();
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(!report.valid());
    FT_ASSERT_EQ(1U, report.errors().size());
    FT_ASSERT_EQ(0, ft_strcmp("child", report.errors()[0].path.c_str()));
    FT_ASSERT_EQ(0, ft_strcmp("invalid", report.errors()[0].message.c_str()));
    return (1);
}

// PSF-07
FT_TEST(test_parser_report_lock_failure_mark_valid)
{
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child"));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("invalid"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.add_error(path, message));
    report.mark_invalid();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.enable_thread_safety());
    int32_t diagnostic;
    {
        parser_lock_error fault;
        report.mark_valid();
        diagnostic = report.get_error();
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(!report.valid());
    FT_ASSERT_EQ(1U, report.errors().size());
    FT_ASSERT_EQ(0, ft_strcmp("child", report.errors()[0].path.c_str()));
    FT_ASSERT_EQ(0, ft_strcmp("invalid", report.errors()[0].message.c_str()));
    return (1);
}

// PSF-08
FT_TEST(test_parser_report_lock_failure_mark_invalid)
{
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.enable_thread_safety());
    int32_t diagnostic;
    {
        parser_lock_error fault;
        report.mark_invalid();
        diagnostic = report.get_error();
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT(report.valid());
    FT_ASSERT_EQ(0U, report.errors().size());
    return (1);
}

// PSF-09
FT_TEST(test_parser_report_lock_failure_valid)
{
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.enable_thread_safety());
    ft_bool result;
    int32_t diagnostic;
    {
        parser_lock_error fault;
        result = report.valid();
        diagnostic = report.get_error();
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, diagnostic);
    FT_ASSERT_EQ(FT_FALSE, result);
    FT_ASSERT(report.valid());
    FT_ASSERT_EQ(0U, report.errors().size());
    return (1);
}

// PSR-01
FT_TEST(test_parser_optional_path_absent)
{
    ft_dom_schema schema;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.initialize());
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    parser_tree tree;
    FT_ASSERT_EQ(1, tree.prepare());
    ft_string path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize("child/missing"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.add_rule(path, FT_DOM_NODE_VALUE, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.validate(tree.doc, report));
    FT_ASSERT(report.valid());
    FT_ASSERT_EQ(0U, report.errors().size());
    return (1);
}

// PSR-02
FT_TEST(test_parser_document_without_root)
{
    ft_dom_schema schema;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.initialize());
    ft_dom_validation_report report;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, report.initialize());
    ft_dom_document document;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schema.validate(document, report));
    FT_ASSERT(!report.valid());
    FT_ASSERT_EQ(1U, report.errors().size());
    FT_ASSERT_EQ(0, ft_strcmp("<root>", report.errors()[0].path.c_str()));
    FT_ASSERT_EQ(0, ft_strcmp("Document has no root node", report.errors()[0].message.c_str()));
    return (1);
}
