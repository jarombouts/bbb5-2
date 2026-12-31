# Discovery replay

This optional search isolates a subset of tables with shrinking runs of marks and growing gaps. It is a heuristic way to find candidates. None of its filters or fitted rules are used as evidence in the proof.

Run `sh search/run.sh` from the directory above this one with a GNU C++17 compiler and OpenMP. It creates just over 1 GB of temporary binary tables in this directory. The thread count defaults to four and can be set with THREADS. The run ends by comparing the sorted output with rules.tsv and printing the target row.

| Stage | Number | Meaning |
| --- | ---: | --- |
| enum | 193,064,948 | Final assignments considered with a self-loop on zero |
| connected | 181,222,588 | All states mutually reachable in the directed graph |
| short screen | 116,627,876 | Early spinouts and recurrences filtered |
| trim at 180 | 11,052,181 | Survivors |
| trim at 900 | 9,774,161 | Survivors |
| gate | 453,253 | Machine and state observations passing sweep tests |
| mine | 761 | Empirical fits on small input gaps |

The enumeration fixes 1RB, names new states in discovery order and reaches all ten instruction slots within 64 transitions. It can discard partial tables when a permanent escape is seen. The two trim stages screen for exact cycles, shifts with matching future tape and escapes. The gate looks within 1,536 transitions for runs of a zero self-loop entered with one contiguous block of marks. Its conditions are in gate.cpp. The mining code tries a synthetic block of 13 marks with different gaps, seeking a periodic affine rule for the new gap and a small charge on the block.

The files with .tsv names use whitespace delimiters. The target row reads

    1RB0LD_0LC0LB_0RE0RD_1LB1LA_1RE1RA E 0 1 0 4 5 5,2 7,3 9,3 8,2

After the machine come the loop state, initial gap and marks, a flag for skipping intermediate entries, period, and growth per period. Each remaining pair gives an offset and a charge. In this example the predicted map for n = 4j+s is 5j plus the offset for s, with a charge of two or three. Boundary cases and validity at arbitrarily large n require separate derivation. That derivation is in the main proof. The script replays discovery through the candidate list. It does not automatically prove or classify the other 760 rows.
