# A nearby machine with an iterated floor map

The machine is `1RB1LE_0LC0LB_0LD1LC_1RD1RE_1RB0LA`. Relative to [Ligocki's Mother of Giants](https://www.sligocki.com/2022/04/03/mother-of-giants.html) we choose E0 = 1RB and change D1 from 1RA to 1RE. The E1 transition remains 0LA.

**Status — unresolved.** A proof of eventual spinout for this machine would improve the published BBB(5,2) lower bound. We have no such proof. The first large refill is much smaller than the three budgets in Ligocki's original post, but it is still about 2 × 10²⁰. Ligocki also reported [other cousins](https://groups.google.com/g/busy-beaver-discuss/c/zUiw3G7hR8E) in April 2022 including a smaller checkpoint on the C0 = 1RD branch. We found no matching public analysis of this particular transition string or refill in our searches. This is not a priority claim.

## Arithmetic question

Start with u = 3 and budget M = 199657392968435495888. Repeat the following.

1. Compute v = floor(7u/4). Charge c = 3 if u mod 4 is 0 or 3, otherwise c = 2.
2. If M = c, the machine escapes.
3. If M = 2 and c = 3, restart at u = 3 with M = 5v − 17.
4. If M = c + 1, restart at u = 3 with M = 5v − 11.
5. Otherwise continue with u = v and M reduced by c.

Does step 2 ever occur? Each phase starts the same floor-map trajectory. For any phase with budget M ≥ 2, the escape criterion for that phase is that a prefix of the charges sums to exactly M. If the running total jumps past M−1 from M−2 using charge 3, step 3 applies even though the arithmetic sum exceeds M.

## Derivation from the tape

Use the following checkpoint with state D reading the bracketed zero. All unshown cells are blank. Powers mean repeated words.

    F(a,b,c) = [D0] 0^a (10)^b 1^c
    G(n,m)   = F(n,0,m)

The initial word A0 B0 C1 C0 leads from the blank tape to G(1,1) in four steps.

- G(n,0) is blank, so D0 runs forever.
- G(n,1) runs D0^(n+1) D1 E0 B0 C1^(n+3) C0. This gives G(1,n+3) in 2n+8 steps.
- At G(n,m) for m ≥ 2, the prefix D0^(n+1) D1 puts E on the rightmost cell of the first n+3 consecutive ones. The next repeated pair E1 A1 erases the right cell and keeps the left. If n = 2h, h+1 repetitions leave one cell. The suffix E1 A0 B0 C1 C0 yields F(1,h+2,m−2) after 2n+9 total steps. If n = 2h+1, h+2 repetitions land on E0. The suffix E0 B1 B1 B0 C0 yields F(5,h+1,m−2) after 2n+10 total steps.

With b ≥ 2, the word D0^(a+1) D1 E0 B1^(a+4) B0 C0 clears two pairs, giving F(a+7,b−2,c) in 2a+9 steps. With b = 1 and c ≥ 1 the same word consumes one trailing one and yields G(a+6,c−1). With b = 1 and c = 0 there is no trailing one. In that case the tape is already G(a,1) because the final zero is indistinguishable from blank tape.

Write b = 2q+r. The first q pair-clearing passes take q(2a+9+7(q−1)) steps by summing their arithmetic progression. For m ≥ 3 the next checkpoint has n' = a+7q+6r, m' = m−2−r.

| n | n' | charge 2+r |
|---|---|---:|
| 4j | 7j+8 | 2 |
| 4j+1 | 7j+11 | 3 |
| 4j+2 | 7j+14 | 3 |
| 4j+3 | 7j+12 | 2 |

For m = 2 and r = 0, the result is blank. For m = 2 and r = 1, the checkpoint is G(n'−6,1), hence the next refill is n'−3. Subtracting three from a budget of two without this exception would yield an incorrect conclusion.

Since the initial n is 1 and every refill sets n to 1, substitute n = 5u−14 starting at u = 3. For u = 4j+s with s = 0,1,2,3 the four n' values in that order are 35j−14, 35j−9, 35j+1 and 35j+11. Thus n' = 5 floor(7u/4)−14, establishing the representation by induction for all ordinary iterations. The exceptional endpoint G(n'−6,1) immediately resets, so no floor-map step starts there. The charges above give exactly the arithmetic question.

Each finite budget takes finitely many rounds. If the machine never escapes there must be infinitely many refills. Each refill uses D0 D1 E0 B0 C1 C0, and the following phase starts at G(1,m) with m ≥ 3. Its first ordinary round visits E1 A1 B1 as well as the other relevant instructions. A0 occurs at the first even n, which need not occur in a short phase, so one further argument is needed. A phase with m ≥ 8 reaches the successive n values 1,11,26 with at least two tokens left, and the even n uses A0. The initial budgets are 4,14,199 and then M above. From any budget m ≥ 8 a non-escaping refill has v ≥ 5 and new budget at least 5v−17 ≥ 8. Therefore all ten instructions occur infinitely often in the non-escaping case. This excludes a hidden finite beep when the recurrence continues forever.

## Exact checkpoints

Run `python3 floor74.py` to reproduce these values and check the instruction words on 768 small inputs, plus 80,000 arithmetic and boundary comparisons. The counts below include each G-to-G move, including a refill as its own move.

| Move | n | m | Physical transitions |
|---:|---:|---:|---:|
| 0 | 1 | 1 | 4 |
| 1 | 1 | 4 | 14 |
| 3 | 1 | 14 | 75 |
| 9 | 1 | 199 | 8755 |
| 87 | 114089938839105997646 | 2 | 2761078757884140314805317830207647641623 |
| 88 | 199657392968435495885 | 1 | 8455803696020179714393253181594820054780 |
| 89 | 1 | 199657392968435495888 | 8455803696020179714792567967531691046558 |

Put k = floor((M−5)/3) = 66552464322811831961. At least five budget units remain after k ordinary rounds. Since floor(7u/4) ≥ 3u/2 for u ≥ 3, the next n exceeds 2^floor(k/2). The next D0 sweep alone takes more than 2^33276232161405915980 transitions before reaching D1. If this machine eventually spins out, that D1 occurs finitely often and its last occurrence beats the old record. The time bound up to the sweep is unconditional. The BBB conclusion is conditional on eventual escape.
