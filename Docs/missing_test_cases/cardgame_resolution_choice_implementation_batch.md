# CardGame resolution stack and choice ledger

The Windows MinGW run passed 745/745 CardGame registrations, including 37 new resolution stack and 110 new choice ledger tests. This batch covers the resolution stack and choice portions of cardgame_replay_resolution_followup.md. Replay and script bridge work remains separate. Repeated checklist rows are not counted as separate completed requirements.

Resolution stack cases exercise deferred and active queues, priority ties, move ownership, duplicate start and premature end, invalid entry fields, and independent allocation failures with retry.

Choice cases cover receiver and move states, timeouts, choice and option limits, output sentinels, snapshot comparisons, cloning and malformed serialized records. A pending choice carrying a selected option was accepted by apply_snapshot even though deserialize rejects that combination. Both paths now reject it and preserve the previous choices.

The lifecycle contract takes precedence over CCH-01's older return-code wording. Duplicate initialization aborts before replacing choices. Two existing tests explicitly initialize the ledger receiving serialized choices. This does not change the separate replay decoder. The test build suppresses diagnostic text, so checks cover signals and visible state.
