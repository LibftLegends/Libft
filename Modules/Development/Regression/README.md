# Development/Regression

compare_frame compares game digests and packed pixels. Supply a per-channel tolerance including alpha, or zero pixels for gameplay alone. ft_regression_result gives the first mismatching pixel or SIZE_MAX, total mismatches, largest channel difference and state change. A successful comparison can report differences.

See [regression.hpp](regression.hpp) for signatures. Build with `make Development/Regression` and run `make test-Development-Regression`.
