# GPGR Shader and Loader Follow-up

**Eight shader and loader cases passed. All [39 window cases](gpgr_window_batch.md) also passed.** See the [GPGR shaders and loader results](gpgr_shader_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

Source-to-body inventory for `ft_gpu_shader` and the non-Apple GL function loader. Read `Libft/AGENTS.md`, `Modules/GPGR/README.md`, `ft_gpu_shader.hpp`, `gpgr_shader.cpp`, `gpgr_gl_funcs.hpp/.cpp`, `Docs/missing_test_cases/gpgr.md`, and the registered shader/loader test bodies. No tests, builds, or code were changed or run.

## Existing verified registrations

- `test_gpgr_shader_default_state`: initial readiness false and `destroy()` from uninitialized state succeeds without deleting a GL program.
- `test_gpgr_shader_uninitialised_access_aborts` and `test_gpgr_shader_destroyed_access_aborts`: `use()` and `uniform()` reject both invalid receiver states.
- `test_gpgr_shader_lifecycle_source_guards_abort`: `initialize()` on initialized receiver aborts; `move()` from uninitialized source aborts.
- Separate null vertex and null fragment source tests assert `FT_ERR_INVALID_ARGUMENT`, not-ready state, and no GL shader creation.
- Compile/create/link failure tests cover each resource-acquisition failure and cleanup; retry-after-failure is covered.
- Ordinary ready/use/uniform forwarding, explicit destroy, reinitialize after destroy, source/destination initialized move, destroyed source move, self-move, and destructor release have direct bodies.
- Loader tests cover no-current-context rejection, clearing stale pointers after that failure, retryability, and a test resolver failing the final required symbol followed by successful reload.
- Existing `gpgr.md` retains GPG-L01 (move an initialized source into a destroyed destination) and historical GP-O05/GP-O06. GP-O06 is window-specific and out of this scope.

## Accepted missing registrations

Each row is one independently asserted behavior. Use the existing fake GL function seam on native Windows; keep each aborting state probe in its own registration, through the native Windows child abort fixture.

| ID | Owner/entry point | Missing assertion | Evidence / fixture |
|---|---|---|---|
| GPS-01 | COVERED | A second destroy succeeds and issues no additional delete. | `test_gpgr_shader_destroy_is_idempotent` initializes a program, destroys twice, and asserts one deletion and false readiness. |
| GPS-02 | `ft_gpu_shader::move()` destination receiver | Transfer an initialized source into a DESTROYED destination; destination becomes ready, source becomes not-ready/DESTROYED, transferred program is the one used and deleted once. | Existing move bodies cover uninitialized and initialized destinations; `gpgr.md` GPG-L01 already specifies this missing destination state. Preserve its existing count rather than duplicating it in rollups. |
| GPS-03 | `ft_gpu_shader::move()` source lifecycle argument | Move from a DESTROYED source into an initialized destination; destination becomes DESTROYED and releases its former program exactly once. | Existing source-destroyed tests use an uninitialized or initialized destination and assert false readiness, but do not assert resulting receiver lifecycle state separately; source explicitly sets receiver state DESTROYED. Reconcile with `gpgr.md` before counting if its destroyed-source-replaces-destination body already asserts exact deletion/state. |
| GPS-04 | `ft_gpu_shader::uniform()` | Empty uniform name is forwarded to GL and returns the GL-provided location. | Existing ordinary forwarding checks a named uniform and `-1` for an unknown name; empty-name argument boundary is not asserted. Use fake GL and avoid native driver dependence. |
| GPS-05 | `ft_gpu_shader::initialize()` | Record the exact empty vertex byte string received by the fake GL source function. Give the fake compiler a controlled rejection and verify that no resource remains. | Null vertex source is covered, but empty is non-null and follows `compile_stage`; mock currently can control compile outcome. |
| GPS-06 | `ft_gpu_shader::initialize()` | Record the exact empty fragment string received after the ordinary vertex stage succeeds. Reject the fragment at the fake compiler and verify both stages are cleaned up. | Null fragment and nonempty fragment compile failure are covered separately; this is the empty-string argument boundary on the later stage. |
| GPS-07 | `gpgr_test_load_gl_functions()` | Resolver failure at the first required symbol clears all published function pointers and returns false. | Existing injected resolver fails only the final `glActiveTexture` symbol; source clears all pointers on every missing symbol. Use all-symbol stale pointer sentinels. |
| GPS-08 | `gpgr_test_load_gl_functions()` | Resolver failure at an interior required symbol clears all published function pointers and returns false. | Distinct partial-publication point from first/last-symbol cases; a deterministic resolver can fail a named middle symbol. |
| GPS-09 | `gpgr_test_load_gl_functions()` | A full successful resolver load leaves every required pointer populated, not only the selected first/late samples. | Existing late-failure/reload body checks only representative pointers after success. Enumerate the required list from `gpgr_resolve_gl_functions`. |

| GPS-10 | `ft_gpu_shader::uniform()` | Pass a null name on a ready shader. Require a `-1` result without invoking the GL lookup. | Add a defensive pointer check before delegating to the driver. Empty non-null names retain the forwarding behavior. |
| GPS-11 | `ft_gpu_shader::move()` | Pass an explicitly destroyed source to an explicitly destroyed destination. Assert successful D propagation with zero additional deletes. | Existing destroyed-source bodies cover U and I destinations. |

**Count.** Seven new cases (GPS-04–08 and GPS-10–11), including one lifecycle case. GPS-01 is covered, GPS-02 aliases GPG-L01, and GPS-03/GPS-09 strengthen existing bodies. Assert exact destroyed destination state and the prior program's deletion in the existing replacement body, and assert all resolved pointers in the existing reload body. Split the three grouped shader abort registrations into one operation per registration. That makes five distinct existing-body corrections.

## U/D receiver and lifecycle argument coverage

The shader has no `initialize(copy)`/`initialize(move)` overload. Vertex and fragment inputs are ordinary source pointers, and both null checks have separate registered tests. The move source is the class lifecycle argument. For `use()` and `uniform()`, uninitialized and destroyed receiver checks are already covered. `move()` source-UNINITIALISED abort is covered; source-DESTROYED behavior is covered in the ordinary destroyed-source tests. Destination UNINITIALISED and INITIALISED transfer are covered. Destination DESTROYED is GPG-L01/GPS-02. Explicit `destroy()` from UNINITIALISED is covered; repeat destroy from DESTROYED is covered by the existing idempotence body (GPS-01).

The GL loader is a stateless function with no receiver lifecycle or output parameter. Its test-only resolver callback is an internal seam, not a public lifecycle argument. A null resolver is not proposed: the seam invokes the function pointer directly and its public contract does not promise null-resolver validation.

## Platform note

Shader and injected-resolver bodies are source-portable under the non-Apple guards, but native Windows execution remains the verification target and has not been run here. `gpgr_load_gl_functions()` depends on a current WGL context and `wglGetProcAddress`/`opengl32.dll` fallback. The no-context and native symbol-resolution claims should remain labeled source-only until verified on Windows with a current context. Apple excludes these loader pointer tests and uses direct OpenGL declarations; no Apple runtime claim is made.
