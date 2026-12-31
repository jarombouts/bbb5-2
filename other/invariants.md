# A limit on finite-automaton proofs for the Mother of Giants

The theorem below concerns **certificates for infinite refilling**. It does not settle whether refilling really continues. It applies both to the ordinary starts and to the start in E for 1RC. No priority claim is intended.

## Setup

Consider a checkpoint with two counters (n,m). For m≥2 one step is

    r = n mod 4
    (n,m) ↦ (g(n), m − D[r])
    g(n) = 7 floor(n/4) + C[r],       D = (2,1,1,2).

| Child | C |
|---|---|
| 0LC | (8,8,9,14) |
| 1LA | (10,8,11,14) |
| 1RC, 1LC | (14,8,15,14) |
| 0RC, 0LD | (7,8,8,14) |

At m=1, a refill replaces (n,1) with (1,n+3). At m=0 the head escapes. Each phase begins at (1,M).

A **base-b automatic relation** is a set of pairs recognized by a finite automaton reading the two base-b integers in parallel, most significant digit first, padding the shorter on the left with zeroes. Reversing the words gives the other digit order. We use canonical encodings, without extra common padding. An invariant for avoiding escape would be such a relation containing the start, closed under the displayed steps and refills, disjoint from m=0. Closure is required at every checkpoint. No constraint is imposed on the implementation used to search for or verify the automaton.

**Theorem.** For every integer base b≥2, no such invariant exists.

A sharper statement does not require the refill rule. Fix any base-b automatic relation R. For all sufficiently large budgets M, if R contains the first O(log M) checkpoints of the phase from (1,M), then it also contains a checkpoint from which m=0 is reached in that phase. The constant and threshold can depend on R, b and the child. This is a result about an overapproximation. The escaping checkpoint need not lie on the true run.

## Why a long low-digit match suffices

For any t≥0, adding 4^t h to n preserves the first t residues of the unbudgeted orbit and changes the t-th output by 7^t h, by induction. Since 7 is odd, each additional base-4 digit can prescribe the next residue independently. In particular every residue word of length t corresponds to one residue class modulo 4^t.

Suppose a set of possible n values at the same m realizes, modulo 4^m, every value congruent to x modulo 2^J. Let t=⌈J/2⌉. If m≥2t+2, one of these values escapes. Retain the first t residues of x. At least two budget units remain. Prescribe cost 1 until exactly two remain, then cost 2. This takes at most m rounds overall. Extend the word arbitrarily to length m. The resulting class modulo 4^m agrees with x modulo 4^t and hence modulo 2^J. The set contains a representative. The same argument can force a refill by spending only ones after the fixed prefix.

## Where to read the counters

Ignoring the budget, put x₀=1 and xᵢ₊₁=g(xᵢ). For all the rows in the table,

    xᵢ₊₁ = (7/4)xᵢ + eᵢ,        0 < eᵢ ≤ 14.

The convergent positive series α = 1 + Σ eᵢ (4/7)^(i+1) gives xᵢ=α(7/4)^i+O(1), with absolute error at most 56/3. Consequently, in any base b,

    log_b xᵢ = i log_b(7/4) + log_b α + o(1).

The slope is irrational, since no positive power of 7/4 is an integer. Every fixed leading digit word beginning with a nonzero digit therefore occurs with bounded gaps for all large i. To see the bounded gap, take a smaller open interval strictly inside the corresponding leading-digit interval on the unit circle. Its translates by the nonnegative multiples of the irrational slope cover the circle by density. A finite subcover gives a uniform bound. The vanishing error cannot spoil a visit once i is large.

Take i near 3 log base 7/4 of M, allowing a bounded extra number of rounds for a chosen prefix. Then xᵢ has 3 log_b M + O(1) digits and m=M−Σ_{j<i} D[xⱼ mod 4] is M−O(log M). The high digits of xᵢ are paired with padding zeroes of m. Only O(log M) checkpoints have been used.

## Even bases

Determinize and complete the automaton. In the graph where each digit of n is paired with zero for m, take a nonempty leading word u beginning with a nonzero digit and reaching a bottom strongly connected component Q. Such a component is reached by first reading a nonzero digit and then following the finite component graph. The set Q is closed under every high digit.

Choose a word w minimizing the size of the image δ(Q,w) among all words, including the empty word. For every word z,

    δ(Q,zw) = δ(Q,w).

Indeed the left side is a subset and cannot have smaller size by minimality.

Choose the actual xᵢ with leading word uw as above. Write its digits as uws. The paired digits of m entirely fit within s. If the true checkpoint is accepted, then **for every z** there exists a bridge v for which

    n' = [u v z w s] in base b

is also accepted with the same m. The state reached by uw belongs to δ(Q,zw). From the state after u, a word v can reach the required state of Q by strong connectivity. After uvzw the original state after uw is restored, and the final digit pairs are unchanged.

Let d be the length of ws and J=d·v₂(b), where v₂ counts factors of two. Take z of length 2m. Every digit preceding z is irrelevant modulo 4^m because b is even. The values

    n' ≡ [ws] + b^d [z]    (mod 4^m)

cover all residues congruent to xᵢ modulo 2^J. This follows from invertibility of the odd part of b^d modulo powers of two and b^(2m)≥4^m. Since J=O(log M), the low-digit argument forces an accepted escaping checkpoint.

## Odd bases

Let the automaton have N states. Among the states reached after the first 1 through N+1 high digits of xᵢ, some pair agrees. Write xᵢ as uvs with u,v nonempty, length of uv at most N+1, and v a loop. The m digits fit in s for large M. All u v^(1+2t) s are accepted with m fixed.

Put A=b^(length of v), p=[u], c=[v], and B=A². Subtracting the original value xᵢ from the new one gives

    b^(length of s) A (p(A−1)+c) (A+1) · Σ_{j=0}^{t−1} B^j.

The factor before the sum is nonzero and has bounded 2-adic valuation J, since b is odd and uv has bounded length. For B≡1 mod 4 the sums as t ranges over nonnegative integers cover all residues modulo every power of two. Indeed the sum of k positive terms starting at exponent zero has 2-adic valuation v₂(k). For odd k the sum is odd. Doubling the length multiplies it by 1+B^k, which has valuation one. Differences of two sums therefore have the same valuation as the difference of the lengths. This gives a permutation modulo each power of two. Thus the same low-digit argument forces an accepted escaping checkpoint.

## Consequences and limits

Every phase ends, since it spends at least one per round. If there are infinitely many refills, the budgets grow without bound. For these rows g(n)≥n+6, and a phase reaching 1 has taken at least (M−1)/2 rounds. Thus xᵢ+3≥4+3(M−1)>M. An invariant would contain a sufficiently long actual phase and therefore contain a checkpoint leading to escape. Closure would put m=0 inside it, a contradiction. If the actual trajectory escapes, closure already gives the same contradiction.

This rules out Presburger-definable inductive invariants of the specified form, since their synchronized base-b encodings are regular. It also rules out a forward-closed context-free language of normalized tape configurations avoiding spinout. Intersect such a language with the regular checkpoint shape consisting of a D head on a blank, some blank cells and a nonempty block of ones. Count the two kinds of cells after the head. These counts are semilinear by Parikh's theorem. At m=0 the actual tape is empty. Excluding that configuration while requiring closure on all single tape steps gives the forbidden checkpoint invariant.

The theorem does not rule out a finite automaton predicting the one-phase answer at the exact seed n=1. It also does not rule out a certificate sampling only refill times, unbounded strides between certified checkpoints, or a more expressive arithmetic argument. An absence of an invariant in this class is not a proof of escape.

### Background

- [Shawn Ligocki's original machine family](https://www.sligocki.com/2022/04/03/mother-of-giants.html)
- [A short proof of Parikh's theorem](https://arxiv.org/abs/1006.3825)
