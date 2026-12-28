#ifndef GAME_CHARACTER_SNAPSHOT_HPP
# define GAME_CHARACTER_SNAPSHOT_HPP

# include "../../Core/Basic/basic.hpp"

class ft_string;
class game_character;
class game_inventory;

#ifdef LIBFT_TEST_BUILD
enum game_checkpoint_allocation
{
    CHECKPOINT_NO_FAILURE,
    CHECKPOINT_INITIAL_RESERVE,
    CHECKPOINT_SKILL_RECORD,
    CHECKPOINT_SKILL_RESERVE
};

extern thread_local game_checkpoint_allocation game_checkpoint_fail_allocation;
#endif

/* Write into an initialized string. A failed save preserves its previous contents.
 * The checkpoint is accepted by game_world::load_from_buffer.
 * A standalone character checkpoint contains an empty world event list. */
int32_t game_character_save_snapshot(ft_string &output,
    const game_character &character, const game_inventory &inventory) noexcept;

#endif
