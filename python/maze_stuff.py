#!/usr/bin/env python3
import itertools
import operator
import random

NEIGHBORS: frozenset[tuple[int, int]] = frozenset([(-1, 0), (1, 0), (0, -1), (0, 1)])


def maze_generate(size: tuple[int, int]) -> list[tuple[int, int]]:
    # NOTE: Itertools reverses the order of its arguments
    pending_cells: set[tuple[int, int]] = set(
        itertools.product(range(0, size[1] * 2, 2), range(0, size[0] * 2, 2))
    )
    old_walls: set[tuple[int, int]] = set(
        itertools.product(range(1, size[1] * 2 + 1, 2), range(1, size[0] * 2 + 1, 2))
    )
    new_walls: list[tuple[int, int]] = []

    while len(pending_cells) > 0:
        cell: tuple[int, int] = random.choice(list(pending_cells))

        cell_walls: frozenset[tuple[int, int]] = frozenset(
            tuple(map(operator.add, cell, neighbor)) for neighbor in NEIGHBORS
        )

        new_walls.append(random.choice(list(cell_walls)))

        old_walls.difference_update(cell_walls)
        new_walls.append(cell)
        pending_cells.remove(cell)

    return new_walls


def maze_print(walls: list[tuple[int, int]], size: tuple[int, int]):
    walls_rendered: list[list[bool]] = [
        [False] * ((size[0] * 2) + 3) for _ in range((size[1] * 2) + 3)
    ]

    for wall in walls:
        walls_rendered[wall[0] + 2][wall[1] + 2] = True

    for i in range(size[0] * 2 + 3):
        walls_rendered[0][i] = True
        walls_rendered[size[1] * 2 + 2][i] = True

    for i in range(size[1] * 2 + 3):
        walls_rendered[i][0] = True
        walls_rendered[i][size[0] * 2 + 2] = True

    for i in walls_rendered:
        print("".join(["█" if j else " " for j in i]))


if __name__ == "__main__":
    size: tuple[int, int] = (32, 16)
    maze: list[tuple[int, int]] = maze_generate(size)

    maze_print(maze, size)
