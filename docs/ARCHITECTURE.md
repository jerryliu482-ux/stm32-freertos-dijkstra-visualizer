# Architecture / 系统架构

```mermaid
flowchart LR
    A[PC13 key input] --> B[InputTask\npriority 2]
    B -->|binary semaphore| C[AlgorithmTask\npriority 1]
    C --> D[Dijkstra solver]
    D -->|visual callback| E[64-byte state snapshot]
    E -->|FreeRTOS queue, depth 5| F[DisplayTask\npriority 3]
    F --> G[128×64 OLED frame buffer]
    G --> H[Software I²C\nPB6 / PB7]
```

## Responsibilities

### InputTask

- Polls the PC13 input every 20 ms.
- Gives a binary semaphore when a press is detected.
- Uses a 500 ms delay after a press as a simple debounce/retrigger guard.

### AlgorithmTask

- Blocks on the start semaphore.
- Runs the shortest-path solver on the fixed 8×8 maze.
- Keeps algorithm data in fixed-size arrays to make memory usage predictable.
- Calls the visualization callback after important state changes.

### DisplayTask

- Blocks on a queue of visualization snapshots.
- Maps algorithm states to four visual encodings.
- Draws an 8×8 maze centered on the 128×64 OLED.
- Flushes the OLED frame buffer after each snapshot.

## State encoding

| Value | Meaning | OLED representation |
| --- | --- | --- |
| 0 | Empty/unvisited | blank cell |
| 1 | Wall | solid 8×8 block |
| 2 | Current node | hollow rectangle |
| 3 | Discovered/visited | centered dot |
| 4 | Final path | `*` character |

## Design choices

- **Queue-based decoupling:** the solver produces state snapshots without
  directly controlling the display driver.
- **Priority separation:** display has the highest application-task priority so
  a newly queued frame can be rendered promptly.
- **Fixed-size algorithm storage:** avoids dynamic allocation inside the solver;
  FreeRTOS task, semaphore, and queue objects still use the configured heap.
- **Callback boundary:** keeps the shortest-path logic reusable and separates it
  from the educational visualization.

## Known limitations and next steps

- Use weighted edges to demonstrate the difference between Dijkstra and BFS.
- Replace the linear open-list search with a binary heap and compare time/RAM.
- Add explicit queue-full handling and counters for generated/rendered frames.
- Add region-based OLED refresh and measure transferred bytes per frame.
- Add host-side unit tests for solver boundary cases.
