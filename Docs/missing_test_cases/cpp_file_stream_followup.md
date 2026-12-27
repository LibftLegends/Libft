# C++ file-stream helper follow-up

[CPP_class file stream copy draft registrations](cpp_class_stream_copy_drafts.md) are awaiting compilation and execution. The original audit follows.

Scope: `Modules/CPP_class/class_file_stream.hpp` and `cpp_class_file_stream.cpp` only. The header declares three free functions: `ft_file_default_buffer_size`, `ft_file_stream_copy`, and `ft_file_stream_copy_into_buffer`. Their `ft_file` dependency is treated as fixture setup; this inventory does not audit the `ft_file` class.

Direct assertion search: the only direct `FT_TEST` assertion found for these helpers is `FT_ASSERT_EQ(ft_file_default_buffer_size(), file_default_copy_buffer_size())` in `test_file_copy_buffer_size_matches_ft_file` (`Test/Test/test_file_utils.cpp`). It checks equality with the separate C helper, but does not assert the C++ helper's literal default value. No direct test calls either copy helper. The nearby C `file_copy_with_buffer` tests exercise a different implementation and do not establish C++ helper coverage.

## Independent gaps

| ID | Single call or condition | Exact expected outcome |
|---|---|---|
| CFS-05 | `ft_file_stream_copy_into_buffer` with an open empty source and a writable destination. | Return success, retain caller-owned handles and write no bytes. |
| CFS-07 | Copy a five-byte source through a real two-byte caller buffer. | Exact destination bytes and successful result after three reads and EOF. |
| CFS-08 | The caller-buffer helper receives a short positive result from the **class** write method. | Script one accepted byte out of three at the outer helper boundary, then completion of the remaining two. Verify the second call's pointer and length. A syscall hook exercises the inner `su_write` retry instead. |
| CFS-10 | The helper's read-count clamp receives a scalar capacity above the native count limit. | Use a tested pointer-free clamp helper or a read-boundary spy that performs no access. Verify the clamp agrees with the maximum supported count. |
| CFS-11 | Allocating copy with a zero requested buffer size. | Observe allocation of the default buffer size, then successful byte-for-byte copy and one release. CFC-02 covers denial of that allocation, not success. |
| CFS-12 | Allocating copy with an explicitly requested two-byte buffer. | Observe one allocation of two bytes, copy five bytes in bounded chunks and free the temporary buffer. |
| CFS-14 | Allocating copy from a source opened write-only. | After the staging allocation succeeds, reach the native read error, return minus one, free the staging block and preserve the borrowed descriptors. CFC-05 uses a caller buffer. |
| CFS-15 | Allocating copy where a successful read is followed by destination write failure. | The writer hook must see the destination descriptor. Assert minus one, temporary release and continued ownership of both caller descriptors. |
| CFS-16 | Allocating copy with positive explicit scratch size and an initially empty source. | One allocation and release, successful EOF with zero writes. CFS-05 has no scratch allocation. |

## Existing outcomes and reachability

CFS-03, CFS-04, CFS-06 and CFS-13 alias CFC-03, CFC-04, CFC-05 and CFC-01. CFS-09 grouped both failure outcomes already specified separately by CFC-06/07. CFS-01 remains covered. CFS-02 would pin a private tuning constant. Verify default behavior against the default-size function as in CFS-11.

Use actual valid files for all I/O fixtures. Capture allocation sizes/counts and retained slots before the controller ends. When testing the outer write loop, never infer an outer retry solely from the syscall-level hook. It reports to an inner loop that normally consumes all positive short writes.

**Nine ordinary cases and no existing-body corrections.**
