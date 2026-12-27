# Printf module review

[Windows verification and case index](printf_implementation_batch.md) covers all 69 planned cases, one additional registration and the FILE test correction. The original review follows.

The broader review covers all eight sources and two declared headers in the [build manifest](../../mk/modules/Printf.mk), plus the directly included `printf_engine.hpp`. The current inventory specifies 69 independent missing registrations, all ordinary cases. The registry uses static storage and the thread-safety compatibility toggles perform no object allocation.

| Source or header | Review and existing evidence |
|---|---|
| `printf_printf.cpp`, `printf_format.cpp`, `printf_ft_fprintf.cpp` | [Writer follow-up](printf_writer_followup.md) and [original failure cases](printf.md). The FILE and descriptor bodies check normal bytes, short-write retry, and rejection before a count store. The existing FILE write-failure fixture needs to prove the exact failure stage. |
| `printf_snprintf.cpp`, `printf_vsnprintf.cpp` | [Bounded buffer](printf_buffer_followup.md) and [temporary stream outcomes](printf_stream_hook_followup.md). Current tests check many capacities, embedded NUL, and hook failures. The new cases pin capacity one, forwarding hooks, and the second flush as separate outcomes. |
| `printf_engine.cpp`, `printf_engine.hpp` | [Engine and callback outcomes](printf_engine_followup.md). Existing native and positional bodies check type handling, selected count stores, and invalid formats before output. The new cases pin dynamic widths, precision, missing count-store variants and callback status translation. |
| `printf_print_args.cpp`, `printf_internal.hpp` | [Descriptor argument helpers](printf_arguments_followup.md). Existing bodies assert common numeric and string encodings. Each new helper case states what bytes and count should be published and how an injected write or allocation failure is verified. |
| `printf_custom_specifier.cpp`, `printf.hpp` | [Custom registry and handlers](printf_custom_followup.md) and [original public API inventory](printf.md). Existing tests cover registration errors, context pairing and native override. The new cases check FILE dispatch, callback ordering, and exact handler allocation rollback across output paths. |

## Implementation and verification state

- The grouped PRT-O08 and PRT-O09 proposals are resolved into individual route and argument cases. The allocation fixture arms the failure inside the callback immediately before the first output append. Parser allocation and handle cleanup have different evidence.
- The final FILE flush remains a separate failure case from `fwrite`. Keep the exact write-failure fixture correction outside the new-registration total.
- Open decisions concern stream rewind/read failure, count arithmetic at its reserved error value, native registry lock errors, and reliable string accessor failure status. These remain documented with the relevant stage. Review the copied argument list's cleanup on a throwing custom handler.
- The accepted cases passed on Windows. The sequential engine now cleans up the copied argument list when a callback throws.

## Count reconciliation

- Earlier inventory accepted three ordinary cases. The broader review adds 18 argument, 27 engine, 12 custom, two bounded-buffer, and seven stream-hook cases.
- **69 total missing cases, 66 new cases, and one existing-body correction.**
