# Game world composition and lifecycle failure stages

These cases cover the world owner, while component ledgers cover isolated owners. The first scheduler object allocation failure remains GAME-CORE-W27. Default vendor profile and upgrade initialization do not allocate by themselves. Do not equate an object allocation failure with an inner initializer failure.

For each initialization fault, observe the exact selected acquisition, confirm the prior acquisitions succeeded, and check the returned first error, D state, and absence of retained resource ownership. Restore fault injection before assertions or cleanup and verify initialization of the same object succeeds on retry. Neutralize errors after test observations.

| ID | Boundary | Exact site | Required assertion |
|---|---|---|---|
| GWO-01 | `game_world::initialize` | registry object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. |
| GWO-02 | `game_world::initialize` | replay session object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. |
| GWO-03 | `game_world::initialize` | economy table object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. |
| GWO-04 | `game_world::initialize` | crafting object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. |
| GWO-05 | `game_world::initialize` | dialogue table object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. |
| GWO-06 | `game_world::initialize` | world region object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. |
| GWO-07 | `game_world::initialize` | quest object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. |
| GWO-08 | `game_world::initialize` | vendor profile object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. |
| GWO-09 | `game_world::initialize` | upgrade object allocation | Permit earlier acquisitions, fail only this owner allocation, and verify all acquired objects are released. |
| GWO-10 | `game_world::initialize` | scheduler shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. |
| GWO-11 | `game_world::initialize` | registry shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. |
| GWO-12 | `game_world::initialize` | replay session shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. |
| GWO-13 | `game_world::initialize` | economy table shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. |
| GWO-14 | `game_world::initialize` | crafting shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. |
| GWO-15 | `game_world::initialize` | dialogue table shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. |
| GWO-16 | `game_world::initialize` | world region shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. |
| GWO-17 | `game_world::initialize` | quest shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. |
| GWO-18 | `game_world::initialize` | vendor profile shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. |
| GWO-19 | `game_world::initialize` | upgrade shared control block allocation | Allow the owner object to be allocated, then fail its shared bookkeeping. Verify that object and every other acquired owner are released. |
| GWO-20 | `game_world::initialize` | economy table price map allocation inside child initialization | Allow all world-level object and control blocks. Fail the exact child allocation and verify destruction of every previously initialized component and all remaining control blocks. |
| GWO-21 | `game_world::initialize` | crafting recipe map allocation inside child initialization | Allow all world-level object and control blocks. Fail the exact child allocation and verify destruction of every previously initialized component and all remaining control blocks. |
| GWO-22 | `game_world::initialize` | dialogue table lines map allocation inside child initialization | Allow all world-level object and control blocks. Fail the exact child allocation and verify destruction of every previously initialized component and all remaining control blocks. |
| GWO-23 | `game_world::initialize` | world registry region map allocation inside child initialization | Allow all world-level object and control blocks. Fail the exact child allocation and verify destruction of every previously initialized component and all remaining control blocks. |
| GWO-24 | `game_world::initialize` | world registry world-to-region map allocation inside child initialization | Allow all world-level object and control blocks. Fail the exact child allocation and verify destruction of every previously initialized component and all remaining control blocks. |
| GWO-25 | `game_world::move` | source scheduler shared handle lock fails | With only the source scheduler handle mutex enabled, observe its failed transfer and require source ownership intact, destination D, and the exact error. |
| GWO-26 | `game_world::move` | source quest shared handle lock fails | Enable only the later source quest handle mutex. Observe earlier transfer staging, then deny this lock and require no ownership lost from any source component. |
| GWO-27 | `game_world::default constructor` | sibling has an existing thread-local diagnostic | Trigger the ordinary initialized-world null-event rejection, default-construct a sibling and verify the prior error remains visible. |

The current world move uses unchecked shared-handle assignments and then clears all source handles, even if a component assignment fails. The move tests require staged ownership and site-specific failure evidence. Restrict each lock selector to the designated source handle. Other active shared handles use no mutex so that an earlier lock does not consume the failure. No tests are proposed for an arbitrary cross-thread destroy of a locked owner.

**Count.** 27 distinct lifecycle and resource ownership cases. No prior registrations replaced or corrected.
