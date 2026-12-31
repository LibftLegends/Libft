# Development/Profiler

[profiler.hpp](profiler.hpp) collects integer durations per game phase.
Use one zero-initialized ft_profile_stats per phase. Supply durations
directly to profile_record or wrap a task with profile_measure and a
monotonic clock. Use the same clock units for the budget. A sample at
the budget is on time. Divide total by samples only for nonempty records.
Assign `stats = {};` to start another interval.

The first callback failure stops measurement. Only successful samples
change the counters. A failing end clock or an overflowing counter can
occur after the task has run. The profiler cannot undo task side effects.
Callbacks must leave the stats alone and are never retained.

Run `make Development/Profiler` and `make test-Development-Profiler`.
