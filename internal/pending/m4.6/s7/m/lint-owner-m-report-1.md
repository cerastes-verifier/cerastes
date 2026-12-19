# lint-owner-m report 1 (M4.6 session 7, phase 1: design only)

**Outcome.** The design is in `$S/design-m-lint.md` (S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s7).
I edited no file outside `$S/lint-owner-m/`, the design, this report and the state file. No process of mine runs.
`design-m-vir.md` and `design-m-encoder.md` did not exist when I finished, so every exact text is S61 (e)'s; nine
places where the encoder may differ are marked ALIGN 1 to 9 (design section 7), each one builder or one regex.

**Findings [R]** (commands in the design, probes in `$S/lint-owner-m/probe1..3.vpr`, `fx/`):
1. The base lint refuses the verifying S61 fixture at line 35 (program_start with no global), and at lines 76, 77, 81 (the
   `write / 2` invariants and the `ARGV_LIVE` invariant). So Part M needs acceptance changes as well as pins.
2. The base lint accepts every escape of item 17: `ARGV_LIVE` declared twice, an extra domain function, a bodyless trusted
   method with `ensures ARGV_LIVE(b)`, `requires ARGV_LIVE(b)`. Nothing pins `domain Block`'s functions. All 339 testdata files'
   domains hold only the eight fixed functions, `GB_x` and `LIT_k`, so a closed list refuses no existing file.
3. A bodyless method with a trusted tag is accepted whatever its text (decision 0012 item 1); only the names the lint knows
   are pinned. So the pin for `ARGV_LIVE` has to be a token sweep, not a method rule.

**Design in one paragraph.** One new section, `lint_entry_args`, run first; it reads and masks (as `LiteralRows` does) the
entry's 13 `program_start` rows (compared `_exact`, never `norm_viper`), the entry's loop invariants that carry the group
(all three or none, entry only), and the load-row disjunct (two exact shapes); the head, the call `program_start(A, V)` with
the entry's own formals, the declaration (once, after `lvloc`, iff the entry has the formals) and a closed list of `domain
Block`'s functions. A final sweep refuses every other line that contains the substring `ARGV_LIVE`: that is the soundness
pin (only `program_start`'s row 13 states it; an occurrence anywhere else is a use or a check, and the sweep refuses it
anyway). Mutation classes `arg-*` (about 45, with 2 controls) and twins (one per class, plus 12 hand-made escapes, each
answered by a named rule) are listed; non-vacuity is shown directly against the tip's lint for the classes that edit legal
tip files (the base accepts them: probes) and by ablating the one rule function for the classes over entry files (the base
cannot judge an entry file at all, so a base comparison there would be vacuous: it refuses the file as a whole).

**Answers to the brief's questions.** Non-entry method carrying `ARGV_LIVE`: never, in this lint (a callee given `argv`
fails the load row: fail closed); whether the disjunct is printed in every method's body or the entry's is ALIGN 5, the
lint's rule B reads bodies either way. The disjunct only in a program with the entry: D2/B4/S. Second `program_start` call,
regrouped row, axiom, fact in another method's `ensures`, disjunct without the entry: each a twin (section 8).

**Decisions / needs for the orchestrator.**
1. Settle ALIGN 1 to 9 with il-analyst-m and edg-backend-m before my code phase (most important: 3 place of the 13 rows,
   5 and 8 which methods and which pointer uses print the disjunct, 6 literal `write / 2` or a ghost amount in the entry's
   loop invariants, 4 call-first or copies-first in the entry). I will re-read both designs and update the design file.
2. D3 (closed list of `domain Block`'s functions) is the one tightening beyond the brief; it refuses no existing file.
   Say if you do not want it.
3. Code phase needs: `$S/go-m-lint.md`, lint-owner-g's commit, and the entry's Part M test outputs for the corpus
   (`scripts/testdata/part_m/emitted_*.vpr`); until then my fixtures are hand-written from this design.
4. The base lint's `program_start` of an entry-only program (no globals, no literals) needs `has_start()` (`lower.cpp:13288`)
   to be true for it: il-analyst-m's.

**Not run:** no lint run over the corpus, no mutation run, no test (design phase).
