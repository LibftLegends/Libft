# BMP regression batch

[Reconciled 147 earlier checklist registrations](bmp_reconciliation.md). The 43 earlier lifecycle cases remain separate.

The 161 new registrations in Test/Test are split across image decode boundaries (25), file boundaries (18), operation boundaries (32), lock failures (37), owner transitions (31) and stream failures (18). The existing test_bmp.cpp cases now check moved ownership, empty state transitions, a short output sentinel and invalid writes on both axes.

The first file run passed 223 of 228. Four cases left the wrong state after a successful open and a failed load. A fifth accepted a failed close. The loader now enters destroyed state after opening, checks read and close results, then publishes decoded pixels only on success. A failed open leaves the prior state unchanged. Stream tests use real files and a test-only thread-local hook, reporting a synthetic close failure after releasing the native stream. They do not simulate a native close that retains its handle.

The batch also checks lifecycle guards before locks, diagnostic reset and propagation, and ownership after failed operations. The Windows MinGW test build passed 231/231 with the test_bmp_, test_su_file_ and test_system_utils_file_stream filters together. These counts include existing tests.
