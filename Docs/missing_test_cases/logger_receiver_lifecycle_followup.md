# Logger public receiver guards and lifecycle setup

[Logger lifetime failures draft registrations](logger_lifetime_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#logger_receiver_lifecycle_followup-87) lists 87 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

The [class declaration](../../Modules/Logger/logger.hpp), [Logger implementation](../../Modules/Logger/logger.cpp) and [context guard](../../Modules/Logger/logger_log_context_guard.cpp) define two owner lifecycles. The tests in the [original review](logger.md) establish valid operations on initialized receivers. The instance configuration and emission methods currently reach the shared runtime without a uniform U/D guard. `set_global()` only aborts for U, and `enable_thread_safety()` returns an error code for U/D. There is no Logger-specific exception to allow ordinary configured-class operations on inactive receivers in [AGENTS.md](../../AGENTS.md).

Use the [native lifecycle child fixture](errno_diagnostic_cases.md), passing valid ordinary arguments and neutral sink or native-test stubs if needed. U is default uninitialized. D is explicitly destroyed while the C++ receiver remains alive. Each row is a separate registration. Check the lifecycle diagnostic and that the method has not entered the global mutation or emission path. Public wrappers that share the same guard still get independent cases. The free global APIs have separate semantics.

| ID | Public receiver call | State required to abort |
|---|---|---|
| LOG-G-01U | `ft_logger::set_global()` | U |
| LOG-G-01D | `ft_logger::set_global()` | D |
| LOG-G-02U | `ft_logger::set_level()` | U |
| LOG-G-02D | `ft_logger::set_level()` | D |
| LOG-G-03U | `ft_logger::set_file()` | U |
| LOG-G-03D | `ft_logger::set_file()` | D |
| LOG-G-04U | `ft_logger::set_rotation()` | U |
| LOG-G-04D | `ft_logger::set_rotation()` | D |
| LOG-G-05U | `ft_logger::get_rotation()` | U |
| LOG-G-05D | `ft_logger::get_rotation()` | D |
| LOG-G-06U | `ft_logger::add_sink()` | U |
| LOG-G-06D | `ft_logger::add_sink()` | D |
| LOG-G-07U | `ft_logger::remove_sink()` | U |
| LOG-G-07D | `ft_logger::remove_sink()` | D |
| LOG-G-08U | `ft_logger::set_alloc_logging()` | U |
| LOG-G-08D | `ft_logger::set_alloc_logging()` | D |
| LOG-G-09U | `ft_logger::get_alloc_logging()` | U |
| LOG-G-09D | `ft_logger::get_alloc_logging()` | D |
| LOG-G-10U | `ft_logger::set_api_logging()` | U |
| LOG-G-10D | `ft_logger::set_api_logging()` | D |
| LOG-G-11U | `ft_logger::get_api_logging()` | U |
| LOG-G-11D | `ft_logger::get_api_logging()` | D |
| LOG-G-12U | `ft_logger::set_color()` | U |
| LOG-G-12D | `ft_logger::set_color()` | D |
| LOG-G-13U | `ft_logger::get_color()` | U |
| LOG-G-13D | `ft_logger::get_color()` | D |
| LOG-G-14U | `ft_logger::close()` | U |
| LOG-G-14D | `ft_logger::close()` | D |
| LOG-G-15U | `ft_logger::set_syslog()` | U |
| LOG-G-15D | `ft_logger::set_syslog()` | D |
| LOG-G-16U | `ft_logger::set_remote_sink()` | U |
| LOG-G-16D | `ft_logger::set_remote_sink()` | D |
| LOG-G-17U | `ft_logger::enable_thread_safety()` | U |
| LOG-G-17D | `ft_logger::enable_thread_safety()` | D |
| LOG-G-18U | `ft_logger::set_async_queue_limit()` | U |
| LOG-G-18D | `ft_logger::set_async_queue_limit()` | D |
| LOG-G-19U | `ft_logger::get_async_queue_limit()` | U |
| LOG-G-19D | `ft_logger::get_async_queue_limit()` | D |
| LOG-G-20U | `ft_logger::get_async_metrics()` | U |
| LOG-G-20D | `ft_logger::get_async_metrics()` | D |
| LOG-G-21U | `ft_logger::reset_async_metrics()` | U |
| LOG-G-21D | `ft_logger::reset_async_metrics()` | D |
| LOG-G-22U | `ft_logger::enable_remote_health()` | U |
| LOG-G-22D | `ft_logger::enable_remote_health()` | D |
| LOG-G-23U | `ft_logger::set_remote_health_interval()` | U |
| LOG-G-23D | `ft_logger::set_remote_health_interval()` | D |
| LOG-G-24U | `ft_logger::probe_remote_health()` | U |
| LOG-G-24D | `ft_logger::probe_remote_health()` | D |
| LOG-G-25U | `ft_logger::get_remote_health()` | U |
| LOG-G-25D | `ft_logger::get_remote_health()` | D |
| LOG-G-26U | `ft_logger::push_context()` | U |
| LOG-G-26D | `ft_logger::push_context()` | D |
| LOG-G-27U | `ft_logger::pop_context()` | U |
| LOG-G-27D | `ft_logger::pop_context()` | D |
| LOG-G-28U | `ft_logger::make_context_guard()` | U |
| LOG-G-28D | `ft_logger::make_context_guard()` | D |
| LOG-G-29U | `ft_logger::debug()` | U |
| LOG-G-29D | `ft_logger::debug()` | D |
| LOG-G-30U | `ft_logger::info()` | U |
| LOG-G-30D | `ft_logger::info()` | D |
| LOG-G-31U | `ft_logger::warn()` | U |
| LOG-G-31D | `ft_logger::warn()` | D |
| LOG-G-32U | `ft_logger::error()` | U |
| LOG-G-32D | `ft_logger::error()` | D |
| LOG-G-33U | `ft_logger::structured()` | U |
| LOG-G-33D | `ft_logger::structured()` | D |
| LOG-G-34U | `ft_logger::structured_debug()` | U |
| LOG-G-34D | `ft_logger::structured_debug()` | D |
| LOG-G-35U | `ft_logger::structured_info()` | U |
| LOG-G-35D | `ft_logger::structured_info()` | D |
| LOG-G-36U | `ft_logger::structured_warn()` | U |
| LOG-G-36D | `ft_logger::structured_warn()` | D |
| LOG-G-37U | `ft_logger::structured_error()` | U |
| LOG-G-37D | `ft_logger::structured_error()` | D |

Optional safety queries, no-mutex disable, destroy, and the two D-state diagnostic getters retain their own contracts. The field-list guard initializer is a distinct two-step API in source and its inactive-state return policy still needs reconciliation. Guard release and `is_active()` are group ownership/status queries, separate from ordinary logging operations.

## Lifecycle transitions and setup faults

| ID | Independent transition | Expected outcome |
|---|---|---|
| LOG-LT-01 | Logger configured duplicate initialize | Initialize a real logger, then call the file-path overload with a test-owned path. Require the existing base initialize abort before touching the file. |
| LOG-LT-02 | Logger fresh configured initialize | Initialize a default logger using a valid private regular file and explicit level, emit one ordinary message, and verify file contents and final lifecycle state. This promotes the old uncounted LOG-L11 candidate. |
| LOG-LT-03 | Logger copy initializer on U self | Use one default real logger as both operands. Require the uninitialized-source abort before the self fast path. |
| LOG-LT-04 | Logger rvalue initializer on U self | Use one default real logger and explicit rvalue entry point. Require the uninitialized-source abort before the self fast path. |
| LOG-LT-05 | Logger explicit move on U self | Call move on one default real logger with itself. Require the uninitialized-source abort through the delegated rvalue initializer. |
| LOG-LT-06 | Logger outer lifetime mutex allocation failure | Deny the recursive mutex object request around live enable. Require FT_ERR_NO_MEMORY, absent mutex, usable receiver and clean retry. Promotes LOG-P01. |
| LOG-LT-07 | Logger inner native mutex failure | Allow the recursive mutex wrapper, then use the existing one-shot native allocation failure flag. Require FT_ERR_NO_MEMORY, wrapper release, absent mutex and clean retry. Promotes LOG-P02. |
| LOG-LT-08 | Logger copy with outer mutex failure | Copy a real live thread-safe source into a default destination. Deny only the destination wrapper request, require exact error and empty D destination, and verify source remains initialized and thread-safe. |
| LOG-LT-09 | Logger copy with inner mutex failure | Allow destination wrapper allocation, fail its native allocation, and require D destination, wrapper release, and retained source fields. LOG-P03 is split by allocation stage. |
| LOG-LT-10 | Context guard duplicate base initialize | Initialize a normal guard, then invoke its no-argument initialize again. Require the exact duplicate-initialize abort. |
| LOG-LT-11 | Context guard copy from U source | Use distinct real guard objects. Require uninitialized-source abort before retaining a group. |
| LOG-LT-12 | Context guard rvalue initialize from U source | Use distinct real guard objects. Require uninitialized-source abort before destination teardown. |
| LOG-LT-13 | Context guard explicit move from U source | Exercise public move, checking the delegated rvalue diagnostic. Require abort before group release. |
| LOG-LT-14 | Context guard get_error in U | Call on a default guard. Require the U lifecycle diagnostic under the ordinary error-accessor contract. |
| LOG-LT-15 | Context guard get_error_str in U | Call the separate error-string query on a default guard. Require the U lifecycle diagnostic. |
| LOG-LT-16 | Context guard get_error in D | Seed the stored status through the test-visible setter after explicit destroy. Require that status is readable. |
| LOG-LT-17 | Context guard get_error_str in D | Seed the stored status through the test-visible setter after explicit destroy. Require the exact mapped text. |
| LOG-LT-18 | Context guard destruction after repeated destroy | Explicitly destroy an initialized guard, then call destroy again. Require success and retained D state. |
| LOG-LT-19 | Context guard group allocation failure | Use a previously active initialized guard with an old group, then attempt a replace operation with a valid field. Deny the new group allocation and require prior group and context retained. |
| LOG-LT-20 | Context guard new group field allocation failure | Allow the new group allocation but deny the new field–key allocation. Require no publication, complete resource cleanup, and continued visibility of the old group. |

The native mutex setup flag is `pt_recursive_mutex_fail_native_allocation_for_test`. The outer object allocation uses CMA; set the failure after setup and identify the specific allocation request. Consult [Logger lifetime argument cases](logger_lifecycle_argument_followup.md) for destroyed-source propagation and transfer of both mutex and registration. The existing base duplicate-initialize and non-self uninitialized source cases remain in [the original ledger](logger.md).

**Count.** 94 lifecycle cases. Some require the guard or status corrections described above. Native execution is pending.
