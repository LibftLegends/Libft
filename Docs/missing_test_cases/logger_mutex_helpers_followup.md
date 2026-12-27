# Logger record mutex helper cases

[Logger record mutexes draft registrations](logger_mutex_drafts.md) are awaiting compilation and execution. The original audit follows.

The [Logger internal declarations](../../Modules/Logger/logger_internal.hpp) and [public field and metrics declarations](../../Modules/Logger/logger.hpp) include separate plain-mutex helpers for five record types. The existing [control](../../Test/Test/test_logger_control.cpp), [file](../../Test/Test/test_logger_file.cpp), and [network](../../Test/Test/test_logger_network.cpp) bodies exercise normal setup and blocking. These rows exercise direct helper boundaries independently from the Logger wrapper, file setup, network setup or metrics reader.

Use a live aggregate record with exclusive fixture ownership. For outer failure, use the [CMA failure controller](../../Test/Test/test_cma_failure_injection.hpp) to select the wrapper request. Arm the native plain mutex override only after preparing the outer fixture. Reset a scoped lock override before inspecting ownership or destroying the object. Field and metrics helpers report `FT_ERR_INTERNAL` for several internal failures; other helpers expose the exact plain mutex error. The source contracts differ and the cases preserve the current observable statuses. The lock-blocking bodies already exercise normal acquisition and release.

| ID | Direct helper call | Independent outcome |
|---|---|---|
| LOG-HLP-FLD-01 | `log_field_prepare_thread_safety(nullptr)` | Return FT_ERR_INTERNAL before allocation. |
| LOG-HLP-FLD-02 | `log_field_prepare_thread_safety` outer allocation | Use a real s_log_field; deny its exact pt_mutex object allocation. Require FT_ERR_INTERNAL and unchanged disabled fields. |
| LOG-HLP-FLD-03 | `log_field_prepare_thread_safety` native allocation | Permit the wrapper, fail native allocation and require FT_ERR_INTERNAL. Verify wrapper release, disabled fields and successful retry. |
| LOG-HLP-FLD-04 | `log_field_lock` with null owner | Seed the acquisition flag true. Require FT_ERR_INTERNAL and a false flag. |
| LOG-HLP-FLD-05 | `log_field_lock` with safety disabled | Seed the flag true on a valid disabled s_log_field. Expect success, a false flag and no native lock attempt. |
| LOG-HLP-FLD-06 | `log_field_lock` with forced lock error | Enable safety, seed the acquisition flag true, and force the plain mutex error. Require FT_ERR_INTERNAL and false. Verify successful reacquisition after reset. |
| LOG-HLP-FLD-07 | `log_field_unlock` with false acquisition flag | Take a normal mutex acquisition on a valid enabled owner. Pass false and confirm the acquisition remains owned until ordinary cleanup. |
| LOG-HLP-FLD-08 | `log_field_teardown_thread_safety` on an enabled owner | Require immediate release of the wrapper and native mutex, null mutex field and cleared enabled flag. Read allocation state before cleanup. |
| LOG-HLP-LOG-01 | `log_sink_prepare_thread_safety(nullptr)` | Return FT_ERR_INVALID_ARGUMENT before allocation. |
| LOG-HLP-LOG-02 | `log_sink_prepare_thread_safety` outer allocation | Use a real s_log_sink; deny its exact pt_mutex object allocation. Require FT_ERR_NO_MEMORY and unchanged disabled fields. |
| LOG-HLP-LOG-03 | `log_sink_prepare_thread_safety` native allocation | Permit the wrapper, fail native allocation and require FT_ERR_NO_MEMORY. Verify wrapper release, disabled fields and successful retry. |
| LOG-HLP-LOG-04 | `log_sink_lock` with null owner | Seed the acquisition flag true. Require FT_ERR_INVALID_ARGUMENT and a false flag. |
| LOG-HLP-LOG-05 | `log_sink_lock` with safety disabled | Seed the flag true on a valid disabled s_log_sink. Expect success, a false flag and no native lock attempt. |
| LOG-HLP-LOG-06 | `log_sink_lock` with forced lock error | Enable safety, seed the acquisition flag true, and force the plain mutex error. Require the injected error and false. Verify successful reacquisition after reset. |
| LOG-HLP-LOG-07 | `log_sink_unlock` with false acquisition flag | Take a normal mutex acquisition on a valid enabled owner. Pass false and confirm the acquisition remains owned until ordinary cleanup. |
| LOG-HLP-LOG-08 | `log_sink_teardown_thread_safety` on an enabled owner | Require immediate release of the wrapper and native mutex, null mutex field and cleared enabled flag. Read allocation state before cleanup. |
| LOG-HLP-FILE-01 | `file_sink_prepare_thread_safety(nullptr)` | Return FT_ERR_INVALID_ARGUMENT before allocation. |
| LOG-HLP-FILE-02 | `file_sink_prepare_thread_safety` outer allocation | Use a real s_file_sink; deny its exact pt_mutex object allocation. Require FT_ERR_NO_MEMORY and unchanged disabled fields. |
| LOG-HLP-FILE-03 | `file_sink_prepare_thread_safety` native allocation | Permit the wrapper, fail native allocation and require FT_ERR_NO_MEMORY. Verify wrapper release, disabled fields and successful retry. |
| LOG-HLP-FILE-04 | `file_sink_lock` with null owner | Seed the acquisition flag true. Require FT_ERR_INVALID_ARGUMENT and a false flag. |
| LOG-HLP-FILE-05 | `file_sink_lock` with safety disabled | Seed the flag true on a valid disabled s_file_sink. Expect success, a false flag and no native lock attempt. |
| LOG-HLP-FILE-06 | `file_sink_lock` with forced lock error | Enable safety, seed the acquisition flag true, and force the plain mutex error. Require the injected error and false. Verify successful reacquisition after reset. |
| LOG-HLP-FILE-07 | `file_sink_unlock` with false acquisition flag | Take a normal mutex acquisition on a valid enabled owner. Pass false and confirm the acquisition remains owned until ordinary cleanup. |
| LOG-HLP-FILE-08 | `file_sink_teardown_thread_safety` on an enabled owner | Require immediate release of the wrapper and native mutex, null mutex field and cleared enabled flag. Read allocation state before cleanup. |
| LOG-HLP-NET-01 | `network_sink_prepare_thread_safety(nullptr)` | Return FT_ERR_INVALID_ARGUMENT before allocation. |
| LOG-HLP-NET-02 | `network_sink_prepare_thread_safety` outer allocation | Use a real s_network_sink; deny its exact pt_mutex object allocation. Require FT_ERR_NO_MEMORY and unchanged disabled fields. |
| LOG-HLP-NET-03 | `network_sink_prepare_thread_safety` native allocation | Permit the wrapper, fail native allocation and require FT_ERR_NO_MEMORY. Verify wrapper release, disabled fields and successful retry. |
| LOG-HLP-NET-04 | `network_sink_lock` with null owner | Seed the acquisition flag true. Require FT_ERR_INVALID_ARGUMENT and a false flag. |
| LOG-HLP-NET-05 | `network_sink_lock` with safety disabled | Seed the flag true on a valid disabled s_network_sink. Expect success, a false flag and no native lock attempt. |
| LOG-HLP-NET-06 | `network_sink_lock` with forced lock error | Enable safety, seed the acquisition flag true, and force the plain mutex error. Require the injected error and false. Verify successful reacquisition after reset. |
| LOG-HLP-NET-07 | `network_sink_unlock` with false acquisition flag | Take a normal mutex acquisition on a valid enabled owner. Pass false and confirm the acquisition remains owned until ordinary cleanup. |
| LOG-HLP-NET-08 | `network_sink_teardown_thread_safety` on an enabled owner | Require immediate release of the wrapper and native mutex, null mutex field and cleared enabled flag. Read allocation state before cleanup. |
| LOG-HLP-MET-01 | `log_async_metrics_prepare_thread_safety(nullptr)` | Return FT_ERR_INTERNAL before allocation. |
| LOG-HLP-MET-02 | `log_async_metrics_prepare_thread_safety` outer allocation | Use a real s_log_async_metrics; deny its exact pt_mutex object allocation. Require FT_ERR_INTERNAL and unchanged disabled fields. |
| LOG-HLP-MET-03 | `log_async_metrics_prepare_thread_safety` native allocation | Permit the wrapper, fail native allocation and require FT_ERR_INTERNAL. Verify wrapper release, disabled fields and successful retry. |
| LOG-HLP-MET-04 | `log_async_metrics_lock` with null owner | Seed the acquisition flag true. Require FT_ERR_INTERNAL and a false flag. |
| LOG-HLP-MET-05 | `log_async_metrics_lock` with safety disabled | Seed the flag true on a valid disabled s_log_async_metrics. Expect success, a false flag and no native lock attempt. |
| LOG-HLP-MET-06 | `log_async_metrics_lock` with forced lock error | Enable safety, seed the acquisition flag true, and force the plain mutex error. Require FT_ERR_INTERNAL and false. Verify successful reacquisition after reset. |
| LOG-HLP-MET-07 | `log_async_metrics_unlock` with false acquisition flag | Take a normal mutex acquisition on a valid enabled owner. Pass false and confirm the acquisition remains owned until ordinary cleanup. |
| LOG-HLP-MET-08 | `log_async_metrics_teardown_thread_safety` on an enabled owner | Require immediate release of the wrapper and native mutex, null mutex field and cleared enabled flag. Read allocation state before cleanup. |

**Count.** 40 cases, including 15 resource setup and teardown cases (rows 02, 03 and 08 for each record) and 25 ordinary argument and lock outcomes. The public file/network setup cases assert end-to-end release of the surrounding runtime resources as separate API contracts.
