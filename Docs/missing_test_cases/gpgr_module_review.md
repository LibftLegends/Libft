# GPGR broader review

**Eight shader and loader cases passed. All [39 window cases](gpgr_window_batch.md) also passed.** See the [GPGR shaders and loader results](gpgr_shader_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

| Checklist | Accepted missing registrations | Lifecycle and ownership subset | Existing registrations to correct |
|---|---:|---:|---:|
| [Historical shader destination state](gpgr.md) | 1 | 1 | 0 |
| [Shader and loader follow-up](gpgr_shader_loader_followup.md) | 7 | 1 | 5 |
| [Window lifecycle and native failures](gpgr_window_followup.md) | 39 | 39 | 3 |
| **Total** | **47** | **41** | **8** |

GPW-15 and GPW-20 replace grouped GP-L08/09 one-for-one. The broader review adds 46 explicit registrations, a net increase of 44 overall and 38 lifecycle registrations after the two replacements. The historical GP-O05 shader family and GP-O06 native failure family retain residual scope. Shader log diagnostics without a native result status and non-Windows failure execution are documented separately.

In Win32, a fresh window currently changes to D when destroyed, and the existing destroyed-source move test relies on that behavior. Preserve the fresh state while continuing to release resources from partially initialized windows. Win32 polling and presentation also need lifecycle guards. Inject separate failures for acquisition, context transfer, and teardown, and verify exact resource ownership throughout.
