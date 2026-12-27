# Scripting bytecode serialization and publication

**All planned Scripting cases passed.** See the [Scripting results](scripting_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

These inventory cases use a benign compiler-produced program and a separate valid destination program. The fixture checks public argument validation, compatibility metadata and transactional publication. Each row is one test. For a rejected load, compare every preexisting destination field and verify the prior program still runs. For a rejected write, observe the output span and the size sentinel.

| ID | Status | Test case |
|---|---|---|
| SC-BE01 | MISSING | Serialize a valid program with a null output buffer and a valid size pointer. Assert invalid argument and unchanged size. |
| SC-BE02 | MISSING | Serialize a valid program with a valid output buffer and a null size pointer. Assert invalid argument and untouched output bytes. |
| SC-BE03 | MISSING | Serialize an in-memory program marked with an unsupported format version. Assert invalid argument from verification and untouched outputs. |
| SC-BE04 | MISSING | Deserialize with a null input and an otherwise valid size and destination. Assert invalid argument and preserved destination. |
| SC-BE05 | MISSING | Deserialize a valid serialized program with a null destination. Assert invalid argument without modifying the input. |
| SC-BE06 | MISSING | Deserialize a prefix shorter than the envelope header. Assert invalid argument and preserved destination. |
| SC-BE07 | MISSING | Deserialize from a fully allocated span one byte longer than the API's maximum supported size. Assert invalid argument and preserved destination. |
| SC-BE08 | MISSING | Load a fixture with a valid envelope and an unsupported declared format version. Assert invalid argument before publishing a destination. |
| SC-BE09 | MISSING | Load a header describing an empty instruction sequence. Assert invalid argument and preserved destination. |
| SC-BE10 | MISSING | Load a fixture whose declared instruction count is outside the API's supported range. Assert invalid argument and preserved destination at the envelope guard. |
| SC-BE11 | MISSING | Load a fixture whose declared string area exceeds the API's supported range. Assert invalid argument and preserved destination at the envelope guard. |
| SC-BE12 | MISSING | Append a trailing byte to an otherwise valid serialized program and include it in the supplied size. Assert invalid argument and intact prior program. This exercises the extra-data side of the exact-size contract. |
| SC-BE13 | STRENGTHEN | In `test_scripting_engine_serializes_and_loads_bytecode_transactionally`, inspect the full prior destination immediately after each rejected load and verify that the undersized serialization preserves all output sentinels. Split the already exercised checksum, truncation, magic, and undersized-output checks into scenario-specific bodies. |

The existing suite covers a valid round trip, full-width instruction fields, canonical output bytes, checksum mismatch, truncated payload, magic mismatch and undersized capacity. The new cases keep those outcomes separate from guard coverage for API arguments and declared metadata. [Serialization implementation](../../Modules/Scripting/scripting.cpp), [Scripting tests](../../Test/Test/test_scripting_engine.cpp), [public format contract](../../Modules/Scripting/README.md)

**Count.** 12 additional ordinary cases and one existing-body correction. Verifier and executor coverage are tracked separately.
