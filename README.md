# Particle update: array of structs vs. struct of arrays

Move 1,000,000 particles forward by one time step, using two memory layouts:

```
position_x += velocity_x * delta_time_seconds
```

**Goal:** each frame's update finishes in under 2 ms on an M2, for both layouts.

## What to do

1. **Predict (5 min).** Before coding, write down how many cache lines each layout touches per frame on M2 (128-byte lines) and x86 (64-byte lines), and how much faster you expect struct of arrays to be.
2. **Implement (15 min).** Fill in the two functions in `particles.cpp`, then run `make test`.
3. **Measure (15 min).** Run `make benchmark` and explain any gap from your prediction.
4. **Explain (10 min).** Answer the follow-ups aloud.

## Commands

| Command | What it does |
|---|---|
| `make test` | Checks correctness, with address and undefined behavior sanitizers |
| `make benchmark` | Times 500 frames per layout at `-O3`; passes if every frame is under 2 ms |
| `make vectorize` | Shows which loops were vectorized and why others weren't (contains hints) |
| `make assembly` | Writes the generated assembly to `particles.s` |
| `make clean` | Removes build output |

If `clang++` is missing, run `xcode-select --install`.

If only a frame or two goes over 2 ms and the median is well under, rerun the benchmark. macOS may have interrupted it.

## Files

| File | Purpose |
|---|---|
| `particles.cpp` | **Your code goes here** |
| `particles.h` | The two layouts and the function declarations |
| `test_particles.cpp` | Correctness tests |
| `benchmark_particles.cpp` | Timing against the 2 ms limit |

## Follow-ups

- How many cache lines does each version touch per frame on M2? On x86?
- When would array of structs win?
