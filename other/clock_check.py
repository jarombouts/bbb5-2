#!/usr/bin/env python3
"""Independent raw-step clock for the Mother of Giants family (Python 3.9+).

Run python3 clock_check.py to check the machine rules and both solved clocks.
Add --full to print the complete step counts. No external dependencies.
"""
from argparse import ArgumentParser
from dataclasses import dataclass

# With n even, after reaching E0: new a, additive offset to n//2
# for the pair count b, and cost from E0 up to F(a,b,m-1).
# The strings are instruction *inputs*, checkable against the raw table.
TAILS = {
    "0LD": (1, 1, "E0"),
    "0RC": (1, 1, "E0 C1 C0"),
    "0LC": (2, 1, "E0 C0"),
    "1LA": (4, 1, "E0 A0 B1 B1 B0 C0"),
    "1LC": (1, 3, "E0 C0 D0 D0 D1 A1 E1 A1 E1 A0 B0 C1 C0"),
    "1RC": (1, 3, "E0 C1 C1 C0 D0 D0 D1 A1 E1 A1 E1 A0 B0 C1 C0"),
}


def advance(child, n, m):
    """Step G(n,m) = [D0] 0^n 1^m to the next G, returning n', m', cost.

    At m=0 the tape is already blank and the permanent D0 loop has begun.
    """
    if n < 0 or m < 1 or child not in TAILS:
        raise ValueError("need n >= 0, m >= 1 and one of the six E0 choices")
    if m == 1:
        return 1, n + 3, 2 * n + 8
    # Produce a string of b copies of '10', with m-1 trailing ones.
    if n & 1:
        a, b, cost = 1, n // 2 + 2, 2 * n + 9
    else:
        a, offset, tail = TAILS[child]
        b, cost = n // 2 + offset, 2 * n + 5 + len(tail.split())
    # Remove two pairs per pass. A residual single pair consumes one more 1.
    pairs, extra = divmod(b, 2)
    passes = pairs + extra
    cost += passes * (2 * a + 9 + 7 * (passes - 1))
    return a + 7 * pairs + 6 * extra, m - 1 - extra, cost


def raw(child, steps, initial=None):
    """Literal table interpreter, for small tests only. Return head-relative ones."""
    table = ("1RB", "1LE", "0LC", "0LB", "0LD", "1LC", "1RD", "1RA", child, "0LA")
    if initial is None:
        state, tape = "A", set()
    else:
        n, m = initial
        state, tape = "D", set(range(n + 1, n + m + 1))
    head = 0
    for _ in range(steps):
        code = table[2 * (ord(state) - ord("A")) + int(head in tape)]
        if code[0] == "1":
            tape.add(head)
        else:
            tape.discard(head)
        head += 1 if code[1] == "R" else -1
        state = code[2]
    return state, {p - head for p in tape}


def check(condition, message):
    if not condition:
        raise AssertionError(message)


def raw_tests():
    cases = 0
    for child in TAILS:
        check(raw(child, 4) == ("D", {2}), "blank start")
        check(raw(child, 12, (1, 0)) == ("D", set(range(-12, 0))), "spinout")
        for n in range(48):
            for m in (1, 2, 3, 8):
                x, y, cost = advance(child, n, m)
                actual = raw(child, cost, (n, m))
                check(actual == ("D", set(range(x + 1, x + y + 1))),
                      (child, n, m, cost, actual))
                if y == 0:
                    check(raw(child, cost - 1, (n, m)) == ("C", set()),
                          "last operation must be C0")
                cases += 1
        n = m = 1
        total = 4
        for _ in range(5):
            n, m, cost = advance(child, n, m)
            total += cost
            check(raw(child, total) == ("D", set(range(n + 1, n + m + 1))),
                  (child, "chained test", total))
    # Ligocki's independent conventional simulator check, April 11 2022.
    n = m = 1
    total = 4
    for _ in range(26):
        n, m, cost = advance("1RC", n, m)
        total += cost
    check((n, m, total) == (1, 1768519, 663445078995), "1RC cross-check")
    return cases


@dataclass(frozen=True)
class Result:
    steps: int
    n: int
    resets: tuple
    transitions: int
    e0_calls: int


def benchmark(child):
    """Compute one solved clock. Never iterate a holdout to completion here."""
    if child not in ("0RC", "0LD"):
        raise ValueError("benchmark supports 0RC or 0LD")
    n = m = 1
    steps, transitions, e0_calls = 4, 0, 0
    resets = []
    while m:
        if m == 1:
            resets.append(n + 3)
        elif n % 2 == 0:
            e0_calls += 1
        n, m, cost = advance(child, n, m)
        transitions += 1
        steps += cost
    return Result(steps, n, tuple(resets), transitions, e0_calls)


def decimal(n):
    """Render a nonnegative integer in chunks, preserving Python's digit limit."""
    parts = []
    while n:
        n, r = divmod(n, 10**1000)
        parts.append(f"{r:01000d}")
    return "".join(reversed(parts)).lstrip("0") or "0"


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--full", action="store_true", help="print exact decimal steps")
    args = parser.parse_args()
    print(f"{raw_tests()} single-transition tape tests passed, plus chained and reference tests")
    rc, ld = benchmark("0RC"), benchmark("0LD")
    for child, result in (("0RC", rc), ("0LD", ld)):
        check(result.resets == (4, 24, 43348), "reset sequence")
        check(result.transitions == 28832, "transition count")
        check(result.steps > 10**14006, "published bound")
        count = decimal(result.steps)
        print(f"{child}: {result.transitions} G transitions, {result.e0_calls} E0 calls, "
              f"resets {result.resets}, steps ({len(count)} digits)")
        print(count if args.full else count[:32] + "..." + count[-32:])
    check(rc.n == ld.n and rc.e0_calls == ld.e0_calls, "sibling agreement")
    check(rc.steps - ld.steps == 2 * rc.e0_calls, "sibling time difference")
    print("0RC minus 0LD:", rc.steps - ld.steps, "steps")


if __name__ == "__main__":
    main()
