# Counting physical steps in the two solved siblings

Run `python3 clock_check.py` or add `--full` for both 14,007-digit clocks.
This is a reproduction of known quasihalting machines. It gives no
new lower bound from the four unsolved children.

| E0 | Steps, first and last 20 digits | G transitions | Calls to E0 |
|---|---|---:|---:|
| 0RC | 13614443204709699538…17575156429532806563 | 28,832 | 14,255 |
| 0LD | 13614443204709699538…17575156429532778053 | 28,832 | 14,255 |

Both machines reset to budgets 4, 24 and 43,348. The 0RC machine takes
**28,510 additional steps** because it spends two more steps on each E0 call.

## Clock convention

The table, in read order 0 then 1 for states A through E, is
`1RB 1LE / 0LC 0LB / 0LD 1LC / 1RD 1RA / child 0LA`.
The bracketed cell is under the head. All missing cells are blank. Use

- `G(n,m) = [D0] 0^n 1^m`
- `F(a,b,c) = [D0] 0^a (10)^b 1^c`

The parentheses matter. Each pair is a one followed by a zero, repeated
as a unit. Thus `F(n,0,m) = G(n,m)`. A superscript counts copies.

Start on the blank tape at time zero. After `A0 B0 C1 C0` the machine
is at G(1,1). At G(n,0) every cell is blank. The clock stops here, just
after executing the last C0. From this point D0 writes ones and moves
right forever. The clock includes that final C0 and zero steps of the
infinite D0 run. It is also the one-based index of the last finite beep.

## Deriving the clock

A token such as `A1` denotes a transition by its state and scanned bit.
Read the following words directly against the table.

1. For a single remaining one, the word
   `D0^(n+1) D1 A0 B0 C1^(n+3) C0` writes a block of n+3 ones and
   returns to G(1,n+3) in 2n+8 steps.
2. With m at least two, `D0^(n+1) D1` fills the gap. A now reads the
   second one in the original block. The repeated pair `A1 E1` moves
   left twice, keeping the right bit and clearing the left.
   For odd n=2k+1, k+2 pairs land on a blank in A. The suffix
   `A0 B0 C1 C0` yields F(1,k+2,m-1) after 2n+9 total steps.
   For even n=2k, k+1 pairs followed by A1 reach E0 after 2n+5 steps.
   At this point the tape is `[E0] (10)^(k+1) 1^(m-1)`.
   The short literal suffixes in `TAILS` give the following F(a,b,m-1).

| child | a | b | steps from E0 |
|---|---:|---:|---:|
| 0LD | 1 | k+1 | 1 |
| 0RC | 1 | k+1 | 3 |
| 0LC | 2 | k+1 | 2 |
| 1LA | 4 | k+1 | 6 |
| 1LC | 1 | k+3 | 13 |
| 1RC | 1 | k+3 | 15 |

3. To clear the pairs from F, execute
   `D0^(a+1) D1 A0 B1^(a+4) B0 C0`. This fills the gap and erases
   the prefix through the next one in 2a+9 steps. When at least
   two pairs remain, the new F parameters are (a+7,b-2,c).
   With one pair, the erased one belongs to the trailing block and
   the result is G(a+6,c-1). This always has c at least one on entry.
   Write b=2q+r with r zero or one and let p=q+r. Summing the arithmetic
   progression of p pass lengths adds exactly p(2a+9+7(p-1)) steps,
   ending at G(a+7q+6r,m-1-r).

## Independent checks

The script tests 1,152 G transitions with a literal single-cell interpreter,
including all six E0 choices, n from 0 to 47 and m in {1,2,3,8}. It also
checks the blank start, chained runs and the final loop. These finite checks
catch implementation errors. The repeated instruction words above justify
the extension to large parameters.

For 1RC it reproduces G(1,1768519)
after 26 G transitions, or 663,445,078,995 raw steps, matching the
independent simulator checkpoint in the April 11 discussion below.

## Background

- [Shawn Ligocki, Mother of Giants](https://www.sligocki.com/2022/04/03/mother-of-giants.html)
- [Pascal Michel and Shawn Ligocki on the 1RC sibling](https://groups.google.com/g/busy-beaver-discuss/c/dKbhDXroxYA/m/Ak8ziwG5AQAJ)
- [Original announcement and sibling comparison](https://groups.google.com/g/busy-beaver-discuss/c/zUiw3G7hR8E)
