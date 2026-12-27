# Game world composition and lifecycle failure stages

**Implemented 27/27**  World acquisition, transfer and sibling diagnostics passed. [Evidence](game_spatial_inventory_regression_batch.md)
These cases cover the world owner, while component ledgers cover isolated owners. The first scheduler object allocation failure remains GAME-CORE-W27. Default vendor profile and upgrade initialization do not allocate by themselves. Do not equate an object allocation failure with an inner initializer failure.

For each initialization fault, observe the exact selected acquisition, confirm the prior acquisitions succeeded, and check the returned first error, D state, and absence of retained resource ownership. Restore fault injection before assertions or cleanup and verify initialization of the same object succeeds on retry. Neutralize errors after test observations.

| ID | Boundary | Exact site | Required assertion | Status |
|---|---|---|---|---|
| GWO-01 | `game_world::initialize` | registry object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. | IMPLEMENTED |
| GWO-02 | `game_world::initialize` | replay session object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. | IMPLEMENTED |
| GWO-03 | `game_world::initialize` | economy table object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. | IMPLEMENTED |
| GWO-04 | `game_world::initialize` | crafting object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. | IMPLEMENTED |
| GWO-05 | `game_world::initialize` | dialogue table object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. | IMPLEMENTED |
| GWO-06 | `game_world::initialize` | world region object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. | IMPLEMENTED |
| GWO-07 | `game_world::initialize` | quest object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. | IMPLEMENTED |
| GWO-08 | `game_world::initialize` | vendor profile object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. | IMPLEMENTED |
| GWO-09 | `game_world::initialize` | upgrade object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. | IMPLEMENTED |
| GWO-10 | `game_world::initialize` | scheduler shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. | IMPLEMENTED |
| GWO-11 | `game_world::initialize` | registry shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. | IMPLEMENTED |
| GWO-12 | `game_world::initialize` | replay session shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. | IMPLEMENTED |
| GWO-13 | `game_world::initialize` | economy table shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. | IMPLEMENTED |
| GWO-14 | `game_world::initialize` | crafting shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. | IMPLEMENTED |
| GWO-15 | `game_world::initialize` | dialogue table shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. | IMPLEMENTED |
| GWO-16 | `game_world::initialize` | world region shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. | IMPLEMENTED |
| GWO-17 | `game_world::initialize` | quest shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. | IMPLEMENTED |
| GWO-18 | `game_world::initialize` | vendor profile shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. | IMPLEMENTED |
| GWO-19 | `game_world::initialize` | upgrade shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. | IMPLEMENTED |
| GWO-20 | `game_world::initialize` | economy table price map allocation inside child initialization | Allow all world-level object and control blocks. Fail the exact child allocation and verify destruction of every previously initialized component and all remaining control blocks. | IMPLEMENTED |
| GWO-21 | `game_world::initialize` | crafting recipe map allocation inside child initialization | Allow all world-level object and control blocks. Fail the exact child allocation and verify destruction of every previously initialized component and all remaining control blocks. | IMPLEMENTED |
| GWO-22 | `game_world::initialize` | dialogue table lines map allocation inside child initialization | Allow all world-level object and control blocks. Fail the exact child allocation and verify destruction of every previously initialized component and all remaining control blocks. | IMPLEMENTED |
| GWO-23 | `game_world::initialize` | world registry region map allocation inside child initialization | Allow all world-level object and control blocks. Fail the exact child allocation and verify destruction of every previously initialized component and all remaining control blocks. | IMPLEMENTED |
| GWO-24 | `game_world::initialize` | world registry world-to-region map allocation inside child initialization | Allow all world-level object and control blocks. Fail the exact child allocation and verify destruction of every previously initialized component and all remaining control blocks. | IMPLEMENTED |
| GWO-25 | `game_world::move` | source scheduler shared handle lock fails | With only the source scheduler handle mutex enabled, observe its failed transfer and require source ownership intact, destination D, and the exact error. | IMPLEMENTED |
| GWO-26 | `game_world::move` | source quest shared handle lock fails | Enable only the later source quest handle mutex. Observe earlier transfer staging, then deny this lock and require no ownership lost from any source component. | IMPLEMENTED |
| GWO-27 | `game_world::default constructor` | sibling has an existing thread-local diagnostic | Trigger the ordinary initialized-world null-event rejection, default-construct a sibling and verify the prior error remains visible. | IMPLEMENTED |

The move now retains each shared handle before clearing the source. A failed transfer releases only the staged references. Each lock test enables one source mutex and checks all ten components before retry.

**Count.** 27 distinct lifecycle and resource ownership cases. No prior registrations replaced or corrected.
