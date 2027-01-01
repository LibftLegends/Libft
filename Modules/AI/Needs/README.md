# AI/Needs

ft_ai_needs describes hunger, fatigue, danger and exposure from zero to 1000. ai_advance_needs applies signed rates per tick, including negative recovery and large offscreen deltas. Invalid starting values preserve every field.

See [needs.hpp](needs.hpp) for signatures. Build with `make AI/Needs` and run `make test-AI-Needs`.
