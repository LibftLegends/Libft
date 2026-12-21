# CardGame zones and ledgers

The five pairs of *_guards.cpp and *_transitions.cpp in Test/Test cover the 49 initial rows and CGZR-001 through CGZR-176. Each owner also has a live move into a fresh destination. The resulting 230 registrations are split across zone store (53), ordered zone (56), usage limit (34), resource (50) and allowance (37).

Public operations guard inactive owners. Moves reject fresh sources before cleanup and propagate destroyed sources. The zone wrap test now inspects moved-from state directly. The scheduled unlock test rereads the pool after refresh(3) before checking the locked balance.

The first focused run passed 27/116 zone tests. All 80 new ledger receiver probes initially failed. After the fixes and final missing-ID sentinel check, the Windows MinGW run passed 635/635 CardGame tests, including the subsequent resolution stack cases. Lifecycle diagnostics are suppressed in this test build.
