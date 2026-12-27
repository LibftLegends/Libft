# Storage replication and counter transactions tests awaiting verification

15 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

Includes T4 from the baseline. Registration rollback probes keep callback contexts alive through retry.

| Checklist | Registration |
| --- | --- |
| [STO-T4](storage.md) | [test_storage_counter_format_rollback](../../Test/Test/test_storage_listener_transactions.cpp) |
| [STO-X01](storage_transaction_followup.md) | [test_storage_apply_vector_lock](../../Test/Test/test_storage_listener_transactions.cpp) |
| [STO-X02](storage_transaction_followup.md) | [test_storage_apply_store_lock](../../Test/Test/test_storage_listener_transactions.cpp) |
| [STO-X03](storage_transaction_followup.md) | [test_storage_apply_clock](../../Test/Test/test_storage_listener_transactions.cpp) |
| [STO-X08](storage_transaction_followup.md) | [test_storage_matched_cas_allocation](../../Test/Test/test_storage_listener_transactions.cpp) |
| [STO-X09](storage_transaction_followup.md) | [test_storage_zero_counters](../../Test/Test/test_storage_listener_transactions.cpp) |
| [STO-X10](storage_transaction_followup.md) | [test_storage_increment_invalid_10](../../Test/Test/test_storage_listener_transactions.cpp) |
| [STO-X11](storage_transaction_followup.md) | [test_storage_increment_invalid_11](../../Test/Test/test_storage_listener_transactions.cpp) |
| [STO-X12](storage_transaction_followup.md) | [test_storage_middle_listener_fails](../../Test/Test/test_storage_listener_transactions.cpp) |
| [STO-X15](storage_transaction_followup.md) | [test_storage_register_null](../../Test/Test/test_storage_listener_transactions.cpp) |
| [STO-X16](storage_transaction_followup.md) | [test_storage_register_lock](../../Test/Test/test_storage_listener_transactions.cpp) |
| [STO-X17](storage_transaction_followup.md) | [test_storage_register_growth](../../Test/Test/test_storage_listener_transactions.cpp) |
| [STO-X18](storage_transaction_followup.md) | [test_storage_unregister_lock](../../Test/Test/test_storage_listener_transactions.cpp) |
| [STO-X19](storage_transaction_followup.md) | [test_storage_unregister_unknown](../../Test/Test/test_storage_listener_transactions.cpp) |
| [STO-X20](storage_transaction_followup.md) | [test_storage_initial_snapshot_rollback](../../Test/Test/test_storage_listener_transactions.cpp) |
