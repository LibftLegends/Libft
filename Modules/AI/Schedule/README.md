# AI/Schedule

ai_routine_at selects the highest priority active ft_ai_routine for a recurring period. Start is inclusive. A routine can span midnight. Ties use table order. Remaining ticks describe the selected interval, so reevaluate when a higher priority activity could start.

See [schedule.hpp](schedule.hpp) for signatures. Build with `make AI/Schedule` and run `make test-AI-Schedule`.
