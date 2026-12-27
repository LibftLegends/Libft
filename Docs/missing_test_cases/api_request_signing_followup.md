# API request-signing output and failure cases

[API signing contracts draft registrations](api_signing_drafts.md) are awaiting compilation and execution. The original audit follows.

The three signing helpers take ordinary caller-prepared `ft_string` outputs. The HMAC helper assigns a signature and the two header helpers append. The public declarations and module README identify no output-initialization exception. Current code initializes inactive outputs implicitly. Record that behavior as a lifecycle mismatch and migrate positive callers to initialize before invoking the helpers. Input records contain raw parameters and have no lifecycle state. Use fixed local signing inputs. No request transport is needed.

| ID | Status | Entry point or site | Required assertion |
|---|---|---|---|
| API-SIGN-01U | MISSING | HMAC signature output in U | Require lifecycle abort before calculating the MAC. |
| API-SIGN-01D | MISSING | HMAC signature output in D | Require lifecycle abort before calculating the MAC. |
| API-SIGN-02U | MISSING | HMAC header output in U | Require lifecycle abort before staging the header. |
| API-SIGN-02D | MISSING | HMAC header output in D | Require lifecycle abort before staging the header. |
| API-SIGN-03U | MISSING | OAuth header output in U | Require lifecycle abort before reserving parameter storage. |
| API-SIGN-03D | MISSING | OAuth header output in D | Require lifecycle abort before reserving parameter storage. |
| API-SIGN-04 | MISSING | HMAC signature with null key | Return failure and preserve the initialized output sentinel. |
| API-SIGN-05 | MISSING | HMAC signature with zero key length | Supply a non-null key, require failure, and preserve the initialized output sentinel. |
| API-SIGN-06 | MISSING | HMAC signature with null method | Supply a valid path and key, require failure, and preserve the initialized output sentinel. |
| API-SIGN-07 | MISSING | HMAC header with null header name | Supply valid signing fields and require failure with the initialized output unchanged. |
| API-SIGN-08 | MISSING | HMAC signature final string allocation | Deny the assignment allocation after a successful MAC and encoding. Preserve the old signature, then retry with the same output. |
| API-SIGN-09 | MISSING | HMAC header scratch allocation | Use a long ordinary header name and deny the first scratch growth after successful signing. Preserve the caller's header and verify scratch cleanup. |
| API-SIGN-10 | MISSING | HMAC header append allocation | Give the caller's header insufficient spare capacity and deny the final append after scratch assembly succeeds. Preserve the prefix and verify a single complete append on retry. |
| API-SIGN-11 | MISSING | OAuth parameter storage reserve | With one ordinary additional parameter, deny the exact vector reserve. Preserve the caller's header and confirm no entry owners were allocated. |
| API-SIGN-12 | MISSING | OAuth parameter entry allocation | Deny allocation of the additional parameter entry after standard entries were registered. Verify all staged entries are freed and preserve the caller's header. |
| API-SIGN-13 | MISSING | OAuth parameter key growth | Use a long ordinary additional parameter key. Deny its encoded string growth after allocating the entry. Verify both the unpublished entry and registered entries are freed. |
| API-SIGN-14 | MISSING | OAuth parameter value growth | Use a long ordinary value. Deny its encoded string growth after the entry and key succeed. Verify both the unpublished entry and registered entries are freed. |
| API-SIGN-15 | MISSING | OAuth normalized string growth | Deny growth of the normalized parameter string after the parameter vector is complete. Preserve the caller's header and verify entry cleanup. |
| API-SIGN-16 | MISSING | OAuth base-string growth | Deny growth when the normalized parameters are appended to the base string. Require that normalization was successful and the caller's header remains intact. |
| API-SIGN-17 | MISSING | OAuth local signing-key buffer growth | Use long fixed test secrets and deny their buffer growth after base string construction. Verify the MAC has not started, caller output remains intact, and staged owners are freed. |
| API-SIGN-18 | MISSING | OAuth scratch header growth | Deny scratch header growth while appending the completed encoded signature. Keep the existing caller header intact and verify scratch cleanup. |
| API-SIGN-19 | MISSING | OAuth final output append | Deny caller string growth after complete scratch emission. Require the previous prefix, restore the allocator, and verify one complete appended header on retry. |
| API-SIGN-20 | MISSING | OAuth null optional token | With both token and token secret absent and valid remaining fields, assert the result against a fixed local expected header with no token field. |
| API-SIGN-21 | MISSING | OAuth null version | With an otherwise valid fixed record, assert the default version and full resulting header. |

Use the native child abort fixture for the six inactive-output cases. For each allocation case, prove earlier stages succeeded and the target allocation was reached. Constrain CMA only for the target `ft_string` site and use a test-only scoped selector for allocations performed by `new` or `std::vector`. Restore selectors before any assertion can exit the test. Leak and retry observations use scoped test counters. Compile these cases only when `NETWORKING_HAS_OPENSSL` enables the public helpers.

Existing bodies cover HMAC with a null path, large-body signing with preallocated output, HMAC append that preserves the prefix, and OAuth output, optional signature method, unsupported signature method, missing parameter array, and output/input alias handling. Replace the uninitialized string assignments in `test_api_request_hmac_signature_basic` and `test_api_request_oauth1_header_hmac_sha256` with explicit fixture initialization. Initialize the OAuth fixture in `test_api_signing_oauth_retains_signature_and_validates_parameter_array` as part of the output guard change. Both standalone signing benchmarks also need explicit output initialization before measuring the signing loop.

**Count.** 24 missing cases, including six lifecycle cases. Three existing test fixtures require updates. [Signing implementation](../../Modules/API/api_request_signing.cpp), [signing and HTTP bodies](../../Test/Test/test_api_http_plain.cpp), [request bodies](../../Test/Test/test_api_request.cpp)
