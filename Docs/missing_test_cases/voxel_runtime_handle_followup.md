# Runtime block handle contract and rooted asset read

[Completed implementation and verification](voxel_implementation_batch.md) / [Test names by case ID](voxel_implementation_index.md)

The original review below records the planning baseline.

These rows extend [the registry and placement review](voxel_api_blocks_followup.md). The runtime handle stores `_initialised_state` and owns a counted reference. Its initialized-state getter preconditions follow `Libft/AGENTS.md`. `is_valid()` remains a safe query; `voxel_acquire_block` is an initializing producer. Start D fixtures with a real acquired block and then destroy it.

| ID | Operation | Setup and assertion |
|---|---|---|
| VXR-L01 | `get_id` | Use U handle with valid face and output where required. Verify receiver lifecycle abort before accessing a block or reporting an asset value. |
| VXR-L02 | `get_id` | Use D handle with valid face and output where required. Verify receiver lifecycle abort before accessing a block or reporting an asset value. |
| VXR-L03 | `get_metadata` | Use U handle with valid face and output where required. Verify receiver lifecycle abort before accessing a block or reporting an asset value. |
| VXR-L04 | `get_metadata` | Use D handle with valid face and output where required. Verify receiver lifecycle abort before accessing a block or reporting an asset value. |
| VXR-L05 | `get_name` | Use U handle with valid face and output where required. Verify receiver lifecycle abort before accessing a block or reporting an asset value. |
| VXR-L06 | `get_name` | Use D handle with valid face and output where required. Verify receiver lifecycle abort before accessing a block or reporting an asset value. |
| VXR-L07 | `get_asset_path` | Use U handle with valid face and output where required. Verify receiver lifecycle abort before accessing a block or reporting an asset value. |
| VXR-L08 | `get_asset_path` | Use D handle with valid face and output where required. Verify receiver lifecycle abort before accessing a block or reporting an asset value. |
| VXR-L09 | `get_asset_data` | Use U handle with valid face and output where required. Verify receiver lifecycle abort before accessing a block or reporting an asset value. |
| VXR-L10 | `get_asset_data` | Use D handle with valid face and output where required. Verify receiver lifecycle abort before accessing a block or reporting an asset value. |
| VXR-L11 | `initialize(const voxel_runtime_block_handle &)` | Invoke on a U handle with itself as the source. Require the U-source abort before the self-transfer shortcut. |
| VXR-L12 | `initialize(const voxel_runtime_block_handle &)` | Transfer a D source to a U destination. Assert success and D propagation, and verify any replaced owned reference is released. |
| VXR-L13 | `initialize(const voxel_runtime_block_handle &)` | Transfer a D source to a I destination. Assert success and D propagation, and verify any replaced owned reference is released. |
| VXR-L14 | `initialize(const voxel_runtime_block_handle &)` | Transfer an I source to a distinct D destination. Verify the resulting data and lifetime after registry unregister, and observe source still I for copy and D for move. |
| VXR-L15 | `initialize(const voxel_runtime_block_handle &)` | Transfer an I source to a distinct I destination. Verify the resulting data and lifetime after registry unregister, and observe source still I for copy and D for move. |
| VXR-L16 | `move` | Invoke on a U handle with itself as the source. Require the U-source abort before the self-transfer shortcut. |
| VXR-L17 | `move` | Transfer a D source to a U destination. Assert success and D propagation, and verify any replaced owned reference is released. |
| VXR-L18 | `move` | Transfer a D source to a I destination. Assert success and D propagation, and verify any replaced owned reference is released. |
| VXR-L19 | `move` | Transfer an I source to a distinct D destination. Verify the resulting data and lifetime after registry unregister, and observe source still I for copy and D for move. |
| VXR-L20 | `move` | Transfer an I source to a distinct I destination. Verify the resulting data and lifetime after registry unregister, and observe source still I for copy and D for move. |
| VXR-L21 | `destroy` | Call on a U handle. Assert success and verify the state remains U by invoking copy from that source in a child test. |
| VXR-L22 | `destroy` | Call twice on a handle that previously owned a runtime block. Assert successful idempotency, no active record, and stable D state. |
| VXR-L23 | `voxel_acquire_block` | Acquire a known block with D output handle. Verify the explicit producer initializes it, preserves exact ID and bytes and keeps the block alive after unregister. |
| VXR-L24 | `initialize(const voxel_runtime_block_handle &)` | Absent contention and with an initialized source, inject a lock failure at the registry ownership increment using a native test-only selector. Require the expected error, unchanged source, and D destination, and verify refcount evidence and a successful retry. |
| VXR-R01 | `voxel_register_block_from_root` | Use a valid regular asset and inject the exact native read failure after successful open and seek. Require no publication or ID consumption, verify stream close, and retry after disarming. A narrow one-shot seam at the asset reader is needed. |

VXR-L10 replaces VXB-H09, which assumed the destroyed asset getter should report a zero size. VXB-H03 and VXB-H04 represent D source into D destination. VXB-H01 and VXB-H02 cover distinct U source, and VXB-H07 and VXB-H08 cover current positive transfers into U. VXR-R01 is the remaining VX-O07 read scope. A native test hook must select that read only after open and seek, and must be cleared on every test exit. Existing tests remain unchanged by this review.

**Review tally:** 25 added cases (24 lifecycle or ownership, 1 ordinary regression) in this ledger, with one earlier standalone row superseded.
