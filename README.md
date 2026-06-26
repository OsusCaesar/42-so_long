# so_long

> 42 Paris project — Small 2D game in C

## 📌 Description

A top-down 2D game built with the MinilibX. You play as a dolphin that must eat every fish on the map, then escape through a whirlpool. The project requires parsing a custom map format (`.ber`) and validating it (closed walls, a valid path, exactly one player, one exit, at least one collectible).

## 🎮 Theme & controls

- **Theme**: play a dolphin — eat all the fish, then reach the whirlpool to exit.
- **Controls**: `W` `A` `S` `D` or arrow keys to move, `Esc` to quit.

## 🎯 Bonus implemented

- ✅ **Animated sprites** — the dolphin and fish use multi-frame animations
- ✅ **Move counter** — live display of the number of moves made
- ❌ Enemies — not implemented

There is no separate `make bonus` target for this project — bonus features are included directly in the base build.

## 🎯 Skills demonstrated

- File parsing and validation (map structure, element consistency)
- Algorithms: reachability checking (flood fill / DFS) to guarantee the map is solvable
- Graphics rendering via MinilibX (sprite animation, keyboard event handling)
- Strict memory management on more complex structures (2D map array, animation states)

## 🛠️ Stack & constraints

- **Language**: C
- **Graphics library**: MinilibX
- **Build**: Makefile
- **Dependency**: Libft
- **Constraints**: 42 Norm, zero memory leaks (including on window close)

## 🚀 Build & usage

```bash
make
./so_long maps/map.ber
```

## 📁 Structure

```
.
├── Makefile
├── assets/        # sprites
├── maps/          # .ber maps (lilmap, map, bigmap, invalidmap)
├── includes/
├── libft/
└── srcs/
```

## 📝 Notes

`invalidmap.ber` is intentionally malformed, used to test parser robustness (clean rejection, no crash).
