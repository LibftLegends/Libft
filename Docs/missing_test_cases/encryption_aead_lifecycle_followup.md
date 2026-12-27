# AEAD copy, move and state transitions

[Encryption aead lifecycle draft registrations](encryption_aead_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

The [prior AEAD ledger](encryption.md) specifies ordinary receiver guards and representative copy and move paths. This follow-up splits the remaining typed source and destination cases against the [lifecycle contract](../../AGENTS.md). Use actual initialized contexts, a bounded known-answer fixture and the [native lifecycle child fixture](errno_diagnostic_cases.md). An uninitialized source must abort before destroying a valid receiver. An explicitly destroyed source may propagate its state through lifecycle copy and move. Every case uses a live object, and an inactive source is never represented by a dangling pointer.

U means default uninitialized, D means explicitly destroyed, and I means successfully initialized. For I source transfer use a configured context with a partly processed valid local message. When a destination already holds a context, observe its old EVP handle released once before asserting its new state. Compare source and destination handle identity only while those handles are live.

| ID | Independent case and expected result |
|---|---|
| ENC-L28 | Copy initialize from a distinct U source into a U destination. Require a lifecycle abort from the source check with the child fixture so abort does not skip destructors in the main runner. |
| ENC-AL-01 | Copy initialize from a distinct I source into a I destination. Require successful setup over the prior context, exact completion of the known-answer data and a usable independent source. |
| ENC-AL-02 | Copy initialize from a distinct I source into a D destination. Require successful setup over destroyed storage, exact completion of the known-answer data and a usable independent source. |
| ENC-AL-03 | Copy initialize from a distinct D source into a I destination. Require success and D in both objects. Release the prior destination context and optional mutex once. |
| ENC-AL-04 | Copy initialize from a distinct D source into a D destination. Require success and D in both objects. Verify no additional provider allocation or free. |
| ENC-AL-05 | Copy initialize from a distinct U source into a I destination. Require source lifecycle abort before freeing the initialized destination. |
| ENC-AL-06 | Copy initialize from a distinct U source into a D destination. Require source lifecycle abort before any destination change. |
| ENC-AL-07 | Copy initialize from itself in U. Require source lifecycle abort before identity handling. |
| ENC-AL-08 | Copy initialize from itself in D. Require success with D unchanged and no provider calls. |
| ENC-AL-09 | Rvalue initialize from a distinct I source into a I destination. Require successful setup over the prior context, exact completion of the known-answer data and D in the consumed source. |
| ENC-AL-10 | Rvalue initialize from a distinct I source into a D destination. Require successful setup over destroyed storage, exact completion of the known-answer data and D in the consumed source. |
| ENC-AL-11 | Rvalue initialize from a distinct D source into a I destination. Require success and D in both objects. Release the prior destination context and optional mutex once. |
| ENC-AL-12 | Rvalue initialize from a distinct D source into a D destination. Require success and D in both objects. Verify no additional provider allocation or free. |
| ENC-AL-13 | Rvalue initialize from a distinct U source into a I destination. Require source lifecycle abort before freeing the initialized destination. |
| ENC-AL-14 | Rvalue initialize from a distinct U source into a D destination. Require source lifecycle abort before any destination change. |
| ENC-AL-15 | Rvalue initialize from itself in U. Require source lifecycle abort before identity handling. |
| ENC-AL-16 | Rvalue initialize from itself in D. Require success with D unchanged and no provider calls. |
| ENC-AL-17 | Explicit move from a distinct I source into a I destination. Require successful setup over the prior context, exact completion of the known-answer data and D in the consumed source. |
| ENC-AL-18 | Explicit move from a distinct I source into a D destination. Require successful setup over destroyed storage, exact completion of the known-answer data and D in the consumed source. |
| ENC-AL-19 | Explicit move from a distinct D source into a I destination. Require success and D in both objects. Release the prior destination context and optional mutex once. |
| ENC-AL-20 | Explicit move from a distinct D source into a D destination. Require success and D in both objects. Verify no additional provider allocation or free. |
| ENC-AL-21 | Explicit move from a distinct U source into a I destination. Require source lifecycle abort before freeing the initialized destination. |
| ENC-AL-22 | Explicit move from a distinct U source into a D destination. Require source lifecycle abort before any destination change. |
| ENC-AL-23 | Explicit move from itself in U. Require source lifecycle abort before identity handling. |
| ENC-AL-24 | Explicit move from itself in D. Require success with D unchanged and no provider calls. |
| ENC-AL-25 | Initialize a D owner after explicit destruction. Require I, no stale configuration flags and successful configuration and use. |
| ENC-AL-26 | Destroy an initialized but unconfigured context. Require D and exactly one release of the native context. |
| ENC-AL-27 | Leave scope with a U owner. Require no provider call, abort or mutex release. |
| ENC-AL-28 | Leave scope with a D owner. Require no repeated release of provider or mutex state. |
| ENC-AL-29 | Copy initialize from an I but unconfigured source to a U destination. Require independently usable native contexts that can each be configured later. |
| ENC-AL-30 | Reset an initialized configured context. Verify I remains, previous mode and IV metadata are cleared, optional mutex identity is retained and a known valid operation can be configured afterward. |

ENC-L28 promotes the prior hold using a native child fixture. ENC-L29/30 already count distinct U sources to U destinations for rvalue initialization and explicit move. ENC-L31–33 already count D sources into U destinations. ENC-L34–36 retain the I self-paths. ENC-L04, ENC-L37 and ENC-L38 already specify I-to-U transfer. The earlier guard paths ENC-L08–27 remain separate. Existing successful enable and disable operations already assert ordinary safety behavior.

**Count.** 31 lifecycle cases. Native Windows execution and lifecycle guard corrections are pending.
