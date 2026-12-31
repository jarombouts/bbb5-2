# From tape instructions to the exact clock

The binary machine starts on an all-zero two-way tape in state A. The code in state order A through E, reading 0 then 1, is

    1RB0LD_0LC0LB_0RE0RD_1LB1LA_1RE1RA

| State | Reads 0 | Reads 1 |
|---|---|---|
| A | 1RB | 0LD |
| B | 0LC | 0LB |
| C | 0RE | 0RD |
| D | 1LB | 1LA |
| E | 1RE | 1RA |

The count below is the number of completed physical transitions up to and including the last C0. This is the one-based index of the last finite beep, or the number of transitions before the first permanently repeated E0. A convention indexing transitions from zero would label the last C0 with one less.

## 1. Tape reduction

The bracket is the scanned cell. Cells omitted on either side are zero. A superscript counts copies. The pair 10 is repeated as a unit.

    G(n,m)   = [E0] 0^n 1^m
    F(a,b,c) = [E0] 0^a (10)^b 1^c

For m=0 all G(n,0) describe the same blank tape. For c=0 the identity F(a,1,0) = G(a,1) matters because the last zero blends into the blank suffix. Each token such as A1 in an instruction word represents one transition from state A scanning a 1.

**Start.** The word `A0 B0 C1 D0 B0 C0` reaches G(0,1) in six steps.

**Refill.** G(n,1) reaches G(0,n+3) in 4n+14 steps by

    E0^(n+1) E1 A0 B0 (C1 D0 B0)^(n+3) C0

For the proof put the old head at position 0. The first sweep fills positions 0 through n+2 with ones. When C scans the rightmost one, the triple C1 D0 B0 moves that one one cell right and places C one cell farther left. Inductively the current C1 has a blank just to its right. After all n+3 triples the block is at positions 1 through n+3. C scans the blank at −1 and C0 lands at 0.

**Split for m at least two.** E0 repeated n+1 times and E1 put the head in A at n+2. The cells from 0 to n+2 are now all ones. The pair A1 D1 moves two positions left, clearing the first bit it visits and keeping the second. Its written pair in left-to-right order is 10. Only the parity of n affects the termination of this sweep.

| Input | Word after E1 | New F(a,b,m−2) parameters | Total cost including E sweep |
|---|---|---|---:|
| n=2k | `(A1 D1)^(k+1) A1 D0 B0 C0` | a=0, b=k+2 | 2n+8 |
| n=2k+1 | `(A1 D1)^(k+2) A0 B1 B1 B0 C0` | a=3, b=k+1 | 2n+10 |

Both branches end at position −2. In the first branch A1 clears cell 0 and D0 writes cell −1 to complete the extra 10 pair. In the second, A0 writes at −1 and the two B1 moves clear cells 0 and −1. The first surviving pair begins at 2. Neither branch reads any of the m−2 untouched ones.

**Clear pairs.** Starting at F(a,b,c), execute

    E0^(a+1) E1 A0 B1^(a+4) B0 C0

when either b≥2, or b=1 and c≥1. This costs 2a+9 steps. Positions 0 through a+3 are all ones immediately after A0. The a+4 B1 moves erase them, then B0 C0 put E at −1. For b≥2 this consumes the first 101 of the repeated pairs, leaving a zero and the remaining pairs. The result is F(a+5,b−2,c). For b=1 the third bit comes from the trailing ones and the result is G(a+4,c−1).

Write b=2q+r with r zero or one, and let e=r for m≥3 and e=0 for m=2. Run p=q+e passes. The first q consume pairs two at a time. When m=2 and r=1, F(a+5q,1,0) already equals G(a+5q,1), so no further pass is taken. In all cases the output and extra charge are

    n' = a + 5q + 4e
    m' = m−2−r   if m≥3,   or r if m=2
    extra steps = p(2a+9+5(p−1)).

This sum follows from the per-pass linear cost and increment of five in a. Every completed macro transition ends in C0. At m'=0 that C0 is followed exclusively by E0 on successive new blanks forever. In particular there is no assumption of eventual escape beyond checking the budget reaches zero.

## 2. Ordinary rounds and the last round

Here write n=4j+s. Substitution in the tape rules gives the table below for m≥3. It remains valid for m=2 when s is 0 or 3. For s=1 or 2 at m=2, use the special case above, which leaves one mark.

| s | n' | m−m' | Physical cost t | B | P | Q |
|---|---:|---:|---:|---:|---:|---:|
| 0 | 5j+5 | 2 | 5j²+22j+17 | 20 | 26 | 56 |
| 1 | 5j+7 | 3 | 5j²+28j+27 | 23 | 29 | 35 |
| 2 | 5j+9 | 3 | 5j²+32j+40 | 26 | 41 | 32 |
| 3 | 5j+8 | 2 | 5j²+28j+31 | 17 | 14 | 50 |

The last three columns express two polynomial identities that avoid multiplying huge integers once per visit.

    4n' = 5n + B[s]
    18t = 10(n'²−n²) − P[s] n + Q[s]

The first 90 macro transitions from G(0,1) include these refills. The six initial physical steps are included in the clock.

| Macro transitions | Budget after refill | Physical clock |
|---:|---:|---:|
| 1 | 3 | 20 |
| 3 | 8 | 71 |
| 7 | 23 | 370 |
| 18 | 176 | 17,374 |
| 90 | 161,662,823 | 14,519,370,483,392,333 |

The independent tape checks in `record_clock.py` compare both instruction words and tape endpoints for 384 examples. They also replay the first 18 macro transitions from the blank tape and evaluate all 90 by integer arithmetic. The instruction arguments above justify using the formula beyond the small examples.

## 3. Auditing the large phase

The input to `weighted_clock.cpp` is one byte per claimed residue s, excluding the last round with m=2. Each block of k rounds carries three nonnegative integers (E,H,J) with the following intended meaning for input x. The letter E here denotes a numerator constant.

    n_out = (5^k x + E)/4^k
    sum_i P[s_i] n_i = (H x + J)/4^k

An empty block has E=H=J=0. Appending one residue to a k-round block updates the triple simultaneously to

    E' = 5E + B[s] 4^k
    H' = 4(H + P[s] 5^k)
    J' = 4(J + P[s] E).

The code uses this update for leaves of length at most 20. Upper bounds follow by replacing B and P with 26 and 41 in every step. At length 20 the resulting E,H,J have bit lengths 52, 54, 59, so 64-bit unsigned leaves suffice. For larger blocks use arbitrary precision. Combining left and right blocks of lengths u and v gives

    E = E_L 5^v + E_R 4^u
    H = H_L 4^v + H_R 5^u
    J = J_L 4^v + H_R E_L + J_R 4^u.

These equations follow by substitution. The calculation does not assume the residues are correct. To check them, the input x=0 implies that E must be divisible by 4^k. This single condition is also sufficient. For every prefix length u the first combination identity reduces modulo 4^u to E_L times an odd factor, so all prefix endpoints are integers. The equation 4n'=5n+B[s] admits an integer n' exactly when n is congruent to s modulo four. Thus every claimed branch is forced. The program also checks that every recorded step starts with m≥3 and that the total expense leaves exactly m=2.

On the generated stream of 64,665,865 bytes the endpoint has residue **3**. The final round therefore consumes two and produces a blank tape. Call its outgoing parameter X. The physical clock for the entire large phase, including this final round, follows from telescoping:

    (10 X² − sum_i P[s_i] n_i + sum_i Q[s_i]) / 18.

Add the prefix clock in the table. The total has 41,635,527 binary digits and 12,533,543 decimal digits. Its remainder modulo 1,000,000,007 is 357,750,571.

## 4. Reproduction

In the extracted directory, unpack the residue file first. The commands below run the weighted clock only. See README.md for the full check. The binary output is unsigned, most significant byte first. The text output includes a trailing newline.

    python3 unpack.py
    python3 record_clock.py
    c++ -std=c++17 -O3 weighted_clock.cpp -lgmpxx -lgmp -o weighted_clock
    ./weighted_clock residues.bin clock-be.bin clock-decimal.txt

The check is an exact integer computation plus an elementary tape argument. The implementation is not a proof assistant formalization.

## 5. Separate check without telescoping

    c++ -std=c++17 -O3 direct_mod.cpp -o direct_mod
    ./direct_mod residues.bin clock-decimal.txt

The modular audit replays all 64,665,866 rounds of the large phase, including the final branch. It evaluates the direct quadratic cost in section 2 at each round. Given n modulo an odd prime and the certified residue s, j equals (n−s)/4 modulo that prime. This uses only 64-bit arithmetic. The primes are below 1.1 billion, so even the largest intermediate, bounded by 5 times the squared prime plus 33 times the prime plus 40, fits in an unsigned 64-bit word.

| Modulus | Sum of direct costs including prefix | Decimal answer reduced independently |
|---:|---:|---:|
| 998244353 | 781360856 | 781360856 |
| 1000000007 | 357750571 | 357750571 |
| 1000000009 | 731652112 | 731652112 |

This comparison tests the clock separately. It relies on the integer certificate for the validity of the branch sequence. Agreement modulo three primes alone cannot establish equality of two 12,533,543-digit integers.
