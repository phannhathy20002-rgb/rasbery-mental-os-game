# EEET2490 · Bare Metal OS

RMIT Vietnam · Semester 2026C · Three-person project

## Starter status

This baseline preserves the course sample source and Makefile from `MyBareMetalOS_SampleGame.zip`. It omits build outputs, IDE settings and the optional music track. The original `cli()` calls `playgame()` directly. Press a key to begin the sample, then use A and D to move. The custom shell, multimedia commands and Meteor Defense are planned work.

## Build the sample

The supplied Makefile uses Windows CMD commands for cleanup. Use GNU Make, the AArch64 bare-metal GNU toolchain (`aarch64-none-elf-*`) and QEMU with a compatible Pi 3 machine. Run these commands from the repository root.

Before building, comment out the hard-coded `#define RPI3` in `src/io.h` (line 2). The emulation target supplies it automatically. Leaving it in place selects Pi 3 peripheral addresses even when building for the Pi 4.

- For emulation, run `make emu` and then `make run`. If the machine name differs, check `qemu-system-aarch64 -machine help` and use the listed Pi 3 model.
- **Pi 4 build blocker.** In the supplied starter, `src/uart.c` uses `GPIO_PUP_PDN_CNTRL_REG0` without a definition when Pi 3 emulation is disabled. Resolve this in the board driver before attempting a Pi 4 build. Then run `make clean` and `make object/kernel8.img`. The output goes to `kernel8.img` at the project root. Neither QEMU nor hardware execution has been verified.
- Keep the `object/` directory. Skip the optional `music` and `test` targets, which expect the omitted MP3.

## Proposed division of work

| Owner | Scope | Starting files |
| --- | --- | --- |
| Member 1 · 35% | Task 1 shell, board info, baud rate, flow control, editing, history and completion. Task 3 ACK/NAK and command logs. | `src/cli.c`, `src/uart.c`, `src/mbox.c` |
| Member 2 · 30% | Task 2 background, team names, custom bitmap font and video playback. Task 3 sprites, menu and score display. | `src/framebf.c`, `src/font.h`, `src/data.h` |
| Member 3 · 35% | Task 3 game loop, movement, collisions, scoring, level progression, restart and exit. | `src/game.c`, `src/game.h` |

These percentages are estimates. Record actual contributions at submission. Proposed branches are `feature/cli-uart`, `feature/graphics-multimedia` and `feature/game-engine`.

## First integration test

1. Boot from `src/start.S` through `src/main.c` to the shell. Launch `image`, `video` and `game` from the prompt.
2. In the proposed Meteor Defense game, move with A/D, fire with Space and quit with Q. Check one ACK for a valid action and one NAK for an invalid key. Count both inputs.
3. Progress from slow meteors to a faster second level. Check victory, game over, restart and return to the prompt. Confirm each new run resets the game state.
4. Test all three tasks in QEMU and on the real board. Save terminal screenshots and board photos. Each member should explain the full system at the demo.

## Attribution

The course sample includes a Breakout example. See the [Raspberry Pi bare-metal tutorial, part 6](https://www.rpi4os.com/part6-breakout/). Keep the baseline separate from original team changes and credit any additional sources in the report.
