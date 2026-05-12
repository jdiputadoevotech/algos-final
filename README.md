# Algorithms & Complexity — Final Exam Study Project

Organized study scaffold for the *Algorithms and Complexity* final exam. Topics follow [coverage.md](coverage.md) exactly.

## How to use this project

The exam has two parts:

1. **Multiple choice** — concept knowledge + *"on this iteration..."* trace questions
2. **Coding / fill-in-the-blank** — writing C code for the algorithms

Each topic folder is laid out to drill both:

| File                | Use it to...                                                                                  |
| ------------------- | --------------------------------------------------------------------------------------------- |
| `01-concepts.md`    | Build the mental model — definition, properties, when/why to use it.                          |
| `02-complexity.md`  | Memorize the Big-O for every operation.                                                       |
| `03-traces.md`      | Walk a sample input step-by-step, exactly like an *"on this iteration"* exam question.        |
| `04-practice-Qs.md` | Self-test with multiple-choice questions (answer key at the bottom — cover it while you go).  |
| `<algo>.c`          | A complete, runnable C program. Run it and watch the output line up with the trace.           |
| `<algo>_blank.c`    | Same program with the core algorithm functions stripped to `// TODO`. Fill them in from memory. |

## Suggested study workflow per topic

1. Read `01-concepts.md` (10 min).
2. Read `02-complexity.md` and *say each row out loud*.
3. Open `03-traces.md` alongside the corresponding `<algo>.c`. Run the C program (see below), and follow the printed iterations on paper.
4. Close the trace file. Re-do one trace from scratch on paper.
5. Open `<algo>_blank.c` and fill in the gutted functions from memory. Compile (`make blanks`) and run to verify.
6. Finish with `04-practice-Qs.md`, answer-key covered.

## Build instructions

Requires `gcc` and a `make` tool. On Windows with MinGW (this project's setup), the make binary is `mingw32-make`. On macOS / Linux / WSL / MSYS2 it's just `make`.

```bash
# Windows + MinGW: use mingw32-make
mingw32-make            # Build every working .c across all 8 topics
mingw32-make clean      # Remove all built binaries
mingw32-make blanks     # Try to build the _blank.c variants (fail on TODOs — fill them in!)

# macOS / Linux / WSL / MSYS2: substitute `make`
make
```

Or build a single topic:

```bash
cd 01-AVL-and-BST
mingw32-make            # or: make
./avl                   # run a demo (./avl.exe on Windows)
./bst
```

No make at all? Each `.c` is a standalone program — compile directly:

```bash
gcc -Wall -Wextra -std=c11 -o avl 01-AVL-and-BST/avl.c
./avl
```

## Topics

1. [01-AVL-and-BST](01-AVL-and-BST/)
2. [02-Dynamic-Programming](02-Dynamic-Programming/)
3. [03-SkipList](03-SkipList/)
4. [04-Red-Black-Trees](04-Red-Black-Trees/)
5. [05-B-Trees](05-B-Trees/)
6. [06-DFS-BFS-TopoSort](06-DFS-BFS-TopoSort/)
7. [07-Dijkstra-BellmanFord](07-Dijkstra-BellmanFord/)
8. [08-Floyd-Warshall-Johnson](08-Floyd-Warshall-Johnson/)

For the night-before-the-exam skim: [CHEATSHEET.md](CHEATSHEET.md).
