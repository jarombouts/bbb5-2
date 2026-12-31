"""A modified five-state machine with floor(7u/4) dynamics.

The default run checks the exact recurrence against elementary TM steps,
reproduces the large refill and checks a lower bound before the next decision.
No command line arguments, no dependencies.
"""
TM = '1RB1LE_0LC0LB_0LD1LC_1RD1RE_1RB0LA'
RULES = {q + str(i): row[3*i:3*i+3] for q, row in zip("ABCDE", TM.split("_"))
         for i in range(2)}


def g(n, m):
    """Return n', m', physical steps until next G. m>0.

    For m'=0 the value of n' is immaterial (all zeros).
    """
    assert n >= 0 and m >= 1
    if m == 1:
        return 1, n + 3, 2*n + 8
    if n & 1:
        a, b, t = 5, (n+1)//2, 2*n+10
    else:
        a, b, t = 1, n//2 + 2, 2*n+9
    q, r = divmod(b, 2)
    c = m - 2
    t += q * (2*a + 9 + 7*(q-1))
    a += 7*q
    if not r:
        return a, c, t
    if c == 0:
        # F(a,1,0) is G(a,1), hence a refill on the following call.
        return a, 1, t
    return a+6, c-1, t+2*a+9


def decision(u, m):
    """Outcome of a single normal step, charging through immediate refills.

    Returns ('more',u',m'), ('reset',3,m') or ('escape',None,0).
    """
    assert u >= 3 and m >= 1
    if m == 1:
        return "reset", 3, 5*u-11
    v = 7*u//4
    cost = 3 if u % 4 in (0, 3) else 2
    if m == cost:
        return "escape", None, 0
    if m < cost:
        assert m == 2 and cost == 3
        return "reset", 3, 5*v-17
    if m == cost + 1:
        return "reset", 3, 5*v-11
    return "more", v, m-cost


def word(n, m):
    """The claimed instruction sequence, for small tests only."""
    if m == 1:
        return ['D0']*(n+1)+['D1','E0','B0']+['C1']*(n+3)+['C0']
    z = ['D0']*(n+1) + ['D1'] + ['E1','A1']*((n+3)//2)
    if n & 1:
        z += ['E0','B1','B1','B0','C0']
        a, b = 5, (n+1)//2
    else:
        z += ['E1','A0','B0','C1','C0']
        a, b = 1, n//2 + 2
    while b >= 2 or (b == 1 and m > 2):
        z += ['D0']*(a+1) + ['D1','E0'] + ['B1']*(a+4) + ['B0','C0']
        a += 7
        b -= 2
    return z


def literal(n, m, test_word=True):
    """Elementary simulator, ignoring g, stopping at first D0 to left
    of a single contiguous block or an all-blank tape.
    """
    q, x, tape = 'D', 0, set(range(n+1, n+1+m))
    log = []
    for _ in range((2*n + 30)**2):
        key = q + str(int(x in tape))
        log.append(key)
        w, d, q = RULES[key]
        if w == '1':
            tape.add(x)
        else:
            tape.discard(x)
        x += 1 if d == 'R' else -1
        if q == 'D' and (not tape or (x<min(tape) and max(tape)-min(tape)+1 == len(tape))):
            if test_word:
                assert log == word(n,m), (n,m)
            return (min(tape)-x-1 if tape else None), len(tape), len(log)
    raise AssertionError((n,m))


def check():
    # The first four steps on an all-blank tape are A0 B0 C1 C0.
    q, x, tape = 'A', 0, set()
    for _ in range(4):
        w,d,q = RULES[q + str(int(x in tape))]
        if w=='1':
            tape.add(x)
        else:
            tape.discard(x)
        x += 1 if d == 'R' else -1
    assert (q, x, tape) == ('D', -2, {0})
    count = 0
    for n in range(96):
        for m in [1,2,3,4,5,8,11,32]:
            a,b,t = g(n,m)
            assert literal(n,m) == (a if b else None,b,t), (n,m)
            count += 1
    print('literal tape and instruction sequence checks', count)
    for u in range(3,10003):
        for m in range(1,9):
            a,b,_ = g(5*u-14,m)
            if not b:
                exp = 'escape', None, 0
            elif m == 1:
                exp = 'reset', 3, b
            elif b == 1:
                exp = 'reset', 3, g(a,b)[1]
            else:
                assert (a+14)%5 == 0
                exp = 'more', (a+14)//5, b
            assert decision(u,m) == exp, (u,m)
    print('floor and boundary checks',80000)


def orbit():
    n=m=1
    t=4
    print('round n m clock')
    for j in range(90):
        if m<=2 or n==1:
            print(j,n,m,t)
        if j==89:
            break
        n,m,dt=g(n,m)
        t+=dt
    assert (n,m)==(1,199657392968435495888)
    u=3
    b=1
    for k in range(87):
        status,u,b=decision(u,b)
        assert status!='escape'
        if b==m:
            break
    assert b==m and u==3
    # Lower bound on physical steps strictly before next reset or spinout.
    # After k normal steps at most 3k tokens have been spent.
    # m >= 5+3k ensures at least one more normal step with cost <= 3.
    k=(m-5)//3
    assert m-3*k>=5 and k//2>=33_000_000_000_000_000_000
    print('guaranteed further normal steps before boundary',k)
    print('conditional lower bound, if this machine eventually spins out: > 2^'+str(k//2))


if __name__ == '__main__':
    check()
    orbit()
