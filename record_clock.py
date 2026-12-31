#!/usr/bin/env python3
"""Check literal tape words and reproduce the prefix clock with Python 3."""
TABLE = "1RB0LD_0LC0LB_0RE0RD_1LB1LA_1RE1RA"
RULES = [s[i:i+3] for s in TABLE.split('_') for i in [0, 3]]
B = (20, 23, 26, 17)
P = (26, 29, 41, 14)
Q = (56, 35, 32, 50)


def check(condition, message):
    if not condition:
        raise AssertionError(message)


def raw(steps, state="A", ones=(), guard=None):
    """Run literally and return state, absolute head position, tape and trace."""
    tape = set(ones)
    head = 0
    trace = []
    for _ in range(steps):
        if guard is not None:
            check(head < guard, "touched arbitrary right suffix")
        bit = int(head in tape)
        op = RULES[2 * (ord(state) - 65) + bit]
        trace.append(state + str(bit))
        if op[0] == "1":
            tape.add(head)
        else:
            tape.discard(head)
        head += 1 if op[1] == "R" else -1
        state = op[2]
    return state, head, tape, trace


def advance(n, m):
    """G(n,m)=[E0] 0^n 1^m -> new n, new m, raw steps."""
    if n < 0 or m < 1:
        raise ValueError((n, m))
    if m == 1:
        return 0, n + 3, 4*n + 14
    k, odd = divmod(n, 2)
    if odd:
        a, b, cost = 3, k + 1, 2*n + 10
    else:
        a, b, cost = 0, k + 2, 2*n + 8
    q, r = divmod(b, 2)
    extra = r if m > 2 else 0
    passes = q + extra
    cost += passes * (2*a + 9 + 5*(passes - 1))
    return a + 5*q + 4*extra, (m - 2 - r if m > 2 else r), cost


def words(n, m):
    """Return the input word predicted by the proof for a small example."""
    word = ["E0"] * (n + 1) + ["E1"]
    if m == 1:
        return word + ["A0", "B0"] + ["C1", "D0", "B0"] * (n + 3) + ["C0"]
    k, odd = divmod(n, 2)
    if odd:
        word += ["A1", "D1"] * (k + 2) + ["A0", "B1", "B1", "B0", "C0"]
        a, b = 3, k + 1
    else:
        word += ["A1", "D1"] * (k + 1) + ["A1", "D0", "B0", "C0"]
        a, b = 0, k + 2
    while b >= 2 or (b == 1 and m >= 3):
        word += ["E0"] * (a + 1) + ["E1", "A0"] + ["B1"] * (a + 4) + ["B0", "C0"]
        a += 5
        b -= 2
    return word


def test():
    start = raw(6)
    check(start == ("E", 0, {1}, ["A0", "B0", "C1", "D0", "B0", "C0"]), "startup")
    count = 0
    for n in range(64):
        for m in (1, 2, 3, 4, 7, 9):
            x, y, cost = advance(n, m)
            s, h, tape, trace = raw(cost, "E", range(n + 1, n + 1 + m))
            check(s == "E" and tape == set(range(h+1+x, h+1+x+y)), (n, m, "tape"))
            check(trace == words(n, m), (n, m, "word"))
            check(trace[-1] == "C0", (n, m, "last instruction"))
            if m >= 3 or (m == 2 and y == 0):
                r = n % 4
                check(4*x == 5*n + B[r], (n, m, "affine equation"))
                check(18*cost == 10*(x*x - n*n) - P[r]*n + Q[r], (n, m, "clock identity"))
            count += 1
    print(count, "single-transition tape, word and cost checks passed")


def prefix():
    n, m, total = 0, 1, 6
    for t in range(1, 91):
        n, m, cost = advance(n, m)
        total += cost
        if n == 0:
            print("after", t, "macro transitions, budget", m, "at physical step", total)
        if t <= 18:
            state, h, tape, _ = raw(total)
            check(state == "E" and tape == set(range(h+1+n, h+1+n+m)), (t, "chained"))
    check((n, m, total) == (0, 161662823, 14519370483392333), "prefix")
    return n, m, total


if __name__ == "__main__":
    test()
    prefix()
