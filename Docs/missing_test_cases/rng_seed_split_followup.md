# RNG split-seed boundaries

[RNG distributions and split seeds draft registrations](rng_numeric_drafts.md) are awaiting compilation and execution. The original audit follows.

The [source](../../Modules/RNG/RNG_stream_split.cpp) provides scalar and sequence derivation from numeric and string seeds. The [existing bodies](../../Test/Test/test_rng_stream_split.cpp) assert numeric reproducibility, six expected words, guard bytes, numeric zero count with a null buffer, successful scalar string derivation and a null seed for a positive sequence count.

| ID | Single call or input | Required observation |
|---|---|---|
| RSS-01 | `rng_stream_seed_from_string(nullptr, 33, &seed)` with a seeded output sentinel. | Return `FT_ERR_INVALID_ARGUMENT` and preserve the output. RNG-21 handles the distinct null-output case. |
| RSS-02 | `rng_stream_seed_sequence_from_string("example-seed", 33, buffer + 1, 3)` with guards around the three-word region. | Return success and the same three words as numeric sequence derivation using the zero-extended `ft_random_seed("example-seed")` and stream ID 33. Preserve both guards. The existing scalar string success body reaches a different wrapper. |
| RSS-03 | `rng_stream_seed_sequence(777, 21, &word, 0)` with a sentinel word. | Return success and leave the supplied word unchanged. |
| RSS-04 | `rng_stream_seed_sequence_from_string("example-seed", 33, nullptr, 0)`. | Return success with valid seed text and an empty destination. |
| RSS-05 | `rng_stream_seed_sequence_from_string(nullptr, 33, nullptr, 0)`. | Return `FT_ERR_INVALID_ARGUMENT`. The string-seed guard takes precedence over the empty numeric sequence path. |

`test_rng_stream_seed_sequence_preserves_word_order_and_buffer_bounds` checks the fifth-word guard after the odd-count call but reads the actual odd tail only after a six-word call overwrites it. Assert the five-word expected prefix immediately after the odd call. Keep the existing six-word assertion and checks outside the writable range.

**Five ordinary cases and one existing-body correction.**
