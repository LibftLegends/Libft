# AI/Decision

Use [ai_decide](decision.hpp) to select one action from an ordered list each
tick. Supply a count, a scoring callback and an optional borrowed context.
The callback gets a fresh unavailable utility for each index. Set it to
`{score, FT_TRUE}` to enter the competition. Scores can be negative.
The highest score wins, with earlier actions winning ties.

Pass `SIZE_MAX` for no previous choice. Otherwise keep the list order stable
and pass the previous index. A still available action stays selected until a
challenger beats its score by **more than** the unsigned margin. For example,
a guard scoring patrol at 10 and pursuit at 13 keeps patrolling with a
margin of 3 and switches at 14. Reset the index if the list changes.

Evaluation runs once per action in ascending order until an error.
An empty or fully unavailable list returns `FT_ERR_NOT_FOUND`. Callback
errors propagate unchanged. The output changes only on success. Callback
side effects belong to the caller. No callback or context is retained.

Build with `make AI/Decision` and test with `make test-AI-Decision`.
The [public consumer](../../../Test/Reference/test_ai_decision.cpp)
compares all three-action combinations over a bounded score range.
