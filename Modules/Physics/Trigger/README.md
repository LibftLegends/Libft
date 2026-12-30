# Physics/Trigger

[trigger.hpp](trigger.hpp) emits enter and leave events for a box without
applying forces. Use one `ft_physics_trigger` and one persistent membership
array per zone. Start with count zero. The [integrated example](../../../Test/Reference/test_physics_triggers.cpp)
steps eight moving bodies, rebuilds a partition and checks each transition.

1. Arrange bodies by strictly increasing stable ID. Keep the parallel
   ID array in source order when building the [partition](../SpatialPartition/README.md).
2. Pass the same IDs to `physics_trigger_update` with separate scratch,
   event and membership buffers. Size scratch and membership for the
   maximum number of simultaneous occupants. Event capacity equal to
   the sum of old and new occupant counts covers complete replacement.
3. Process the events in ascending ID order. A touching box counts as
   inside. Continuing occupants produce no events. Removing a body emits
   a leave on the next update. Disable and update to emit all remaining
   leaves. Re-enable to allow new entries.

If only the event buffer is too small, `FT_ERR_FULL` sets the required
event count and preserves membership and the event buffer. Retry with
more space. Insufficient scratch or membership also returns `FT_ERR_FULL`
but leaves the event count unchanged. Scratch is disposable. Resetting
the count directly forgets all members silently.

This is sampled overlap. A body crossing a zone entirely between samples
will not register. Use smaller steps or a sweep for such crossings.

Build with `make Physics/Trigger` and run `make test-Physics-Trigger`.
