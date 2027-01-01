# Physics/PlatformNavigation

platform_connections builds candidate ft_platform_connection edges from top surfaces, ladder rectangles and ft_platform_limits in positive-down coordinates. Actions 1, 2, 4 and 8 match AI/Navigation2D walk, jump, climb and drop. Use local one-way platforms. Check obstructions and assign travel ticks for the game's movement model before routing. A full buffer remains unchanged.

See [platform_navigation.hpp](platform_navigation.hpp) for signatures. Build with `make Physics/PlatformNavigation` and run `make test-Physics-PlatformNavigation`.
