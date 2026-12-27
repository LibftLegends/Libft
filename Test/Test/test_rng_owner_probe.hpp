#pragma once
#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/RNG/deck.hpp"
#include "../../Modules/RNG/loot_table.hpp"
#include "../../Modules/Template/move.hpp"

struct rng_owner_probe
{
    using deck = ft_deck<int32_t>;
    using table = ft_loot_table<int32_t>;
    using entry = ft_loot_entry<int32_t>;
    using cards = ft_vector<int32_t *>;

    static ft_bool state(const deck &owner, uint8_t expected)
    {
        const cards &base = owner;
        return (owner._initialised_state == expected && base._initialised_state == expected);
    }

    static ft_bool state(const table &owner, uint8_t expected)
    {
        return (owner._initialised_state == expected);
    }

    static ft_bool state(const entry &owner, uint8_t expected)
    {
        return (owner._initialised_state == expected);
    }

    static ft_bool released(const deck &owner)
    {
        const cards &base = owner;
        return (!owner._mutex && !base._mutex && !base._size
            && (!base._data || base.using_small_buffer()));
    }

    static ft_bool released(const table &owner)
    {
        return (!owner._mutex && !owner._entries && !owner._size && !owner._capacity);
    }

    static ft_bool defaults(const entry &owner)
    {
        return (!owner._item && owner._weight == 1 && owner._rarity == 0);
    }

    static ft_bool released(const entry &owner)
    {
        return (!owner._mutex && defaults(owner));
    }

    static const void *storage(const deck &owner)
    {
        return (static_cast<const cards &>(owner)._data);
    }

    static const void *storage(const table &owner)
    {
        return (owner._entries);
    }

    template<typename Owner>
    static const pt_recursive_mutex *mutex(const Owner &owner)
    {
        return (owner._mutex);
    }

    static ft_bool safe(const deck &owner, ft_bool enabled)
    {
        const cards &base = owner;
        return (owner.is_thread_safe() == enabled && base.is_thread_safe() == enabled);
    }

    static ft_bool matches(const deck &owner, int32_t *items, ft_size_t count)
    {
        if (owner.size() != count)
            return (FT_FALSE);
        ft_size_t index = 0;
        while (index < count)
        {
            if (owner[index] != &items[index])
                return (FT_FALSE);
            ++index;
        }
        return (FT_TRUE);
    }

    static ft_bool ordered(const table &owner, int32_t *items, ft_size_t count)
    {
        if (owner._size != count || !owner._entries)
            return (FT_FALSE);
        ft_size_t index = 0;
        while (index < count)
        {
            if (owner._entries[index].item != &items[index]
                || owner._entries[index].cumulative_weight != index + 1U)
                return (FT_FALSE);
            ++index;
        }
        return (FT_TRUE);
    }

    static ft_bool matches(const table &owner, int32_t *item)
    {
        if (owner.size() != 1U)
            return (FT_FALSE);
        const auto draw = owner.get_random_loot();
        return (draw.key == FT_ERR_SUCCESS && draw.value == item);
    }

    static ft_bool matches(const entry &owner, int32_t *item)
    {
        const auto pointer = owner.get_item();
        const auto weight = owner.get_weight();
        const auto rarity = owner.get_rarity();
        return (pointer.key == FT_ERR_SUCCESS && pointer.value == item
            && weight.key == FT_ERR_SUCCESS && weight.value == 7
            && rarity.key == FT_ERR_SUCCESS && rarity.value == 1);
    }
};
