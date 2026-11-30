# so_long

A 2D top-down adventure game built in **C** using **MiniLibX** (42 School graphics project). The player navigates a tile-based `.ber` map, collects all items, and reaches the exit while tracking the total number of moves.

## Features

- **Map parser & validator** (`src/map_check.c`, `src/flood_fill.c`) — Verifies rectangular shape, closed walls, required elements (`P`, `E`, `C`), and uses a **flood-fill algorithm** to guarantee that all collectibles and the exit are reachable.
- **2D sprite rendering** (`src/game_init.c`, `src/map_init.c`) — Renders custom `.xpm` textures for walls, floor, collectibles, player, and exit via MiniLibX.
- **Keyboard controls & clean exit** (`src/movement.c`, `src/exit.c`) — Smooth movement (`W`/`A`/`S`/`D` or arrow keys), move counter printed to the terminal, and leak-free cleanup on `ESC` or window close.

## Requirements

- Linux with X11 development libraries (`libx11-dev`, `libxext-dev`, `libbsd-dev`)
- `gcc` / `cc` and `make`

## Build & Run

```bash
# Compile MiniLibX, libft, ft_printf, and so_long
make

# Launch the game with a valid .ber map
./so_long maps/map.ber
```

## Controls

| Key | Action |
| :--- | :--- |
| `W` / `A` / `S` / `D` | Move up / left / down / right |
| `ESC` | Exit the game |

## Project Structure

```text
so_long/
├── Makefile
├── includes/        # Header files (so_long, libft, ft_printf, mlx)
├── src/             # Game loop, map validation, flood-fill, movement
├── libft/           # Custom C standard library
├── printf/          # Custom ft_printf implementation
├── minilibx-linux/  # MiniLibX graphics library
├── maps/            # Valid & invalid test .ber maps
└── textures/        # .xpm sprite assets
```
