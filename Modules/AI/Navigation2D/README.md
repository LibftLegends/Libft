# AI/Navigation2D

ai_platform_route searches directed ft_platform_link edges by travel ticks. Each link has one ft_traversal action. Pass a bitmask of available actions and one ft_route_cost scratch record per platform. The separate result gives total ticks and the first link index, or SIZE_MAX at the destination. Follow its walk, jump, climb or drop action and query again on arrival. Use small local graphs because the search scans the edges per visited node.

See [navigation2d.hpp](navigation2d.hpp) for signatures. Build with `make AI/Navigation2D` and run `make test-AI-Navigation2D`.
