#include "../../Modules/Engine/Persistence/persistence.hpp"
#include <chrono>
#include <cstdio>

static constexpr ft_size_t EDIT_COUNT = 32768;
static ft_world_edit entries[EDIT_COUNT];
static ft_world_edit scratch[EDIT_COUNT];
static uint8_t bytes[24 + 24 * EDIT_COUNT];

static ft_world_edit expected_edit(ft_size_t index) noexcept
{
    uint64_t key = (index * 7919) % EDIT_COUNT;
    return (ft_world_edit{UINT64_MAX - key / 16, key % 16, UINT64_MAX - index});
}

int main()
{
    ft_world_journal journal{entries, EDIT_COUNT, EDIT_COUNT};
    ft_size_t index = 0;
    while (index < EDIT_COUNT)
    {
        entries[index] = expected_edit(index);
        index++;
    }
    ft_size_t length = 0;
    if (world_snapshot(journal, bytes, sizeof(bytes), length) != FT_ERR_SUCCESS)
        return (1);
    journal.count = 0;
    index = 0;
    while (index < EDIT_COUNT)
        entries[index++] = {};
    auto start = std::chrono::steady_clock::now();
    if (world_restore(journal, bytes, length, scratch, EDIT_COUNT) != FT_ERR_SUCCESS)
        return (1);
    auto elapsed = std::chrono::steady_clock::now() - start;
    if (journal.count != EDIT_COUNT)
        return (1);
    index = 0;
    while (index < EDIT_COUNT)
    {
        ft_world_edit expected = expected_edit(index);
        if (entries[index].object != expected.object || entries[index].property != expected.property
            || entries[index].value != expected.value)
            return (1);
        index++;
    }
    std::printf("Restored 32768 edits in %.3f ms\n",
        std::chrono::duration<double, std::milli>(elapsed).count());
    return (0);
}
