# L-System Explorer

**A terminal-based L-System fractal renderer** — generates and displays fractal plants, trees, and curves using Lindenmayer systems with turtle graphics and ANSI colors.

## Features

- **7 built-in L-Systems**: Fractal Tree, Koch Snowflake, Sierpinski Triangle, Dragon Curve, Lévy C Curve, Hilbert Curve, Pythagoras Tree
- **Auto-demo mode**: Cycles through all systems with iteration-by-iteration animation
- **Interactive mode**: List and select individual L-systems (`./lsystem --list`)
- **Pure terminal rendering**: ANSI colored output, no external dependencies
- **No libraries required**: Uses only C++ standard library and POSIX `usleep`

## Installation

```bash
# Compile with any C++11 compiler
g++ -std=c++11 -O2 -o lsystem lsystem.cpp

# Or with optimization flags
g++ -std=c++11 -O3 -march=native -o lsystem lsystem.cpp
```

## Usage

```bash
# Auto-demo mode (cycles through all 7 L-systems)
./lsystem

# Or explicitly
./lsystem --demo

# List all available L-systems
./lsystem --list

# Render a specific L-system by index
./lsystem 0        # Fractal Tree
./lsystem 1        # Koch Snowflake
./lsystem 4        # Lévy C Curve
```

## L-Systems Included

| # | Name | Angle | Description |
|---|------|-------|-------------|
| 1 | Fractal Tree | 22.5° | Recursive branching plant structure |
| 2 | Koch Snowflake | 60° | Classic snowflake fractal |
| 3 | Sierpinski Triangle | 120° | Triangle subdivision fractal |
| 4 | Dragon Curve | 90° | Space-filling Heighway dragon |
| 5 | Lévy C Curve | 45° | Self-similar C-shaped fractal |
| 6 | Hilbert Curve | 90° | Space-filling Hilbert curve |
| 7 | Pythagoras Tree | 25° | Square-based fractal tree |

## Example Output

When you run `./lsystem`, the program clears the terminal and cycles through all L-systems, displaying each iteration building up:

```
  =========================================
     L-SYSTEM FRACTAL EXPLORER
  =========================================
  Rendering 7 L-systems in terminal...
  Press Ctrl+C to skip ahead.
```

Each L-system is shown with its name, iteration count, and a colored ASCII rendering. The final summary lists all systems.

## How It Works

1. **Generation**: Starting from an axiom, production rules are applied iteratively to produce a string of turtle commands
2. **Simulation**: A turtle (position + heading) interprets the string — `F` draws forward, `+`/`-` rotate, `[`/`]` push/pop state for branching
3. **Rendering**: Line segments are mapped to an 80×24 character grid with ANSI color codes

## Technical Details

- **Language**: C++11
- **Dependencies**: None (stdlib + POSIX only)
- **File**: Single `lsystem.cpp` — ~420 lines of clean, modular code
- **Build**: `g++ -std=c++11 -O2 -o lsystem lsystem.cpp`

## License

MIT License — see [LICENSE](LICENSE).

---

*Terminal art with the power of formal grammars. Run `./lsystem --demo` to explore.*