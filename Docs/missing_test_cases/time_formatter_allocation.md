# Time formatter allocation tests

All [13 display and allocation cases](time_display_batch.md) passed on Windows and Linux.

`time_format_rfc3339` and `time_format_duration` format into local arrays before passing their results to `time_format_make_string` in [time_format.cpp](../../Modules/Time/time_format.cpp). That helper allocates the owning `ft_string`, then initializes its backing buffer. Failure at either site returns null. Neither public formatter provides an error output or exposes the destroyed temporary owner's diagnostic. Existing [formatter tests](../../Test/Test/test_time_rfc3339_duration.cpp) assert the formatted bytes and ownership on success.

| Case ID | Failure site and fixture | Assertions |
|---|---|---|
| TIME-FMT-01 | Call `time_format_rfc3339(0)` under CMA cap `sizeof(ft_string) - 1`. The valid epoch formats on the stack and the first Libft allocation is the wrapper `new (std::nothrow) ft_string()`. | Assert null and a fresh `g_cma_malloc_failure_for_test` entry for `sizeof(ft_string)`, the selected cap, and `FT_ERR_NO_MEMORY` at `allocation limit`. Reset the cap before assertions and retry. Expect `1970-01-01T00:00:00Z`, then destroy and delete the returned owner. |
| TIME-FMT-02 | Prepare `time_duration_ms_create(0)` before injection. Install the existing [CMA failure controller](../../Test/Test/test_cma_failure_injection.cpp) and fail its second ordinary allocation during `time_format_duration`. The first allocation creates the wrapper. The fresh backing buffer uses `cma_realloc(nullptr, 9)`, which the active CMA backend dispatches to its allocate callback. | Assert null, two ordinary callback attempts in the isolated call and live slots restored to the pre-call baseline before controller cleanup. Retry after the one-shot failure is consumed, expect `PT0S`, destroy and delete the returned owner while the controller is active, and verify live slots before ending it. |

For the second test, the four-character `PT0S` requests capacity eight plus one terminator. The backend dispatch makes an ordinary allocation. A controller failure configured on the `REALLOCATE` operation would miss that branch. Snapshot attempts and live slots before and after each call, and avoid test assertions while a capped operation or global hook is active and cleanup is pending. The controller's end operation frees residual slots, so only the pre-end slot count can show that the formatter deleted its partial owner.

These two registration specs replace FS-O-22 with one case for each shared allocation failure site. They use different public entry points to cover both formatter families. Any future cases for a specific wrapper must establish a distinct contract or failure path. This is a source review. Native builds and tests have not run.
