# Snake in C++

Real-time Snake game in the terminal, built in C++. Written by hand as a learning project following the tic-tac-toe project. The jump from turn-based to real-time introduced dynamic data structures, non-blocking input, random number generation, and smooth terminal rendering.

---

## How It's Built

### Data model

The snake is a `std::vector<std::pair<int,int>>` — a growable list of `(row, col)` coordinates. The head is the last element; the tail is the first.

Food is a single `std::pair<int,int>`.

The board doesn't exist as data. It's **derived** each frame from the snake vector and food position. The render function loops over every cell and asks: is this cell on the snake? is it food? otherwise empty. No separate grid array, no possibility of the board going out of sync.

### File structure

```cpp
const int BOARD_SIZE = 17;

bool isOnSnake(const std::vector<std::pair<int,int>>& snake, int row, int col);

void render(const std::vector<std::pair<int,int>>& snake, std::pair<int,int> food);
void moveSnake(std::vector<std::pair<int,int>>& snake, std::pair<int,int> direction, bool grow);
char getInput();
std::pair<int,int> updateDirection(char key, std::pair<int,int> current);
std::pair<int,int> spawnFood(const std::vector<std::pair<int,int>>& snake);

int main() {
    srand(time(NULL));
    // Initialize snake, food, direction
    std::cout << "\033[2J\033[H";   // clear screen once at start

    while (true) {
        std::cout << "\033[H";      // cursor home (no flicker)
        render(snake, food);
        char key = getInput();
        direction = updateDirection(key, direction);
        // Compute next head, check collisions
        // moveSnake with grow flag
        // If food eaten: check win or spawn new food
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}
```

### Direction as a vector

Direction is stored as `{rowDelta, colDelta}` rather than a label like `'U'`:

| Direction | Pair |
|---|---|
| Up | `{-1, 0}` |
| Down | `{1, 0}` |
| Left | `{0, -1}` |
| Right | `{0, 1}` |

Computing the next head is just addition — no conditionals inside `moveSnake`:

```cpp
newHead = {head.first + direction.first, head.second + direction.second};
```

Detecting a reverse input is just sign comparison — opposite of `{0,1}` is `{0,-1}`, so negate both components and compare.

---

## Key Concepts Learned

### `std::vector` — the default growable container

```cpp
vec.push_back(x)       // add to end (grow)
vec.erase(vec.begin()) // remove front (shrink)
vec.back()             // last element (head)
vec.front()            // first element (tail)
```

Growing the snake = push new head, skip the erase. Moving = push new head, erase old tail.

### `std::pair<A,B>`

Holds two related values as `.first` and `.second`. Pairs support `==` natively — `if (head == food)` compares both fields at once.

Brace initialization works for construction and reassignment:

```cpp
std::pair<int,int> p = {3, 4};
p = {5, 6};
```

### `const` references for read-only parameters

```cpp
void render(const std::vector<std::pair<int,int>>& snake, ...)
```

- `&` avoids copying the whole vector on every call.
- `const` lets the compiler enforce that this function won't modify it.

For functions that do modify the caller's data, drop the `const`:

```cpp
void moveSnake(std::vector<std::pair<int,int>>& snake, ...)
```

### Non-blocking input — `<conio.h>`

Standard `cin` blocks until Enter. For real-time, you need to poll for a key without waiting:

```cpp
if (_kbhit()) {
    char key = _getch();   // reads one char, no Enter needed, no echo
}
```

`_kbhit()` returns nonzero if a key is waiting; otherwise returns immediately. `conio.h` is Windows-specific — the Linux equivalent uses `ncurses` or raw termios.

### Smooth rendering — ANSI escape codes

`system("cls")` causes visible flicker (screen goes blank between clear and redraw). ANSI escape codes avoid this entirely:

```cpp
std::cout << "\033[2J\033[H";   // one-time clear at startup
std::cout << "\033[H";          // cursor home each frame — overwrites in place
```

Each frame overwrites the previous one byte-by-byte. The screen never goes blank.

### Sleep — `<thread>` and `<chrono>`

```cpp
std::this_thread::sleep_for(std::chrono::milliseconds(100));
```

Modern C++, cross-platform, unit is explicit in the code.

### Random number generation

```cpp
srand(time(NULL));              // seed once at start of main()
int x = rand() % BOARD_SIZE;   // 0 to BOARD_SIZE-1
```

Without `srand`, `rand()` returns the same sequence every run.

### `do-while` for "keep trying until valid"

```cpp
do {
    row = rand() % BOARD_SIZE;
    col = rand() % BOARD_SIZE;
} while (isOnSnake(snake, row, col));
```

Runs the body once first, then checks the condition. Cleaner than initializing outside a regular `while` and duplicating the generation logic.

### Terminal character aspect ratio

Monospace characters are roughly twice as tall as they are wide. A 17×17 grid of single characters renders as a tall rectangle. Fix: render each cell as two characters wide (`"# "` instead of `'#'`). The board becomes ~34 chars wide × 17 rows tall — approximately square.

---

## What's Different From Tic-Tac-Toe

| | Tic-Tac-Toe | Snake |
|---|---|---|
| Pacing | Player-paced (waits for input) | Program-paced (ticks on its own clock) |
| Data | Fixed 3×3 array | Growing `vector` |
| Input | Blocking `cin` | Non-blocking `_kbhit` / `_getch` |
| Rendering | Print fresh each turn | ANSI cursor positioning |
| Randomness | None | `rand()` with `srand` seed |
| Board | Stored as data | Derived each frame |

The individual new concepts — vectors, pairs, non-blocking input, sleep, ANSI codes, random numbers — are each small. The hard part is combining them.

---

## What It Doesn't Have (Yet)

- **Score display** — count of food eaten shown above the board.
- **Arrow key support** — currently WASD only. Arrow keys send two `_getch()` reads on Windows (sentinel byte + arrow code).
- **Start screen + restart loop** — game over → play again prompt.
- **Variable speed** — snake speeds up as it grows.
- **OOP rewrite** — `Game` class owning snake, food, direction, and the loop. Natural next step after learning classes properly.
- **Multi-file structure** — split into `game.h`, `game.cpp`, `main.cpp`.

---

## Building

Built with Visual Studio on Windows. Open `Snake.slnx` and run, or compile directly:

```
g++ snake.cpp -o snake
./snake
```

Requires a Windows terminal that supports ANSI escape codes (Windows Terminal, VS Code terminal, or any modern console). `conio.h` is Windows-only.
