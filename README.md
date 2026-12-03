# Snake2 – DFS Pathfinding with raylib

A small C++ / [raylib](https://www.raylib.com/) project that finds a path from a start node (`S`) to an end node (`E`) on a grid with random walls, using **Depth First Search (DFS)**. The search prints the step number on every node it visits, then animates the traced path from `S` to `E`.

No AI is involved. DFS is a plain graph search algorithm.

## What it does

1. Builds a 20 x 40 grid of nodes.
2. Blocks 30% of the nodes at random (dark gray walls).
3. Places a start node (blue, `S`) and an end node (green, `E`) on random free nodes.
4. Runs DFS from `S` to `E`, writing the step number on each visited node.
5. Animates the traced path in red, one node at a time, from `S` to `E`.

If there is no path (the walls block it), the console prints `No path found from start to end.` Run the program again for a new random grid.

## Project structure

| File | Purpose |
|------|---------|
| `main.cpp` | Entry point. Creates a `Snake2` object and calls `Main()`. |
| `Snake2.h` | Class declaration, grid size defines, DFS and animation variables. |
| `Snake2.cpp` | Window loop, grid setup, DFS, path animation, neighbor lookup. |
| `Node.h` | One grid cell: position, walls, step, parent, drawing. |

## Build and run

You need a C++ compiler and raylib installed.

```bash
g++ main.cpp Snake2.cpp -o snake2 -lraylib
./snake2
```

On Windows (MinGW) add the system libraries:

```bash
g++ main.cpp Snake2.cpp -o snake2.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```

In Visual Studio or another IDE, add all three source and header files to the project and link raylib.

## How the DFS works

DFS follows one direction as far as it can, then backtracks when it reaches a dead end. It uses a **stack** (last in, first out). BFS uses a queue instead, which explores level by level.

1. Push the start node onto the stack.
2. Pop the top node. If it was already visited, skip it.
3. Mark it visited and set its step number (its parent's step + 1).
4. If it is the end node, trace back through each node's `parent` to build the path, reverse it, and stop.
5. Otherwise push every unvisited, unblocked neighbor (up, down, left, right), setting its `parent` to the current node.

Because DFS goes deep first, **the path it finds is not the shortest path**. It is often long and winding. That is expected for DFS. BFS is the algorithm that finds the shortest path on a grid like this.

## Changes from the class code

This project started from the class version (BFS on the same grid). These are the changes.

**Assignment instructions**

- **Print the step on each node:** each visited node gets `step = parent->step + 1`, shown as its text. `S` and `E` keep their letters.
- **Expand to DFS:** `BFS` became `DFS`, the `queue` became a `stack`, and nodes are marked visited when popped instead of when pushed. Names changed to match (`dfsTracedPath`, `dfsColor`).
- **Animate the traced path:** `pathShown` and `frameCounter` reveal one more node of the path every 5 frames instead of drawing it all at once.

**Other changes**

- Renamed `AiSnake` to `Snake2` (files and class).
- Added `main.cpp`.
- Moved `SetRandomSeed(time(0))` from `findAnUnblockedNode` into `Start()`, so it is seeded once. Reseeding on every call can return the same cell repeatedly and freeze the program.
- In `Node.h`, changed `bool visited;` to `bool visited = false;` so nodes start unvisited, and added `#include <string>`.

Everything else (grid setup, `GetNeighbors`, the main loop, the drawing code) is unchanged.

## Tweaking

- **Wall density:** change `0.3` in `Start()` (`Snake2.cpp`).
- **Animation speed:** change the `5` in `frameCounter % 5 == 0` in `Update()`. A lower number is faster.
- **Grid size:** change `ROWS`, `COLS` and `NODE_SIZE` in `Snake2.h`.
- **DFS direction preference:** reorder the neighbors in `GetNeighbors`. The stack pops the last neighbor pushed first.
