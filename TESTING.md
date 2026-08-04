# Hardware test guide / 实机测试指南

## Required hardware

- STM32F103C8T6 development board
- 128×64 SSD1306-compatible OLED module
- USB power cable
- Push button on PC13, or a jumper wire for briefly connecting PC13 to GND

## Wiring

| OLED pin | STM32F103C8T6 | Description |
| --- | --- | --- |
| VCC | 5V | Power |
| GND | GND | Ground |
| SCL | PB6 | Software I²C clock |
| SDA | PB7 | Software I²C data |

The key input uses `PC13` with an internal pull-up. A low level is treated as a
press.

## Test procedure

1. Open `Project/MyPrj.uvprojx` in Keil MDK and build the project.
2. Flash the generated firmware to the STM32F103C8T6 board.
3. Connect the OLED and power on the board.
4. Confirm that the OLED displays `Dijkstra Demo` and `Press KEY0...`.
5. Press the PC13 key once.
6. Observe the 8×8 maze animation:
   - solid block: wall;
   - hollow rectangle: node currently being processed;
   - dot: discovered/visited node;
   - asterisk: final path.
7. Confirm that the path reaches the bottom-right cell and the program remains
   responsive.

## Suggested regression cases

- Original maze: a valid path is displayed.
- Start equals end: the start cell is returned as the path.
- No-path maze: the solver returns `-1` and does not access memory out of bounds.
- Repeated key presses: the binary semaphore does not create an unbounded number
  of pending runs.
- Queue pressure: visualization remains ordered and no frame is silently lost.

## Current limitations

- The demonstration map is fixed at 8×8.
- All traversable edges have weight 1, so this demo is a special case of
  Dijkstra's algorithm and produces the same shortest-path length as BFS.
- The OLED driver flushes the complete frame buffer. Region-based refresh is a
  possible future optimization, not a completed feature.
