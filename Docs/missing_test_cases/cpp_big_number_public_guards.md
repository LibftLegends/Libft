# Big Number public receiver and operand guards

Windows verification on 2026-12-19 covered 72 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#cpp_big_number_public_guards-72) lists their IDs and registrations and supersedes their original missing labels below.

Static Windows inventory of real-object lifecycle guards on public Big Number methods and operators. This is additive to [`cpp_big_number.md`](cpp_big_number.md), [`cpp_big_number_serialization_followup.md`](cpp_big_number_serialization_followup.md), [`cpp_big_number_formatting_followup.md`](cpp_big_number_formatting_followup.md), and [`cpp_big_number_owner_followup.md`](cpp_big_number_owner_followup.md). Arithmetic allocation cases are in the [arithmetic follow-up](cpp_big_number_arithmetic_followup.md).

## Fixture rules and evidence

Use only normally constructed `ft_big_number` instances. For UNINITIALISED, leave a local default-constructed receiver untouched. For DESTROYED, call `initialize()` then `destroy()` and pass that still-live local by reference. Each abort is its own callback passed to `test_expect_sigabrt_signal` (or its existing initialized-object variant); keep owning locals in the enclosing `FT_TEST` so Windows longjmp does not skip callback-local destructors. Operand cases should initialize all non-target operands to valid values. For a method with more than one guarded operand, test each named operand position separately with the others active.

Existing `test_big_number_data_access_aborts_when_uninitialised` in `test_big_number_errno.cpp` has four generic-helper callbacks for assign, append, c_str, and size on unconstructed raw storage. `raw_storage_remaining_evidence_index.md` already lists those four callback fixture repairs. They are **not** real-receiver coverage and are not repeated/countable cases below. Repair that one existing registration separately; do not treat it as a new API case. Existing real receiver bodies cover UNINITIALISED/destroyed `get_error`/`get_error_str` abort behavior (with destroyed `get_error` valid), and basic lifecycle state checks.

All rows below specify one independent guard location and proposed test body. A source guard shared by multiple overloads/operators is still distinct per public entry point. Unless otherwise stated, expected behavior is `SIGABRT` before ordinary operation, matching the `errno_abort_if_uninitialised_or_destroyed` call in the named public method.

## Mutators and accessors

| ID | Public entry / guarded state | Exact proposed FT_TEST body and current evidence |
|---|---|---|
| BNG-84 | `assign(const char*)`, DESTROYED receiver | Initialize and destroy the number before calling `value.assign("1")` in the abort callback. |
| BNG-02 | `assign_base(const char*, int32_t)`, UNINITIALISED receiver | Default local; callback `value.assign_base("1", 10)` aborts. No real-receiver guard case. |
| BNG-03 | `assign_base`, DESTROYED receiver | Initialize/destroy local; callback `value.assign_base("1", 10)` aborts. Distinct from uninitialized guard. |
| BNG-04 | `append_digit(char)`, UNINITIALISED receiver | Default local; callback `value.append_digit('1')` aborts. No existing public guard test. |
| BNG-05 | `append_digit`, DESTROYED receiver | Initialize/destroy local; callback `value.append_digit('1')` aborts. |
| BNG-06 | `append(const char*)`, DESTROYED receiver | Initialize/destroy local; callback `value.append("1")` aborts. The raw-storage append case is only the already-indexed fixture repair. |
| BNG-07 | `append_unsigned(uint64_t)`, UNINITIALISED receiver | Default local; callback `value.append_unsigned(1U)` aborts. |
| BNG-08 | `append_unsigned`, DESTROYED receiver | Initialize/destroy local; callback `value.append_unsigned(1U)` aborts. |
| BNG-09 | `trim_leading_zeros()`, UNINITIALISED receiver | Default local; callback `value.trim_leading_zeros()` aborts. |
| BNG-10 | `trim_leading_zeros()`, DESTROYED receiver | Initialize/destroy local; callback `value.trim_leading_zeros()` aborts. |
| BNG-11 | `reduce_to(ft_size_t)`, UNINITIALISED receiver | Default local; callback `value.reduce_to(0U)` aborts. |
| BNG-12 | `reduce_to`, DESTROYED receiver | Initialize/destroy local; callback `value.reduce_to(0U)` aborts. |
| BNG-13 | `clear()`, UNINITIALISED receiver | Default local; callback `value.clear()` aborts. |
| BNG-14 | `clear()`, DESTROYED receiver | Initialize/destroy local; callback `value.clear()` aborts. |
| BNG-17 | `empty()`, UNINITIALISED receiver | Default local; callback `(void)value.empty()` aborts. |
| BNG-19 | `is_negative()`, UNINITIALISED receiver | Default local; callback `(void)value.is_negative()` aborts. |
| BNG-21 | `is_positive()`, UNINITIALISED receiver | Default local; callback `(void)value.is_positive()` aborts. |
| BNG-23 | `to_string_base(int32_t)`, UNINITIALISED receiver | Default local; callback `value.to_string_base(10)` aborts. The no-abort allocator result is irrelevant because guard precedes formatting. |
| BNG-24 | `to_string_base`, DESTROYED receiver | Initialize/destroy local; callback `value.to_string_base(10)` aborts. |
| BNG-25 | `enable_thread_safety()`, UNINITIALISED receiver | Default local; callback `value.enable_thread_safety()` aborts. Existing mutex tests only cover initialized receivers. |
| BNG-27 | `disable_thread_safety()`, UNINITIALISED receiver | Default local; callback `value.disable_thread_safety()` aborts. |
| BNG-29 | `is_thread_safe()`, UNINITIALISED receiver | Default local; callback `(void)value.is_thread_safe()` aborts. |

The existing raw-storage callbacks need real default-constructed fixtures. Those repairs retain their existing accounting.

## Arithmetic, comparison, and power operators

The operator guards reject both `this` and the explicitly named right operand before doing arithmetic/comparison. Current arithmetic tests assert numeric values, allocation diagnostics, lock failures, and retry behavior for active operands; none is a real-object UNINITIALISED/DESTROYED guard invocation. Comparison tests cover active first/second lock failure and aliases, not lifecycle state. Add a dedicated FT_TEST for each row below, with the indicated slot as the sole inactive object and all other operands initialized to ordinary values.

| ID | Public operator / operand slot | Exact test body |
|---|---|---|
| BNG-31 | `+`, left receiver UNINITIALISED | `(void)(left + right)` aborts. |
| BNG-32 | `+`, left receiver DESTROYED | `(void)(left + right)` aborts. |
| BNG-33 | `+`, right operand UNINITIALISED | `(void)(left + right)` aborts. |
| BNG-34 | `+`, right operand DESTROYED | `(void)(left + right)` aborts. |
| BNG-35 | `-`, left receiver UNINITIALISED | `(void)(left - right)` aborts. |
| BNG-36 | `-`, left receiver DESTROYED | `(void)(left - right)` aborts. |
| BNG-37 | `-`, right operand UNINITIALISED | `(void)(left - right)` aborts. |
| BNG-38 | `-`, right operand DESTROYED | `(void)(left - right)` aborts. |
| BNG-39 | `*`, left receiver UNINITIALISED | `(void)(left * right)` aborts. |
| BNG-40 | `*`, left receiver DESTROYED | `(void)(left * right)` aborts. |
| BNG-41 | `*`, right operand UNINITIALISED | `(void)(left * right)` aborts. |
| BNG-42 | `*`, right operand DESTROYED | `(void)(left * right)` aborts. |
| BNG-43 | `/`, left receiver UNINITIALISED | `(void)(left / right)` aborts. |
| BNG-44 | `/`, left receiver DESTROYED | `(void)(left / right)` aborts. |
| BNG-45 | `/`, divisor UNINITIALISED | `(void)(left / right)` aborts. |
| BNG-46 | `/`, divisor DESTROYED | `(void)(left / right)` aborts. |
| BNG-47 | `%`, left receiver UNINITIALISED | `(void)(left % right)` aborts. |
| BNG-48 | `%`, left receiver DESTROYED | `(void)(left % right)` aborts. |
| BNG-49 | `%`, divisor UNINITIALISED | `(void)(left % right)` aborts. |
| BNG-50 | `%`, divisor DESTROYED | `(void)(left % right)` aborts. |
| BNG-51 | `==`, left receiver UNINITIALISED | `(void)(left == right)` aborts. |
| BNG-52 | `==`, left receiver DESTROYED | `(void)(left == right)` aborts. |
| BNG-53 | `==`, right operand UNINITIALISED | `(void)(left == right)` aborts. |
| BNG-54 | `==`, right operand DESTROYED | `(void)(left == right)` aborts. |
| BNG-55 | `!=`, left receiver UNINITIALISED | `(void)(left != right)` aborts. |
| BNG-56 | `!=`, left receiver DESTROYED | `(void)(left != right)` aborts. |
| BNG-57 | `!=`, right operand UNINITIALISED | `(void)(left != right)` aborts. |
| BNG-58 | `!=`, right operand DESTROYED | `(void)(left != right)` aborts. |
| BNG-59 | `<`, left receiver UNINITIALISED | `(void)(left < right)` aborts. |
| BNG-60 | `<`, left receiver DESTROYED | `(void)(left < right)` aborts. |
| BNG-61 | `<`, right operand UNINITIALISED | `(void)(left < right)` aborts. |
| BNG-62 | `<`, right operand DESTROYED | `(void)(left < right)` aborts. |
| BNG-63 | `<=`, left receiver UNINITIALISED | `(void)(left <= right)` aborts. |
| BNG-64 | `<=`, left receiver DESTROYED | `(void)(left <= right)` aborts. |
| BNG-65 | `<=`, right operand UNINITIALISED | `(void)(left <= right)` aborts. |
| BNG-66 | `<=`, right operand DESTROYED | `(void)(left <= right)` aborts. |
| BNG-67 | `>`, left receiver UNINITIALISED | `(void)(left > right)` aborts. |
| BNG-68 | `>`, left receiver DESTROYED | `(void)(left > right)` aborts. |
| BNG-69 | `>`, right operand UNINITIALISED | `(void)(left > right)` aborts. |
| BNG-70 | `>`, right operand DESTROYED | `(void)(left > right)` aborts. |
| BNG-71 | `>=`, left receiver UNINITIALISED | `(void)(left >= right)` aborts. |
| BNG-72 | `>=`, left receiver DESTROYED | `(void)(left >= right)` aborts. |
| BNG-73 | `>=`, right operand UNINITIALISED | `(void)(left >= right)` aborts. |
| BNG-74 | `>=`, right operand DESTROYED | `(void)(left >= right)` aborts. |

Register each row as its own test. For Windows safety, callbacks should use pointers/references to FT_TEST-owned locals and contain no nontrivial local objects. The abort helper must restore/reset any global callback pointer in its enclosing test after each expected abort.

## `mod_pow` guarded operands

`mod_pow` explicitly validates base (`this`), exponent, then modulus, before result allocation. Existing `test_big_number_modular_exponentiation`, `test_big_number_mod_pow_large_exponent_and_allocation_retry`, and `test_big_number_mod_pow_checks_domain_before_allocating_operand_copies` exercise only initialized receivers. Each of the six operand/state cases needs a dedicated callback with remaining two numbers valid and initialized; a destroyed operand is a constructed object explicitly initialized and destroyed before invocation.

| ID | Operand / state | Exact callback call |
|---|---|---|
| BNG-75 | base receiver UNINITIALISED | `base.mod_pow(exponent, modulus)` |
| BNG-76 | base receiver DESTROYED | `base.mod_pow(exponent, modulus)` |
| BNG-77 | exponent UNINITIALISED | `base.mod_pow(exponent, modulus)` |
| BNG-78 | exponent DESTROYED | `base.mod_pow(exponent, modulus)` |
| BNG-79 | modulus UNINITIALISED | `base.mod_pow(exponent, modulus)` |
| BNG-80 | modulus DESTROYED | `base.mod_pow(exponent, modulus)` |

Each callback must be observed aborting; do not assert result allocation, diagnostic, or domain errors because operand guards precede those paths.

## Boundary and scope

- The 72 missing cases are independent lifecycle registrations. The reconciled rows below retain existing accounting.
- Assignment operators and copy/move initialize lifecycle/source guards are already atomized in the BN-L rows in `cpp_big_number.md`; this note does not duplicate them. Proxy-class continuation operators are not included because they are a different receiver type and their source contract/status is not part of this bounded public ft_big_number guard slice.
- Lock-failure fallbacks for accessors and relation operators are separately recorded as BN-O14a–e and BN-O18/O19. They are not lifecycle-state checks and are not re-counted here.
- Formatting serialization helper cases remain BN-S01/S02 and BN-F01–F06; this inventory only covers the `ft_big_number::to_string_base` receiver-state guard.

## Reconciled cases

| Earlier proposed ID | Operation and state | Existing accounting |
|---|---|---|
| BNG-01 | `assign(const char*)`, UNINITIALISED receiver | existing raw-storage fixture repair |
| BNG-81 | `append(const char*)`, UNINITIALISED receiver | existing raw-storage fixture repair |
| BNG-15 | `c_str()`, DESTROYED receiver | covered by the destroyed c_str callback |
| BNG-82 | `c_str()`, UNINITIALISED receiver | existing raw-storage fixture repair |
| BNG-16 | `size()`, DESTROYED receiver | BN-O13a |
| BNG-83 | `size()`, UNINITIALISED receiver | existing raw-storage fixture repair |
| BNG-18 | `empty()`, DESTROYED receiver | BN-O13b |
| BNG-20 | `is_negative()`, DESTROYED receiver | BN-O13c |
| BNG-22 | `is_positive()`, DESTROYED receiver | BN-O13d |
| BNG-26 | `enable_thread_safety()`, DESTROYED receiver | BN-O30 |
| BNG-28 | `disable_thread_safety()`, DESTROYED receiver | BN-O31 |
| BNG-30 | `is_thread_safe()`, DESTROYED receiver | BN-O32 |
