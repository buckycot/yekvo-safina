# Feature: bounded wait for a ready status
**Need:** firmware must not hang when a device never becomes ready. (Source: book section 9.10; no hardware contract.)
| ID | Requirement |
|---|---|
| R1 | Return OK if ready is true on attempt k, 1 <= k <= N. |
| R2 | Return TIMEOUT after exactly N attempts if ready was never true. |
| R3 | Call the ready check at most N times and report the number of attempts. |
**Algorithm:** for i = 1..N: if ready() return OK(i). Return TIMEOUT(N).
**Invariant:** before attempt i, exactly i-1 checks were made and none was true.
**Bounded model:** attempts <= N, N = 5 (unit: calls). It says nothing about time.
**Open:** register address, READY bit, real deadline.
