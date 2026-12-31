# Game/Projectile

Call `projectile_step` once per fixed tick with stationary target boxes.
Velocity moves the projectile along the tick segment. Gravity changes the
following velocity. A swept box stops at first contact, recording index,
time fraction and outward normal. Initial overlap yields time zero. Ties
use array order. SIZE_MAX means no hit. A hit or expiry sets ticks to zero.
Reuse by assigning a fresh state. Invalid input preserves both outputs.

Build with `make Game/Projectile` and run `make test-Game-Projectile`.
