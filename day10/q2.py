from os import environ
import numpy as np
from scipy.optimize import milp, LinearConstraint, Bounds


def parse_input(lines):
    """
    Parses input lines into:
    - buttons: list of button mask lists
    - joltages: list of required bit sums
    """
    buttons = []
    joltages = []

    for line in lines:
        if not line.strip():
            continue

        tokens = line.split()

        # buttons (bitmasks)
        mask_list = [
            sum(1 << int(x) for x in t[1:-1].split(","))
            for t in tokens[1:-1]
        ]

        # required sums
        b_vec = [int(x) for x in tokens[-1][1:-1].split(",")]

        buttons.append(mask_list)
        joltages.append(b_vec)

    return buttons, joltages


def part2(buttons, joltages):
    total = 0

    for mask_list, b_vec in zip(buttons, joltages):
        rows = len(b_vec)          # bit positions
        cols = len(mask_list)      # buttons

        # Build constraint matrix A
        A = np.zeros((rows, cols), dtype=int)
        for j, mask in enumerate(mask_list):
            for i in range(rows):
                if (mask >> i) & 1:
                    A[i, j] = 1

        # Objective: minimize total button presses
        c = np.ones(cols)

        # Constraints: A @ x == b_vec
        constraints = LinearConstraint(A, b_vec, b_vec)

        # x >= 0 and integer
        bounds = Bounds(0, np.inf)
        integrality = np.ones(cols)

        res = milp(
            c=c,
            constraints=constraints,
            integrality=integrality,
            bounds=bounds
        )

        if res.success:
            total += int(round(res.fun))

    return total


if __name__ == "__main__":
    filename = "10.txt"
    lines = open(filename).read().splitlines()

    buttons, joltages = parse_input(lines)

    print(part2(buttons, joltages))
