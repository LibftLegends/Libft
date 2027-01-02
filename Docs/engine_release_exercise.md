# Gameplay change exercise

Use this exercise for the [independent release checks](code_first_game_engine_architecture.md#release-checks).
It tests whether someone starting from a public example can find the API,
make a gameplay change and diagnose a failing test. The example runs without
a display, network connection or audio device.

## Participant brief

Start with [A rescue remembered](../Examples/ai_rescue/README.md).
Build and run the unchanged example from the Libft root. Keep the existing
checks for trust, fatigue, rescue memory, warning expiry and family movement.

Add a cold-weather rule. A rescued fox with exposure of 700 or more must
shelter instead of distracting the dog. Below 700, use the existing decision.
Let the fox recover by warming up. Do not refresh either memory when it warms up.
Keep this rule in the example and use public engine operations to change needs.

Write a failing check before implementing the rule. Record the observed
failure, explain its cause, then make the example pass. The executable must
exit with a nonzero status on a failed check. Exercise these decisions with
the same rescued fox and the original trusted player. Start each decision
with the dog pursuing the player.

| Tick | Exposure | Expected target after the decision |
| ---: | ---: | --- |
| 24 | 699 | Fox |
| 25 | 700 | Player |
| 26 | 800 | Player |
| 27 | 699 after warming | Fox |
| 28 | 699 | Player because the sighting has expired |

Keep all other needs unchanged during these five decisions. Preserve the
original checks as separate cases. Run the updated executable twice and
confirm both runs reach the same decisions.

## Running the review

1. Record the starting Git revision, compiler version and platform. Use a
   clean copy of the same revision for each attempt. Keep build output
   inside the checkout.
2. Have a person complete the brief with code generation and AI assistance
   disabled. Save their patch and results separately.
3. Give a fresh coding agent the same brief and original checkout without
   the first participant's patch, transcript or hints.
4. Review each patch independently. Verify the failure on the old behavior
   with the new checks present, then rebuild and run the complete change.
   Check that the output reflects actual decisions and the implementation
   also applies when the exposure or tick differs from the table.
5. Record any undocumented build steps, hints or private headers needed.
   Resolve those issues before counting an attempt as independent.

## Evidence per attempt

| Evidence | Record |
| --- | --- |
| Participant | Human or fresh agent, revision, OS, compiler and flags |
| Discovery | Example, public declarations and guides used |
| Baseline | Build command, run command and exit status |
| Failing check | Tick, expected target, observed target, status and diagnosis |
| Passing change | Patch, commands, both runs and per-tick results |
| Review | Existing checks preserved, public headers only, assistance received and outcome |

A successful baseline build alone leaves both attempts outstanding.
