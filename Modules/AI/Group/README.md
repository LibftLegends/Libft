# AI/Group

ai_formation selects the highest leadership among available ft_ai_member records. Lower stable ID breaks ties. Use unique IDs. Provide one ft_ai_destination per member. The leader aims for the supplied anchor, followers use individual offsets mirrored by facing and unavailable members get an empty destination. Recompute after losing a leader.

See [group.hpp](group.hpp) for signatures. Build with `make AI/Group` and run `make test-AI-Group`.
