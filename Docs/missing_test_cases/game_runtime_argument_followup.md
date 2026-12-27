# Game runtime lifecycle-class arguments

**Implemented 76/76**  The test files label each case by ID. [Evidence](game_spatial_inventory_regression_batch.md)
Use one registration per row with an initialized receiver, unless invoking a configured initializer. U is default-constructed and D is explicitly destroyed while the C++ object stays alive. All other lifecycle operands remain active. Use the existing native child abort fixture and verify it reaches the named boundary. For shared ownership, an inactive pointee test starts with an initialized handle that retains a live C++ object; an inactive handle test keeps the handle object itself in U or D. Preserve the existing defined handling for initialized-empty or nullable arguments.

World loading clears the event scheduler before it calls inventory accessors and character deserialization. The load cases require argument validation before any of those mutations. The world snapshot buffer is an intentional producer that adopts storage into an inactive destination; existing snapshot tests cover fresh destination success. The route output has its own output contract in the spatial audit. Initialized-empty character handles, valid equipped item retrieval, and ordinary null event arguments remain covered in their existing test groups. A fresh read-equipment destination is used intentionally by the current positive body and documented separately from ordinary caller-prepared arguments.

| ID | Owner and operation | Inactive operand | Required result | Status |
|---|---|---|---|---|
| GAME-RARG-01 | `game_state::set_variable` | key in U | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-02 | `game_state::set_variable` | key in D | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-03 | `game_state::set_variable` | value in U | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-04 | `game_state::set_variable` | value in D | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-05 | `game_state::get_variable` | key in U | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-06 | `game_state::get_variable` | key in D | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-07 | `game_state::remove_variable` | key in U | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-08 | `game_state::remove_variable` | key in D | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-09 | `game_state::add_character` | shared handle in U | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-10 | `game_state::add_character` | shared handle in D | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-11 | `game_state::add_character` | owned character in U | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-12 | `game_state::add_character` | owned character in D | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-13 | `game_state::set_hooks` | shared handle in U | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-14 | `game_state::set_hooks` | shared handle in D | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-15 | `game_state::set_hooks` | owned hooks registry in U | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-16 | `game_state::set_hooks` | owned hooks registry in D | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-17 | `game_state::dispatch_item_crafted` | character in U | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-18 | `game_state::dispatch_item_crafted` | character in D | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-19 | `game_state::dispatch_item_crafted` | item in U | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-20 | `game_state::dispatch_item_crafted` | item in D | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-21 | `game_state::dispatch_character_damaged` | character in U | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-22 | `game_state::dispatch_character_damaged` | character in D | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-23 | `game_state::dispatch_event_triggered` | world in U | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-24 | `game_state::dispatch_event_triggered` | world in D | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-25 | `game_state::dispatch_event_triggered` | event in U | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-26 | `game_state::dispatch_event_triggered` | event in D | Require abort before collection lookup, mutation or callback. Use an initialized shared handle when testing its pointee. | IMPLEMENTED |
| GAME-RARG-27 | `game_world::schedule_event` | shared handle in U | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-28 | `game_world::schedule_event` | shared handle in D | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-29 | `game_world::schedule_event` | owned event in U | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-30 | `game_world::schedule_event` | owned event in D | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-31 | `game_world::update_events` | self handle in U | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-32 | `game_world::update_events` | self handle in D | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-33 | `game_world::update_events` | self pointee in U | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-34 | `game_world::update_events` | self pointee in D | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-35 | `game_world::update_events` | non-null log buffer in U | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-36 | `game_world::update_events` | non-null log buffer in D | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-37 | `game_world::plan_route` | grid in U | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-38 | `game_world::plan_route` | grid in D | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-39 | `game_server::initialize(world, token)` | world handle in U | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-40 | `game_server::initialize(world, token)` | world handle in D | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-41 | `game_server::initialize(world, token)` | world pointee in U | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-42 | `game_server::initialize(world, token)` | world pointee in D | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-43 | `game_server::send_to_client` | message in U | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-44 | `game_server::send_to_client` | message in D | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-45 | `game_character::equip_item` | item handle in U | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-46 | `game_character::equip_item` | item handle in D | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-47 | `game_character::equip_item` | owned item in U | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-48 | `game_character::equip_item` | owned item in D | Require abort before starting ordinary work or changing a game resource. | IMPLEMENTED |
| GAME-RARG-49 | `game_world::save_to_file` | character in U | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-50 | `game_world::save_to_file` | character in D | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-51 | `game_world::save_to_file` | inventory in U | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-52 | `game_world::save_to_file` | inventory in D | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-53 | `game_world::load_from_file` | character in U | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-54 | `game_world::load_from_file` | character in D | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-55 | `game_world::load_from_file` | inventory in U | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-56 | `game_world::load_from_file` | inventory in D | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-57 | `game_world::save_to_store` | store in U | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-58 | `game_world::save_to_store` | store in D | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-59 | `game_world::save_to_store` | character in U | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-60 | `game_world::save_to_store` | character in D | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-61 | `game_world::save_to_store` | inventory in U | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-62 | `game_world::save_to_store` | inventory in D | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-63 | `game_world::load_from_store` | store in U | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-64 | `game_world::load_from_store` | store in D | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-65 | `game_world::load_from_store` | character in U | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-66 | `game_world::load_from_store` | character in D | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-67 | `game_world::load_from_store` | inventory in U | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-68 | `game_world::load_from_store` | inventory in D | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-69 | `game_world::save_to_buffer` | character in U | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-70 | `game_world::save_to_buffer` | character in D | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-71 | `game_world::save_to_buffer` | inventory in U | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-72 | `game_world::save_to_buffer` | inventory in D | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-73 | `game_world::load_from_buffer` | character in U | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-74 | `game_world::load_from_buffer` | character in D | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-75 | `game_world::load_from_buffer` | inventory in U | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |
| GAME-RARG-76 | `game_world::load_from_buffer` | inventory in D | Require abort before opening a file, accessing a store, creating a snapshot, or clearing current game data. Use a valid local snapshot or slot key. | IMPLEMENTED |

Both existing add_character receiver fixtures now initialize the shared handle and its character before invoking the inactive state.

**Count.** 76 distinct lifecycle cases and two existing-body corrections.
