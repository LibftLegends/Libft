# Encoding module review

[Windows verification and case index](encoding_implementation_batch.md) covers all 105 planned cases and five earlier test corrections. The inventory below records the original review.

The broader review covers `encoding.cpp` and `encoding.hpp` in the [build manifest](../../mk/modules/Encoding.mk), plus the directly included `encoding_internal.hpp`. Encoding has free-function entry points only and no lifecycle classes. The review distinguishes returned allocations, caller buffers, and wrapper-level UTF-8 reporting.

| Implementation or declaration scope | Test-body evidence and case specification |
|---|---|
| Base64 and Base64url wrappers and shared helpers in `encoding.cpp` | [Original inventory](encoding.md), [public and internal outcomes](encoding_remaining.md), and [Base64 follow-up](encoding_base64_followup.md). Existing bodies assert padded standard encoding, unpadded URL decoding, output guards, and caller-buffer capacities. |
| Base32 in `encoding.cpp` | [Base32 follow-up](encoding_base32_followup.md). Existing bodies assert known padded round-trip values and a two-symbol unpadded tail. The follow-up separates the three remaining valid unpadded widths and confirms the earlier tail and allocator cases. |
| Hex and percent codecs in `encoding.cpp` | [Hex and percent follow-up](encoding_hex_percent_followup.md). Existing round trips, short buffers and invalid inputs were matched to case-specific output, rollback and error assertions. |
| UTF-8 wrappers and diagnostics in `encoding.cpp`, public declarations in `encoding.hpp` | [UTF-8 follow-up](encoding_utf8_followup.md) and [diagnostic TLS isolation](encoding_remaining.md#encoding-error-tls-isolation). Existing Basic-only tests do not verify Encoding's status and cursor publication. |
| Caller-buffer declarations in `encoding_internal.hpp` | [Caller-buffer inventory](encoding_remaining.md#internal-caller-buffer-variants), [Base64 follow-up](encoding_base64_followup.md) and [hex and percent follow-up](encoding_hex_percent_followup.md). Fixtures distinguish direct bounded writers from public allocating wrappers. |

## Fixes and test implementation

- [Allocation checkpoints](encoding_allocation_checkpoints.md) pin ten existing case IDs to exact result-buffer allocations. Validate requests and cleanup before releasing the fixture backend.
- EN-P01 is specified by two pointer-free checked-size cases. The production size calculation should share the tested helper after scanning the actual input.
- [EN-X01](encoding.md#provisional-or-excluded-boundary) remains a source-only capacity and validation finding. Use a single validated output-size calculation before any caller-buffer write, and make the writer consume the same validated result. Keep ordinary success, rejection and output preservation assertions within valid fixtures.
- Four existing bodies need stronger allocation or output-reset evidence. Three are in hex/percent, and one is in Base32. The earlier ER-S01 caller-buffer correction remains tracked separately.

**105 ordinary missing cases.** The 76 earlier cases are joined by six Base64, three Base32, 11 hex/percent and nine UTF-8 cases. All 105 registrations passed on Windows. EN-X01 remains source-only.
