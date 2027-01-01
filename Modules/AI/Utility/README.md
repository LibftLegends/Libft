# AI/Utility

ai_prioritize scores each available ft_ai_option by adding base to the weighted sum of four needs. Use negative weights to discourage risky choices. Pass SIZE_MAX for no current action. AI/Decision retains the incumbent within the margin. Invalid needs or score overflow preserve the last choice.

See [utility.hpp](utility.hpp) for signatures. Build with `make AI/Utility` and run `make test-AI-Utility`.
