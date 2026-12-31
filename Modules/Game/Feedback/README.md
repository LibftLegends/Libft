# Game/Feedback

Zero-initialize `ft_feedback`. Merge hit-stop, tint and burst requests
with `feedback_impact`. Longer remaining durations win. Burst counts add
and are consumed once. Call `feedback_step` even during hit-stop, skip
gameplay when frozen and feed burst into the particle emitter. Flash uses
alternating period-length blocks counted backwards from the last lit tick.
Color retains the base alpha. Invalid periods and overflow leave state intact.

Build with `make Game/Feedback` and run `make test-Game-Feedback`.
