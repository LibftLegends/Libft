# Compatebility macOS rendering results

All eight cases passed on macOS 15 Intel in [GitHub Actions run 52153836206](https://github.com/LibftLegends/Libft/actions/runs/52153836206) at commit 8e0fdcf6. The focused C++17 runner checks exactly eight registrations. The test build injects native failures with a headless window fixture and real Core Graphics backing resources. This result excludes the full library suite and Apple Silicon.

| Checklist | Registration |
| --- | --- |
| [CRW-21](compat_render_windows.md) | [test_cmp_render_macos_crw_21](../../Test/Test/test_cmp_render_macos_draft.cpp) |
| [CRW-22](compat_render_windows.md) | [test_cmp_render_macos_crw_22](../../Test/Test/test_cmp_render_macos_draft.cpp) |
| [CRW-23](compat_render_windows.md) | [test_cmp_render_macos_crw_23](../../Test/Test/test_cmp_render_macos_draft.cpp) |
| [CRW-24](compat_render_windows.md) | [test_cmp_render_macos_crw_24](../../Test/Test/test_cmp_render_macos_draft.cpp) |
| [CRW-25](compat_render_windows.md) | [test_cmp_render_macos_crw_25](../../Test/Test/test_cmp_render_macos_draft.cpp) |
| [CRW-26](compat_render_windows.md) | [test_cmp_render_macos_crw_26](../../Test/Test/test_cmp_render_macos_draft.cpp) |
| [CRW-27](compat_render_windows.md) | [test_cmp_render_macos_crw_27](../../Test/Test/test_cmp_render_macos_draft.cpp) |
| [CRW-28](compat_render_windows.md) | [test_cmp_render_macos_crw_28](../../Test/Test/test_cmp_render_macos_draft.cpp) |
