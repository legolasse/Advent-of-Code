import re
import sys
from z3 import Int, Solver

coordinates = {} # All coordinates of points mentioned in the input
solver = Solver() # Will solve this problem
input_constraints = [] # constraints + their points, so that between-constraints with unreferenced points can be deleted
targets = {"SHOVEL", "X"}

between_pattern = re.compile(r"(\S+) is between (\S+) and (\S+)")
at_pattern = re.compile(r"(\S+) is at ([+-]?\d+),([+-]?\d+)")
relative_pattern = re.compile(r"(\S+) is ([+-]?\d+),([+-]?\d+) from (\S+)")

for line_number, line in enumerate(sys.stdin, start=1):
    line = line.strip()

    match = between_pattern.fullmatch(line)
    if match:
        a, b, c = match.groups()
        # Ensure a, b, c in coordinates:
        for point in (a, b, c):
            if point not in coordinates:
                coordinates[point] = (Int(f"x_{point}"), Int(f"y_{point}"))
        # Use 2 * to avoid division in the constrains:
        input_constraints.append((
            (a, b, c), (
                2 * coordinates[a][0] == coordinates[b][0] + coordinates[c][0],
                2 * coordinates[a][1] == coordinates[b][1] + coordinates[c][1]
            )
        ))
        continue

    match = at_pattern.fullmatch(line)
    if match:
        a, x, y = match.groups()
        # Ensure a in coordinates:
        if a not in coordinates:
            coordinates[a] = (Int(f"x_{a}"), Int(f"y_{a}"))
        input_constraints.append((
            (a,), (
                coordinates[a][0] == int(x), coordinates[a][1] == int(y)
            )
        ))
        continue

    match = relative_pattern.fullmatch(line)
    if match:
        a, dx, dy, b = match.groups()
        offset = (int(dx), int(dy))
        # Ensure a and b in coordinates:
        for name in (a, b):
            if name not in coordinates:
                coordinates[name] = (Int(f"x_{name}"), Int(f"y_{name}"))
        input_constraints.append((
            (a, b), (
                coordinates[a][0] == coordinates[b][0] + offset[0],
                coordinates[a][1] == coordinates[b][1] + offset[1]
            )
        ))
        continue

# Ensure not to add between-constraints to solver if they have points not seen elsewhere, such as:
# GRJ in "GRJ is between RSNSP and MKFN" not seen anywhere else...
line_counts = {} # How many times each points is seen
for names, _ in input_constraints:
    for name in set(names):
        line_counts[name] = line_counts.get(name, 0) + 1

# Only add constraints to solver if all points in them are referenced elsewhere:
for names, constraints in input_constraints:
    if any(name not in targets and line_counts[name] == 1 for name in names):
        continue # Isolated point makes Z3 not work... ignore it and learn more about Z3 later...
    solver.add(*constraints)

# Solve...
solver.check() # Solve the constraints by preparing a model. Needed before solver.model():
model = solver.model() # Performed the solving.

# Extract/eval and output directly:
for name in targets:
    x = model.eval(coordinates[name][0]).as_long()
    y = model.eval(coordinates[name][1]).as_long()
    print(f"{name}: {x},{y}")

