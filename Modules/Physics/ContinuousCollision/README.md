# Physics/ContinuousCollision

sweep_tiles returns the earliest ft_sweep_hit for a moving box against solid rectangles and translating platforms. Displacements cover the same tick. Multiply the body displacement by fraction to reach contact. SIZE_MAX means clear. Initial overlap has zero normal. Ties use input order. Slopes, ladders and one-way surfaces use tile_move separately.

See [continuous_collision.hpp](continuous_collision.hpp) for signatures. Build with `make Physics/ContinuousCollision` and run `make test-Physics-ContinuousCollision`.
