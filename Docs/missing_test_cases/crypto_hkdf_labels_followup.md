# HKDF multi-label expansion and argument boundaries

[Crypto primitives draft registrations](crypto_primitives_drafts.md) are awaiting compilation and execution. The original audit follows.

The [internal label API](../../Modules/Crypto/crypto_primitives_internal.hpp) expands each label separately using one prepared HMAC prefix. The [session test](../../Test/Test/test_crypto_session.cpp) compares derived keys and IVs with separate expand calls through the higher-level session interface. The direct descriptor validation and later-label failure paths in [crypto_primitives.cpp](../../Modules/Crypto/crypto_primitives.cpp) need their own cases. Use disjoint local buffers, fixed non-secret known-answer inputs and a sentinel outside each requested output.

| ID | Independent case and expected result |
|---|---|
| CRY-HL-01 | Pass null PRK with a valid one-label descriptor array. Require FT_ERR_INVALID_ARGUMENT and no output mutation. |
| CRY-HL-02 | Pass null descriptors with a valid PRK and count one. Require FT_ERR_INVALID_ARGUMENT. |
| CRY-HL-03 | Pass valid PRK and descriptors with count zero. Require FT_ERR_INVALID_ARGUMENT and untouched outputs. |
| CRY-HL-04 | Give the second descriptor null info with nonzero length. Require FT_ERR_INVALID_ARGUMENT and the first label's output unchanged, proving complete prevalidation before any publication. |
| CRY-HL-05 | Give the second descriptor a null output and a valid nonzero length. Require FT_ERR_INVALID_ARGUMENT with the first output unchanged. |
| CRY-HL-06 | Give the second descriptor a valid output pointer and zero output length. Require FT_ERR_INVALID_ARGUMENT with the first output unchanged. |
| CRY-HL-07 | Give the second descriptor an output buffer of 33 bytes with that exact requested length. Require FT_ERR_OUT_OF_RANGE with both buffers unchanged. |
| CRY-HL-08 | Use one descriptor with exactly 32 output bytes and nonempty info. Verify an independent HKDF known answer and adjacent sentinel unchanged. |
| CRY-HL-09 | Use one descriptor with null info and zero length. Verify the empty-info known answer and the requested short output extent. |
| CRY-HL-10 | Expand a valid short first label and a distinct second label with a different output length. Compare both exact results with independently established answers and verify no dependence on the preceding label's digest. |
| CRY-HL-11 | Use two valid bounded labels and have a scoped test-build observer report an error from processing the second HMAC label after the first was produced. Require exact propagated status, zeroed first result, unchanged second sentinel and wiped scratch. |
| CRY-HL-12 | Reject null input key material with positive length in public extract, with a writable seeded PRK. Require FT_ERR_INVALID_ARGUMENT. Verify output preservation together with CRY-P03 once the extract failure-output policy is settled. |

CRY-HL-11 uses a narrow operation-boundary seam. A CMA denial cannot isolate this path because the HMAC prefix and label expansion use fixed stack storage. CRY-HL-12 counts the independent IKM argument guard; the buffer-policy assertion remains held alongside CRY-P03.

**Count.** 12 ordinary cases. Native Windows execution is pending.
