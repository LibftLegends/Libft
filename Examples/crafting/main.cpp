#include "../../Modules/Game/Crafting/crafting.hpp"
#include "../../Modules/Game/Inventory/inventory.hpp"
#include <new>

static game_item *make_stack(int32_t item_id, int32_t quantity)
{
    game_item *item;

    item = new (std::nothrow) game_item();
    if (item == ft_nullptr)
        return (ft_nullptr);
    if (item->initialize() != FT_ERR_SUCCESS)
    {
        delete item;
        return (ft_nullptr);
    }
    item->set_item_id(item_id);
    if (item->get_error() == FT_ERR_SUCCESS)
        item->set_max_stack(64);
    if (item->get_error() == FT_ERR_SUCCESS)
        item->set_stack_size(quantity);
    if (item->get_error() == FT_ERR_SUCCESS)
        item->set_width(1);
    if (item->get_error() == FT_ERR_SUCCESS)
        item->set_height(1);
    if (item->get_error() != FT_ERR_SUCCESS)
    {
        item->destroy();
        delete item;
        return (ft_nullptr);
    }
    return (item);
}

int main(void)
{
    game_inventory inventory;
    game_crafting crafting;
    ft_vector<game_crafting_ingredient> ingredients;
    game_crafting_ingredient ingredient;
    ft_sharedptr<game_item> wood;
    ft_sharedptr<game_item> plank;
    game_crafting_prepared prepared;
    game_item *stack;
    int32_t status;

    status = inventory.initialize();
    if (status == FT_ERR_SUCCESS)
        status = crafting.initialize();
    if (status == FT_ERR_SUCCESS)
        status = ingredients.initialize();
    if (status == FT_ERR_SUCCESS)
        status = ingredient.initialize(7, 2, -1);
    if (status == FT_ERR_SUCCESS)
        status = ingredients.push_back(ingredient);
    if (status != FT_ERR_SUCCESS)
        return (1);
    stack = make_stack(7, 2);
    if (stack == ft_nullptr)
        return (1);
    if (wood.initialize(stack) != FT_ERR_SUCCESS)
    {
        stack->destroy();
        delete stack;
        return (1);
    }
    stack = make_stack(11, 1);
    if (stack == ft_nullptr)
        return (1);
    if (plank.initialize(stack) != FT_ERR_SUCCESS)
    {
        stack->destroy();
        delete stack;
        return (1);
    }
    status = inventory.add_item(wood);
    if (status == FT_ERR_SUCCESS)
        status = crafting.register_recipe(79,
            static_cast<ft_vector<game_crafting_ingredient> &&>(ingredients),
            plank, 1, FT_TRUE);
    if (status == FT_ERR_SUCCESS)
        status = crafting.prepare_craft(inventory, 79, 1, &prepared);
    if (status == FT_ERR_SUCCESS)
        status = crafting.commit_craft(inventory, &prepared);
    if (status != FT_ERR_SUCCESS)
        return (1);
    if (inventory.count_item(7) != 0 || inventory.count_item(11) != 1)
        return (2);
    return (0);
}
