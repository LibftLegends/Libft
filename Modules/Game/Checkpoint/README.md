# Game/Checkpoint

Call `checkpoint_save` with a spawn ID in the current room, positive
respawn health and a game-defined progress value. The checkpoint stores
IDs and values only. Persist individual fields through your game's save
format. `checkpoint_restore` checks level identity and revision, resolves
the spawn and checks the player's dimensions against room bounds. It then
restores the room, body top-left, health and progress together. Velocity,
jump buffers and ladder state reset. Failed operations preserve all outputs.

Build with `make Game/Checkpoint` and run `make test-Game-Checkpoint`.
