# Other lines of attack

These files document the separate work on the four open [Mother of Giants](https://www.sligocki.com/2022/04/03/mother-of-giants.html) machines and a nearby example. No result here is needed for the main proof. The four remain unresolved in this work.

## Baseline

`python3 clock_check.py` reproduces both solved siblings, using the derivation in clock_notes.md. Their shared blank-tape start is G(1,1) after four steps. The checkpoint uses D, unlike the new witness, which uses E.

## What survives a refill?

Write g(n) = (7n + A[r])/4, where r is n modulo four and A[r] = 4C[r]−7r. The offsets C and costs D appear in invariants.md. In a phase the starting n is 1. When one mark remains, n+3 becomes the next budget and n resets to 1. Thus the new budget minus three is an exact record of the preceding endpoint. How much does that tell us?

Consider two histories of length b with endpoints equal modulo 7^b. Starting with carry z=0, compare their branches backward, i for the first history and j for the second. Update

    z' = (4z + A[i] − A[j])/7.

Discard choices that give a noninteger. At each step z tracks the difference (second minus first) of the two gap values modulo the remaining power of seven. Initially they agree modulo 7^b. The recurrence follows by solving for the previous gap and reducing the exponent by one.

The finite graph explored in `terminal.py` has the following implications, valid for any b.

- For 1LA the only carry is zero and the only possible pairs have i=j. The endpoint modulo 7^b identifies the last b residues.
- For 1RC and 1LC the possible carries are 0 and ±3. Nonzero carries have no outgoing edge. Each possible pair has equal cost. Only the earliest residue of the suffix can be ambiguous, and the cost word is determined.
- For 0LC all carries are between −3 and 3 and z'−z = D[i]−D[j] on every edge. The difference in cumulative cost of two compatible suffixes has absolute value at most three.

This gives information about the **preceding** phase. Predicting whether the **next** phase hits zero requires connecting its charge sequence to that exact new budget. We found no such implication. The same script checks [the alternative 1RC start in E listed by Ligocki](https://github.com/sligocki/busy-beaver/blob/e6645024ec381d56ffa2af8a856547f092a9c25f/Machines/beep/5x2-Giants#L8), which reaches a much smaller but still impractical 63-digit budget. It also checks finite suffix counts through b=8 and samples of odd moduli below 200. Run `python3 terminal.py` to reproduce them.

## Two other results to review

- `invariants.md` gives an argument excluding a particular class of finite-automaton invariants for infinite refilling. It concerns a relation closed at every counter checkpoint. It does not decide the trajectories or rule out arguments restricted to refill times.
- `floor74.md` reduces a nearby unresolved machine to an iterated floor map. The very long runtime before the next decision is unconditional. A later *last* beep is conditional on eventual escape. Run `python3 floor74.py` to reproduce the checkpoints.
