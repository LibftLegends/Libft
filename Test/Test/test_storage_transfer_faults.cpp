#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Storage/kv_store.hpp"

// STO-C06
FT_TEST(test_storage_transfer_copy_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.configure_encryption("0123456789abcdef", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("later", "second"));
    kv_store target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, target.initialize(owner));
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._file_path.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._encryption_key.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._encryption_algorithm_name.get_lifecycle_state());
    FT_ASSERT(owner._encryption_enabled && owner._encryption_key == "0123456789abcdef");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT(owner._file_path == "Fixtures/lifecycle_store.json");
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("second", owner.kv_get("later")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(owner));
    FT_ASSERT(target._encryption_enabled && target._encryption_key == "0123456789abcdef");
    FT_ASSERT(target._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(0, ft_strcmp("value", target.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("second", target.kv_get("later")));
    return (1);
}

// STO-C07
FT_TEST(test_storage_transfer_copy_key)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.configure_encryption("0123456789abcdef", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("later", "second"));
    kv_store target;
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, target.initialize(owner));
        FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._file_path.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._encryption_key.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._encryption_algorithm_name.get_lifecycle_state());
    FT_ASSERT(owner._encryption_enabled && owner._encryption_key == "0123456789abcdef");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT(owner._file_path == "Fixtures/lifecycle_store.json");
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("second", owner.kv_get("later")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(owner));
    FT_ASSERT(target._encryption_enabled && target._encryption_key == "0123456789abcdef");
    FT_ASSERT(target._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(0, ft_strcmp("value", target.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("second", target.kv_get("later")));
    return (1);
}

// STO-C08
FT_TEST(test_storage_transfer_copy_label)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.configure_encryption("0123456789abcdef", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("later", "second"));
    kv_store target;
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, target.initialize(owner));
        FT_ASSERT_EQ(3U, heap.control.allocation_attempts);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._file_path.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._encryption_key.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._encryption_algorithm_name.get_lifecycle_state());
    FT_ASSERT(owner._encryption_enabled && owner._encryption_key == "0123456789abcdef");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT(owner._file_path == "Fixtures/lifecycle_store.json");
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("second", owner.kv_get("later")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(owner));
    FT_ASSERT(target._encryption_enabled && target._encryption_key == "0123456789abcdef");
    FT_ASSERT(target._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(0, ft_strcmp("value", target.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("second", target.kv_get("later")));
    return (1);
}

// STO-C09
FT_TEST(test_storage_transfer_copy_map)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.configure_encryption("0123456789abcdef", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("later", "second"));
    kv_store target;
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(4U));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, target.initialize(owner));
        FT_ASSERT_EQ(4U, heap.control.allocation_attempts);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._file_path.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._encryption_key.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._encryption_algorithm_name.get_lifecycle_state());
    FT_ASSERT(owner._encryption_enabled && owner._encryption_key == "0123456789abcdef");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT(owner._file_path == "Fixtures/lifecycle_store.json");
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("second", owner.kv_get("later")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(owner));
    FT_ASSERT(target._encryption_enabled && target._encryption_key == "0123456789abcdef");
    FT_ASSERT(target._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(0, ft_strcmp("value", target.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("second", target.kv_get("later")));
    return (1);
}

// STO-C10
FT_TEST(test_storage_transfer_copy_second_value)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.configure_encryption("0123456789abcdef", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("later", "second"));
    kv_store target;
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(8U));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, target.initialize(owner));
        FT_ASSERT_EQ(8U, heap.control.allocation_attempts);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._file_path.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._encryption_key.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._encryption_algorithm_name.get_lifecycle_state());
    FT_ASSERT(owner._encryption_enabled && owner._encryption_key == "0123456789abcdef");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT(owner._file_path == "Fixtures/lifecycle_store.json");
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("second", owner.kv_get("later")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(owner));
    FT_ASSERT(target._encryption_enabled && target._encryption_key == "0123456789abcdef");
    FT_ASSERT(target._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(0, ft_strcmp("value", target.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("second", target.kv_get("later")));
    return (1);
}

// STO-C11
FT_TEST(test_storage_transfer_move_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.configure_encryption("0123456789abcdef", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("later", "second"));
    kv_store target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, target.move(owner));
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._file_path.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._encryption_key.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._encryption_algorithm_name.get_lifecycle_state());
    FT_ASSERT(owner._encryption_enabled && owner._encryption_key == "0123456789abcdef");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT(owner._file_path == "Fixtures/lifecycle_store.json");
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("second", owner.kv_get("later")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT(target._encryption_enabled && target._encryption_key == "0123456789abcdef");
    FT_ASSERT(target._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(0, ft_strcmp("value", target.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("second", target.kv_get("later")));
    return (1);
}
