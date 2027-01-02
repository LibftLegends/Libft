# A rescue remembered

This [headless example](main.cpp) uses public Libft headers. The game
defines the rescue event, movement costs, warning range and choice between
hiding and drawing a dog away from the player. Libft supplies the memory,
relationships, schedule, routing, communication, formation and scoring.

Run these commands in Bash from the Libft root with a C++17 compiler.

```sh
mkdir -p build
g++ -std=c++17 -O2 -Wall -Wextra -Werror Examples/ai_rescue/main.cpp \
    Modules/AI/{Communication,Memory,Group,Relationships,Schedule,Utility,Needs,Decision,Navigation2D}/*.cpp \
    -o build/ai-rescue
./build/ai-rescue
```

## What to look for

- At tick 18, the fox remembers the rescue and a dog sighting. The rescue
  increases trust and loyalty. A recurring evening routine takes priority
  over foraging. Jumping and walking home costs five ticks. Climbing alone
  would cost eight.
- At tick 23, a family member hears the warning. A second listener at the
  range boundary has a full memory. The sender saves the broadcast cursor.
- At tick 24, a food memory expires and the second listener receives the
  warning. A third listener outside the radius stays put. The two informed
  foxes retreat in formation. The rescued fox draws pursuit away from the
  player by changing the dog's target.
- The example replays the decision with neutral trust, high fatigue and
  missing rescue memory. Each prevents assistance. The warning remains
  valid at tick 27 and expires at tick 28, measured from the sighting.

The example uses waypoints and travel times. For controller movement,
see the [platform routing example](../../Test/Reference/test_platform_navigation.cpp).
