# Search strategy for BBB(5,2)

1 January 2027

    1RB0LD_0LC0LB_0RE0RD_1LB1LA_1RE1RA

This document describes the search conducted on 31 December 2026. The archived programs reproduce a list of 761 transition tables, including the table above. The logs do not establish the order in which the candidates were examined or why this table was selected.

The original search tested a range of growth rates. The [follow-up experiment](#a-test-with-the-answer-known) used the growth rate derived from the known result.

## The search on 31 December

The first calculation reproduced the running times of the `0RC` and `0LD` children of the [Mother of Giants](https://www.sligocki.com/2022/04/03/mother-of-giants.html). It left the four harder children unresolved. The [notes on those machines](other/README.md) describe that work.

The broader search looked for similar behaviour in other transition tables. A machine can spend a long time in a state that moves right on every blank, then leave that state when it encounters a mark. Suppose each successive sweep has to cross a wider gap to reach a shrinking block of marks. If the last mark disappears, the next sweep may continue forever.

### Enumeration and screening

The [enumerator](search/enum.cpp) started with `A0 = 1RB`. It simulated each partial table on a blank tape, branching whenever the next instruction had yet to be assigned. It named new states in order of first use. All ten slots had to be reached within 64 transitions. The search also required a state that returns to itself on a blank. These restrictions can exclude other candidates.

| Stage | Result |
|---|---:|
| Final assignments considered with a self-loop on zero | 193,064,948 |
| Strongly connected | 181,222,588 |
| Pass the initial short screen | 116,627,876 |
| Survive the screen at 180 steps | 11,052,181 |
| Survive the screen at 900 steps | 9,774,161 |
| Machine and loop-state observations passing the 1,536-step screen | 453,253 |
| Distinct tables with fitted rules | 761 |

The [short simulations](search/trim.cpp) removed detected cycles, translations and early spinouts. The [sweep detector](search/gate.cpp) recorded runs of a blank self-loop when the tape contained a single block of marks. It looked for changes in run length and block size. The [search notes](search/README.md) and [log](search/replay.log) give the parameters.

### Experiments on artificial tapes

Waiting for a blank-tape run to produce many long sweeps is expensive. The [next program](search/mine.cpp) put the machine directly into the loop state on a blank, facing a block of 13 ones. It varied the number of intervening blanks and recorded the gap and block size when the machine returned to a comparable configuration.

The program first tried gaps of 8 through 11 cells. For promising cases it tested gaps of 0 through 49 and looked for a period of at most 16 over gaps 6 through 49. The question was whether adding a fixed number of blanks to the input gap always added a larger fixed number to the output gap, with the same charge against the block. The test allowed intermediate returns to be skipped.

Here is [row 129](search/rules.tsv#L129) of the sorted output.

    1RB0LD_0LC0LB_0RE0RD_1LB1LA_1RE1RA E 0 1 0 4 5 5,2 7,3 9,3 8,2

The loop state is E. The blank start leads to a gap of zero and one mark. No intermediate returns were skipped. Increasing the input gap by four increased the output gap by five. For an input gap of `4j + r`, the last four pairs predict the following rule.

| r | Next gap | Marks consumed |
|---:|---:|---:|
| 0 | 5j + 5 | 2 |
| 1 | 5j + 7 | 3 |
| 2 | 5j + 9 | 3 |
| 3 | 5j + 8 | 2 |

Thirteen marks were enough to detect this pattern. The experiment could not determine what happens when only one or two marks remain. Those cases decide whether the machine escapes. The [tape proof](record_proof.md) derives the rule for arbitrary gaps and handles the boundary cases separately.

### What the records establish

The [replay script](search/run.sh) generates the entire list, sorts it and compares it with [the saved list](search/rules.tsv). Only then does it search for the specific table above. The row number reflects the sort order. The search programs take no holdout list as input.

A later check with the [February 2022 enumerator](https://github.com/sligocki/busy-beaver/tree/82f9f4d2078e97c05a8314542f1a200ad13383cb) generated this table in the relevant branch and still classified it as unknown at 50,000 simulator loops. The original archive of 10,822,343 rows was not checked. The evidence concerns the analysis of this machine and the time of its last finite beep. It does not establish priority for generating the table.

## A test with the answer known

On 1 January 2027 the search was repeated. All 761 sorted rows matched byte for byte. The eight tables with period four and increment five were then simulated from a blank tape. This filter was chosen after the recurrence was known. There is no record of its use on 31 December.

| Row | Steps completed on entering the permanent blank self-loop |
|---:|---:|
| 78 | 1,388 |
| 86 | 4,262 |
| 129 | No spinout observed by step 5,000 |
| 130 | 2,374 |
| 131 | 2,360 |
| 631 | 2,021 |
| 708 | No spinout observed by step 5,000 |
| 709 | 2,029 |

The two remaining tables describe the same computation after the first three steps. Row 129 executes `A0 B0 C1`, leaving the tape blank in state D. Start there, reflect left and right, and rename D, B, C, E, A to A, B, C, D, E in that order. The resulting table is [row 708](search/rules.tsv#L708).

    1RB1RE_0RC0RB_0LD0LA_1LD1LE_1LB0RA

Rows 631 and 709 have the same fitted offsets and charges as row 129. Both escape in fewer than 2,100 steps. The fit alone would have been a poor way to predict the running time.

## How the counters work

At a checkpoint the head is in state E on a blank. There are n more blanks ahead, followed by m consecutive ones. All other cells are blank. A round fills the gap with ones, cuts alternating holes and then clears pairs of marks. Each full clearing pass removes two copies of 10 and backs up by one cell, adding five blanks to the gap. A leftover pair changes the end of the pass. On an ordinary round n grows by roughly a factor of 5/4 and the block loses two or three marks.

| Physical steps completed | Gap n | Marks m |
|---:|---:|---:|
| 71 | 0 | 8 |
| 88 | 5 | 6 |
| 148 | 12 | 3 |
| 276 | 20 | 1 |
| 370 | 0 | 23 |

With only one mark, E fills the gap and reaches that mark. A then reads a blank instead of a second mark. This different branch produces n+3 consecutive marks and resets the gap to zero. With no marks ahead, E keeps writing ones and moving right forever.

The five refill sizes are 3, 8, 23, 176 and 161,662,823. In the last phase, 64,665,865 ordinary rounds bring the block down to two marks with n congruent to 3 modulo 4. One more round erases both. Immediately after the last B1 the tape is blank. B0 then C0 take two steps without writing marks. If T is the one-based index of the last C0, E0 repeats from step T+1. For the machine restarted after step 3, the first blank return is at T−5. See [page 5 of the proof](BBB5-proof.pdf).

The table contains five left and five right moves. The Mother fixes six left and three right moves, so completing its last slot cannot give this table, even after reflection and renaming. Both designs have a growing gap, a shrinking block, a refill and a possible spinout. The solved 0RC and 0LD children grow the gap by about 7/4 per ordinary round and consume one or two marks. They reset to gap one. See [the earlier clock derivation](other/clock_notes.md).

## Reproduce

From the repository root, using Python 3.9 or newer with no packages, run

    python3 search/shortlist.py
    python3 record_clock.py

The [shortlist script](search/shortlist.py) checks the archived list, runs the eight simulations and verifies the change of initial state. The [clock script](record_clock.py) checks the tape rules on small inputs and computes the first 90 macro transitions.

To regenerate the full candidate list with GNU C++17 and OpenMP, allow about 1.2 GB of scratch space and run

    THREADS=4 sh search/run.sh
    python3 search/shortlist.py search/ordered.tsv

The two lists matched byte for byte on 1 January. Their SHA-256 digest is 61b567b4cd94e0e378b20d8853e56dd821ebf68f6728fd327283b34d69f99dca.

To check the lower bound without the search data, use C++17 and GMP on a platform with 64-bit long.

    c++ -O3 -std=c++17 BBB5-check.cpp -lgmpxx -lgmp -o check5
    ./check5

The [main README](README.md) describes the separate checks of the lower bound and exact clock. An early exploratory program incorrectly predicted another refill after processing a partial block. The [verification](record_proof.md) checks the sequence of branches by exact divisibility and computes the physical transition count separately. On 1 January, `make full` reproduced every digit in all three comparisons and rejected the deliberately corrupted certificate.
