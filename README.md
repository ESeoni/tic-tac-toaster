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

## How the Win Check Works (or: why we multiply primes inside a toaster)

The obvious way to detect a tic-tac-toe win is to scan all eight winning lines (3 rows, 3 columns, 2 diagonals) and ask "does the current player own all three squares?" That works, but it's branchy, and branchy code on a microcontroller is sad code.

`checkWin` in [functions.c](functions.c) does something cuter. The trick rests on the [fundamental theorem of arithmetic](https://en.wikipedia.org/wiki/Fundamental_theorem_of_arithmetic): every integer has exactly one prime factorization. So if you encode each square as a unique prime, the *product* of any 3 squares is a unique fingerprint — no two different trios can collide.

**Step 1 — map each square to a prime:**

| Square | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|--------|---|---|---|---|---|---|---|---|---|
| Prime  | 3 | 5 | 7 | 11| 13| 17| 19| 23| 29|

**Step 2 — precompute the 8 winning fingerprints** by multiplying the primes for each line. These live in `winArray`, kept in ascending order so we can binary-search them:

| Line | Squares | Product |
|---|---|---|
| Row 1 | 1·2·3 | 3·5·7 = **105** |
| Col 1 | 1·4·7 | 3·11·19 = **627** |
| Diag ↘ | 1·5·9 | 3·13·29 = **1131** |
| Col 2 | 2·5·8 | 5·13·23 = **1495** |
| Diag ↙ | 3·5·7 | 7·13·19 = **1729** |
| Row 2 | 4·5·6 | 11·13·17 = **2431** |
| Col 3 | 3·6·9 | 7·17·29 = **3451** |
| Row 3 | 7·8·9 | 19·23·29 = **12673** |

**Step 3 — check the player.** A player can hold up to 5 squares (the game ends by turn 9, and player 1 moves first/last). For each of the C(5,3) = 10 ways to choose 3 of their claimed squares, multiply the corresponding primes and binary-search the result in `winArray`. A hit means those three squares form a winning line; nothing else can produce that product.

Unclaimed slots in the player's array are stored as `0`, so any product that includes one comes out as `0` and is skipped — no special-casing partially-filled boards.

The whole check is a tight triple loop with one multiplication and an 8-entry binary search per iteration. The branches are uniform, the table fits in 32 bytes, and there's no string comparison or row/column/diagonal case-analysis — exactly the shape of code your toaster will thank you for.

## Known Limitations

- Does not actually toast bread.
- AI opponent not included (your toaster has feelings and would lose every time).
- Input validation assumes the player can count to nine.

## License

Use it however you like. If you do get this running on an actual toaster, please send photos.
