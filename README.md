*This project was created as part of the 42 curriculum by brendos- -bchagas.*

# cub3D

## Description

**cub3D** is a first person 3D graphics engine written in C, inspired by
*Wolfenstein 3D* (id Software, 1992), the first true FPS in video game history.

The goal is to render the inside of a maze in perspective using **ray-casting**:
for each of the 1200 screen columns a ray is cast from the player and walks the
map grid with the **DDA** algorithm (*Digital Differential Analyzer*) until it
hits a wall. The perpendicular distance to that wall sets the height of the
column drawn on screen — the farther away, the shorter. That relationship is
what creates the illusion of depth.

What the program does:

- Reads a `.cub` scene file describing textures, colours and the maze
- Renders walls with **four different textures**, one per cardinal point, picked
  from the face the ray hit
- Paints floor and ceiling with configurable colours
- Lets you walk (W/A/S/D or the arrow keys) and turn the camera (← →), with
  collision against the walls
- Fully validates the scene file and exits with an explicit message on any
  configuration error

All rendering happens in an off-screen image (double buffering), pushed to the
window exactly once per frame.

## Instructions

### Build

```bash
make          # mandatory part
make bonus    # mandatory part + minimap, doors and mouse look
make clean    # remove object files
make fclean   # remove objects and executable
make re       # rebuild from scratch
```

The `Makefile` builds `libft` and `MiniLibX` from the sources under `lib/`.

Dependencies on Linux (Debian/Ubuntu):

```bash
sudo apt install gcc make xorg libxext-dev libbsd-dev
```

`make` and `make bonus` produce the same `cub3D` executable. Switching between
them relinks automatically, so the binary always matches the last rule you ran.

### Norm check

```bash
make norm
```

That runs Norminette over `src/`, `include/` and `lib/libft` — every file
written for this project — and reports no error.

`lib/mlx` is deliberately left out. MiniLibX is a third party library shipped
with the subject, it has never been Norm compliant, and it is not code written
for this project. Running bare `norminette` from the repository root walks into
it and reports thousands of errors coming from that library alone.

### Run

```bash
./cub3D maps/01_room.cub
```

The program takes **exactly one argument**: the path to a `.cub` file.

### Controls

| Key | Action |
|---|---|
| `W` / `S` or `↑` / `↓` | walk forward / backward |
| `A` / `D` | strafe left / right |
| `←` / `→` | turn the camera |
| mouse | turn the camera *(bonus only)* |
| `E` | open or close the door ahead *(bonus only)* |
| `M` | toggle the minimap *(bonus only)* |
| `ESC` | close the window and quit |

The red cross on the window also quits cleanly.

### Scene file format

```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 220,100,0
C 30,60,120

1111111
1000001
100N001
1000001
1111111
```

- The six elements may appear in **any order**, separated from their value by
  one or more spaces, with blank lines between them
- `F` and `C` are the floor and ceiling colours, as `R,G,B` with each channel in
  `[0,255]`
- The **map is always the last block** of the file
- Valid map characters: `0` (floor), `1` (wall), space (void) and `N`/`S`/`E`/`W`
  for the starting position and orientation of the player
- The map must be **closed by walls** and hold **exactly one** player
- Rows of different lengths are accepted: the parser normalises the map into a
  rectangle, padding with spaces

The bonus build additionally accepts `D` for a closed door.

## Test scenes

The `maps/` directory holds ready made scenes covering every requirement.

**Valid scenes**

| File | Exercises |
|---|---|
| `01_room.cub` | camera rotation in a plain room |
| `02_hallway.cub` | depth and perspective down a corridor |
| `03_irregular.cub` | irregular map, with spaces outside the playable area |
| `04_pillars.cub` | movement and collision around pillars |
| `05_texture_test.cub` | orientation of the four wall textures |
| `06_forty_two.cub` | a maze spelling out "42" |
| `07_complex_maze.cub` | heavily irregular map, to stress the parser |
| `08_spiral_walk.cub` | long spiral, to judge how smooth it feels |
| `12_spawn_north.cub` | spawn facing **North** |
| `13_spawn_south.cub` | spawn facing **South** |
| `14_spawn_east.cub` | spawn facing **East** |
| `15_spawn_west.cub` | spawn facing **West** |
| `16_minimal.cub` | smallest possible map (3×3) |
| `17_shuffled_order.cub` | the six elements out of order |
| `18_extra_spaces.cub` | several spaces between identifier and value |
| `19_maze.cub` | medium maze to walk around |

**Bonus scenes** — need `make bonus`; the mandatory build rejects them, since
`D` is not a valid character there

| File | Exercises |
|---|---|
| `37_bonus_doors.cub` | two doors, opened and closed with `E` |
| `38_bonus_big.cub` | larger maze with a door |

**Invalid scenes** — every one exits with `Error` and an explicit message

| File | Expected error |
|---|---|
| `09_err_open_wall.cub` | hole in the wall |
| `10_err_bad_char.cub` | invalid character in the map |
| `11_err_double_spawn.cub` | two players |
| `20_err_no_player.cub` | no player at all |
| `21_err_missing_element.cub` | one of the six elements is missing |
| `22_err_duplicate_element.cub` | repeated element |
| `23_err_unknown_element.cub` | unknown identifier |
| `24_err_color_range.cub` | colour channel above 255 |
| `25_err_color_format.cub` | colour without the three channels |
| `26_err_color_not_numeric.cub` | colour written with letters |
| `27_err_missing_texture.cub` | texture path that does not exist |
| `28_err_open_top.cub` | map open at the top |
| `29_err_open_side.cub` | map open on the side |
| `30_err_inner_hole.cub` | space leaking inside the map |
| `31_err_blank_line_in_map.cub` | blank line in the middle of the map |
| `32_err_no_map.cub` | file without a map |
| `33_err_map_not_last.cub` | content after the map |
| `34_err_invalid_char.cub` | `@` inside the map |
| `35_err_two_players.cub` | two spawn markers |
| `36_err_empty_file.cub` | empty file |

These must also fail cleanly: no argument, two arguments, a file without the
`.cub` extension, a file named exactly `.cub`, a path that does not exist and a
directory.

## Project layout

```
src/
├── main.c            entry point
├── init.c            window and image buffer
├── events.c          keyboard, Expose and main loop hooks
├── render.c          pixel writing and frame assembly
├── textures.c        .xpm loading and colour lookup
├── clean.c           memory release and error exit
├── no_bonus.c        do-nothing bonus hooks (mandatory build)
├── raycast/
│   ├── raycast.c     main ray-casting loop
│   ├── dda.c         DDA algorithm and wall height
│   └── wall.c        ceiling, wall and floor drawing
├── player/
│   ├── movement.c    movement and collision
│   └── rotation.c    camera rotation
├── parse/
│   ├── parse_scene.c   file reading and orchestration
│   ├── parse_texture.c the six configuration elements
│   ├── parse_color.c   F and C colours
│   ├── parse_map.c     map extraction and normalisation
│   ├── validate_map.c  characters, spawn and closure
│   ├── player_init.c   initial camera orientation
│   └── parse_utils.c   parser helpers
└── bonus/
    ├── minimap_bonus.c minimap
    ├── doors_bonus.c   doors that open and close
    └── mouse_bonus.c   mouse look
```

## Technical choices

**Closure check without recursion.** Instead of a flood fill, the program walks
every walkable cell and requires its four neighbours to be inside the grid and
different from a space. If every walkable cell passes, no route leads outside
the maze — the same guarantee a flood fill gives, but without recursion, so
there is no risk of blowing the stack on a large map.

**Grid normalised into a rectangle.** The parser pads short rows with spaces
before any validation runs. That lets collision, DDA and validation index the
grid without checking each row length.

**Movement per frame, not per key press.** Keys only switch flags on and off
(`KeyPress` / `KeyRelease`); the displacement is applied once per frame inside
`mlx_loop_hook`. Otherwise the game would depend on the X11 auto-repeat, which
waits about half a second before repeating and makes diagonal movement
impossible.

**One `mlx_put_image_to_window` per frame.** Ceiling, wall and floor are drawn
column by column into the buffer, each pixel written exactly once, and only then
does the image reach the window.

**Guaranteed release on the error path.** The parser's temporary allocations are
stored in the main struct, which lets the error function free everything from
any point of the parsing before quitting.

**Bonus kept out of the mandatory build.** `no_bonus.c` provides do-nothing
versions of the bonus hooks and is compiled by `make`; the real ones live in
`src/bonus/` and are compiled by `make bonus`. The mandatory binary therefore
carries no bonus behaviour at all, down to the parser rejecting the door
character.

### A note on Valgrind

`make` leaves no allocation behind at all — Valgrind reports *"All heap blocks
were freed"*.

`make bonus` reports `definitely lost: 0`, `indirectly lost: 0` and
`possibly lost: 0`, plus around 28 KB *still reachable*. Those blocks come from
Xcursor and the X resource manager (`XcursorNoticeCreateBitmap`,
`XrmGetStringDatabase`), allocated when `mlx_mouse_hide` hides the pointer for
mouse look. They are internal X11 caches that the library never frees, not
allocations owned by this program.

## Resources

- **Lode Vandevenne — *Raycasting* (Lodev Computer Graphics Tutorial)**
  <https://lodev.org/cgtutor/raycasting.html> — the classic reference for this
  project: DDA derivation, fisheye correction and texture mapping
- **Permadi — *Ray-Casting Tutorial***
  <https://permadi.com/1996/05/ray-casting-tutorial-table-of-contents/> — the
  geometric explanation of the perspective projection
- **MiniLibX documentation** — `man/` inside `lib/mlx`, and
  <https://harm-smits.github.io/42docs/libs/minilibx>
- **Fabien Sanglard — *Game Engine Black Book: Wolfenstein 3D*** — historical
  context and the engineering decisions behind the original engine
- `man 3 math`, `man 2 open`, `man 2 read` — functions allowed by the subject

### Use of AI

Artificial Intelligence was used as a learning and productivity tool during the development of this project.

It assisted with:

understanding raycasting mathematics;
discussing rendering algorithms;
explaining graphics concepts;
improving documentation.
All design decisions, implementation, debugging, testing, and final code integration were carried out manually.