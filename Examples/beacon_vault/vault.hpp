#pragma once

#include "../../Modules/Engine/Simulation/simulation.hpp"
#include "../../Modules/Game/Inventory/inventory.hpp"
#include "../../Modules/Physics/Character/character.hpp"

constexpr uint64_t NORTH = 1U;
constexpr uint64_t SOUTH = 2U;
constexpr uint64_t WEST = 4U;
constexpr uint64_t EAST = 8U;

struct vault_wall
{
    int32_t left;
    int32_t back;
    int32_t right;
    int32_t front;
};

constexpr vault_wall WALLS[] = {
    {-830, -530, -800, 530}, {800, -530, 830, 530},
    {-800, -530, 800, -500}, {-800, 500, 800, 530},
    {-450, 0, 450, 60}, {-300, -500, -240, -215}, {240, -500, 300, -215}
};
constexpr ft_size_t WALL_COUNT = sizeof(WALLS) / sizeof(WALLS[0]);

struct vault
{
    geometry_aabb3 obstacles[WALL_COUNT];
    game_inventory inventory;
    ft_simulation clock;
    int32_t horizontal = 0;
    int32_t depth = 350;
};

int32_t vault_initialize(vault &room) noexcept;
int32_t vault_keys(const vault &room, uint32_t &keys) noexcept;
ft_bool vault_won(const vault &room, uint32_t keys) noexcept;
int32_t vault_restore(vault &room, int32_t horizontal, int32_t depth, uint32_t keys) noexcept;
int32_t vault_save(const vault &room, const char *path) noexcept;
int32_t vault_load(vault &room, const char *path) noexcept;
