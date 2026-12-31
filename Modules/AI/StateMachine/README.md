# AI/StateMachine

Use [ai_transition](state_machine.hpp) for one event at a time. The game owns
the state ID. Pass the same variable as the first and last arguments to
commit in place, or keep the next state separate for a later tick.

```cpp
const ft_ai_rule patrol[] = {{{0U, 7U, 1U}}, {{1U, 8U, 0U}}};
uint32_t state = 0U;
if (ai_transition(state, 7U, patrol, 2U, nullptr, state) != FT_ERR_SUCCESS)
    return (1);
```

All unsigned IDs are valid. Rules match state and event in array order.
A missing guard accepts. A supplied guard must set its initially false
output to true to accept. Rejection continues to the next rule. Only the
first accepted rule runs its optional action, including on self transitions.
A callback error stops evaluation and propagates unchanged. No accepted
rule returns `FT_ERR_NOT_FOUND`. Errors leave the output untouched.

Keep the borrowed table stable for the call. Callbacks own their side
effects and must leave the output alone. The evaluator stores no context
between events. To restart, supply the initial ID again.

Run `make AI/StateMachine` and `make test-AI-StateMachine`.
See the [consumer](../../../Test/Reference/test_ai_state_machine.cpp).
