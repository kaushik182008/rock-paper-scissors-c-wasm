# Rock Paper Scissors Game — C Programming Project

**Live web demo:** https://kaushik182008.github.io/
**Full C project page (algorithm, flowchart, source, sample output):** https://kaushik182008.github.io/c-project/
**Direct link to the C source file:** https://github.com/kaushik182008/rock-paper-scissors-c-wasm/blob/main/rps_game.c

![Game demo](screenshots/game.jpg)

![C project page](screenshots/c-project.jpg)

This repository contains the complete C source code for the project
**Rock Paper Scissors Game** (C Programming, Project No. 12).

The web app is a visual demonstration of the same game rules. The graded
program is `rps_game.c` in this repository.

---

## The C program

`rps_game.c` is a single-file console program written in C. Compile it with any
C compiler:

![Complete C source code on the project page](screenshots/c-source.jpg)

```bash
gcc rps_game.c -o rps_game
./rps_game        # Windows: rps_game.exe
```

### Menu

```
---------------- MAIN MENU ----------------
 1. Play Game
 2. View Score
 3. View Game History
 4. Restart (Reset Score)
 5. How to Play
 6. Exit
-------------------------------------------
```

### What it does

- The player enters their name.
- The computer picks Rock, Paper or Scissors at random with `rand()`.
- The winner of each round is decided by the standard rules.
- The score board tracks player wins, computer wins and draws.
- Every round is appended to `rps_records.txt` using file handling.
- Option 3 reads the file back and shows the complete game history.
- Option 4 resets the score.
- Option 6 prints a final summary and the overall winner.
- Invalid menu options and invalid moves are handled safely.

### C concepts covered

| Concept | Where it is used |
|---------|------------------|
| Structures | `struct GameRecord`, `struct Score` |
| Arrays | Session history array of structures |
| Functions | `displayMenu`, `readNumber`, `playGame`, `determineWinner`, `displayScore`, `saveGameRecord`, `showGameHistory`, `askPlayAgain`, `showSessionSummary` |
| Loops | `while` main menu loop, `do...while` play-again loop, `for` history loops |
| Conditional statements | `if / else if / else`, `switch` menu handling |
| Operators | Arithmetic, relational, logical and assignment operators |
| Strings | Player name and move names, `strcmp`, `strcpy`, input handling |
| File handling | `fopen`, `fprintf`, `fscanf`, `fclose` with `rps_records.txt` |
| Random numbers | `srand(time(NULL))` and `rand()` |

---

## Web demonstration

The live site is a React/TypeScript demo that matches the game rules and the
project documentation. It has two pages:

| Page | URL |
|------|-----|
| Play the game | https://kaushik182008.github.io/ |
| C project documentation | https://kaushik182008.github.io/c-project/ |

The C project page contains:

- A. Project title and introduction
- B. Problem statement and objectives
- C. Algorithm
- D. Flowchart
- E. Complete C source code (`rps_game.c`, with a download button)
- F. Sample input and output (three test cases)
- G. Result and conclusion

The source of the website is in the companion repository:
https://github.com/kaushik182008/kaushik182008.github.io

### Run the website locally

```bash
git clone https://github.com/kaushik182008/kaushik182008.github.io
cd kaushik182008.github.io
python -m http.server 8000
```

Then open http://localhost:8000/.

---

## Repository contents

```
.
├── rps_game.c     # Complete C source code
├── README.md      # This file
└── screenshots/   # Screenshots of the live game and C project page
```

## Game rules

- Rock beats Scissors
- Scissors beats Paper
- Paper beats Rock
- Same choices = Draw

## License

MIT
