# Experimental QUIC lifecycle and resource coverage

[Networking QUIC session ownership draft registrations](networking_quic_drafts.md) are awaiting compilation and execution. The original audit follows.

These are defensive lifecycle and ordinary error-path cases for the experimental wrapper. Use the existing cooperative TLS pair or a scoped provider failure stub. The fixtures need no external endpoint and do not exercise security-boundary bypasses. Keep the fixture TLS owners alive until the wrapper has been destroyed. This review keeps the existing OpenSSL dependency.

| ID | Status | Test case |
|---|---|---|
| NET-Q01 | MISSING | Configure a fresh session with otherwise valid arguments. Assert lifecycle abort before provider activity. |
| NET-Q02 | MISSING | Configure a destroyed session with otherwise valid arguments. Assert lifecycle abort before provider activity. |
| NET-Q03 | MISSING | Encrypt a valid fixture datagram on a fresh session. Assert receiver lifecycle abort before the output changes. |
| NET-Q04 | MISSING | Encrypt a valid fixture datagram on a destroyed session. Assert receiver lifecycle abort. |
| NET-Q05 | MISSING | Call decrypt with a valid cooperative fixture vector on a fresh session. Assert receiver lifecycle abort. |
| NET-Q06 | MISSING | Call decrypt with a valid cooperative fixture vector on a destroyed session. Assert receiver lifecycle abort. |
| NET-Q07 | MISSING | Query configuration on a fresh session. Assert receiver lifecycle abort. |
| NET-Q08 | MISSING | Query configuration on a destroyed session. Assert receiver lifecycle abort. |
| NET-Q09 | MISSING | Call decrypt with an uninitialized input vector and an initialized session. Assert the input lifecycle guard before any output initialization. |
| NET-Q10 | MISSING | Call decrypt with an explicitly destroyed input vector and an initialized session. Assert the input lifecycle guard before any output initialization. |
| NET-Q11 | MISSING | Initialize an already initialized session. Assert the initialize lifecycle abort. |
| NET-Q12 | MISSING | Destroy a fresh session. Assert success and unchanged uninitialized state. |
| NET-Q13 | MISSING | Destroy a session twice after successful initialization. Assert successful no-op on the second call and stable destroyed state. |
| NET-Q14 | MISSING | Destroy a configured fixture session, then initialize the same object and configure it again. Verify all four owned vector lifecycles have been reset and the new session is usable. The current destroy clears their contents while leaving the vectors initialized. |
| NET-Q15 | MISSING | Copy-initialize from a distinct uninitialized session. Assert the source-state diagnostic and abort. |
| NET-Q16 | MISSING | Copy-initialize from a distinct destroyed session into an initialized destination. Assert successful destroyed-state propagation and release of the destination's prior material. |
| NET-Q17 | MISSING | Move-initialize from a distinct uninitialized session. Assert the source-state diagnostic and abort. |
| NET-Q18 | MISSING | Move-initialize from a distinct destroyed session. Assert a destroyed destination. |
| NET-Q19 | MISSING | Call the separately public explicit move with a distinct uninitialized session source. Assert the source-state diagnostic and abort. |
| NET-Q20 | MISSING | Call explicit move with a distinct destroyed source and live destination. Assert destroyed-state propagation and destination cleanup. |
| NET-Q21 | MISSING | Self-copy initialize a live unconfigured session. Assert success and preservation of its lifecycle state. |
| NET-Q22 | MISSING | Self move-initialize a live unconfigured session. Assert success and preservation of its lifecycle state. |
| NET-Q23 | MISSING | Self-move a live unconfigured session through the explicit move method. Assert success and unchanged lifecycle state. |
| NET-Q24 | MISSING | Copy-initialize a fresh destination from a distinct live unconfigured session. Assert independent initialized owners and successful destruction of each. |
| NET-Q25 | MISSING | Move-initialize a fresh destination from a live unconfigured session. Assert initialized destination and destroyed source. |
| NET-Q26 | MISSING | Explicitly move a live unconfigured source into an already initialized destination. Assert proper destination cleanup and successful lifecycle transfer. |
| NET-Q27 | MISSING | Configure an initialized session with feature enabled and a null external TLS handle. Verify failure and unchanged previously configured state. |
| NET-Q28 | MISSING | Configure with an ordinary unconnected fixture TLS object. Verify rejection before key export and unchanged session state. |
| NET-Q29 | MISSING | Query the feature configuration of a valid unconfigured session. Assert false and unchanged supplied fields. |
| NET-Q30 | MISSING | Fail the provider export in an initial configure call after legitimate TLS fixture setup. Assert failure, absent configuration and no new material published. Retry with the provider restored. |
| NET-Q31 | MISSING | Fail the provider export during reconfiguration of an already configured fixture. Require the previous consistent configuration and resource state to survive the rejected reconfiguration. |
| NET-Q32 | MISSING | Encrypt a valid cooperative payload into a fresh output vector. Verify this deliberately initializing output becomes usable and the call succeeds. |
| NET-Q33 | MISSING | Encrypt a valid cooperative payload into a destroyed output vector. Verify successful output reinitialization. |
| NET-Q34 | MISSING | Decrypt a cooperative fixture datagram into a fresh output vector. Verify this deliberately initializing output becomes usable and holds the expected bytes. |
| NET-Q35 | MISSING | Decrypt a cooperative fixture datagram into a destroyed output vector. Verify successful output reinitialization. |
| NET-Q36 | MISSING | Return a generic provider error during encryption after setup. Assert the caller's prior output and sequence state remain unchanged. Observe the provider call through a stub. |
| NET-Q37 | MISSING | Return a generic provider error during decryption of a valid cooperative datagram. Assert the caller's prior output and sequence state remain unchanged. Observe the provider call through a stub. |
| NET-Q38 | STRENGTHEN | Separate the allocation failures in `test_networking_quic_encrypt_roundtrip` from its success path. Observe the selected output allocation in each direction and check unchanged output and sequence immediately after failure. |

Configured-session copy/move semantics need a documented ownership policy. Copy must avoid duplicating live ownership of state that is meant to advance uniquely. Keep tests for configured transfer behavior pending that decision. The existing cooperative round trip covers in-place success, ordinary allocation failure, empty payload, and echoed configuration. [Session implementation](../../Modules/Networking/networking_quic_experimental.cpp), [existing tests](../../Test/Test/test_networking_quic.cpp), [native lifecycle fixture](errno_diagnostic_cases.md)

**Count.** 37 additional cases, including 30 lifecycle or ownership cases and seven ordinary cases, plus one existing-body correction. Native execution is pending.
