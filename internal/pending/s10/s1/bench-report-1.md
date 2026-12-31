# bench: report 1 (S10 s1)

**Done.** `internal/pending/s10/tools/`: `attack.py`, `sweep.py`, `leakcount.c`, `README.md`, `controls/` (c1 to c7,
canary_leak.c, canary_uninit.c).  Nothing else in the tree touched.
`S10_SHARE=bench S10_RUNS=2 python3 internal/pending/s10/tools/attack.py --self-check --msan`: 7 controls and 3 canaries
(leak count, lint refusal of an injected `inhale`, MSan), 0 failed, both modes.  `sweep.py` run on a 3-row TSV and a
2x2 grid.  Frozen sums checked after: ok.

**c2 and c7** as the coordinator settled them: c2 expects `error permission` (note cites error-messages.adoc 1006); c7
(`return p == q;` after `free(p)`) expects `error lifetime`, runs clean.

**attack.py changes since the coordinator's message** (all defects, or c7):
1. An interrupted attack.py (TERM, INT) could orphan native runs started while it was stopping (up to 10 s CPU each);
   now no child starts once stopping.  Retested: no leftover.
2. The control count 6 -> 7.
3. A second `--msan` run into the same case directory failed with `PermissionError` (the copies of the read-only frozen
   vlibc stayed read-only).  Fixed.  A case directory that failed this way before the fix is refused as "not a bench case
   directory": `chmod -R u+w` it and delete it, or give another `--out`.

**Deviations.**
- c3 is probe a2 word for word plus a `main` that calls `f` (without one nothing runs, so "no witness" says nothing).
- c6 hides its `main` from the tool (`#ifndef __CERASTES__`): it prints `VERIFIED + WITNESS` by construction, no finding;
  it is the one control that shows the bench can report one.
- An extra file `leakcount.c` (a malloc counter): no sanitizer reports a leak on this Mac and `leaks(1)`/LSan miss a lone
  lost block.
- `invalid-pointer-pair` checking is on at -O0 only: at clang -O2 it reported a right program.

**Left over: PID 13943** (`./leak.gcc-16`, my probe: gcc ASan with `detect_leaks=1` spins on this Mac), one core, since
about 18:12.  It is in process group 13915, the shell of my background Bash call b3r2vbzyb, so `stopours.sh -n 13943`
refuses ("a shell of the session"), rightly; I have no TaskStop.  Nothing was killed.  `attack.py` never sets that option.

**Not checked.** A real status 3 or a real Silicon `--timeout` run (classified from the driver's strings, tried on
synthetic input only; the memrun limit, 137, was tried for real); a lint refusal other than the injected `inhale`; a
program using headers from /usr/local/include (the frozen build does not see them).  `vlibc_malloc` and C++ `new` blocks
are not counted as leaks.  The printed verify time includes waiting for a memrun slot.

**Counsel calls:** none.  **Questions:** none open.
