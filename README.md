# Beeping Busy Beaver (5, 2)

The proposed lower bound is

$$\mathrm{BBB}(5,2) \ge T > 10^{12{,}533{,}542}.$$

The following machine executes `C0` (state C, reading 0) for the last time at step $T$.

    1RB0LD_0LC0LB_0RE0RD_1LB1LA_1RE1RA

The machine starts in state A on a blank tape infinite in both directions. Steps are numbered from 1. At step $T$ the machine enters state E on a blank tape. From step $T+1$ onward it writes a 1, moves right and stays in E at every step.

$T \approx 1.70294464679018 \times 10^{12{,}533{,}542}$. The exact value in [steps.txt](steps.txt) has 12,533,543 decimal digits.

The search covered a subset of five-state binary machines. The bound awaits independent verification.

## Calculation

The [proof](BBB5-proof.pdf) divides the run into rounds starting after step 6. At the start of each round the head scans a 0 in state E. To its right are $n$ zeros followed by $m$ ones. All other cells are blank.

When $m=1$, the next round starts with $n+3$ ones and no gap. This happens five times. The successive counts are 3, 8, 23, 176 and 161,662,823. After the fifth refill, the machine takes 64,665,866 rounds to reach $m=0$. The last two rounds take more than $10^{12{,}533{,}542}$ steps in total. The [derivation](record_proof.md) gives the recurrence and the step count for each case.

## Verification

[BBB5-check.cpp](BBB5-check.cpp) checks the lower bound without reading any data files. It requires C++17, a 64-bit `long` and GMP with C++ headers (`libgmp-dev` on Debian).

```sh
c++ -O3 -std=c++17 BBB5-check.cpp -lgmpxx -lgmp -o check5
./check5
```

Run `make full` in the repository root to recompute $T$. This requires a 64-bit Unix system, Python 3.9 or later, Make, `cmp` and about 180 MB of temporary space.

On macOS with GMP installed via Homebrew, specify the include and library paths if necessary.

```sh
make full CPPFLAGS="-I$(brew --prefix gmp)/include" LDFLAGS="-L$(brew --prefix gmp)/lib"
```

| Command | Operation |
| --- | --- |
| `make check` | Tests the tape rules on small inputs, checks the first 90 rounds and verifies the lower bound using [word.2bit](word.2bit). |
| `make full` | Runs `make check` and the C++ checker, regenerates the certificate and compares three computations of $T$ with [steps.txt](steps.txt). It also checks the step count modulo three primes and tests rejection of a modified certificate. |
| `make clean` | Removes generated files. |
| `python3 other/clock_check.py` | Reproduces the 14,007-digit step counts for two machines in [the 2022 analysis](https://www.sligocki.com/2022/04/03/mother-of-giants.html). |

The [verification log](reproduction.log) records a run on Linux. All three computations of $T$ use the same algebraic identity. The modular checks sum the original quadratic costs directly.

An earlier search program incorrectly restored the high digits of $n$ after a partial block and predicted a sixth refill. The current generator discards the result of a partial block. Both lower bound checks avoid this calculation.

## Blanking Beaver (5, 2)

The tape first returns to blank after step 3 in state D. It next returns to blank after step $T-2$. Starting in D, reversing left and right and renaming the states gives the machine

    1RB1RE_0RC0RB_0LD0LA_1LD1LE_1LB0RA

Its first return to blank occurs after $T-5$ steps. Hence $\mathrm{BLB}(5,2) \ge T-5$. See page 5 of the [proof](BBB5-proof.pdf).

## Search history

On 31 December 2026 an AI agent ran the [search](search/), derived the tape rules and wrote the verification programs for [exercise 4 in the Beeping Busy Beaver post](https://nickdrozd.github.io/2026/12/08/beeping-busy-beaver-record.html). The calculation uses the [two-counter method](https://www.sligocki.com/2022/04/03/mother-of-giants.html) to describe tape sweeps.

[The 2022 enumeration](https://www.sligocki.com/2022/02/17/bbb-5-2-search-results.html) may have generated the same transition table. Priority for the table and for the calculation of $T$ remains unconfirmed. Calculations for related machines are in [other/](other/).

The [search strategy](DISCOVERY.md) was reconstructed on 1 January 2027 from the saved code, logs and list of 761 candidates. The [follow-up experiment](search/shortlist.py) used the known result to narrow that list. The original records do not show the order in which the candidates were examined.
