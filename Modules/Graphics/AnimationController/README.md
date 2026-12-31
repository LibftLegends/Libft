# Graphics/AnimationController

Pass a caller-initialized `ft_sprite_animation` and transition table to
`animation_controller_step` once per fixed tick. Clip IDs are states.
A nonzero matching signal starts the destination at tick zero and emits its
event ID. Zero matches a completed clip on the following tick. Unmatched
signals advance one tick. Use entered with clip_id and frame for hit or
sound markers. Finished is an edge. Pause suppresses transitions and time.
Do not mix queued clips with rules. Duplicate active matches or a rejected
target preserve the player and event. Keep active frame arrays alive.

Build with `make Graphics/AnimationController` and run `make test-Graphics-AnimationController`.
