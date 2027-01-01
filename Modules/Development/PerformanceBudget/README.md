# Development/PerformanceBudget

check_budget compares ft_frame_cost measurements with inclusive limits. Zero-initialize ft_budget_report. Last is a mask with bits 1 for time, 2 for memory and 4 for allocations. Violations count frames. Clear the report to start another sample window.

See [performance_budget.hpp](performance_budget.hpp) for signatures. Build with `make Development/PerformanceBudget` and run `make test-Development-PerformanceBudget`.
