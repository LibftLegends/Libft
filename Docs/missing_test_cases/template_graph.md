# Graph test inventory

[Template graph draft registrations](template_graph_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 28 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_graph-28) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed `Modules/Template/graph.hpp`, the four direct graph test files, and graph-using pathfinding tests. U means default-constructed, I initialized, and D explicitly destroyed. Each ID denotes one registration.

## Receiver guards

Use ordinary scalar vertices, initialize any output vector, and use harmless nonthrowing callbacks. For D, initialize and explicitly destroy the graph. Use the lifecycle termination path and capture the selected method diagnostic in the Windows child runner where supported.

| U ID | D ID | Operation that must abort |
|---|---|---|
| GRF-G01U | GRF-G01D | Lvalue `add_vertex` |
| GRF-G02U | GRF-G02D | Rvalue `add_vertex` |
| GRF-G03U | GRF-G03D | `add_edge` |
| GRF-G04U | GRF-G04D | `bfs` |
| GRF-G05U | GRF-G05D | `dfs` |
| GRF-G06U | GRF-G06D | `neighbors` |
| GRF-G07U | GRF-G07D | `size()` |
| GRF-G08U | GRF-G08D | `empty()` |
| GRF-G09U | GRF-G09D | `clear()` |
| GRF-G10U | GRF-G10D | `enable_thread_safety()` |
| GRF-G11U | GRF-G11D | `is_thread_safe()` |
| GRF-G12U | GRF-G12D | `lock(&acquired)` |

## Lifecycle transitions

| ID | Expected result |
|---|---|
| GRF-L01 | A second initialize on I aborts. |
| GRF-L02 | Destroy on U succeeds and the same owner remains eligible for initialization. |
| GRF-L03 | Repeated destroy on D succeeds without another free. |
| GRF-L04 | Same-owner initialization after destroy of a populated graph starts empty. |
| GRF-L05 | Exact initial node-array allocation failure returns `FT_ERR_NO_MEMORY` and leaves usable destroyed diagnostic access. |
| GRF-L06 | Retrying configured initialization on the same owner after allocation failure yields I empty. |
| GRF-L07 | Zero-capacity initialization makes no node-array allocation. |
| GRF-L08 | Explicit destroy releases each tracked vertex and all adjacency arrays and node storage. |
| GRF-L09 | Destructor on I releases the vertices and adjacency storage still present. |
| GRF-L10 | Destructor on D does not release previously destroyed storage again. |
| GRF-L11 | Destructor on U completes normally and preserves a same-specialization peer's prior diagnostic. |
| GRF-L12 | Move from a distinct U source aborts. |
| GRF-L13 | I self-move preserves vertex payloads and edges. |
| GRF-L14 | D self-move succeeds and preserves valid destroyed diagnostic access. |
| GRF-L15 | Move from D to U makes the destination D. Immediate diagnostic access distinguishes D from U. |
| GRF-L16 | Move from D to populated I destroys the old vertices and adjacency storage and leaves the destination D. |
| GRF-L17 | Move from populated I to D transfers original vertex allocations and edges. |
| GRF-L18 | Move from populated I into populated I releases the former destination vertices and adjacency arrays exactly once. |
| GRF-L19 | Disable thread safety on U returns `FT_ERR_INVALID_STATE`. |
| GRF-L20 | Disable thread safety on D without a mutex returns success. |

## Graph operations and failures

| ID | Expected result |
|---|---|
| GRF-O01 | BFS on I empty returns `FT_ERR_NOT_FOUND` without attempting allocation or calling the visitor. |
| GRF-O02 | DFS on I empty returns `FT_ERR_NOT_FOUND` without attempting allocation or calling the visitor. |
| GRF-O03 | BFS with start equal to the vertex count rejects the index without invoking the visitor. |
| GRF-O04 | DFS with start equal to the vertex count rejects the index without invoking the visitor. |
| GRF-O05 | Invalid edge source returns `FT_ERR_NOT_FOUND` without changing existing adjacency. |
| GRF-O06 | Invalid edge destination returns `FT_ERR_NOT_FOUND` without changing existing adjacency. |
| GRF-O07 | BFS invokes the visitor only once per reachable vertex when adjacency contains duplicate edges. |
| GRF-O08 | Neighbors of a valid isolated vertex preserve an existing caller output prefix. |
| GRF-O09 | Missing neighbor index in a populated graph preserves an existing caller output prefix. |
| GRF-O10 | Exact node-array growth failure in lvalue add preserves existing vertices and edges. |
| GRF-O11 | Exact node-array growth failure in rvalue add leaves the input unmoved. |
| GRF-O12 | Vertex storage allocation failure after successful node-array growth in lvalue add consumes no vertex index and preserves existing adjacency. |
| GRF-O13 | Vertex storage allocation failure after successful node-array growth in rvalue add consumes no vertex index and leaves the input unmoved. |
| GRF-O14 | Retrying vertex insertion after value allocation failure commits the original next vertex index. |
| GRF-O15 | First adjacency allocation failure adds no edge. |
| GRF-O16 | Adjacency growth failure retains all earlier edges in order. |
| GRF-O17 | Retrying failed adjacency growth appends the requested edge once. |
| GRF-O18 | Exact BFS work allocation failure produces no visitor calls or live work allocation and leaves the graph intact. |
| GRF-O19 | Exact DFS work allocation failure produces no visitor calls or live work allocation and leaves the graph intact. |
| GRF-O20 | Clear frees payloads and adjacency storage but retains the node array for later insertion. |
| GRF-O21 | Lvalue add-vertex lock failure performs no allocation or insertion. |
| GRF-O22 | Rvalue add-vertex lock failure leaves the input unmoved. |
| GRF-O23 | Add-edge lock failure preserves adjacency. |
| GRF-O24 | BFS lock failure publishes the injected status without visiting any vertex. |
| GRF-O25 | DFS lock failure publishes the injected status without visiting any vertex. |
| GRF-O26 | Neighbors lock failure leaves caller output untouched. |
| GRF-O27 | Size lock failure returns zero and publishes the injected status. Seed a populated graph. |
| GRF-O28 | Empty lock failure returns true and publishes the injected status. Seed a populated graph. |
| GRF-O29 | Clear lock failure preserves vertices and adjacency. |
| GRF-O30 | Public lock failure reports the injected status and clears the acquired flag. |
| GRF-O31 | Exact mutex wrapper allocation failure leaves thread safety disabled and existing graph data usable. |
| GRF-O32 | Repeated enable on an enabled graph makes no new mutex allocation. |

Use an observer with scoped failure injection. With initial capacity one and one existing vertex, the first allocation in a new insertion grows the node array and the second allocates the vertex value. Verify exact attempts and check that later successful insertion uses the previously unconsumed index. A successful node-array growth can remain allocated even when the vertex allocation fails. Assert the live allocation set accordingly. Each source vertex starts with edge capacity zero and the first edge fills capacity one. For adjacency growth, seed one edge and observe the second add independently. Each traversal uses one combined temporary allocation after start validation. Keep callbacks allocation-free and observe their invocation count. For lock failures install the mutex and seed the graph before injection. Capture the diagnostic, reset the override and then inspect preserved data.

## Existing evidence and fixture improvements

- The registered traversal bodies exercise ordered BFS and DFS across cycles, and dense DFS with duplicate edges and self-loops. The neighbors growth body explicitly asserts that duplicate adjacency entries are retained in insertion order. GRF-O07 checks the distinct BFS visitation count when duplicates are present. The dense test asserts arithmetic rejection for an oversized configured node count. GRF-S01 strengthens it with zero allocator attempts and valid D diagnostics.
- The dedicated neighbors error body covers a missing vertex in an empty graph. The neighbors allocation test checks caller prefix retention and successful retry, with the forced allocation in the output vector. GRF-F01 records replacing the broad limit with exact append growth evidence. The Dijkstra allocation test exercises a different routine and does not establish BFS or DFS work allocation failure.
- The two main move tests cover mutex transfer into U and into populated I, source reinitialization and adjacency queries. In the populated-destination test both graphs have the same topology, so GRF-S02 strengthens it with distinguishable source and destination adjacency. GRF-L18 independently verifies ownership cleanup. Diagnostics tests cover both U aborts and valid D query access.

## Source decisions and fixture needs

- GRF-H01 tracks U self-move. The implementation returns success before validating source state.
- GRF-H02 and GRF-H03 track I-source and D-source diagnostic propagation. Move currently replaces the diagnostic with success.
- GRF-H04 and GRF-H05 track `unlock(false)` in U and D. Resolve inactive-state guarding versus existing cleanup semantics.
- GRF-H06 tracks native recursive mutex setup failure after successful wrapper allocation. Establish a separate failure fixture.
- GRF-H07 tracks busy disable, which detaches and deletes the mutex wrapper despite an unsuccessful destroy.
- GRF-H08 tracks old-destination destroy failure during explicit move once the busy ownership path is safe.
- GRF-H09 tracks a null acquire output to public lock when a mutex is installed. Establish the output and ownership contract.
- GRF-H10 and GRF-H11 track vertex copy and move construction exceptions after successful value allocation. Construction occurs before the node is published and while the mutex is held. Establish cleanup of the staged allocation and lock before adding regressions.
- GRF-H12 and GRF-H13 track throwing visitors in BFS and DFS. Resolve exception support and the required work allocation and lock cleanup.
- GRF-H14 tracks mutation of graph topology by a visitor. Resolve the traversal snapshot and reentrancy contract before specifying a regression.
- GRF-H15 and GRF-H16 track the BFS and DFS work-size arithmetic limits. The public API requires allocated vertices to reach the traversal helper. Identify a bounded seam to exercise each arithmetic branch.

The 76 accepted cases comprise 44 lifecycle and 32 ordinary cases. Two strengthening tasks, one fixture repair, and 16 source or fixture decisions are tracked separately. TPL-L29 maps to the lifecycle and insertion cases. TPL-O15 maps to boundary, adjacency, traversal and work-size cases.
