# Audit OL (Opus): the lint's rule for `old` of a member in a loop (lint_viper.py 6094e5c78656); 2026-12-27 20:22 to 20:43 EST

**Verdict: the rule holds. BLOCKING, one item, by record 0082 item 11's own rule (a limit without a carrier): no lint change is needed, one must-fail file and two sentences close it.** No wrong verdict of the tool found.
`A` = S/auditor-ol (programs `A/c`, planted text `A/v`, emitted text `A/emit`, scripts and raw results `A/p`).

## Blocking
1. **Three faults that lint clean, let a wrong program verify, and that I found no test for.** All in a clause that reads one member in both states.
   (a) The old read's own rows missing: its framing rows dropped (or copies of the current read's), its flag line asked over the current read's conditions. The likely fault: a lowering that skips a member's rows because the member has some already, whatever the state.
       `A/c/a.c`: `permission` before; planted (`a1`) lint clean, Silicon verifies. `raised_count` reads the old value alone, so it does not turn red. The record names the general limit ("may miss the rows of the second", line 306 ff.), its carriers read the current state only.
   (b) `old` added to one of two current reads (`A/c/f.c`, `adds`; plant `f1`): `invariant-preserved` lost. The record lists it (item 11, "or added to one of two or more current reads"); the carrier landed (`two_reads`) covers the dropped half only.
   (c) The states of the two reads exchanged, `p[k].y <= old(p[k].y)` as `old(p[k].y) <= p[k].y` (`f.c`, `swaps`; plant `f2`): `invariant-preserved` lost. NOT on the list (one read of each state, not "two or more"); the relations over one member in the tests I read are symmetric.
   **Repair, tried:** `A/c/old_reads_apart.c`, one function per fault and a fourth for a second old clause over the first's conditions (`two_clauses`). frozen/o2, c23: `permission @ L40`, `permission @ L54`, `invariant-preserved @ L67`, `@ L80`.
   All four faults planted at once (`A/v/all4_*`): lint clean, Silicon 5 errors before, 0 after. Add (c) to the sentence, and to the presence sentence "nor whether an old read has rows of its own beside a current read's". c++20 not run.

## Should fix
2. **The mutation class `fq-leaf-old` changes a clause but not its copies** (`_fq_old_mutants`: `{n: ...}`). A clause stands again as the prior of later lines, so an older rule ("a quantifier of the prior is not an earlier clause") refuses the mutant and hides whether rule (d) does. In my own one-line battery that rule alone refused 199 of 1,236.
   With every copy changed too, the member rule still refuses all but the listed kinds (below), so nothing is open today; the class should change the copies, or a later loosening of (d) would not show.

## Notes
3. The guard of an old read taken in the other state in its rows and flag line alike (`c1`, `c2`, `c3`, `k1`) lints clean where the clause reads the guard in both states. I found no program that verifies wrongly by it: the leaves of one root share permission and `must_init`, `requires` may not read a `must_init` element, a guard that reads memory beside two roots is refused. A sentence, no carrier.
4. One of two old reads replaced by its dummy `0` lints clean ("is not its dummy", listed). A scalar `old(a[k])` beside a member is not read (dropped, interval moved, another base: clean), the same as in a scalar clause; named by the author.

## What held
- **(1)** `old` dropped or added on a value, a flag, a row, one at a time: refused, but for 1 and 3. All alike on `claims_x` (dropped: `cx1`; added: `cx2`): lint clean, listed; its error is lost in both, so it is the carrier.
- **(2)** Another structure type's range, the guard dropped, the interval moved, the body's copy for the parameter, a place of the loop (a local array beside the range), inside `old` alone or in every row: refused.
- **(3)** Every group of equal rows or flag lines dropped, 141 groups in 9 files with inner and second loops: only obligation lines are clean. Old rows over the loop's places, or dropped with the flag line moved to those places: refused.
- **(4)** `old` around the quantifier, the prior, the consequent, the bare read; doubled; labelled (also in a `check`); no test; `null`; a guard `false`, `&& false`, `&& (0 == 1)`: refused. (`old` around a `decreases` obligation is clean; it reads no heap.)
- **(5)** Scalar `old`: 253 mutants of 3 files, before against after: 0 differ. Legal text: 18 new programs (division, shift, `bool` guards, mixed states, a range given away): 0 refused.
- `two_reads`' fault on my copy of that program (`b1`): lint clean, 1 error before, verifies after.

## Not covered, not reproduced
An `ensures` site by reading only (`entry_sites` takes `requires` alone); three binders; `old` in two slot classes beyond the row drops; the author's sweep (2,637 mutants), the 125 `fqm_*`, the suites and the token table. 20 prover runs, one at a time; no process of mine is left. No `counsel` or `advisor` call.
