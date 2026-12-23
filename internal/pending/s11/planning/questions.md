## The planning of S11 (2026-12-21): questions 750 to 757

(Text for `internal/questions.md`, folded in by S11's first close. Numbered from 750 to stay clear of M4.6 session
10's and M4.7's numbers.)

**Answered by the owner in the planning's dialog (2026-12-21):**

- **750. Spikes at planning.** Plan mode forbids writing files; the planning wanted three small spikes (the frozen
  base binary on scratch programs; emitted Viper edited by hand; the same edit timed on the merge sort), scratch
  files only in the session scratchpad, one verifier run at a time. **Answer: "Run them now"** (as at M4.5f3's
  planning). Run: four spikes (the fourth, on the residuals, after answer 751);
  `internal/pending/s11/planning/spikes.md`. Not taken: no spikes, each unknown a Step 0 table.
- **751. The three guard residuals of the same loop place** (`internal/notes/m8.md`, "Added by M4.5e2 session 5";
  all fail closed). **Answer: "Take all three"** (the widest of three options): S11 is two sessions against its row's
  "1 (short)". Not taken: leave them in M8 (the planner's recommendation); take residual 3 only if shown. *A
  correction of the question's text:* it said residuals 1 and 2 change "hundreds of programs"; the base
  regeneration gives at most 134. Spike 4 then showed residuals 1 and 2 with three correct programs that fail
  today, and no program for residual 3.

**Settled by the planner, for the owner's review (each fail closed):**

- **752. Where the cell place is emitted.** Every pointer local of an array-allocated type gets it, under `B != null
  && !tk`; not only those whose assignments show they may need it. Spike 3 saw no cost; the plan's §5 fixes the
  time rule before the session's numbers, with the narrowing by assignments as its pre-approved fallback.
- **753. The types.** Every array-allocated element type: the eight integer types and the three character types
  (M4.6 made character buffers array allocations, and spike 1 shows the limit for a `char` member). Tests pin
  `int` and `char`.
- **754. An explicit apart conjunct** between the cell place and another root's range place, although the token
  ghost implies it: a reader of the Viper (and the lint) sees a conjunct, and the audit checks the implication
  instead of resting on it.
- **755. Part U, the unit-switch sweep.** A proof of the row's claim on the corpus: to each of the 681 heap programs
  with a loop an unrelated function that allocates arrays of every element type is appended in a scratch checkout,
  and every program must keep its `expect:` lines. What it finds in a loop's places is fixed in the row; what it
  finds through record 0065 item 17's rows outside a loop (the per-type `free` rows, the `len == 1` user rows) is
  listed in `internal/notes/m4.8.md` and told to the owner at the close; a must-fail program that verifies stops
  the session unless its pin says it is a false alarm on a correct program.
- **756. Residual 3 and a fourth sibling.** Residual 3 is closed by an argument and a pair of tests if the session
  finds no program for it (table T-C); its fix is built only if a program shows it and the audit agrees with the
  premise. The cold read found one more guard of the family that `m8.md` does not name (a cell place against an
  array part whose root may be null, `lower.cpp` 28268): it is given the null test only if a program shows it in 30
  minutes (table T-B), else it is a line in `m8.md`.
- **757. Nothing of the planning on `main`.** M4.6 session 10 is live on `main`'s handoff and M4.7 on its own
  branch; the planning's one commit is on the branch `s11`, and `plan.md`'s rows and the status entry are folded in
  at S11's close (`plan-md-rows.md`, `status-entry.md`).
