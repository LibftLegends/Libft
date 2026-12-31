# Multiplayer race

A headless host picks two runners and starts a race. The client predicts
a 4–3 result. An authoritative correction rejects the leading player's
first move. Replaying only the remaining inputs yields a 3–3 draw.
The example uses in-memory packets with fixed send and receive ticks.
There is no socket or dependency on a remote service.

Run from the root with Bash and GCC on Linux.

```sh
make -j4 Multiplayer/Session Multiplayer/Matchmaking Multiplayer/Prediction Multiplayer/Synchronisation
g++ -std=c++17 Examples/multiplayer_race/main.cpp build/features/Multiplayer/{Session,Matchmaking,Prediction,Synchronisation}.a -pthread -lz -ldl -o build/race
./build/race
```

[Prediction](../../Modules/Multiplayer/Prediction/README.md) includes
Replication in its archive. See the [package check](../../Test/Reference/test_engine_package.py)
for the minimal headers and relocated install.
