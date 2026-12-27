# Regex owner and allocation follow-up

[Verified cases and current lifecycle contract](regex_implementation_batch.md) supersede the original coverage estimates below.

Native Windows source-only inventory of Regex lifecycle, resource, and allocation behavior. Compared `Modules/Regex/regex.hpp/.cpp`, `Test/Test/test_regex_count_matches.cpp`, and [`regex.md`](regex.md). No source or test files were changed, and no builds or tests were run.

## Accepted independently runnable cases

| ID | Case and bounded fixture | Expected observation |
|---|---|---|
| REG-R01 | Start the CMA backend controller and initialize an `ft_string` output to empty so the controller owns its backing allocation. Confirm that replacing `"a"` with `"bb"` in `"a"` requires growth. Arm only the next reallocation, call `regex_replace_all`, and require one additional reallocation attempt. | `FT_ERR_NO_MEMORY`; the output remains initialized and empty with its original storage/capacity intact; the tracked original allocation remains owned; after the one-shot failure, retry succeeds with `"bb"`. This selects the CMA-backed final assignment path only; `std::regex_replace` uses the standard library allocator. |
| REG-A01 | Call `regex_replace_all("a", "x", output.c_str(), &output)` when initialized output contains `"a-a"`. | Success and final value `"x-x"`. Replacement text is materialized in `std::string` before assigning output, so the input alias is consumed before possible output-buffer movement. |
| REG-A02 | Call `regex_replace_all("a", output.c_str(), "a-a", &output)` when initialized output contains `"bb"`. | Success and final value `"bb-bb"`; the replacement pointer aliases the destination bytes, but `std::regex_replace` consumes it before the later `assign`. |
| REG-A03 | Call `regex_replace_all(output.c_str(), "x", "a", &output)` when initialized output contains the valid pattern `"a"`. | Success and final value `"x"`; pattern compilation copies/builds the regex before the destination is assigned. |

Destroy the output before ending the CMA controller. Verify its tracked allocation count returns to baseline.

## Lifecycle and held allocation items

- `regex_pattern_cache` is an internal `thread_local` two-entry object with `std::regex` resources and thread-exit cleanup. It is not a public lifecycle class. No test should assert its eviction order, cross-thread sharing, or exact destruction timing as a public contract; the cache cleanup/eviction and synchronization questions in [`regex.md`](regex.md) remain held/provisional.
- The [fault boundary follow-up](regex_fault_boundary_followup.md) replaces PAR-98 with exact stage cases. REG-R01 selects only the final CMA-backed string assignment.
- The public API is free functions. Its lifecycle argument is `ft_string *output`, with separate uninitialized and destroyed guard cases REG-O14 and REG-L01 in [the public API ledger](regex.md).
- Alias rows are distinct only for the three source parameters (`text`, `replacement`, `pattern`) that may point into the destination's storage. No separate `regex_is_match`, `regex_search`, count, or capture alias/resource case is accepted here: those APIs only read caller buffers and publish scalar/array outputs after their regex operations, and no ownership crosses the call.

## Evidence

- `regex_replace_all` computes `replaced_text` before calling `output->assign`; all three source pointer parameters are read before that assignment.
- `ft_string::assign(const char *, ft_size_t)` delegates to `assign_buffer`; when the initialized output capacity is insufficient, it resizes before copying and preserves the prior contents if resize fails.
- Current registered Regex tests initialize output and cover ordinary replacement, but do not select destination allocation failure or any of the three output-buffer aliases.
