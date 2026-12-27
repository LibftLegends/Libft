# DUMB WAV loading and sound factory

[DUMB audio and WAV draft registrations](dumb_audio_drafts.md) are awaiting compilation and execution. The original audit follows.

These are individual cases for an initialized `ft_sound_clip` and the public sound factory. Use small ordinary PCM files with known sample bytes in a private Windows test directory. For failed reloads, seed the clip with a valid file and verify sample bytes, address, size, capacity and specification are unchanged. Keep fixture preparation outside the fault scope. Observe the targeted call and cleanup before retrying.

## File and allocation stages

The loader uses the native stream-size and seek adapters plus stdio open, read and close. A test-build selector can scope failures to a fixture stream and phase. A positive short read here is an error. For simulated close failure, close the real fixture stream exactly once and then report the selected result.

| ID | Status | Test case |
|---|---|---|
| DU-W01 | MISSING | Pass a null path to `load_wav` on an initialized clip. Assert `FT_ERR_IO`, no open attempt and clip preservation. |
| DU-W02 | MISSING | Pass a nonexistent file in a valid private directory to `load_wav`. Observe native open failure, `FT_ERR_IO` and clip preservation. |
| DU-W03 | MISSING | Fail the clip mutex lock before a reload. Assert the exact lock error and no file open, then retry with a valid file. |
| DU-W04 | MISSING | Fail the stream-size query after successful open. Assert the selected adapter error, one close, no parse read and clip preservation. |
| DU-W05 | MISSING | Return a short RIFF header read after a successful size query reports a properly sized file. Assert `FT_ERR_IO`, close and clip preservation. |
| DU-W06 | MISSING | Return a short chunk-header read after the RIFF header has been read successfully. Assert `FT_ERR_IO` and no payload allocation. |
| DU-W07 | MISSING | Return a short PCM format read after its chunk header is read successfully. Assert `FT_ERR_IO` and no payload allocation. |
| DU-W08 | MISSING | Fail the seek over valid metadata to the following chunk header. Assert the seek was attempted at the expected stage and `FT_ERR_IO` returns with no payload allocation. |
| DU-W09 | MISSING | Fail the seek back to sample data after a successful metadata scan. Assert `FT_ERR_IO`, release of the temporary sample allocation and the previous clip intact. |
| DU-W10 | MISSING | Return a positive short sample read after the sample allocation succeeds. Confirm the partial bytes stay in the temporary buffer, it is freed, and the previous clip is intact. |
| DU-W11 | MISSING | Report a close failure after all sample bytes have been read. Assert `FT_ERR_IO`, temporary-buffer release and no publication. |
| DU-W12 | MISSING | Report a distinct earlier stream-size error and then a close error. Assert the first error survives and close still occurs once. |
| DU-W13 | STRENGTHEN | Replace the sparse 16 MiB and POSIX-oriented setup in `test_dumb_sound_clip_load_wav_reports_failure_when_allocation_is_constrained` with a small valid PCM file and a loaded baseline. Arm the cap after both files are created and verify the allocation observer names the exact sample request. Assert retry and allocation balance. |
| DU-W14 | MISSING | Fail the heap allocation in `ft_create_sound_device` before any native playback setup. Assert null and a successful factory retry with a closed, initialized device. DUMB-OWN-01 covers successful allocation ownership separately. |

## Format and replacement cases

These fixtures check ordinary format handling and clip preservation. Keep every changed header field independent and every input bounded. Physically truncated payload, chunk length beyond declared RIFF, unsupported bit depth, and successful odd-chunk padding already have passing-path specifications in the existing tests. The baseline separately lists a RIFF extent excluding valid data and zero channels.

| ID | Status | Test case |
|---|---|---|
| DU-W15 | MISSING | Load a file physically shorter than the RIFF header. Assert invalid argument and no stream-read attempt after size discovery. |
| DU-W16 | MISSING | Load a small complete file with an incorrect RIFF identifier and otherwise valid PCM records. Assert invalid argument and clip preservation. |
| DU-W17 | MISSING | Load a small complete file with a valid RIFF identifier and an incorrect WAVE form identifier. Assert invalid argument and clip preservation. |
| DU-W18 | MISSING | Load a full RIFF header whose declared extent ends before the form header. Assert invalid argument before any chunk read. |
| DU-W19 | MISSING | Load a file whose RIFF extent has a partial final chunk header after valid PCM chunks. Assert invalid argument and clip preservation. |
| DU-W20 | MISSING | Load a file with a declared format payload smaller than the required 16-byte PCM structure, fully contained in the RIFF extent. Assert invalid argument from format validation. |
| DU-W21 | MISSING | Load a valid PCM file with an odd-length final metadata chunk and no required pad byte. Assert invalid argument and clip preservation. |
| DU-W22 | MISSING | Load a file with an unsupported format tag and otherwise supported 16-bit layout. Assert unsupported type independently of the already-tested bit-depth rejection. |
| DU-W23 | MISSING | Load an otherwise valid PCM clip with zero sample rate. Assert invalid argument and clip preservation. |
| DU-W24 | MISSING | Load PCM where frame size differs from the declared channels times bytes per sample. Assert invalid argument and clip preservation. |
| DU-W25 | MISSING | Load a small PCM file with the exact maximum accepted sample rate for its two-byte frame size. Assert successful load and retained rate. This fixture never opens a playback device. |
| DU-W26 | MISSING | Load the same small layout at one sample rate above that maximum. Assert invalid argument and clip preservation. |
| DU-W27 | MISSING | Load a RIFF with a data chunk but no format chunk. Assert invalid argument and no sample allocation. |
| DU-W28 | MISSING | Load a RIFF with a valid format chunk but no data chunk. Assert invalid argument and no sample allocation. |
| DU-W29 | MISSING | Load a small complete PCM file whose declared data length includes a partial sample frame. Include the RIFF padding byte so the frame-size check is the first rejection. |
| DU-W30 | MISSING | Load PCM with the data chunk preceding the format chunk. Assert the later format is used and the expected bytes are read from the earlier data chunk. |
| DU-W31 | MISSING | Reload an existing clip from valid PCM with an empty data chunk. Assert new format and zero size with no sample read or allocation. |
| DU-W32 | MISSING | Successfully reload with fewer sample bytes and a different format. Verify existing capacity is reused and the new prefix and format are fully published. |
| DU-W33 | MISSING | Successfully reload with more sample bytes than current capacity. Verify the prior sample allocation is released and the new allocation contains the expected complete data. |
| DU-W34 | STRENGTHEN | Split `test_dumb_sound_clip_load_wav_rejects_truncated_or_unsupported_reloads` into separate existing scenario registrations. Check unchanged samples and format immediately after each rejection so later calls cannot hide an earlier mutation. |

The clip loader validates RIFF boundaries before reading payloads and publishes samples only after the stream closes. The waveform test currently exercises a small valid mono clip, same-size address reuse and padding. Native playback resources and wave API errors are tracked by the [Compatibility sound review](compat_sound_devices.md). [Loader](../../Modules/DUMB/dumb_sound_clip.cpp), [factory](../../Modules/DUMB/dumb_sound.cpp), [existing waveform tests](../../Test/Test/test_dumb_sound_clip_load_wav.cpp), [existing allocation fixture](../../Test/Test/test_dumb_sound_clip_allocation_failure.cpp)

**Count.** 32 additional cases, including one factory ownership case and 31 ordinary cases, plus two existing-body corrections. The current clip format and practical Windows fixture limits keep the pointer-difference width guard outside the native end-to-end file fixture. Track it separately if testing the arithmetic as a pure helper.
