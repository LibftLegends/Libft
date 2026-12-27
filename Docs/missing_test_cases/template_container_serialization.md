# Container serialization test inventory

[Template container serialization draft registrations](template_container_serialization_drafts.md) are awaiting compilation and execution. The original audit follows.

Reviewed `Modules/Template/container_serialization.hpp`, both direct test files, and the Basic, JSON, YAML and vector helpers called by the adapters. Each ID denotes one registration. The functions borrow initialized containers and build temporary output before replacing an output vector or publishing a serialized tree.

## Scalar helpers

| ID | Isolated expected result |
|---|---|
| CSZ-S01 | Serializing a nonnull C string into an initialized output replaces the old text. |
| CSZ-S02 | Serializing a null C string returns `FT_ERR_INVALID_ARGUMENT` and preserves initialized output. |
| CSZ-S03 | Serializing a floating-point value into initialized output writes an exactly representable decimal value. |
| CSZ-S04 | Unsupported element serialization returns `FT_ERR_INVALID_ARGUMENT` and preserves output. |
| CSZ-S05 | Null deserializer input returns `FT_ERR_INVALID_ARGUMENT` and preserves the scalar output. |
| CSZ-S06 | Unsupported element deserialization returns `FT_ERR_INVALID_ARGUMENT` and preserves output. |
| CSZ-S07 | Signed destination rejects a value above its narrower type's maximum and preserves its sentinel. |
| CSZ-S08 | Signed destination rejects a value below its narrower type's minimum and preserves its sentinel. |
| CSZ-S09 | Unsigned destination rejects a value beyond its narrower type's maximum and preserves its sentinel. |
| CSZ-S10 | Floating deserialization with no conversion returns `FT_ERR_INVALID_ARGUMENT` and preserves output. |
| CSZ-S11 | Floating deserialization of an out-of-range double reports `FT_ERR_INVALID_ARGUMENT` and preserves output. |
| CSZ-S12 | Floating deserialization of an exactly representable in-range value updates the destination. |

Use initialized string outputs for C-string and floating serialization. Keep locale-sensitive decimal expectations isolated from other tests.

## JSON adapter

| ID | Isolated expected result |
|---|---|
| CSZ-J01 | Empty vector serialization publishes a group containing only the zero count item. |
| CSZ-J02 | Null group name rejects serialization with a null output group. |
| CSZ-J03 | Null count key rejects serialization with a null output group. |
| CSZ-J04 | Null item prefix rejects serialization with a null output group. |
| CSZ-J05 | A custom serializer failing on the second element releases the group and all linked items, leaving output null. |
| CSZ-J06 | Exact group-name allocation failure leaves output null. |
| CSZ-J07 | Exact item-value allocation failure after one successful item releases all partial output. |
| CSZ-J08 | Exact count-item allocation failure after successful element serialization releases the staged group and items. |
| CSZ-J09 | Deserializing count zero replaces populated output with an empty vector. |
| CSZ-J10 | Null group input preserves populated output. |
| CSZ-J11 | Missing count item preserves populated output. |
| CSZ-J12 | Negative count preserves populated output. |
| CSZ-J13 | Missing later item preserves populated output after an earlier item was parsed. |
| CSZ-J14 | Custom deserializer rejecting a later element preserves populated output and releases staged elements. |
| CSZ-J15 | Exact staged vector growth failure preserves populated output and releases the temporary vector. |
| CSZ-J16 | Unsupported default serializer for a nonempty vector returns an error without publishing a group. |

Set up the input tree or vector before arming allocation fault injection. Distinguish serializer error from creation of the temporary key or DOM item. For CSZ-J07, a deterministic custom serializer can arm an exact value-copy failure after preparing the second element text, so the first item is already linked. For CSZ-J08, verify the allocation trace through a small successful reference call and observe failure at count-item creation. For CSZ-J15, exceed the staging vector's inline capacity and select the allocation after parsing an element. Verify the precise site and preserve caller output independently of temporary storage accounting.

## YAML adapter

| ID | Isolated expected result |
|---|---|
| CSZ-Y01 | Empty vector serialization publishes an initialized YAML list with zero entries. |
| CSZ-Y02 | Exact root YAML wrapper allocation failure leaves output null. |
| CSZ-Y03 | Exact entry wrapper allocation failure after one entry was linked releases all partial output. |
| CSZ-Y04 | Custom serializer rejection on a later entry releases the staged entry and tree and leaves output null. |
| CSZ-Y05 | Unsupported default serializer for a nonempty vector returns an error and leaves output null. |
| CSZ-Y06 | Empty list deserialization replaces populated output with an empty vector. |
| CSZ-Y07 | Scalar input rejects deserialization and preserves populated output. |
| CSZ-Y08 | Map input rejects deserialization and preserves populated output. |
| CSZ-Y09 | A null list entry rejects deserialization and preserves populated output. |
| CSZ-Y10 | A plain non-scalar list entry rejects deserialization and preserves populated output after processing a preceding scalar. |
| CSZ-Y11 | Custom deserializer failure on a later entry preserves populated output and releases staged elements. |
| CSZ-Y12 | Exact staged vector reserve failure preserves populated output. |
| CSZ-Y13 | Default deserialization of YAML strings copies the text into independently owned output elements. |
| CSZ-Y14 | Default serialization of YAML strings produces scalar entries whose text remains independent of the source vector. |
| CSZ-Y15 | Default deserializer rejection of a later invalid signed scalar preserves populated output. |
| CSZ-Y16 | A custom deserializer successfully returns a value different from the decoded text, and the output reflects that value. |

For CSZ-Y02/03 verify wrapper `nothrow` routing through the test allocation observer. For CSZ-Y12 build the YAML input and caller output beforehand and exceed the staging vector's inline capacity. For failure cleanup cases record storage counts only around the target operation. Free DOM inputs and results with their matching JSON or YAML ownership helpers.

## Existing evidence

- The registered bodies cover signed minimum and unsigned maximum formatting, unsigned negative and range rejection, default JSON string round-trip, default YAML integer round-trip, custom JSON key names and ordered round-trip of 65 values. The last body verifies JSON replacement of populated output. None force a later element or DOM allocation failure.
- JSON/YAML owner tests can establish the underlying node or list behavior. An adapter failure still needs to demonstrate that the adapter propagates the actual error, cleans up and preserves the caller's prior output.

## Source decisions and fixture needs

- CSZ-H01 and CSZ-H02 track C-string and floating serialization to an uninitialized output. Those branches use assignment directly, while the other serializer branches establish initialization.
- CSZ-H03 tracks signed overflow diagnostics from the parser, including checking conversion status before narrowing. CSZ-H04, CSZ-H05 and CSZ-H06 separately track suffix validation for signed, unsigned, and floating text. The adapter does not require full token consumption.
- CSZ-H07 tracks values that fit double but not the destination floating type. CSZ-H08 tracks the precision contract for serialization of wider floating types, which currently pass through double.
- CSZ-H09 tracks JSON count validation when no digits are consumed. CSZ-H10 tracks count suffixes and CSZ-H11 tracks count overflow/narrowing and a supported maximum. Choose valid API limits before a large-input regression. Serialization narrows the vector size to `int32_t`.
- CSZ-H12 tracks YAML scalar copy failure, since the current void scalar setter does not communicate a failure to this adapter.
- CSZ-H13 tracks YAML list insertion allocation failure. The current adapter uses the non-status append wrapper, so it cannot detect failed ownership transfer or prevent publication of a shortened list.
- CSZ-H14 and CSZ-H15 track throwing custom serializers for JSON and YAML respectively. CSZ-H16 and CSZ-H17 track throwing custom deserializers. Decide whether callbacks are required to be nonthrowing before testing exception cleanup under each public `noexcept` adapter.
- CSZ-H18 and CSZ-H19 track output replacement if destroying the existing JSON or YAML output vector fails. Establish a safe failure fixture and the destination ownership guarantee.

The 44 cases are ordinary adapter or scalar tests. Nineteen source or fixture decisions are tracked separately. TPL-O26 was provisional. This review expands it without subtracting a historical missing entry.
