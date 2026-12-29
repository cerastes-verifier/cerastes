# mutator-lane2 report 1 (M4.5e3 session 5): item 1 done (23:43Z)

**No hole found and no wrong program verified with any Viper as emitted.** (M/out/VERIFIED_* are MUTANTS that verify: killed mutants.)

M = S/mutator-lane2. Base: frozen S/frozen/asm; Viper regenerated from W's tests as they stood at 23:01Z (M/vpr, hook, no prover; 42 files; not S/asm/vpr, whose
`forall_argument_reads_check` is older). All 15 must-fail files give their expected reports in c23 from that Viper (bases.json). c23 only. 2 runs.
Tools: M/lane.py (base/list/run), kinds.py (+ kinds_own.py). No tree file changed. No counsel call.

## Numbers
| queue | what | recorded | killed | not run (passing) | same |
|---|---|---|---|---|---|
| own + drop01 + drop2 | row and clause drops, failing rows and all clauses, 15 must-fail files; f__wf included | 176 | 81 | 71 | 31 (29 passing invariant clauses run before the filter, 1 redundant conjunct, 1 sibling E row) |
| local | the `check`'s local | 92 | 67 | 0 | 25 (below) |

`check` local, must-fail files: stale (earlier local) 7/7 killed; early 17 of 21; one less 11 of 22; zero 14 of 22 (the rest: the claim is false for both values).
Positives: dropped, late 10/10 turn red; four/one more 8 of 10 (the claim holds on the longer range).

## The kinds of the count's own rows (26): 11 exercised, 15 by no must-fail
- Lint REFUSES the drop (3 kinds): the permission row of the read in its other three provenance wordings.
- Lint admits the drop (12 kinds), none a soundness hole by reading (the access or framing row of the same read fails on the same states, or the general load path
  emits them): element count through a pointer (forms/adds/outside: 4 body, 2 wf), loop-invariant rows of an element count (null, forms, index: 3), the loop
  framing rows of a local whose callee kept it (Audit CL N3, fails closed by the flag line: 1), `calls _, which reads _` in f__wf (older, member arrays: 1),
  signed subtraction overflow in f__wf (`forms` positive only: 1). Draft twin for the last and for one pointer-read bound: M/drafts/ (not yet run).
