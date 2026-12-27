# File copy wrapper and destination preparation cases

[Verified watcher and copy cases](file_watch_copy_batch.md) are recorded separately from this audit.

Source and body evidence comes from [File's path wrapper](../../Modules/File/file_copy.cpp), [CPP_class's stream copy](../../Modules/CPP_class/cpp_class_file_stream.cpp), [native destination preparation](../../Modules/Compatebility/Compatebility_file_io.cpp), [File copy tests](../../Test/Test/test_file_copy.cpp), [File utility tests](../../Test/Test/test_file_utils.cpp), and [System_utils copy tests](../../Test/Test/test_system_utils_file_copy_errors.cpp). The old `ft_file_copy_with_buffer` name in FS-O-04 maps to the present `file_copy_with_buffer`. The current File wrapper maps endpoint and streaming errors to `FT_ERR_IO`. The stream helper returns `-1` and an already-open `ft_file` can expose the detailed error separately. CFC-01–07 cover those helper entry points and stay separate. The System_utils tests invoke `su_copy_file` and establish a different wrapper path.

## File wrapper

Use unique temporary file names and close and remove fixture files on every path. Use real binary source and destination descriptors. Write-failure injections use the existing `su_set_write_syscall_hook`. When successful progress matters, forward the specified bytes to the actual `cmp_write` from the hook and return its verified byte count. Returning a positive number by itself proves only simulated progress. Restore the hook before reading filesystem state or cleaning up. The write callback is global, so isolate it from other test writers.

| Case | Action and independently expected outcome |
| --- | --- |
| FCP-01 | Pass a verified absent source under an existing directory and a preexisting destination. Expect `FT_ERR_IO` and unchanged destination, since the source open fails before any destination operation. |
| FCP-02 | Open a valid source and pass a destination under a verified absent parent. Expect `FT_ERR_IO` from destination open and an intact source. |
| FCP-03 | Copy an empty existing source onto a longer distinct file. Expect success and a zero-length destination, proving the initial EOF is successful after truncation. |
| FCP-04 | Call the internal `file_copy_using_buffer` wrapper with a real caller byte array and a nonempty binary source. Set a small chunk size, and verify exact copied bytes and a sentinel beyond the declared chunk. This is the path used by the recursive file-copy consumer. |
| FCP-05 | Inject a terminal read error on the first read, after both regular paths opened and destination preparation succeeded. Expect `FT_ERR_IO`, no write hook call, and no bytes copied. |
| FCP-06 | Copy with a two-byte buffer and a source longer than two bytes. Allow one real read and write, verify two bytes of progress, then inject a terminal read error at the next read. Expect `FT_ERR_IO` and exactly the copied prefix in the destination. |
| FCP-07 | Fail the first destination write on a nonempty source after the first real read. Verify a nonzero write request for that first chunk, return `-1` with `errno=EIO`, and assert `FT_ERR_IO` and no bytes copied. |
| FCP-08 | Feed one genuine short write from a multi-byte chunk, then fail the next callback with `errno=EIO`. Verify the second request starts at the remaining byte offset. Expect `FT_ERR_IO` and only the persisted prefix. |
| FCP-09 | Return zero progress from the first write callback on a nonempty chunk. Verify one attempt, `FT_ERR_IO`, and no bytes copied. |
| FCP-10 | Forward one positive short write and then finish the remainder through the native writer. Expect success and exact full payload. Verify distinct byte counts and offsets for the partial first chunk. |
| FCP-11 | Use a distinctly sized scratch request in `file_copy_with_buffer`, allow both native opens and verify the allocation trace selects that exact scratch allocation. Expect `FT_ERR_IO` and no copied bytes. Use an initially absent destination in this test. Cleanup removes the empty destination the current wrapper has already created. |

FCP-05 and FCP-06 require an independent read seam. No existing write hook can fail the read. A test-build-only read callback at the descriptor call can observe the expected descriptor and requested bytes, forward genuine reads until the named attempt, then return a terminal mapped error with zero bytes at the chosen checkpoint. An ordinary EOF is already tested by FCP-03 and cannot be substituted for an error. Because the wrapper opens its own descriptors, the CFC write-only source fixture cannot be reused as a public path-level read failure. FCP-11 requires distinguishing scratch denial from an earlier owner or path allocation. A request cap alone is insufficient if any earlier allocation also exceeds it.

**Strengthen FCP-S01.** The current alias test initializes the alias copy result to the expected error even if hard-link construction failed. Verify the hard link was established in a supported fixture or explicitly report a platform skip for that assertion. The direct same-path result still supplies separate evidence.

## Compatibility destination preparation

These are direct cases for `cmp_prepare_file_copy_destination`. Existing wrapper bodies exercise the function but do not assert its output classification. Set the classification output to a sentinel or contrary initial value before each call. Use known valid descriptors and no data-racing seeks.

| Case | Action and independently expected outcome |
| --- | --- |
| FCP-C01 | Pass two distinct regular descriptors, with writable output positioned at zero. Success truncates output and sets the regular-pair classification true. |
| FCP-C02 | Open independent descriptors for the same regular file. Returns `-1`, clears the classification and preserves the original bytes. |
| FCP-C03 | Pass a valid pipe write descriptor for output and a valid regular input. Success leaves classification false and the pipe usable for a subsequent small round trip. |
| FCP-C04 | Pass a valid pipe read descriptor for input and a regular writable destination positioned at zero. Success truncates the destination and leaves classification false. No read is needed. |
| FCP-C05 | Pass two distinct regular descriptors with the output opened read-only. Source and output identity checks succeed, but native truncation fails. Expect `-1`, classification false and unchanged output bytes. |

## Historical disposition

FCP-05–10 expand FS-O-04. The first-read and later-read cases require the planned read seam. The current direct helper and existing writer loop are independently retained. The wrapper truncates a distinct regular destination before copying and does not restore previous contents after a later failure. The tests specify the current partial-copy behavior with temporary files. Additional contract questions include whether a nonnull caller scratch buffer with zero size should be rejected before destination preparation, and whether direct destination preparation should have identical nonzero-cursor semantics on Windows and POSIX.

The review adds 16 missing cases comprising 11 File and five Compatebility cases, all ordinary, with one existing test improvement. FS-O-04 is replaced by the explicitly enumerated cases, for a net increase of 15 overall. Native fixtures have not been built or executed.
