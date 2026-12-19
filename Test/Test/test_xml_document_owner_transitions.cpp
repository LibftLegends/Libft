#include "../test_internal.hpp"
#include "../../Modules/XML/xml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "test_lifecycle_guard_fixture.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/Template/move.hpp"

#ifdef LIBFT_TEST_BUILD

FT_TEST(test_xml_destroy_fresh)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, document._initialised_state);
    FT_ASSERT(!document._root && !document._mutex);
    return (1);
}

FT_TEST(test_xml_destroy_repeated)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT(!document._root && !document._mutex);
    return (1);
}

FT_TEST(test_xml_destroy_populated)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<x>text</x>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT(!document._root && !document._mutex);
    return (1);
}

FT_TEST(test_xml_destroy_synchronized)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<x>text</x>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT(!document._root && !document._mutex);
    return (1);
}

FT_TEST(test_xml_destructor_fresh)
{
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    {
        xml_document document;
    }
    const ft_size_t live = controller.allocation_slots;
    const ft_size_t attempts = controller.allocation_attempts;
    const int32_t status = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, attempts);
    FT_ASSERT_EQ(0U, live);
    return (1);
}

FT_TEST(test_xml_destructor_destroyed)
{
    test_cma_failure_controller controller;
    int32_t initialized;
    int32_t destroyed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    {
        xml_document document;
        initialized = document.initialize();
        destroyed = document.destroy();
    }
    const ft_size_t live = controller.allocation_slots;
    const ft_size_t attempts = controller.allocation_attempts;
    const int32_t status = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialized);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroyed);
    FT_ASSERT_EQ(0U, attempts);
    FT_ASSERT_EQ(0U, live);
    return (1);
}

FT_TEST(test_xml_destructor_populated)
{
    test_cma_failure_controller controller;
    int32_t initialized;
    int32_t loaded;
    int32_t enabled;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    {
        xml_document document;
        initialized = document.initialize();
        loaded = document.load_from_string("<root><child/></root>");
        enabled = document.enable_thread_safety();
    }
    const ft_size_t live = controller.allocation_slots;
    const ft_size_t attempts = controller.allocation_attempts;
    const int32_t status = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialized);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, loaded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, enabled);
    FT_ASSERT(attempts > 0);
    FT_ASSERT_EQ(0U, live);
    return (1);
}

FT_TEST(test_xml_destructor_keeps_peer_error)
{
    xml_document survivor;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, survivor.initialize());
    {
        xml_document peer;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
        survivor.set_manual_error(FT_ERR_INVALID_ARGUMENT);
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, survivor.get_error());
    return (1);
}

FT_TEST(test_xml_self_copy_live)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<x>text</x>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    const xml_node *root = document._root;
    const pt_recursive_mutex *mutex = document._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize(document));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, document._initialised_state);
    FT_ASSERT(document._root == root && document._mutex == mutex);
    return (1);
}

FT_TEST(test_xml_self_copy_destroyed)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    const xml_node *root = document._root;
    const pt_recursive_mutex *mutex = document._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize(document));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT(document._root == root && document._mutex == mutex);
    return (1);
}

FT_TEST(test_xml_self_copy_rejects_fresh)
{
    xml_document document;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)document.initialize(document);
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_self_rvalue_live)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<x>text</x>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    const xml_node *root = document._root;
    const pt_recursive_mutex *mutex = document._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize(ft_move(document)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, document._initialised_state);
    FT_ASSERT(document._root == root && document._mutex == mutex);
    return (1);
}

FT_TEST(test_xml_self_rvalue_destroyed)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    const xml_node *root = document._root;
    const pt_recursive_mutex *mutex = document._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize(ft_move(document)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT(document._root == root && document._mutex == mutex);
    return (1);
}

FT_TEST(test_xml_self_rvalue_rejects_fresh)
{
    xml_document document;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)document.initialize(ft_move(document));
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_self_move_live)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<x>text</x>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    const xml_node *root = document._root;
    const pt_recursive_mutex *mutex = document._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.move(document));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, document._initialised_state);
    FT_ASSERT(document._root == root && document._mutex == mutex);
    return (1);
}

FT_TEST(test_xml_self_move_destroyed)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    const xml_node *root = document._root;
    const pt_recursive_mutex *mutex = document._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.move(document));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT(document._root == root && document._mutex == mutex);
    return (1);
}

FT_TEST(test_xml_self_move_rejects_fresh)
{
    xml_document document;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)document.move(document);
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_move_to_fresh)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<x>text</x>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    xml_document target;
    const xml_node *root = document._root;
    const pt_recursive_mutex *mutex = document._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(document));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT(!document._root && !document._mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT(target._root == root && target._mutex == mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(0, std::strcmp(target.get_root()->text, "text"));
    return (1);
}

FT_TEST(test_xml_move_to_destroyed)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<x>text</x>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    xml_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.load_from_string("<old/>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    const xml_node *root = document._root;
    const pt_recursive_mutex *mutex = document._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(document));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT(!document._root && !document._mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT(target._root == root && target._mutex == mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(0, std::strcmp(target.get_root()->text, "text"));
    return (1);
}

FT_TEST(test_xml_move_destroyed_source)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    xml_document target;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.load_from_string("<old/>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(document));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT(!target._root && !target._mutex);
    return (1);
}

FT_TEST(test_xml_rvalue_to_fresh)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<x>text</x>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    xml_document target;
    const xml_node *root = document._root;
    const pt_recursive_mutex *mutex = document._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(document)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT(!document._root && !document._mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT(target._root == root && target._mutex == mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(0, std::strcmp(target.get_root()->text, "text"));
    return (1);
}

FT_TEST(test_xml_rvalue_to_live)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<x>text</x>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    xml_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.load_from_string("<old/>"));
    const xml_node *root = document._root;
    const pt_recursive_mutex *mutex = document._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(document)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT(!document._root && !document._mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT(target._root == root && target._mutex == mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(0, std::strcmp(target.get_root()->text, "text"));
    return (1);
}

FT_TEST(test_xml_rvalue_destroyed_source)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.destroy());
    xml_document target;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.load_from_string("<old/>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(document)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, document._initialised_state);
    FT_ASSERT(!target._root && !target._mutex);
    return (1);
}

FT_TEST(test_xml_rvalue_initialization_rejects_fresh)
{
    xml_document document;
    xml_document target;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.initialize(ft_move(document));
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_repeated_enable_same_mutex)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<x>text</x>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    const pt_recursive_mutex *mutex = document._mutex;
    document.set_manual_error(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    FT_ASSERT(document._mutex && document._mutex == mutex);
    return (1);
}

FT_TEST(test_xml_repeated_disable_clears_error)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<x>text</x>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.disable_thread_safety());
    document.set_manual_error(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    FT_ASSERT(document._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_xml_safety_query_resets_error_enabled)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<x>text</x>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    document.set_manual_error(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_TRUE, document.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    return (1);
}

FT_TEST(test_xml_safety_query_resets_error_disabled)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());

    document.set_manual_error(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_FALSE, document.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.get_error());
    return (1);
}
#endif
