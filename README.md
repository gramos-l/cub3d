*This project has been created as part of the 42 curriculum by gramos-l.*

# cub3D

## Description

cub3D is a small first-person 3D game engine inspired by Wolfenstein 3D,
the first FPS in video game history. Given a scene description file
(`.cub`), the program renders the inside of a maze from a first-person
perspective using the **ray-casting** technique: for every column of the
screen a ray is cast into a 2D grid map (DDA algorithm), and the distance
to the first wall hit determines the height of the textured wall slice
drawn on screen.

Features of the mandatory part:

- Scene parsing with full validation (textures, floor/ceiling colors,
  map closure, player position) and explicit error messages.
- Four wall textures, one per facing direction (North, South, East, West).
- Configurable floor and ceiling colors.
- Smooth movement with `W` `A` `S` `D`, rotation with the left/right
  arrow keys, clean exit with `ESC` or the window close button.

## Instructions

### Requirements

- **Linux**: `cc`, `make` and the X11 development packages
  (`sudo apt install build-essential xorg libxext-dev libbsd-dev`).
- **macOS**: `cc` (Xcode command line tools) and `make`.

The Makefile detects the operating system and builds the matching
MinilibX (`lib/mlx_linux` or `lib/mlx_macos`) automatically.

### Build and run

```sh
make
./cub3D maps/subject.cub
```

Test maps live in `maps/` (valid scenes) and `maps/bad/` (invalid scenes
that must produce an `Error` message). Run the program from the project
root so the relative texture paths in the `.cub` files resolve.

### Scene file format

```
NO textures/north.xpm
SO textures/south.xpm
WE textures/west.xpm
EA textures/east.xpm
F 220,100,0
C 225,30,0

111111
1000N1
111111
```

The map must be the last element, contain only `0 1 N S E W` and spaces,
be closed by walls and hold exactly one player.

## Resources

- [Lode Vandevenne — Raycasting tutorial](https://lodev.org/cgtutor/raycasting.html)
  (reference for the DDA algorithm and the camera plane model).
- [42docs — MinilibX](https://harm-smits.github.io/42docs/libs/minilibx)
  (events, hooks and image API).
- [Wolfenstein 3D](http://users.atw.hu/wolf3d/) — the original game.
