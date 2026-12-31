# Beeping Busy Beaver (5, 2) · A 12,533,543-digit last beep

31 December 2026 · Proposed lower bound, pending independent review

**[Five-page proof](BBB5-proof.pdf) · [Standalone checker](BBB5-check.cpp) · [Detailed derivation](record_proof.md) · [Replication log](reproduction.log)**

On the blank two-way tape in state A, the binary machine

    1RB0LD_0LC0LB_0RE0RD_1LB1LA_1RE1RA

visits **C0** for the last time at transition **T**. The first transition counts as 1. From T+1 on, it executes only E0 (write 1, move right, stay in E). The last visit to state C has the same index.

$$\mathrm{BBB}(5,2) \ge T > 10^{12{,}533{,}542}.$$

The step count is approximately $1.70294464679018 \times 10^{12{,}533{,}542}$. T begins 17029446467901806675 and ends 65083076522663906922. The complete integer is in `steps.txt`, with one trailing newline. This would improve the 14,007-digit benchmark in [Shawn Ligocki's family](https://www.sligocki.com/2022/04/03/mother-of-giants.html). The search was selective. Optimality and priority remain open. This package has had internal computational cross-checks and awaits external review.

## Origin and scope

An autonomous AI agent ran the search, derived the tape rules and wrote the checkers in response to [Nick Drozd’s challenge, exercise 4](https://nickdrozd.github.io/2026/12/08/beeping-busy-beaver-record.html). The search used the same general idea of reducing tape sweeps to two counters as in Shawn Ligocki’s work. Here the gap grows by a factor close to 5/4 per ordinary round. The number of ones after successive refills is 3, 8, 23, 176 and finally 161,662,823.

[Earlier enumeration](https://www.sligocki.com/2022/02/17/bbb-5-2-search-results.html) may already have generated this transition table. The claim for review concerns the last finite beep and its proof. We welcome references to any earlier analysis, independent implementations and corrections.

## Shortest route to review

Read pages 1–3 of `BBB5-proof.pdf` or the first two sections of `record_proof.md`. The repeated instruction words show why the two-counter description works for unbounded inputs. The tests on small tapes are useful for catching mistakes.

A single C++ file is enough to check the numerical part of the bound from scratch. It needs C++17, 64-bit long and the GMP libraries with C++ headers (e.g. libgmp-dev on Debian). It reads no data files.

    c++ -O3 -std=c++17 BBB5-check.cpp -lgmpxx -lgmp -o check5
    ./check5

The program recomputes 90 rounds from the six-step starting configuration. It then uses the identity f^k(x + 4^k h) = f^k(x) + 5^k h for the ordinary gap recurrence. The two inputs follow the same k branches by induction. This permits processing short integers at the leaves of a binary recursion. The last two rounds start with m = 4 and m = 2, both with n congruent to 3 modulo four. Their combined physical cost alone exceeds the threshold, and the second leaves m = 0.

## Check the certificate and exact time

Run the commands in the repository root. In addition to the compiler and GMP, use Python 3.9+, Make and cmp. No Python packages or network access are required. The full check writes about 180 MB of temporary files. Use a 64-bit Unix environment. The reference run used Linux.

    make check
    make full

On macOS with Homebrew GMP outside the compiler search path, use

    make full CPPFLAGS="-I$(brew --prefix gmp)/include" LDFLAGS="-L$(brew --prefix gmp)/lib"

- `make check` checks the machine's small runs, the prefix through its last refill, and the lower bound. This time the lower-bound checker uses the supplied residue sequence and a single exact divisibility test. It is independent of the standalone check, the search and the exact clocks.
- `make full` also runs the standalone check, reconstructs the residue sequence and compares it byte for byte, recomputes the endpoint, evaluates three versions of the exact clock and compares every digit. It checks the original quadratic costs modulo three primes and verifies that the checker rejects a deliberately altered, cost-preserving residue.
- `make clean` removes outputs from the Makefile. The reference data stay in place. `reproduction.log` records a clean run. Wall time varies.
- To compare to the prior benchmark, run `python3 other/clock_check.py`. The older machine with E0 = 0RC takes approximately 1.36144432047 × 10^14006 steps. The other sibling takes 28,510 fewer.

### Files and assumptions

| File | Purpose |
| --- | --- |
| BBB5-proof.pdf | Five-page proof, including the first return to blank |
| record_proof.md | Detailed derivations, clocks and arithmetic checks |
| BBB5-check.cpp | Recompute the bound without any witness file |
| record_clock.py, checks.py | Literal tape comparisons, prefix, special boundaries and rejection test |
| word.2bit | 64,665,865 residues, four per byte starting at the low two bits. Six unused high bits in the last byte are zero. Excludes the final m = 2 round. |
| lower.cpp | Prove all branches by checking the numerator modulo 4^N. Check the last two round costs exactly. |
| unpack.py, generate.cpp | Expand the packed data and generate a second copy from scratch |
| independent54.cpp | Recalculate the gap and branch counts from the iteration count |
| certify.cpp, weighted_clock.cpp | Compute exact elapsed time by two implementations of block composition |
| exact_clock.cpp | Compute time without reading the packed word, using the same telescoping identity |
| direct_mod.cpp | Compare direct quadratics with the decimal output modulo three primes |
| search/ | Optional discovery replay, 761 empirical patterns and selection limits |
| other/ | Prior benchmark, four unresolved starts, related open machine and a limitation of finite automata |

**Audit note.** An early exploration program restored skipped high digits incorrectly after a partial block and incorrectly predicted another refill. That program is excluded. The generator here discards the return value on a partial block. Both the single-file check and the independent divisibility check avoid relying on that generator. All three full clocks use equivalent algebra. The modular comparisons alone would be insufficient to establish the exact time.

## A second witness for Blanking Beaver

The original run first blanks after three steps in state D. Start there, reflect left and right, and rename old D,B,C,E,A to A,B,C,D,E. This gives

    1RB1RE_0RC0RB_0LD0LA_1LD1LE_1LB0RA

The restarted machine first returns to blank at **T−5**, giving **BLB(5,2) ≥ T−5**. The initial D0 writes a mark that survives to the first G. In a refill, each C1 removes one of at least three marks before D0 replaces it. In a split, each A1 D1 leaves a mark. The even tail retains at least one pair, and the odd tail erases only the new A0 mark and one of at least two retained marks. During a clearing pass all erasures occur in one uninterrupted B1 run. The only such run that ends with zero marks is the last one. The final B0 and C0 follow this erasure, so the first return after restarting occurs at (T−2)−3.

## Background

- [Shawn Ligocki's 2022 announcement](https://groups.google.com/g/busy-beaver-discuss/c/zUiw3G7hR8E)
- [Nick Drozd's December 2026 challenge](https://nickdrozd.github.io/2026/12/08/beeping-busy-beaver-record.html)
- [Beeping Busy Beaver definitions and scores](https://wiki.bbchallenge.org/wiki/Beeping_Busy_Beaver)
- [Blanking Beaver definition and scores](https://wiki.bbchallenge.org/wiki/Blanking_Beaver)
