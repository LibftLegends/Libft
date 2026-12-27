# Filesystem module review

[Verified Filesystem cases and current results](filesystem_implementation_batch.md) are recorded separately from this audit.

The [build manifest](../../mk/modules/Filesystem.mk) lists ten compiled sources and the public header. The review also covers the internal header used by the same module. The follow-ups add 58 missing cases, including three output lifecycle cases, to the 21 previously accepted cases.

| Source or header | Reviewed behavior |
|---|---|
| `filesystem_path.cpp`, `filesystem_glob.cpp` | [Path and glob failure review](filesystem_path_glob_followup.md), [prior path cases](file_stdio_path_helpers.md), [split publication](filesystem_walk_temp_failure_cases.md#split-output-publication) |
| `filesystem_temp.cpp`, `filesystem_walk.cpp` | [Walk and temp ownership and failure cases](filesystem_walk_temp_failure_cases.md), [existing test-body evidence](filesystem_walk_temp_followup.md) |
| `filesystem_atomic_write.cpp` | [Atomic wrapper, commit and rollback inventory](file_atomic_replace.md), [follow-up on shared staging ownership](file_atomic_followup.md) |
| `filesystem_canonical_path.cpp` | [Canonical buffer ownership](filesystem_canonicalization_ownership.md), [ordinary file equivalence and ownership](filesystem_normalization_ownership_followup.md) |
| `filesystem_is_inside_root.cpp`, `filesystem_is_safe_relative_path.cpp`, `filesystem_safe_join_path.cpp`, `filesystem_validate_inside_root.cpp` | [Lexical validation and exact allocation boundaries](filesystem_normalization_ownership_followup.md), [public API evidence](filesystem_api_coverage.md) |
| `filesystem.hpp`, `filesystem_internal.hpp` | [Public declaration roster](filesystem_api_coverage.md#public-declaration-map), [portable separators and safe normalization](filesystem_normalization_ownership_followup.md) |

This pass corrected the planned FPH-27 fixture to deny the third reallocation after both string owners and their first storage allocations succeed. The count excludes that correction because the test is already in the inventory. Precise stipulations for post-open native failures remain in Compatebility. The Filesystem wrapper tests require only the public status, observable work and ownership effects.

Split-output destruction failures, callback exceptions during walk, and platform-specific symlink/reparse contracts still need decisions or controlled fixtures. The lexical checks establish path-string relationships. Native authorization belongs to the code that opens or mutates a path. Test implementation, source fixes and native Windows verification remain pending.
