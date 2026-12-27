# RNG stream lifecycle and lock failure cases

[RNG stream lifecycle draft registrations](rng_stream_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#rng_stream_lifecycle-39) lists 39 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Review scope is `rng_stream` in `Modules/RNG/rng_stream.hpp` and `RNG_stream.cpp`, alongside the existing bodies in `Test/Test/test_rng_stream.cpp`. Each ID is one planned `FT_TEST` registration. U is default-constructed, I is successfully initialized, and D is explicitly destroyed after successful initialization unless the case produces D itself. Use real constructed streams. Exact U/D postconditions require a test-build-only state observation since the state is private and `is_thread_safe()` cannot distinguish them. Release builds should retain the existing visibility.

The lifecycle rules in `AGENTS.md` require separate invalid receiver states, source checks before the self check, idempotent destroy and a destroyed receiver on reported initialization failure. Destroyed-source propagation follows the explicit source-state rule. For death checks, establish fixture state and verify its setup before invoking the target call with the existing abort harness. Check the target method and the reason where the harness supports diagnostic matching. Arguments are otherwise valid.

## Invalid receiver calls

Each row contains two independent registrations. The guard line identifies the exact `RNG_stream.cpp` abort site.

| U case | D case | Call | Guard line |
| --- | --- | --- | ---: |
| RGS-G01-U | RGS-G01-D | `enable_thread_safety()` | 41 |
| RGS-G02-U | RGS-G02-D | `disable_thread_safety()` | 61 |
| RGS-G03-U | RGS-G03-D | `reseed(17U)` | 173 |
| RGS-G04-U | RGS-G04-D | `reseed_from_string("stream")` | 186 |
| RGS-G05-U | RGS-G05-D | `random_int()` | 213 |
| RGS-G06-U | RGS-G06-D | `dice_roll(2, 6)` | 224 |
| RGS-G07-U | RGS-G07-D | `random_float()` | 254 |
| RGS-G08-U | RGS-G08-D | `random_normal()` | 265 |
| RGS-G09-U | RGS-G09-D | `random_exponential(2.0f)` | 284 |
| RGS-G10-U | RGS-G10-D | `random_poisson(3.0)` | 302 |
| RGS-G11-U | RGS-G11-D | `random_binomial(5, 0.4)` | 338 |
| RGS-G12-U | RGS-G12-D | `random_geometric(0.1)` | 368 |
| RGS-G13-U | RGS-G13-D | `random_gamma(2.0f, 3.0f)` | 393 |
| RGS-G14-U | RGS-G14-D | `random_beta(2.0f, 3.0f)` | 407 |
| RGS-G15-U | RGS-G15-D | `random_chi_squared(4.0f)` | 431 |

## Lifecycle transitions

`RNG_stream.cpp:75–169` contains the transition logic. The existing copy and move tests cover an initialized source into a fresh receiver and compare the moved-from sequence to a default-seeded engine. The existing snapshot-lock failure test covers plain initialization failure and retry. The `move()` wrapper forwards directly to rvalue initialization and is already exercised on success. Use a same-runtime seeded peer to check the next draw where needed.

| Case | Transition | Expected result |
| --- | --- | --- |
| RGS-L01 | Destroy U | Returns success and preserves U. |
| RGS-L02 | Destroy I with thread safety enabled | Returns success, clears the mutex and enters D. |
| RGS-L03 | Repeat destroy on D | Returns success, keeps the mutex absent and preserves D. Replaces historical RNG-01. |
| RGS-L04 | Plain initialize on D | Returns success and resumes sampling from a fresh global-engine snapshot. Compare with a separately initialized peer before either consumes a draw. |
| RGS-L05 | Plain initialize on I | Aborts at the already-initialized guard. |
| RGS-L06 | Copy U source into U | Aborts at the uninitialized-source guard. |
| RGS-L07 | Copy U source into I | Aborts at the uninitialized-source guard. Enable receiver safety before the call so the test exercises the initialized-receiver path. |
| RGS-L08 | Copy U source into D | Aborts at the uninitialized-source guard. |
| RGS-L09 | Rvalue initialize U source into U | Aborts at the uninitialized-source guard. |
| RGS-L10 | Rvalue initialize U source into I | Aborts at the uninitialized-source guard with a thread-safe initialized receiver. |
| RGS-L11 | Rvalue initialize U source into D | Aborts at the uninitialized-source guard. |
| RGS-L12 | Copy D source into U | Returns success and changes the receiver to D. |
| RGS-L13 | Copy D source into I | Returns success, clears the receiver's mutex and changes it to D. |
| RGS-L14 | Copy D source into D | Returns success and preserves receiver D. |
| RGS-L15 | Rvalue initialize D source into U | Returns success and changes the receiver to D. |
| RGS-L16 | Rvalue initialize D source into I | Returns success, clears the receiver's mutex and changes it to D. |
| RGS-L17 | Rvalue initialize D source into D | Returns success and preserves receiver D. |
| RGS-L18 | Copy I source into I | Returns success, clears receiver's old mutex, and the next receiver draw matches the next source draw from the copied position. |
| RGS-L19 | Copy I source into D | Returns success, changes receiver to I, and the next receiver draw matches the next source draw. |
| RGS-L20 | Rvalue initialize I source into I | Returns success, clears receiver's old mutex, and yields the source's next pre-move draw. Source remains I and retains its mutex. |
| RGS-L21 | Rvalue initialize I source into D | Returns success, changes receiver to I, and yields the source's next pre-move draw. |
| RGS-L22 | Self-copy I | Returns success and preserves the mutex identity and next seeded draw. |
| RGS-L23 | Self-rvalue initialize I | Returns success and preserves the mutex identity and next seeded draw. |
| RGS-L24 | Self-copy D | Returns success and preserves D. |
| RGS-L25 | Self-rvalue initialize D | Returns success and preserves D. |
| RGS-L26 | Self-copy U | Aborts at the source guard before reaching the self check. |
| RGS-L27 | Self-rvalue initialize U | Aborts at the source guard before reaching the self check. |
| RGS-L28 | Copy I source into U when source lock fails | Returns the injected status, leaves receiver D and preserves source state and next draw. |
| RGS-L29 | Rvalue initialize I source into U when source lock fails | Returns the injected status, leaves receiver D and preserves source state and next draw before reseeding could occur. |
| RGS-L30 | Enable safety on a stream that already owns a mutex | Returns success and preserves the exact mutex pointer. |
| RGS-L31 | Disable safety twice on I | Both calls succeed, the mutex remains absent after the second call, and the stream stays I. |

For RGS-L28 and RGS-L29, initialize the source and enable its mutex before arming `pt_recursive_mutex_lock_override_error_code`. Use a fresh receiver and restore the override immediately after the call. Inspect receiver state and verify source continuity only after restoring the override. This targets the source lock after the receiver has entered D. The existing snapshot-lock failure uses a different, global mutex.

An independently observable destructor resource-release case still needs a verified accounting fixture for the owned mutex. The test-only getter and the public `is_thread_safe()` have no lifecycle guard in the implementation. They are excluded from the abort matrix.

## Sampler lock failures

Use an initialized, seeded stream and enable thread safety before arming `pt_recursive_mutex_lock_override_error_code` to return `FT_ERR_SYS_MUTEX_LOCK_FAILED`. Have the caller acquire the stream mutex first. Each registration makes just the named sampler call under the injected failure. Restore the override before assertions and cleanup. Assert the injected status, zero result and intact caller ownership. After releasing the caller's lock, compare the next stream draw to an identically seeded peer to confirm the call consumed no random state. The existing `test_rng_stream_failed_samples_keep_the_callers_mutex_acquisition` body calls eight other methods and omits these four.

| Case | Call | Entry line |
| --- | --- | ---: |
| RGS-F01 | `random_poisson(3.0)` | 300 |
| RGS-F02 | `random_gamma(2.0f, 3.0f)` | 391 |
| RGS-F03 | `random_beta(2.0f, 3.0f)` | 405 |
| RGS-F04 | `random_chi_squared(4.0f)` | 429 |
| RGS-F05 | `random_poisson(20.0)` | 305 |

RGS-F04 verifies error propagation through the chi-squared entry point, which calls gamma internally. RGS-F01 and RGS-F05 target the separate lock calls below and above the product-algorithm threshold of 16. The injection targets the existing test-only seam after native-mutex setup. It makes no claim about a real Windows system call failing.

## Native mutex allocation failure

| Case | Call | Exact injection and expected result |
| --- | --- | --- |
| RGS-F06 | `enable_thread_safety()` | Start with I and safety disabled. Arm `pt_recursive_mutex_fail_native_allocation_for_test` immediately before enabling. Verify the one-shot flag was consumed by `pt_recursive_mutex::initialize()` and reset it before assertions. The stream returns `FT_ERR_NO_MEMORY`, publishes no mutex and stays I. With the hook cleared, enabling succeeds. This flag targets the nested native backing storage, independent of the outer mutex object's allocation. |

## Count

67 missing registrations, comprising 30 invalid-receiver checks, 31 lifecycle transitions, five sampler failures and one allocation failure. RGS-L03 replaces one historical lifecycle parent. RNG-52 and RNG-53 in the original RNG report were held proposals and add no separate registrations.
