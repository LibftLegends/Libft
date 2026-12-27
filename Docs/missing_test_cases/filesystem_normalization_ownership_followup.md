# Filesystem normalization and ownership follow-up

[Verified Filesystem cases and current results](filesystem_implementation_batch.md) are recorded separately from this audit.

This static audit adds 19 ordinary cases for [safe joining](../../Modules/Filesystem/filesystem_safe_join_path.cpp), [relative-path classification](../../Modules/Filesystem/filesystem_is_safe_relative_path.cpp), [lexical validation](../../Modules/Filesystem/filesystem_validate_inside_root.cpp), and [canonical path ownership](../../Modules/Filesystem/filesystem_canonical_path.cpp). Existing FPH and FPATH IDs retain their counts.

## Early inputs and safe join allocation

Observe allocation and reallocation separately. Use two ordinary relative names made of single ten-byte components for failure setups unless otherwise specified. Normalizing each first constructs a heap `ft_string` and then reallocates null storage for 17 bytes. Capture the operation sequence and live allocation ownership before ending the CMA controller.

| ID | Independent fixture and required outcome |
|---|---|
| FSN-01 | Pass null root and a valid relative component to `filesystem_safe_join_path`. Require null before any allocation. |
| FSN-02 | Pass a valid root and null relative input. Require null before any allocation. |
| FSN-03 | Pass a valid root and a nonnull empty relative input. Require null before any allocation. |
| FSN-04 | Deny the first heap string owner allocation while normalizing the relative input. Require null, one failed `sizeof(ft_string)` request and no root allocation attempt. |
| FSN-05 | Allow the relative owner, then deny its first storage reallocation. Require null, the failed 17-byte request and release of the relative owner. |
| FSN-06 | Allow the relative owner and its storage, then deny the root heap string owner. Verify both earlier allocations succeeded and are released, with no joined result returned. Match the root owner as the third allocation attempt in the controller, whose null-buffer reallocation delegates to its allocation callback. |
| FSN-07 | Allow the relative normalization and root owner, then deny the root storage request. Require a second reallocation attempt with a 17-byte request, no append attempt, and zero remaining slots for both owners' storage. |
| FSN-08 | Use a 15-byte ordinary root component and a shorter valid relative name. Deny the 33-byte reallocation while appending the separator to the normalized root. Verify failure occurs before the relative component is appended and both objects are released. |
| FSN-09 | Use an ordinary nonempty root and a dot relative component. Let joining succeed, then deny the root normalization owner in the additional lexical containment check. Require null and release of the completed joined string. Use recorded successful append and allocation order to pin the failing normalization call. |

### Corrected fixture for FPH-27

The original 17-byte allocation cap cannot admit a heap `ft_string` owner on the reviewed Windows x64 target. FPH-27 is an existing missing case, so this correction adds no registration. With two ten-byte names, verify both owner allocations and both 17-byte storage requests succeed. The separator fits in the root's current buffer, and appending the relative name requires one 33-byte reallocation. Fail that third reallocation only. Require null, unchanged inputs and no outstanding allocations before ending the controller.

## Lexical results and ownership

| ID | Independent fixture and required outcome |
|---|---|
| FSN-10 | Pass a nonnull empty path to `filesystem_is_safe_relative_path`. Require false without reaching normalization. |
| FSN-11 | Pass an ordinary filename containing two adjacent periods within a component. Require true and confirm the normalization path cleaned up its temporary string. This tests that embedded periods in a filename retain their ordinary meaning. |
| FSN-12 | Pass an ordinary relative path without adjacent periods with the allocator observer active. Require true and zero allocation attempts for the fast path. An existing assertion checks the result but does not check the allocation-free behavior. |
| FSN-13 | Use a valid component containing adjacent periods and deny normalization's first owner allocation. Require false, one targeted failed allocation and no owned result. Confirm the same input succeeds with the fault cleared. |
| FSN-14 | Call `filesystem_is_inside_root` on a lexically contained pair that requires normalization, then fail the first root owner allocation. Require false and no candidate normalization. |
| FSN-15 | Use the same contained pair, allow root normalization, then fail the candidate owner allocation. Require false and release of the already acquired root object and storage. |
| FSN-16 | Pass null root and a valid candidate to the public `filesystem_validate_inside_root` wrapper. Require `FT_ERR_INVALID_ARGUMENT` before normalization. |
| FSN-17 | Pass a valid root and null candidate to the public status wrapper. Require `FT_ERR_INVALID_ARGUMENT` before normalization. |
| FSN-18 | Pass the same ordinary normalized path as root and candidate to `filesystem_is_inside_root`. Require true and no allocation. Existing wrapper assertions cover a child and a distinct peer. |
| FSN-19 | Resolve a regular file beneath a temporary directory through its ordinary path and a path with a redundant dot component. Require both canonical outputs to be initialized owned absolute strings naming the same file. Release each returned object independently. This exercises successful equivalence on Windows without requiring symlink support. |

These are lexical and ownership tests. They do not establish authorization for subsequent native path operations. The existing symlink/reparse and post-open native canonicalization holds remain in the [canonicalization audit](filesystem_canonicalization_ownership.md).
