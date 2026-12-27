# Linear algebra public lifecycle guards and mutex management failures

[Math linear algebra mutex management draft registrations](math_linear_mutex_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 151 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#math_linear_algebra_public_guards-151) lists their IDs and registrations and supersedes their original missing labels below.

This inventory adds one test registration per public method, target operand, and lifecycle state. It reconciles the [owner lifecycle ledger](math_owners.md), [quaternion guards](math_quaternion_guards.md), and [existing runtime abort bodies](../../Test/Test/test_math_linear_algebra_lifecycle_state_matrix.cpp). Quaternion ordinary guards retain their prior IDs. U is default-constructed, D is explicitly initialized and destroyed, and I is live. Keep all non-target operands live. Construct fixtures outside the abort callback or use the [native child fixture](test_abort_helper_windows_reliability.md).

## Vector and matrix public guards

Each row expects an abort before the guarded receiver or operand is used. Vector3 transform input is checked by the vector3 bulk snapshot guard. Use distinct operands for source guard cases. The six skipped destroyed runtime body IDs retain their existing fixture repair, using the documented [Windows replay list](raw_storage_low_level_evidence_index.md).

| ID | Public method | Target |
|---|---|---|
| MLAG-001 | `vector2::get_x` | receiver U |
| MLAG-002 | `vector2::get_y` | receiver U |
| MLAG-003 | `vector2::get_y` | receiver D |
| MLAG-004 | `vector2::length` | receiver U |
| MLAG-005 | `vector2::length` | receiver D |
| MLAG-006 | `vector2::normalize` | receiver U |
| MLAG-007 | `vector2::normalize` | receiver D |
| MLAG-008 | `vector2::enable_thread_safety` | receiver U |
| MLAG-009 | `vector2::enable_thread_safety` | receiver D |
| MLAG-010 | `vector2::disable_thread_safety` | receiver U |
| MLAG-011 | `vector2::disable_thread_safety` | receiver D |
| MLAG-012 | `vector2::is_thread_safe` | receiver U |
| MLAG-013 | `vector2::is_thread_safe` | receiver D |
| MLAG-014 | `vector2::get_error` | receiver U |
| MLAG-015 | `vector2::get_error_str` | receiver U |
| MLAG-016 | `vector2::add` | receiver U |
| MLAG-017 | `vector2::add` | receiver D |
| MLAG-018 | `vector2::add` | right operand U |
| MLAG-019 | `vector2::add` | right operand D |
| MLAG-020 | `vector2::subtract` | receiver U |
| MLAG-021 | `vector2::subtract` | receiver D |
| MLAG-022 | `vector2::subtract` | right operand U |
| MLAG-023 | `vector2::subtract` | right operand D |
| MLAG-024 | `vector2::dot` | receiver U |
| MLAG-025 | `vector2::dot` | receiver D |
| MLAG-026 | `vector2::dot` | right operand U |
| MLAG-027 | `vector2::dot` | right operand D |
| MLAG-028 | `vector3::get_x` | receiver U |
| MLAG-029 | `vector3::get_x` | receiver D |
| MLAG-030 | `vector3::get_y` | receiver U |
| MLAG-031 | `vector3::get_y` | receiver D |
| MLAG-032 | `vector3::get_z` | receiver U |
| MLAG-033 | `vector3::get_z` | receiver D |
| MLAG-034 | `vector3::get_components` | receiver U |
| MLAG-035 | `vector3::get_components` | receiver D |
| MLAG-036 | `vector3::length` | receiver U |
| MLAG-037 | `vector3::normalize` | receiver U |
| MLAG-038 | `vector3::normalize` | receiver D |
| MLAG-039 | `vector3::enable_thread_safety` | receiver U |
| MLAG-040 | `vector3::enable_thread_safety` | receiver D |
| MLAG-041 | `vector3::disable_thread_safety` | receiver U |
| MLAG-042 | `vector3::disable_thread_safety` | receiver D |
| MLAG-043 | `vector3::is_thread_safe` | receiver U |
| MLAG-044 | `vector3::is_thread_safe` | receiver D |
| MLAG-045 | `vector3::get_error` | receiver U |
| MLAG-046 | `vector3::get_error_str` | receiver U |
| MLAG-047 | `vector3::add` | receiver U |
| MLAG-048 | `vector3::add` | receiver D |
| MLAG-049 | `vector3::add` | right operand U |
| MLAG-050 | `vector3::add` | right operand D |
| MLAG-051 | `vector3::subtract` | receiver U |
| MLAG-052 | `vector3::subtract` | receiver D |
| MLAG-053 | `vector3::subtract` | right operand U |
| MLAG-054 | `vector3::subtract` | right operand D |
| MLAG-055 | `vector3::dot` | receiver U |
| MLAG-056 | `vector3::dot` | receiver D |
| MLAG-057 | `vector3::dot` | right operand U |
| MLAG-058 | `vector3::dot` | right operand D |
| MLAG-059 | `vector3::cross` | receiver U |
| MLAG-060 | `vector3::cross` | receiver D |
| MLAG-061 | `vector3::cross` | right operand U |
| MLAG-062 | `vector3::cross` | right operand D |
| MLAG-063 | `vector4::get_x` | receiver U |
| MLAG-064 | `vector4::get_x` | receiver D |
| MLAG-065 | `vector4::get_y` | receiver U |
| MLAG-066 | `vector4::get_y` | receiver D |
| MLAG-067 | `vector4::get_z` | receiver U |
| MLAG-068 | `vector4::get_z` | receiver D |
| MLAG-069 | `vector4::get_w` | receiver U |
| MLAG-070 | `vector4::get_w` | receiver D |
| MLAG-071 | `vector4::length` | receiver U |
| MLAG-072 | `vector4::length` | receiver D |
| MLAG-073 | `vector4::normalize` | receiver U |
| MLAG-074 | `vector4::normalize` | receiver D |
| MLAG-075 | `vector4::enable_thread_safety` | receiver U |
| MLAG-076 | `vector4::enable_thread_safety` | receiver D |
| MLAG-077 | `vector4::disable_thread_safety` | receiver U |
| MLAG-078 | `vector4::disable_thread_safety` | receiver D |
| MLAG-079 | `vector4::is_thread_safe` | receiver U |
| MLAG-080 | `vector4::is_thread_safe` | receiver D |
| MLAG-081 | `vector4::get_error` | receiver U |
| MLAG-082 | `vector4::get_error_str` | receiver U |
| MLAG-083 | `vector4::add` | receiver U |
| MLAG-084 | `vector4::add` | receiver D |
| MLAG-085 | `vector4::add` | right operand U |
| MLAG-086 | `vector4::add` | right operand D |
| MLAG-087 | `vector4::subtract` | receiver U |
| MLAG-088 | `vector4::subtract` | receiver D |
| MLAG-089 | `vector4::subtract` | right operand U |
| MLAG-090 | `vector4::subtract` | right operand D |
| MLAG-091 | `vector4::dot` | receiver U |
| MLAG-092 | `vector4::dot` | right operand U |
| MLAG-093 | `vector4::dot` | right operand D |
| MLAG-094 | `matrix2::invert` | receiver U |
| MLAG-095 | `matrix2::invert` | receiver D |
| MLAG-096 | `matrix2::enable_thread_safety` | receiver U |
| MLAG-097 | `matrix2::enable_thread_safety` | receiver D |
| MLAG-098 | `matrix2::disable_thread_safety` | receiver U |
| MLAG-099 | `matrix2::disable_thread_safety` | receiver D |
| MLAG-100 | `matrix2::is_thread_safe` | receiver U |
| MLAG-101 | `matrix2::is_thread_safe` | receiver D |
| MLAG-102 | `matrix2::get_error` | receiver U |
| MLAG-103 | `matrix2::get_error_str` | receiver U |
| MLAG-104 | `matrix2::multiply` | receiver U |
| MLAG-105 | `matrix2::multiply` | receiver D |
| MLAG-106 | `matrix2::multiply` | right operand U |
| MLAG-107 | `matrix2::multiply` | right operand D |
| MLAG-108 | `matrix2::transform` | receiver U |
| MLAG-109 | `matrix2::transform` | input vector U |
| MLAG-110 | `matrix2::transform` | input vector D |
| MLAG-111 | `matrix3::invert` | receiver U |
| MLAG-112 | `matrix3::enable_thread_safety` | receiver U |
| MLAG-113 | `matrix3::enable_thread_safety` | receiver D |
| MLAG-114 | `matrix3::disable_thread_safety` | receiver U |
| MLAG-115 | `matrix3::disable_thread_safety` | receiver D |
| MLAG-116 | `matrix3::is_thread_safe` | receiver U |
| MLAG-117 | `matrix3::is_thread_safe` | receiver D |
| MLAG-118 | `matrix3::get_error` | receiver U |
| MLAG-119 | `matrix3::get_error_str` | receiver U |
| MLAG-120 | `matrix3::multiply` | receiver U |
| MLAG-121 | `matrix3::multiply` | receiver D |
| MLAG-122 | `matrix3::multiply` | right operand U |
| MLAG-123 | `matrix3::multiply` | right operand D |
| MLAG-124 | `matrix3::transform` | receiver U |
| MLAG-125 | `matrix3::transform` | receiver D |
| MLAG-126 | `matrix3::transform` | input vector U |
| MLAG-127 | `matrix3::transform` | input vector D |
| MLAG-128 | `matrix4::invert` | receiver U |
| MLAG-129 | `matrix4::invert` | receiver D |
| MLAG-130 | `matrix4::enable_thread_safety` | receiver U |
| MLAG-131 | `matrix4::enable_thread_safety` | receiver D |
| MLAG-132 | `matrix4::disable_thread_safety` | receiver U |
| MLAG-133 | `matrix4::disable_thread_safety` | receiver D |
| MLAG-134 | `matrix4::is_thread_safe` | receiver U |
| MLAG-135 | `matrix4::is_thread_safe` | receiver D |
| MLAG-136 | `matrix4::get_error` | receiver U |
| MLAG-137 | `matrix4::get_error_str` | receiver U |
| MLAG-138 | `matrix4::multiply` | receiver U |
| MLAG-139 | `matrix4::multiply` | right operand U |
| MLAG-140 | `matrix4::multiply` | right operand D |
| MLAG-141 | `matrix4::transform` | receiver U |
| MLAG-142 | `matrix4::transform` | receiver D |
| MLAG-143 | `matrix4::transform` | input vector U |
| MLAG-144 | `matrix4::transform` | input vector D |

## Value initialization and native mutex failure

All types below already have a plain repeated-initialize abort body. Value initialization is a separate public overload. Initialize the fixture with ordinary nonzero components, then call the tagged overload with different valid values.

Native mutex enable failure must permit the CMA wrapper allocation, consume the existing one-shot native allocation flag during candidate initialization, reclaim the wrapper, return `FT_ERR_NO_MEMORY`, and leave the live value unchanged and unsynchronized. Retry after removing the fault. The existing allocation bodies deny the wrapper itself.

For direct disable and destroy, use the [release-then-report seam](cpp_data_buffer_diagnostics_followup.md) scoped to the selected native mutex. A real release succeeds before the seam reports the scripted non-busy error. Disable must report the error, clear and free the wrapper, and preserve the live value. Destroy must report the same error, clear and free the wrapper, and enter D with reset fields. Inspect tracked slots before controller cleanup. Do not construct a fixture that tears down a held native mutex.

| ID | Public method | Target |
|---|---|---|
| MLAG-145 | `vector2::initialize(value components)` | receiver I, abort |
| MLAG-146 | `vector2::enable_thread_safety` | native allocation fails after wrapper allocation |
| MLAG-147 | `vector2::disable_thread_safety` | post-release error, preserve live value |
| MLAG-148 | `vector2::destroy` | post-release error, mark owner destroyed |
| MLAG-149 | `vector3::initialize(value components)` | receiver I, abort |
| MLAG-150 | `vector3::enable_thread_safety` | native allocation fails after wrapper allocation |
| MLAG-151 | `vector3::disable_thread_safety` | post-release error, preserve live value |
| MLAG-152 | `vector3::destroy` | post-release error, mark owner destroyed |
| MLAG-153 | `vector4::initialize(value components)` | receiver I, abort |
| MLAG-154 | `vector4::enable_thread_safety` | native allocation fails after wrapper allocation |
| MLAG-155 | `vector4::disable_thread_safety` | post-release error, preserve live value |
| MLAG-156 | `vector4::destroy` | post-release error, mark owner destroyed |
| MLAG-157 | `matrix2::initialize(value components)` | receiver I, abort |
| MLAG-158 | `matrix2::enable_thread_safety` | native allocation fails after wrapper allocation |
| MLAG-159 | `matrix2::disable_thread_safety` | post-release error, preserve live value |
| MLAG-160 | `matrix2::destroy` | post-release error, mark owner destroyed |
| MLAG-161 | `matrix3::initialize(value components)` | receiver I, abort |
| MLAG-162 | `matrix3::enable_thread_safety` | native allocation fails after wrapper allocation |
| MLAG-163 | `matrix3::disable_thread_safety` | post-release error, preserve live value |
| MLAG-164 | `matrix3::destroy` | post-release error, mark owner destroyed |
| MLAG-165 | `matrix4::initialize(value components)` | receiver I, abort |
| MLAG-166 | `matrix4::enable_thread_safety` | native allocation fails after wrapper allocation |
| MLAG-167 | `matrix4::disable_thread_safety` | post-release error, preserve live value |
| MLAG-168 | `matrix4::destroy` | post-release error, mark owner destroyed |
| MLAG-169 | `quaternion::initialize(value components)` | receiver I, abort |
| MLAG-170 | `quaternion::enable_thread_safety` | native allocation fails after wrapper allocation |
| MLAG-171 | `quaternion::disable_thread_safety` | post-release error, preserve live value |
| MLAG-172 | `quaternion::destroy` | post-release error, mark owner destroyed |

Count **172 lifecycle cases**, 144 vector/matrix public guards and 28 value-overload or native mutex management cases. The listed classes return class TLS diagnostics for destroyed owners; no destroyed-error-getter abort is proposed.
