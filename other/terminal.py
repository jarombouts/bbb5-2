"""Finite exact checks for the Mother of Giants terminal residues. Python 3.9+, no dependencies."""
from itertools import product
from math import gcd

C = {"0LC": (8, 8, 9, 14), "1LA": (10, 8, 11, 14), "1RC": (14, 8, 15, 14)}
D = (2, 1, 1, 2)
H = {"0LC": -3, "1LA": 5, "1RC": 21}
A = {name: tuple(4 * c - 7 * r for r, c in enumerate(row)) for name, row in C.items()}
E_M = 428982741037663480916900781915497026249901865807289824529065500


def check(ok, *message):
    if not ok:
        raise ValueError(message)


def phase(x, m, name):
    """One exact phase, used for small examples only."""
    r = []
    while m >= 2:
        i = x % 4
        r.append(i)
        m -= D[i]
        x = 7 * (x // 4) + C[name][i]
    return x, m, r


def reverse(y, b, name):
    """Recover all b final branch words from y modulo 7**b."""
    result = [(y % 7**b, ())]
    for j in range(b, 0, -1):
        m = 7**(j - 1)
        result = [(((4*z - a)//7) % m, (r,) + w)
                  for z, w in result for r, a in enumerate(A[name]) if (4*z - a) % 7 == 0]
    return [w for z, w in result]


def check_e():
    # 1RC, starting in E on all blanks.
    table = ("1RB", "1LE", "0LC", "0LB", "0LD", "1LC", "1RD", "1RA", "1RC", "0LA")
    ones, h, state = set(), 0, "E"
    for t in range(1, 2049):
        op = table[2 * (ord(state) - 65) + int(h in ones)]
        if op[0] == "1":
            ones.add(h)
        else:
            ones.discard(h)
        h += 1 if op[1] == "R" else -1
        state = op[2]
        if state == "D" and ones == {h+2, h+3}:
            break
    else:
        raise ValueError("missing E start")
    print("G(1,2) after", t, "raw steps")
    m = 2
    for new_m, length in [(11, 1), (389, 6), (E_M, 253)]:
        n, end, r = phase(1, m, "1RC")
        check(end == 1 and n + 3 == new_m and len(r) == length, m, n)
        candidates = reverse(n, length, "1RC")
        check(len(candidates) == 2 and tuple(r) in candidates)
        check(all(tuple(D[i] for i in w) == tuple(D[i] for i in r) for w in candidates))
        print("budget", m, "after", length, "rounds gives", new_m)
        m = new_m
    check(m % 21 == 17)
    return r


def carry_check(name):
    """Enumerate all reachable reverse comparison carries exactly."""
    out, todo = {}, [0]
    while todo:
        z = todo.pop()
        if z in out:
            continue
        out[z] = set()
        for i, j in product(range(4), repeat=2):
            numerator = 4*z + A[name][i] - A[name][j]
            if numerator % 7:
                continue
            k = numerator // 7
            out[z].add((i, j, k))
            if name == '0LC':
                check(k-z == D[i]-D[j])
            else:
                check(D[i] == D[j])
            todo.append(k)
    if name == "0LC":
        check(set(out) == set(range(-3, 4)))
        check({(i, j, k) for i, j, k in out[0] if i != j} == {(0, 1, 1), (1, 0, -1)})
        check(out[1] == {(0, 2, 2), (1, 2, 1), (3, 0, 1), (3, 1, 2)})
        check(out[2] == {(3, 2, 3)} and out[3] == set())
    elif name == "1LA":
        check(set(out) == {0})
    else:
        check(set(out) == {0, 3, -3} and not out[3] and not out[-3])
    return out


def sizes(name):
    allowed = {0}
    for b in range(1, 9):
        mod = 7**b
        inv = pow(4, -1, mod)
        parts = [{((7*x + a)*inv) % mod for x in allowed} for a in A[name]]
        allowed = set.union(*parts)
        esc = parts[0] | parts[3]
        if name == "0LC":
            check(len(allowed) == (4**b + 2**b)//2 and len(esc) == 4**(b-1) + 2**(b-1))
            check(len({x for x in allowed if (x + 1) % mod in allowed}) == 2**b)
        elif name == "1LA":
            check(len(allowed) == 4**b and len(esc) == 2 * 4**(b-1))
        else:
            check(len(allowed) == 2*4**(b-1) and len(esc) == 4**(b-1))


def evaluate(digits, name, modulus, seed=1):
    """Compute endpoint mod odd modulus, ignoring initial digit consistency."""
    inv = pow(4, -1, modulus)
    n = seed % modulus
    for r in digits:
        n = ((7*n + A[name][r]) * inv) % modulus
    return n


def mixed(name):
    # After k low digits, all j allowed parity choices yield full odd-part
    # coverage at depth j >= u / gcd(h, u) - 1. Brute check by set propagation.
    for u in range(1, 200, 2):
        if u % 7 == 0:
            continue
        g = gcd(H[name], u)
        for t in (0, 1, 42):
            reachable = {1 % u}
            cost = 0
            for j in range(u // g - 1):
                d = 1 + ((t+j*j+j//3) % 2)
                cost += d
                reachable = {evaluate((r,), name, u, x)
                             for x in reachable for r in range(4) if D[r] == d}
            desired = (1 + cost if name != "1LA" else pow(3, u//g - 1, g)) % g
            check(reachable == set(range(desired, u, g)), u, g, t)


if __name__ == "__main__":
    check_e()
    for name in C:
        check(A[name] == tuple(15+10*D[r]+H[name]*(1-r%2) for r in range(4)))
        carries = carry_check(name)
        sizes(name)
        mixed(name)
        print(name, "reverse carries", sorted(carries), "checked suffix counts b=1..8 and odd u<200")
