# Rock Paper Scissors Game (C + WebAssembly)

Rock Paper Scissors game converted from a Lovable prototype to **pure C**,
compiled to **WebAssembly (WASM)** for browser execution while keeping the
original UI/UX (same colors, layout, animations and buttons).

- Lovable prototype: `aa4287c0-06c6-402a-820f-6f97d4113035`
- C source: `game.c`
- Web UI: `index.html` + `lovable_rps/style.css` + `script.js`

## Features

- Rock / Paper / Scissors gameplay against the computer
- Random computer choice via `srand()` / `rand()`
- Score tracking: player wins, computer wins, draws
- Game history (last 10 games), stored in structures and arrays
- Save / load game state to a file (`rps_save.dat`)
- Input validation for all player choices
- Full Instruction Sheet #1 compliance:
  structures, variables, operators, conditional statements, loops,
  functions, arrays, strings and file handling in C

## Project structure

```
.
├── game.c              # Complete C game logic (compiled to WASM)
├── index.html          # Web interface (Lovable clone UI)
├── lovable_rps/
│   └── style.css       # Styling matching the Lovable prototype
├── script.js           # JavaScript <-> WASM glue and UI logic
└── README.md
```

## Build (C -> WebAssembly)

Install the [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html), then:

```bash
emcc game.c -o index.html \
    -s WASM=1 \
    -s EXPORTED_FUNCTIONS='["_init_game", "_play_round", "_save_game", "_load_game"]'
```

## Run

Serve the folder over HTTP (WASM does not load from `file://`):

```bash
python -m http.server 8000
```

Then open <http://localhost:8000>.

## Compile & run as a plain C program (no browser)

```bash
gcc game.c -o rps
./rps
```

### Menu

```
1. Play Round
2. View Statistics
3. View History
4. Reset Game
5. Quit (save and exit)
```

### Game rules

- Rock beats Scissors
- Scissors beats Paper
- Paper beats Rock
- Same choice = Draw

## Testing

| Test | Status |
|------|--------|
| C code compiles with no errors | ✅ |
| Game initialization | ✅ |
| R/P/S round playable | ✅ |
| Win / loss / draw determination | ✅ |
| Score tracking | ✅ |
| History save & load | ✅ |
| Input validation | ✅ |
| Save / quit / restart cycle | ✅ |

## License

MIT
