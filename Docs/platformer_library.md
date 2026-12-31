# Building a 2D platformer with Libft

Use the [headless example](../Examples/platformer/main.cpp) as a small C++17
consumer. Each feature can be built separately. State records and arrays
belong to the game. Initialize the renderer and animation player explicitly
before passing them into a frame. None of the new APIs opens a window,
starts a thread or loads an asset implicitly.

| Feature | Use |
| --- | --- |
| [Graphics/Camera2D](../Modules/Graphics/Camera2D/README.md) | Bounded camera following, smoothing and deterministic shake. |
| [Graphics/Parallax](../Modules/Graphics/Parallax/README.md) | Repeat a layer at an independent scroll rate. |
| [Graphics/Tilemap](../Modules/Graphics/Tilemap/README.md) | Cull and animate visible cells across ordered layers. |
| [Graphics/Sprite](../Modules/Graphics/Sprite/README.md) | Cache flipped or rotated atlas frames and stably order draws by layer. |
| [Graphics/AnimationController](../Modules/Graphics/AnimationController/README.md) | Route signals between clips and deliver frame and finish events. |
| [Physics/TileCollision](../Modules/Physics/TileCollision/README.md) | Sweep boxes against nearby surfaces, including slopes, one-way tops, ladders and moving platforms. |
| [Physics/Platformer](../Modules/Physics/Platformer/README.md) | Run acceleration, jumping, gravity, ledge grace and buffered jump presses. |
| [Game/Combat2D](../Modules/Game/Combat2D/README.md) | Apply hitbox and hurtbox damage, knockback and immunity. |
| [Game/Projectile](../Modules/Game/Projectile/README.md) | Sweep shots against target boxes with gravity, expiry and first impact. |
| [Game/Feedback](../Modules/Game/Feedback/README.md) | Combine hit-stop, damage flashing and particle burst requests. |
| [Development/AssetPipeline](../Modules/Development/AssetPipeline/README.md) | Slice regular sprite sheets and import decimal CSV map layers. |
| [Game/Level](../Modules/Game/Level/README.md) | Validate a borrowed room graph and resolve doors and spawn positions. |
| [Game/Checkpoint](../Modules/Game/Checkpoint/README.md) | Restore progress, health, room and movement state at a named spawn ID. |

## Suggested update order

1. Load a decoded sheet, slice its frames and import one CSV per tile layer.
   Reserve ID zero for empty cells. Keep arrays alive until the level is
   replaced. Define the collision surface for each solid tile in the game.
   A decorative tile can be visible without blocking movement.
2. On each fixed tick consume feedback. During hit-stop keep consuming
   feedback but skip movement and combat. Collect input press edges in the
   game until the next active tick.
3. Build a short list of nearby collision tiles covering the swept path.
   Pass moving platforms at their starting coordinates with their tick
   displacement. Step the character before advancing platform positions.
   Use positive Y down and the same pixel scale for rendering and physics.
4. Advance the animation state machine. Read frame entry events for attack
   timing. Resolve shots, active hitboxes and immunity. Copy knockback to
   the character velocity when a hit lands. Advance immunity once per tick.
5. Update the camera with the player center. Use the resulting world
   rectangle for parallax, tile layers and conversion of actors to screen
   coordinates. Draw the background, tiles and ordered actors in sequence.
   Both layer builders return ordinary sprite instances. Bake and cache
   transformed poses before drawing when memory permits.
6. On room entry, resolve a door, position the actor from the new spawn
   and switch the camera bounds. On death restore a compatible checkpoint.
   The game chooses which other world changes survive a respawn.

## Limits

The collision solver uses axis-ordered sweeps, a center foot sample on
slopes and rectangular ladder regions. Supply collision geometry separately
from the visual map. Projectile targets are stationary during a tick.
CSV import accepts integer layers, with no editor-specific metadata. The
checkpoint is a data record for the game's save format. The example uses
software rendering and scripted input. Its timings exclude display swaps,
audio, file loading and player input latency.
