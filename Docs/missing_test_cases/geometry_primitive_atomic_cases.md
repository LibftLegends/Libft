# Geometry primitive operation and lifecycle cases

Compare the three primitive implementations with the actual registered bodies in `test_geometry_aabb.cpp`, `test_geometry_circle.cpp`, `test_geometry_sphere.cpp`, and `test_geometry_3d.cpp`. The [existing evidence and contract notes](geometry_primitives_lifecycle_followup.md) discuss geometry-specific concurrent moves. The cases below give the accepted counts.

## Lock errors on live primitive access

Initialize the selected shape with distinct, nonzero values and enable thread safety. Arm `pt_recursive_mutex_lock_override_error_code` for exactly the selected access, restore it, then use a normal access to verify preserved state and retry. A setter returns the injected error without mutating its fields. A getter returns its current zero fallback, while the actual value remains nonzero. Use valid setter arguments that would otherwise change state.

| ID | Shape | Single method |
|---|---|---|
| GPA-A01 | `aabb` | `set_bounds` |
| GPA-A02 | `aabb` | `set_minimum` |
| GPA-A03 | `aabb` | `set_minimum_x` |
| GPA-A04 | `aabb` | `set_minimum_y` |
| GPA-A05 | `aabb` | `set_maximum` |
| GPA-A06 | `aabb` | `set_maximum_x` |
| GPA-A07 | `aabb` | `set_maximum_y` |
| GPA-A08 | `aabb` | `get_minimum_x` |
| GPA-A09 | `aabb` | `get_minimum_y` |
| GPA-A10 | `aabb` | `get_maximum_x` |
| GPA-A11 | `aabb` | `get_maximum_y` |
| GPA-C01 | `circle` | `set_center` |
| GPA-C02 | `circle` | `set_center_x` |
| GPA-C03 | `circle` | `set_center_y` |
| GPA-C04 | `circle` | `set_radius` |
| GPA-C05 | `circle` | `get_center_x` |
| GPA-C06 | `circle` | `get_center_y` |
| GPA-C07 | `circle` | `get_radius` |
| GPA-S01 | `sphere` | `set_center` |
| GPA-S02 | `sphere` | `set_center_x` |
| GPA-S03 | `sphere` | `set_center_y` |
| GPA-S04 | `sphere` | `set_center_z` |
| GPA-S05 | `sphere` | `set_radius` |
| GPA-S06 | `sphere` | `get_center_x` |
| GPA-S07 | `sphere` | `get_center_y` |
| GPA-S08 | `sphere` | `get_center_z` |
| GPA-S09 | `sphere` | `get_radius` |

## Lifecycle cases

Each case uses a real object, with state inspection through the test-build fields when the public value methods would abort. Keep other fixtures outside the fault scope. U denotes uninitialized, D destroyed, and I initialized.

| ID | Shape | One lifecycle outcome |
|---|---|---|
| GPL-A01 | `aabb` | Self-copy initialize in I succeeds and keeps the original values and enabled mutex. |
| GPL-A02 | `aabb` | Self-copy initialize in D succeeds and leaves D with no mutex. |
| GPL-A03 | `aabb` | Self-rvalue initialize in I succeeds and preserves the values and enabled mutex. |
| GPL-A04 | `aabb` | Self-rvalue initialize in D succeeds and leaves D with no mutex. |
| GPL-A05 | `aabb` | Named self-move in D succeeds and leaves D with no mutex. |
| GPL-A06 | `aabb` | Initialize then enable safety, destroy directly, and initialize back to I. Verify the previously owned mutex was released and the plain initializer resets values with safety disabled. |
| GPL-A07 | `aabb` | Copy initialize a U destination from an I source with safety enabled. Inject only the source mutex lock failure, assert the exact status and D destination, then verify the source state, mutex and values survive and a valid retry succeeds. |
| GPL-A08 | `aabb` | Fail the nested native recursive-mutex allocation during enable. Track the outer mutex allocation with the CMA backend controller, arm the thread-local native fault, and require freed outer allocation, unchanged values and disabled safety before retry. |
| GPL-C01 | `circle` | Self-copy initialize in I succeeds and keeps the original values and enabled mutex. |
| GPL-C02 | `circle` | Self-copy initialize in D succeeds and leaves D with no mutex. |
| GPL-C03 | `circle` | Self-rvalue initialize in I succeeds and preserves the values and enabled mutex. |
| GPL-C04 | `circle` | Self-rvalue initialize in D succeeds and leaves D with no mutex. |
| GPL-C05 | `circle` | Named self-move in D succeeds and leaves D with no mutex. |
| GPL-C06 | `circle` | Initialize then enable safety, destroy directly, and initialize back to I. Verify the previously owned mutex was released and the plain initializer resets values with safety disabled. |
| GPL-C07 | `circle` | Copy initialize a U destination from an I source with safety enabled. Inject only the source mutex lock failure, assert the exact status and D destination, then verify the source state, mutex and values survive and a valid retry succeeds. |
| GPL-C08 | `circle` | Fail the nested native recursive-mutex allocation during enable. Track the outer mutex allocation with the CMA backend controller, arm the thread-local native fault, and require freed outer allocation, unchanged values and disabled safety before retry. |
| GPL-S01 | `sphere` | Self-copy initialize in I succeeds and keeps the original values and enabled mutex. |
| GPL-S02 | `sphere` | Self-copy initialize in D succeeds and leaves D with no mutex. |
| GPL-S03 | `sphere` | Self-rvalue initialize in I succeeds and preserves the values and enabled mutex. |
| GPL-S04 | `sphere` | Self-rvalue initialize in D succeeds and leaves D with no mutex. |
| GPL-S05 | `sphere` | Named self-move in D succeeds and leaves D with no mutex. |
| GPL-S06 | `sphere` | Initialize then enable safety, destroy directly, and initialize back to I. Verify the previously owned mutex was released and the plain initializer resets values with safety disabled. |
| GPL-S07 | `sphere` | Copy initialize a U destination from an I source with safety enabled. Inject only the source mutex lock failure, assert the exact status and D destination, then verify the source state, mutex and values survive and a valid retry succeeds. |
| GPL-S08 | `sphere` | Fail the nested native recursive-mutex allocation during enable. Track the outer mutex allocation with the CMA backend controller, arm the thread-local native fault, and require freed outer allocation, unchanged values and disabled safety before retry. |
| GPL-A09 | `aabb` | Start in D, attempt bounds initialization with only Y reversed, require `FT_ERR_INVALID_ARGUMENT` and D, then retry with valid bounds. The legacy invalid constructor fixture exercises a fresh receiver. |

The nested allocation cases use `pt_recursive_mutex_fail_native_allocation_for_test`. The existing small CMA-limit tests generally select the outer allocation before nested initialization. Record the observed failure site before comparing bounds or retrying. The existing named self-move in I covers that entry point. Copy and rvalue initialization each have their own distinct public call.

## Existing-body corrections

Update `test_aabb_initialize_from_destroyed_source_aborts`, `test_circle_initialize_from_destroyed_source_succeeds`, and `test_sphere_initialize_from_destroyed_source_succeeds`. Assert return and destination D state for the copy and rvalue branches. Rename the AABB body to match its expected successful propagation. The [contract notes](geometry_primitives_lifecycle_followup.md) retain the separate initialized-destination concurrency question.

**Count.** 27 ordinary lock-access cases, 25 lifecycle cases, and three existing-body corrections.
