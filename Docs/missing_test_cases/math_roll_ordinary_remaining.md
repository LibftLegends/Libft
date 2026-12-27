# Math roll parser: ordinary cases still missing

[Math roll expressions and helpers draft registrations](math_roll_boundaries_drafts.md) are awaiting compilation and execution. The original audit follows.

Static inventory only. Inspected the Math roll/evaluator sources, the Math README and `Libft/AGENTS.md`, plus every currently registered `FT_TEST` body in `test_math_roll.cpp`, `test_math_eval.cpp`, `test_math_roll_validate.cpp`, `test_math_roll_validate_utils.cpp`, and `test_math_roll_utilities.cpp`. Native Windows source inspection; no builds or tests were run and no source/test files were changed.

## Existing registered coverage

- `test_math_roll.cpp`: null and empty input, invalid character, unbalanced parentheses, divide by zero, arithmetic overflow, nested expression, precedence, negative numbers, `2d6` range, long expression; numeric limits/precedence; selected malformed grammar and `math_eval` dice rejection; eval allocation cap and 1024-level parentheses; deterministic seeded sibling-group order; dice arithmetic/overflow and many nested dice groups.
- `test_math_eval.cpp`: `1+2`, `2*(3+4)`, and rejection of `1d6`.
- `test_math_roll_validate.cpp`: only punctuation rejection (`!2+3`).
- `test_math_roll_validate_utils.cpp`: `math_roll_check_number_next` digit/signed-digit/invalid/missing-digit; `math_roll_check_number_previous` digit/non-digit; supported/rejected `math_roll_check_character` values.
- `test_math_roll_utilities.cpp`: signed/unsigned complete number, invalid suffix, sign-only; previous/next numeric conversions, one unary-negative conversion, one conversion overflow each; integer formatting; legacy `math_free_parse` freeing.

The `math.md` ledger excludes roll/parser coverage as a shared scope, saying core grammar, precedence and validation are covered. That characterization is directionally right, but it does not enumerate a roll-specific ledger. The cases below fill distinct ordinary input and validation gaps without duplicating existing registrations.

## Counted missing cases

Each row is one independently registered test. For rejection rows, assert `math_roll(fixture) == nullptr` (or `math_eval` when explicitly named). For success rows, release the returned `int32_t *` with `cma_free` after checking the value/range.

| ID | Status | One-test behavior and exact fixture | Source-backed reason / non-duplication |
|---|---|---|---|
| MROLL-01 | MISSING | `math_roll("+7")` succeeds with `7`. | The public roll function delegates a no-dice expression to `math_eval`, whose optional unary sign accepts plus. |
| MROLL-02 | MISSING | `math_roll("d6")` succeeds with a result in `[1, 6]`. | `math_check_dice` explicitly allows `d` at index zero; `math_roll_execute_dice` uses the default count 1. Existing dice success always supplies a count (`2d6`, `10d1`, etc.). This is a grammar default plus range assertion, not a distribution test. |
| MROLL-03 | MISSING | `math_roll("0d6")` rejects. | Validator accepts the shape, then dice execution rejects `count < 1`. Existing tests exercise count 1, 2, 10, and 20, but not zero. |
| MROLL-04 | MISSING | `math_roll("d0")` rejects. | Validator accepts a digit after `d`; dice execution rejects `faces < 1`. No existing body pins zero-sided dice rejection. |
| MROLL-05 | MISSING | `math_roll("1+")` rejects. | Existing bad-grammar body checks `math_eval("1+")`; it does not check the `math_roll` validation/dispatch path. `math_roll` sees no `d` here and delegates to `math_eval`, but a roll API regression test is still absent. |
| MROLL-06 | MISSING | `math_roll("1**2")` rejects. | Consecutive multiplicative operators are a separate malformed-operator class. Existing malformed grammar covers trailing plus and implicit number/parenthesis adjacency, not repeated binary operators. |
| MROLL-07 | MISSING | `math_roll("++2")` rejects. | The delegated evaluator consumes one unary sign before attempting to parse the number. This fixture targets the optional-sign route. |
| MROLL-08 | MISSING | `math_roll("(1+2")` rejects. | The existing roll unbalanced-parenthesis case starts with an unmatched closing parenthesis. The aggregate bad-grammar body checks an unmatched opening only through `math_eval`. |
| MROLL-09 | MISSING | `math_roll("1/(-2)")` succeeds with `0` (integer truncation toward zero). | Existing roll negative arithmetic covers `10/2`, and the eval limit test covers `8/(-2)` but has an overall expected result of `-10`; neither isolates a negative, non-exact quotient. This exercises the parser's signed operand conversion and integer division result. |
| MROLL-10 | MISSING | `math_eval("+7")` succeeds with `7`. | Direct evaluator unary-plus boundary. |
| MROLL-11 | MISSING | `math_eval(ft_nullptr)` rejects. | Independent public null guard. The existing public null fixture calls `math_roll`. |
| MROLL-12 | MISSING | `math_eval("")` rejects. | The direct evaluator encounters the end before reading the initial operand. Existing empty-expression test invokes `math_roll`. |
| MROLL-13 | MISSING | `math_eval("1/0")` rejects. | Direct division-by-zero route with an otherwise valid expression. The existing named division-by-zero test calls `math_roll`. |

**Counted total: 13 ordinary cases.** Direct evaluator and no-dice public roll cases retain separate registrations, like the allocation checkpoints for those entry points.

## Policy holds (not counted)

| Candidate | Hold | Why not to register as ordinary coverage without a contract decision |
|---|---|---|
| `math_roll("2d+6")`, `math_roll("d+6")` | HOLD | Validator and conversion utilities permit a signed face operand and `replace_number` handles its sign, but the Math README does not specify whether signed dice-face syntax is public grammar. The intuitive domain is positive integer faces; pinning an accepted spelling would promote source behavior into API contract. |
| `math_roll("-2d6")` | HOLD | Validation permits unary minus before `d`, then executor treats it as a negative dice count and fails. The README does not document negative-count semantics or whether the intended grammar should instead parse a negative dice result. |
| `math_roll("2d(6)")`, implicit multiplication or parenthesized dice operands | HOLD | The validator has special boundary logic for `d` and parentheses, but parser execution only consumes numeric operands; behavior around parentheses adjacent to `d` is not documented. Avoid asserting malformed/accepted syntax from implementation details alone. |
| Whitespace forms such as `math_roll(" 1+2")` | HOLD | `math_roll_validate` rejects spaces/whitespace as unsupported characters even though the number reader skips C whitespace. The public README does not define whether whitespace is allowed; this apparent source inconsistency needs an API decision. |
| `math_roll_validate` direct empty/sign-only, excess closing, and individual punctuation cases | HOLD / overlap | Public API tests already cover empty input, unmatched parentheses, and punctuation via `math_roll`/`math_eval`; helper-only assertions would mostly duplicate those visible outcomes. Add direct helper tests only if the inventory explicitly counts private/internal helper unit coverage. |
| RNG min/max distribution, exact seed draw order, and statistical properties | EXCLUDED | Existing seeded order tests cover parser RNG sequencing. Range/distribution quality belongs to RNG inventory and was explicitly out of scope here. |
| Allocation failure, nested error propagation, parser cleanup | EXCLUDED | Handled by the parent inventory, per task scope. |


