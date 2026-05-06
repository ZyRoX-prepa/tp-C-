# Basic C Drone Collision Project

This is a simple beginner-friendly C project based on the assignment.

## What it does

- Defines a `Drone` struct with `id`, `x`, `y`, `z`
- Allocates all drones with `malloc`
- Fills drones with random positions
- Finds the closest pair of drones
- Uses pointer arithmetic in the main drone-processing logic

## Build

```bash
make
```

## Run

```bash
./drone_collision
./drone_collision 1000
```

If no number is given, it uses `100` drones by default.
