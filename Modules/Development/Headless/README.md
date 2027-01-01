# Development/Headless

headless_advance turns held-action masks into fixed simulation ticks without a display or clock. Supply an ft_headless_step that updates a game digest on success and preserves game state on failure. ft_headless_run commits each completed tick. Resume from next using the unconsumed input suffix.

See [headless.hpp](headless.hpp) for signatures. Build with `make Development/Headless` and run `make test-Development-Headless`.
