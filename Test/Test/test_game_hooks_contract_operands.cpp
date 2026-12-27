#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_hooks.hpp"
#include "../../Modules/CMA/CMA.hpp"

// GBED-18
FT_TEST(test_game_behavior_contract_invoke_on_item_crafted_character_fresh)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    game_character character;
    game_item item;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    hooks.set_on_item_crafted([&calls](game_character &, game_item &)
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.get_error());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.invoke_on_item_crafted(character, item);
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    return (1);
}

// GBED-19
FT_TEST(test_game_behavior_contract_invoke_on_item_crafted_character_destroyed)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    game_character character;
    game_item item;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(character));
    hooks.set_on_item_crafted([&calls](game_character &, game_item &)
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.get_error());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.invoke_on_item_crafted(character, item);
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    return (1);
}

// GBED-20
FT_TEST(test_game_behavior_contract_invoke_on_item_crafted_item_fresh)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    game_character character;
    game_item item;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    hooks.set_on_item_crafted([&calls](game_character &, game_item &)
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.get_error());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.invoke_on_item_crafted(character, item);
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    return (1);
}

// GBED-21
FT_TEST(test_game_behavior_contract_invoke_on_item_crafted_item_destroyed)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    game_character character;
    game_item item;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(item));
    hooks.set_on_item_crafted([&calls](game_character &, game_item &)
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.get_error());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.invoke_on_item_crafted(character, item);
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    return (1);
}

// GBED-22
FT_TEST(test_game_behavior_contract_invoke_on_character_damaged_character_fresh)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    game_character character;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    hooks.set_on_character_damaged([&calls](game_character &, int32_t, uint8_t)
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.get_error());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.invoke_on_character_damaged(character, 4, 1U);
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    return (1);
}

// GBED-23
FT_TEST(test_game_behavior_contract_invoke_on_character_damaged_character_destroyed)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    game_character character;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(character));
    hooks.set_on_character_damaged([&calls](game_character &, int32_t, uint8_t)
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.get_error());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.invoke_on_character_damaged(character, 4, 1U);
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    return (1);
}

// GBED-24
FT_TEST(test_game_behavior_contract_invoke_on_event_triggered_world_fresh)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    game_world world;
    game_event event;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event.initialize());
    hooks.set_on_event_triggered([&calls](game_world &, game_event &)
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.get_error());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.invoke_on_event_triggered(world, event);
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    return (1);
}

// GBED-25
FT_TEST(test_game_behavior_contract_invoke_on_event_triggered_world_destroyed)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    game_world world;
    game_event event;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(world));
    hooks.set_on_event_triggered([&calls](game_world &, game_event &)
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.get_error());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.invoke_on_event_triggered(world, event);
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    return (1);
}

// GBED-26
FT_TEST(test_game_behavior_contract_invoke_on_event_triggered_event_fresh)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    game_world world;
    game_event event;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize());
    hooks.set_on_event_triggered([&calls](game_world &, game_event &)
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.get_error());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.invoke_on_event_triggered(world, event);
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    return (1);
}

// GBED-27
FT_TEST(test_game_behavior_contract_invoke_on_event_triggered_event_destroyed)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    game_world world;
    game_event event;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(event));
    hooks.set_on_event_triggered([&calls](game_world &, game_event &)
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.get_error());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.invoke_on_event_triggered(world, event);
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    return (1);
}

// GBED-28
FT_TEST(test_game_behavior_contract_invoke_hook_hook_identifier_fresh)
{
    game_hooks hooks;
    ft_string hook_identifier;
    ft_game_hook_context context{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.invoke_hook(hook_identifier, context);
        return ;
    }));
    return (1);
}

// GBED-29
FT_TEST(test_game_behavior_contract_invoke_hook_hook_identifier_destroyed)
{
    game_hooks hooks;
    ft_string hook_identifier;
    ft_game_hook_context context{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(hook_identifier));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.invoke_hook(hook_identifier, context);
        return ;
    }));
    return (1);
}

// GBED-30
FT_TEST(test_game_behavior_contract_unregister_listener_hook_identifier_fresh)
{
    game_hooks hooks;
    ft_string hook_identifier;
    ft_string listener_name;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, listener_name.initialize("valid"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.unregister_listener(hook_identifier, listener_name);
        return ;
    }));
    return (1);
}

// GBED-31
FT_TEST(test_game_behavior_contract_unregister_listener_hook_identifier_destroyed)
{
    game_hooks hooks;
    ft_string hook_identifier;
    ft_string listener_name;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, listener_name.initialize("valid"));
    FT_ASSERT_EQ(1, test_guard_destroy(hook_identifier));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.unregister_listener(hook_identifier, listener_name);
        return ;
    }));
    return (1);
}

// GBED-32
FT_TEST(test_game_behavior_contract_unregister_listener_listener_name_fresh)
{
    game_hooks hooks;
    ft_string hook_identifier;
    ft_string listener_name;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hook_identifier.initialize("valid"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.unregister_listener(hook_identifier, listener_name);
        return ;
    }));
    return (1);
}

// GBED-33
FT_TEST(test_game_behavior_contract_unregister_listener_listener_name_destroyed)
{
    game_hooks hooks;
    ft_string hook_identifier;
    ft_string listener_name;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hook_identifier.initialize("valid"));
    FT_ASSERT_EQ(1, test_guard_destroy(listener_name));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.unregister_listener(hook_identifier, listener_name);
        return ;
    }));
    return (1);
}

// GBED-34
FT_TEST(test_game_behavior_contract_get_catalog_metadata_for_hook_identifier_fresh)
{
    game_hooks hooks;
    ft_string hook_identifier;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        delete hooks.get_catalog_metadata_for(hook_identifier);
        return ;
    }));
    return (1);
}

// GBED-35
FT_TEST(test_game_behavior_contract_get_catalog_metadata_for_hook_identifier_destroyed)
{
    game_hooks hooks;
    ft_string hook_identifier;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(hook_identifier));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        delete hooks.get_catalog_metadata_for(hook_identifier);
        return ;
    }));
    return (1);
}

// GBED-36
FT_TEST(test_game_behavior_contract_register_listener_hook_identifier_fresh)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    ft_game_hook_metadata metadata;
    ft_function<void(ft_game_hook_context &)> callback([&calls](ft_game_hook_context &)
    {
        ++calls;
        return ;
    });

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.listener_name.initialize("listener_name"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.description.initialize("description"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.argument_contract.initialize("argument_contract"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.register_listener(metadata, 1, ft_move(callback));
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    ft_vector<ft_game_hook_metadata> *catalog = hooks.get_catalog_metadata();
    FT_ASSERT(catalog != ft_nullptr);
    const ft_size_t count = catalog->size();
    delete catalog;
    FT_ASSERT_EQ(0U, count);
    return (1);
}

// GBED-37
FT_TEST(test_game_behavior_contract_register_listener_hook_identifier_destroyed)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    ft_game_hook_metadata metadata;
    ft_function<void(ft_game_hook_context &)> callback([&calls](ft_game_hook_context &)
    {
        ++calls;
        return ;
    });

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.listener_name.initialize("listener_name"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.description.initialize("description"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.argument_contract.initialize("argument_contract"));
    FT_ASSERT_EQ(1, test_guard_destroy(metadata.hook_identifier));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.register_listener(metadata, 1, ft_move(callback));
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    ft_vector<ft_game_hook_metadata> *catalog = hooks.get_catalog_metadata();
    FT_ASSERT(catalog != ft_nullptr);
    const ft_size_t count = catalog->size();
    delete catalog;
    FT_ASSERT_EQ(0U, count);
    return (1);
}

// GBED-38
FT_TEST(test_game_behavior_contract_register_listener_listener_name_fresh)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    ft_game_hook_metadata metadata;
    ft_function<void(ft_game_hook_context &)> callback([&calls](ft_game_hook_context &)
    {
        ++calls;
        return ;
    });

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.hook_identifier.initialize("hook_identifier"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.description.initialize("description"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.argument_contract.initialize("argument_contract"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.register_listener(metadata, 1, ft_move(callback));
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    ft_vector<ft_game_hook_metadata> *catalog = hooks.get_catalog_metadata();
    FT_ASSERT(catalog != ft_nullptr);
    const ft_size_t count = catalog->size();
    delete catalog;
    FT_ASSERT_EQ(0U, count);
    return (1);
}

// GBED-39
FT_TEST(test_game_behavior_contract_register_listener_listener_name_destroyed)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    ft_game_hook_metadata metadata;
    ft_function<void(ft_game_hook_context &)> callback([&calls](ft_game_hook_context &)
    {
        ++calls;
        return ;
    });

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.hook_identifier.initialize("hook_identifier"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.description.initialize("description"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.argument_contract.initialize("argument_contract"));
    FT_ASSERT_EQ(1, test_guard_destroy(metadata.listener_name));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.register_listener(metadata, 1, ft_move(callback));
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    ft_vector<ft_game_hook_metadata> *catalog = hooks.get_catalog_metadata();
    FT_ASSERT(catalog != ft_nullptr);
    const ft_size_t count = catalog->size();
    delete catalog;
    FT_ASSERT_EQ(0U, count);
    return (1);
}

// GBED-40
FT_TEST(test_game_behavior_contract_register_listener_description_fresh)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    ft_game_hook_metadata metadata;
    ft_function<void(ft_game_hook_context &)> callback([&calls](ft_game_hook_context &)
    {
        ++calls;
        return ;
    });

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.hook_identifier.initialize("hook_identifier"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.listener_name.initialize("listener_name"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.argument_contract.initialize("argument_contract"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.register_listener(metadata, 1, ft_move(callback));
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    ft_vector<ft_game_hook_metadata> *catalog = hooks.get_catalog_metadata();
    FT_ASSERT(catalog != ft_nullptr);
    const ft_size_t count = catalog->size();
    delete catalog;
    FT_ASSERT_EQ(0U, count);
    return (1);
}

// GBED-41
FT_TEST(test_game_behavior_contract_register_listener_description_destroyed)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    ft_game_hook_metadata metadata;
    ft_function<void(ft_game_hook_context &)> callback([&calls](ft_game_hook_context &)
    {
        ++calls;
        return ;
    });

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.hook_identifier.initialize("hook_identifier"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.listener_name.initialize("listener_name"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.argument_contract.initialize("argument_contract"));
    FT_ASSERT_EQ(1, test_guard_destroy(metadata.description));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.register_listener(metadata, 1, ft_move(callback));
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    ft_vector<ft_game_hook_metadata> *catalog = hooks.get_catalog_metadata();
    FT_ASSERT(catalog != ft_nullptr);
    const ft_size_t count = catalog->size();
    delete catalog;
    FT_ASSERT_EQ(0U, count);
    return (1);
}

// GBED-42
FT_TEST(test_game_behavior_contract_register_listener_argument_contract_fresh)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    ft_game_hook_metadata metadata;
    ft_function<void(ft_game_hook_context &)> callback([&calls](ft_game_hook_context &)
    {
        ++calls;
        return ;
    });

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.hook_identifier.initialize("hook_identifier"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.listener_name.initialize("listener_name"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.description.initialize("description"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.register_listener(metadata, 1, ft_move(callback));
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    ft_vector<ft_game_hook_metadata> *catalog = hooks.get_catalog_metadata();
    FT_ASSERT(catalog != ft_nullptr);
    const ft_size_t count = catalog->size();
    delete catalog;
    FT_ASSERT_EQ(0U, count);
    return (1);
}

// GBED-43
FT_TEST(test_game_behavior_contract_register_listener_argument_contract_destroyed)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    ft_game_hook_metadata metadata;
    ft_function<void(ft_game_hook_context &)> callback([&calls](ft_game_hook_context &)
    {
        ++calls;
        return ;
    });

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.hook_identifier.initialize("hook_identifier"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.listener_name.initialize("listener_name"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, metadata.description.initialize("description"));
    FT_ASSERT_EQ(1, test_guard_destroy(metadata.argument_contract));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        hooks.register_listener(metadata, 1, ft_move(callback));
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    ft_vector<ft_game_hook_metadata> *catalog = hooks.get_catalog_metadata();
    FT_ASSERT(catalog != ft_nullptr);
    const ft_size_t count = catalog->size();
    delete catalog;
    FT_ASSERT_EQ(0U, count);
    return (1);
}

// GBED-44
FT_TEST(test_game_behavior_contract_invoke_hook_initialized_unmatched_identifier)
{
    game_hooks hooks;
    uint32_t calls = 0U;
    ft_string missing;
    ft_game_hook_context context{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, missing.initialize("absent"));
    hooks.set_on_item_crafted([&calls](game_character &, game_item &)
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    ft_vector<ft_game_hook_metadata> *catalog = hooks.get_catalog_metadata();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    delete catalog;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, hooks.get_error());
    hooks.invoke_hook(missing, context);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.get_error());
    FT_ASSERT_EQ(0U, calls);
    return (1);
}
