# Logger callback registration and JSON sink cases

[Logger dispatch draft registrations](logger_dispatch_drafts.md) are awaiting compilation and execution. The original audit follows.

The [registration and JSON sink source](../../Modules/Logger/logger_log_add_sink.cpp), [removal](../../Modules/Logger/logger_log_remove_sink.cpp), and [dispatch](../../Modules/Logger/logger_log_async.cpp) establish the cases below. The registered tests already cover continuing after a callback error, removing a sink from a callback, and waiting for an active callback to retire. The [JSON output bodies](../../Test/Test/test_logger.cpp) cover ordinary JSON and known escaped content.

Use isolated initialized Logger state and stable test-owned callback data. Run growth cases in a fresh runtime or verify actual inline capacity before arming the allocator. The global nothrow overload delegates to CMA. Record exact request and release with the [CMA failure controller](../../Test/Test/test_cma_failure_injection.hpp). File output tests use a private regular file or a descriptor-scoped hook.

| ID | Independent case | Exact outcome |
|---|---|---|
| LOG-SNK-01 | Null callback registration | Call the public registration function with a null callback. Require FT_ERR_INVALID_ARGUMENT and no registry mutation. |
| LOG-SNK-02 | Initial registration object allocation failure | Keep one valid callback active and deny the exact new registration object allocation. Require FT_ERR_NO_MEMORY, unchanged prior delivery and no publication of the failed callback. |
| LOG-SNK-03 | Registry growth after successful registration allocation | Use a fresh registry with its eight inline slots filled. Permit the new registration object, then deny the 16-slot vector allocation. Require FT_ERR_NO_MEMORY, candidate release, and unchanged delivery/order for the previous registrations. |
| LOG-SNK-04 | Two registrations of the same pair | Register the same callback and caller-data pointer twice. Verify one logged message invokes both independently. |
| LOG-SNK-05 | Remove one duplicate registration | Register a pair twice, remove it once, and verify one callback remains eligible for delivery. |
| LOG-SNK-06 | Remove only the matching user-data registration | Register one callback with two distinct stable user-data pointers. Remove one matching pair and verify delivery reaches only the other. |
| LOG-SNK-07 | Remove absent registration | Keep a valid callback registered and attempt to remove a different pair. Verify no change in prior registration or delivery. |
| LOG-SNK-08 | Delivery heap snapshot allocation failure | Register nine callbacks, then call the internal delivery entry point with already prepared initialized text. Deny only its nine-entry snapshot allocation. Require no callbacks, exact FT_ERR_NO_MEMORY, unchanged registry and a successful retry proving both locks were released. |
| LOG-SNK-09 | Delivery at the inline snapshot limit | Prepare eight valid callbacks and a preformatted message, then deny heap allocation only during delivery. Verify all eight callbacks receive the message and no snapshot allocation occurs. |
| LOG-SNK-10 | JSON sink null message | Provide a valid output descriptor with a null message. Require FT_ERR_INVALID_ARGUMENT and no write. |
| LOG-SNK-11 | JSON sink quoted key | Pass a normal formatted event with a quoted context field name containing one space. Verify the resulting JSON key and value. |
| LOG-SNK-12 | JSON sink unquoted flag | Include an ordinary context token without an equals sign. Verify its JSON value is the boolean true. |
| LOG-SNK-13 | JSON sink omission of severity | Pass a valid formatted event without a severity token. Verify ordinary fields and no severity member. |
| LOG-SNK-14 | JSON sink direct plain formatting | Pass a normal text message through ft_json_sink directly and verify the resulting message member is a JSON string. |
| LOG-SNK-15 | JSON sink full-write error | Allow payload preparation, then inject a hard write error for the test-owned descriptor. Require FT_ERR_IO and a successful ordinary retry. |
| LOG-SNK-16 | JSON sink context vector allocation fails | Use nine small context fields. Allow individual field strings, then deny the vector's growth past its small inline capacity. Verify FT_ERR_NO_MEMORY, release of field storage and no write. |

**Count.** 16 ordinary cases. LOG-SNK-02/03 resolve the previously provisional LOG-P08a/b allocation cases.
