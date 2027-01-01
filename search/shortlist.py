"""Retrospective test, 1 January 2027. See DISCOVERY.md for the selection limits."""

import argparse
from collections import Counter
from hashlib import sha256
from pathlib import Path


DIGEST = "61b567b4cd94e0e378b20d8853e56dd821ebf68f6728fd327283b34d69f99dca"


def require(condition, message):
    if not condition:
        raise ValueError(message)


def decode(table):
    actions = {}
    for state, pair in zip("ABCDE", table.split("_")):
        for bit in (0, 1):
            write, direction, target = pair[3 * bit:3 * bit + 3]
            actions[state, bit] = int(write), 1 if direction == "R" else -1, target
    return actions


def trace(table, loop, limit):
    """Return elapsed steps at blank spinout, checkpoints and first blank return."""
    actions = decode(table)
    require(actions[loop, 0][2] == loop, "expected a self-loop on zero")
    tape = set()
    state, x, prev = "A", 0, None
    checkpoints = []
    first_blank = None
    for t in range(limit + 1):
        bit = int(x in tape)
        write, direction, target = actions[state, bit]
        if t and not tape and first_blank is None:
            first_blank = t, state
        if state == loop and bit == 0:
            if not tape:
                return t, checkpoints, first_blank
            # Count entries into a sweep, skipping repeats of its own instruction.
            if prev != (state, 0):
                lo, hi = min(tape), max(tape)
                gap = lo - x - 1 if direction == 1 else x - hi - 1
                if gap >= 0 and hi - lo + 1 == len(tape):
                    checkpoints.append((t, gap, len(tape)))
        if t == limit:
            break
        if write:
            tape.add(x)
        else:
            tape.discard(x)
        x += direction
        prev = state, bit
        state = target
    return None, checkpoints, first_blank


def reflected_restart(table):
    """Old D is the new initial state. Reflect positions and rename states."""
    actions = decode(table)
    order = "DBCEA"
    names = dict(zip(order, "ABCDE"))

    def action(state, bit):
        write, direction, target = actions[state, bit]
        return str(write) + ("L" if direction == 1 else "R") + names[target]

    return "_".join(action(state, 0) + action(state, 1) for state in order)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rules", type=Path, nargs="?", default=Path(__file__).with_name("rules.tsv"))
    data = parser.parse_args().rules.read_bytes()
    require(sha256(data).hexdigest() == DIGEST, "expected the archived sorted rules.tsv")
    rows = [line.split() for line in data.decode().splitlines()]
    require(len(rows) == len({row[0] for row in rows}) == 761, "unexpected candidate list")
    print("original rows", len(rows))
    histogram = Counter((int(row[5]), int(row[6])) for row in rows)
    print("period and increment histogram", sorted(histogram.items()))

    # These choices were made with knowledge of the result.
    subset = {i: row for i, row in enumerate(rows, 1) if row[5:7] == ["4", "5"]}
    print("rows with period 4 and increment 5", len(subset))
    require(len(subset) == 8, "unexpected number of fitted rules")
    times = {}
    for i, row in subset.items():
        t, _, _ = trace(row[0], row[1], 5000)
        times[i] = t
        label = f"enters blank loop at {t}" if t is not None else "no blank loop seen by step 5000"
        print(i, row[0], label)

    require(times == {78: 1388, 86: 4262, 129: None, 130: 2374, 131: 2360,
                      631: 2021, 708: None, 709: 2029}, "spinout times differ")
    a, b = [i for i, t in times.items() if t is None]
    matches = [i for i, row in subset.items() if row[2:] == subset[a][2:]]
    print("same predicted rule as first survivor", matches)
    _, original, first = trace(*subset[a][:2], 20000)
    _, restarted, _ = trace(*subset[b][:2], 19997)
    require(first == (3, "D"), "expected a blank tape in D after three steps")
    require(reflected_restart(subset[a][0]) == subset[b][0], "restart table differs")
    require(original == [(t + 3, n, m) for t, n, m in restarted], "checkpoint traces differ")
    print("second survivor equals first restarted at step 3 after reflection and renaming")
    print("steps completed, gap, ones")
    for item in original:
        print(*item)


if __name__ == "__main__":
    main()
