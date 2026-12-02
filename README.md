# cub3d

School 42 project · C · 2025

A first-person 3D maze renderer written from scratch in C, using the raycasting technique of early 1990s shooters.

![cub3d demo](docs/demo.gif)

## What it does

- Reads a `.cub` scene file: four wall textures, floor and ceiling colors, and a map.
- Rejects invalid scenes with an explicit error: unknown or duplicate settings, color values out of range, a missing or duplicate player, a map the player could walk out of.
- Renders the maze in real time, with one texture per wall orientation and a minimap.

## Run it

Requires Linux with X11 development libraries (`libx11-dev`, `libxext-dev`), `cc` and `make`.

    make
    ./cub3D maps/ok_house.cub

Move with `W` `A` `S` `D`, turn with the left and right arrow keys, quit with `Esc`.
