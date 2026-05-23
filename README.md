# Tic-Tac-Toaster: Hyper-Optimized Tic-Tac-Toe for Your Toaster

> Finally, a Tic-Tac-Toe implementation worthy of the 4KB of RAM sitting idle inside your smart toaster.

While the rest of the industry wastes gigabytes shipping Tic-Tac-Toe as an Electron app, **Tic-Tac-Toaster** has been painstakingly engineered from the ground up in pure ANSI C to run on the most under-utilized compute platform in the modern kitchen: your toaster.

## Why?

Your toaster has a microcontroller. That microcontroller spends 99.7% of its life waiting for someone to press a lever. That is a tragedy. Tic-Tac-Toaster fixes this.

## Features

- **Bare-metal C implementation** — no garbage collector, no runtime, no excuses. Compiles down to a binary small enough to fit between your bagel and crumpet presets.
- **Zero dynamic memory allocation** — every byte is accounted for at compile time. Your toaster will never `malloc` mid-toast.
- **Constant-time win detection** — `checkWin()` evaluates the board state without breaking a sweat, leaving plenty of cycles for the heating element.
- **Persistent score tracking** — match results are flushed to `results.txt`, presumably stored on the same flash chip that remembers you like your toast "medium-dark."
- **Two-player hot-seat mode** — because asking a toaster to implement minimax AI would be cruel.
- **Numeric grid input (1–9)** — designed for the limited input surface of a typical toaster (one knob, one lever, two buttons you've never pressed).

## Hardware Requirements

| Component | Minimum Spec |
|-----------|--------------|
| CPU | Anything that can execute a `for` loop |
| RAM | ~200 bytes (mostly the board and claimed-squares arrays) |
| Storage | Enough room for `results.txt` (negligible) |
| Display | A terminal, or in the target deployment, the toaster's status LCD |
| Toaster | Optional but recommended |

## Building

```
gcc main.c functions.c -o tictactoaster
```

For deployment to your actual toaster, cross-compile for your toaster's MCU. Consult your toaster's firmware documentation (which definitely exists).

## Running

```
./tictactoaster
```

Then follow the prompts. Players take turns entering a number from 1 to 9 to claim a square:

```
1 | 2 | 3
---------
4 | 5 | 6
---------
7 | 8 | 9
```

Player 1 plays as `O`. Player 2 plays as `X`. First to three in a row wins the round. After each game you'll be asked if you'd like a rematch — say `y` to keep going, anything else to quit.

When you exit, the final scores are saved to `results.txt`.

## Project Structure

| File | Purpose |
|------|---------|
| `main.c` | The game loop, input handling, and turn management |
| `functions.c` | Implementations of `printBoard`, `checkWin`, and `saveScore` |
| `header.h` | Function prototypes shared between translation units |
| `results.txt` | Generated at exit — your permanent toaster-leaderboard |

## Known Limitations

- Does not actually toast bread.
- AI opponent not included (your toaster has feelings and would lose every time).
- Input validation assumes the player can count to nine.

## License

Use it however you like. If you do get this running on an actual toaster, please send photos.
