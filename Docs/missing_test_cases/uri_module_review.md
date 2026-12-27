# URI module review

[Verified URI results and case index](uri_implementation_batch.md) cover all 93 accepted cases. The review below records the original findings.

The broader review covers all nine sources and two headers in the [build manifest](../../mk/modules/URI.mk). The current inventory specifies 93 cases, including 18 aggregate lifecycle and ownership cases and 75 ordinary cases. `uri_components` is a C aggregate. Its ownership cases verify reset, release, reuse, and partial-allocation rollback.

| Manifest entries | Assertions and remaining cases |
|---|---|
| `uri_parse.cpp`, `uri_components_reset.cpp`, `uri_components_destroy.cpp` | [Original ledger](uri.md), [bracket and endpoint paths](uri_remaining.md), and [parse and normalize follow-up](uri_parse_normalize_followup.md). Existing bodies assert fully populated absolute and relative parses. New cases check absence, empty components, direct spans, and reuse after destroy. |
| `uri_normalize.cpp` | [Parse and normalize follow-up](uri_parse_normalize_followup.md) and [allocation checkpoints](uri_allocation_checkpoints.md). Existing bodies assert ordinary normalization and storage reuse. Test parser failure separately from final assembly failure and prove exact temporary ownership. |
| `uri_percent_encode_component.cpp`, `uri_percent_decode_component.cpp` | [Codec follow-up](uri_codec_followup.md) and [original ledger](uri.md). Existing bodies assert typical escaped output. Empty spans, omitted length, and binary bytes have separate cases. |
| `uri_query_get_value.cpp`, `uri_query_has_key.cpp` | [Query follow-up](uri_query_followup.md) and [bracket and endpoint ledger](uri_remaining.md). Existing bodies demonstrate selected decoding, missing-key and duplicate-key behavior, and allocator failures. The new cases assert the returned text and progress past empty pairs and valid escapes. |
| `uri_internal.cpp`, `uri_internal.hpp`, `uri.hpp` | [Allocation checkpoints](uri_allocation_checkpoints.md), [original declaration inventory](uri.md), and the diagnostic case below. Production entry points exercise the shared span copying and percent helpers. |

## Diagnostic isolation

| ID | Single fixture | Required observation |
|---|---|---|
| UDI-01 (formerly URI-R18) | Set success in the main thread through a benign valid operation. In a worker, call the public parse guard with null output components and record both invalid-argument results. Join the worker and read the main thread status before resetting it. | The worker observes `FT_ERR_INVALID_ARGUMENT` in its direct return and error accessor. The main thread still observes success. Use thread-local fixture state and no shared allocation hook. This verifies the actual dedicated TLS diagnostic channel without relying on concurrent use of shared components. |

## Remaining decisions and implementation

- Fix the redundant root separator in normalization while preserving ordinary path separators. The root regression uses a conventional absolute URI.
- Define the initialized-output status required by `uri_parse` before changing the handling of already populated components. Keep the existing source-only ownership finding distinct from supported parse-after-destroy reuse.
- Empty keys, empty ports, unresolved strict URI grammar, and error publication for the invalid-span has-key guards remain contract questions. The existing query wrapper already returns a decoder allocation failure. Its body needs stronger exact-failure evidence, and no new registration was counted for it.
- Test implementation, fixture registration and native Windows verification remain pending.

## Count reconciliation

- Earlier reviews accepted 50 cases, including 12 lifecycle or ownership cases.
- This review adds 43 cases. These are 28 parse/normalize cases, seven codec cases, seven query cases and one diagnostic case. Six of the 43 concern lifecycle or resource ownership.
- Two existing bodies need stronger fixture evidence. The allocation sheet specifies exact requests and cleanup observations for 14 case IDs already counted in the owning ledgers.
