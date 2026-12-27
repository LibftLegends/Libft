# Thread owner start and synchronized transfer follow-up

[Threading thread start and transfer draft registrations](threading_thread_transfer_drafts.md) are awaiting compilation and execution. The original audit follows.

The [owner's constructor](../../Modules/Threading/thread.hpp) publishes a worker only after allocating its payload, ownership control block, callable and handoff capsule. The [owner implementation](../../Modules/Threading/threading_thread.cpp) maps native join and detach results and optionally transfers a dynamically allocated state mutex. [Current thread owner tests](../../Test/Test/test_pthread_thread_thread_safety.cpp) cover ordinary lock and join. [Existing cases](thread_owner_barrier_cancel.md) already cover initial payload denial, unsynchronized moves and rejected lock acquisitions. Each row below specifies one further registration.

Use the scoped CMA controller with an allocation-free callable probe and verify the denied call index and requested allocation. For a known nonzero native return, use a test-build seam at the thread owner's actual `pt_thread_*` delegation, record the operation and selected handle, and restore the seam before real cleanup. Worker gates and capture probes outlive all wrappers. The full fixture must provide bounded cleanup when a guard lock is unexpectedly retained.

| ID | Independent case and expected result |
|---|---|
| TH-OW-01 | Deny the second ordinary startup allocation, after the successful raw payload allocation and during construction of its `std::shared_ptr` ownership control block. Require the same inert wrapper and no callable start as the existing first-stage allocation case. C++ unwinding must release the raw payload exactly once. The current constructor lets `std::bad_alloc` escape at this stage while its other allocation branches leave a nonjoinable wrapper. |
| TH-OW-02 | Deny the wrapped callable allocation after the payload and control block succeed. Require an inert wrapper and no live payload allocations before resetting the controller. |
| TH-OW-03 | Let the callable allocate, then deny the handoff capsule allocation. Require an inert wrapper, no worker creation and exact cleanup of payload, control block and stored callable. |
| TH-OW-04 | Let all startup allocations succeed, then return an ordinary recoverable create error from the exact `pt_thread_create` call. Require an inert wrapper and release of the previously constructed handoff capsule and every remaining payload allocation. |
| TH-OW-05 | Inject a failed native join without consuming the thread handle. Require unchanged joinability and payload, followed by one successful real join on retry. |
| TH-OW-06 | Inject a failed native detach without consuming the thread handle. Require unchanged joinability and payload, followed by successful real cleanup. |
| TH-OW-07 | Move-construct from a live thread owner with safety enabled. Require original state mutex identity in the new owner and no mutex remaining in the source. Before any method can reacquire it, check the transferred mutex carries no lock from the move operation. Current source clears the source pointer before attempting unlock through it. |
| TH-OW-08 | Move-assign from a synchronized live source into an idle unsynchronized receiver. Require preserved worker ownership, transfer of the source mutex and release of its move-time acquisition. |
| TH-OW-09 | Move-assign from a live unsynchronized source into an idle synchronized receiver. Require the replaced mutex is released before destruction and is disposed once. Successful join must remain possible on the destination. |
| TH-OW-10 | Move-assign between two synchronized live owners with distinct state mutexes. Require the replaced destination mutex is released before disposal, the transferred mutex has no move-time acquisition left, and the original workers each finish once. |
| TH-OW-11 | Return an ordinary recoverable error from the destination's detach attempt during move assignment over a live worker. Require both owners keep their original native handles and payloads so each can be joined once. The current move assignment ignores the failed detach and overwrites the destination handle. |

TH-OW-01 selects a consistent allocation-failure outcome for the constructor. Preserve the existing no-worker result in all constructor allocation failure cases. Keep terminal ESRCH/EINVAL return behavior and errors from PThread's post-join tracking cleanup separate until fixtures clearly establish whether the native thread handle was consumed.

**Count.** 11 lifecycle or ownership cases. Native Windows execution and the narrow thread-operation failure seam are pending.
