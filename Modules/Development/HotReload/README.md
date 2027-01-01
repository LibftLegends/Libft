# Development/HotReload

Start ft_live_asset with a provider, nonzero ID, null payload and zero revision. Call reload_asset at a frame boundary after detecting a new asset or configuration revision. The provider returns a fresh allocation. ft_reload_check checks compatibility against the old payload or null. Failure releases temporary resources. reload_clear retires the live value. Synchronize readers before changing data.

See [hot_reload.hpp](hot_reload.hpp) for signatures. Build with `make Development/HotReload` and run `make test-Development-HotReload`.
