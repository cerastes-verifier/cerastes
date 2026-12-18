# lint-owner-c3 (a fresh instance), M4.6 session 5: the lint's rules for Part C2 (read-only globals; record 0075 item 18)

Read first: `$W/build/m4.6/s5/briefings/common.md`, `part-c2-common.md`, `build/m4.6/s5/go-c2.md`; record 0075 item 11 with "Amended before
C2's code", item 18; record 0067 items 1 and 17; **`build/m4.6/s5/part-c2-vir.md` section 4 (RO1 to RO7, the tag
`// cerastes:read-only-global GB_<name>`, the mutation battery) and section 2 (the exact Viper)**; il-analyst-c4's lint notes
(`build/m4.6/s5/il-analyst-c4-report-1.md`: the tag in `program_start`'s head, the trusted reason's suffix, the 2.10 lend row's
`assert false` with one `permission` map entry, texts "reads `K` itself" and "names it itself") and il-analyst-c5's two new shapes
(`build/m4.6/s5/il-analyst-c5-report-1.md`: a marked `assert forall k: Int :: { loc(GB_K__0(), k) } ((0 <= k) && (k < N)) ==> acc(...,
write / 2)` row at a return and before a call of a holder, and `assert perm(lvloc(GB_K__0()).lv) >= (write / 2)`); how C1's literal rules
were written and fixed (`build/m4.6/s5/lint-owner-c2-report-*.md`, Audit CL's report `build/m4.6/s5/auditor-cl-report.md`: write so that
its two blocking shapes cannot recur for read-only groups: every return carries its rows, and a value row names one block).
`W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`. **Your files:** `scripts/lint_viper.py`, `scripts/lint_mutate.py`,
`scripts/viper_tokens/`, their tests and testdata. Role `lint-owner-c3`: reports `build/m4.6/s5/lint-owner-c3-report-<k>.md`, state
`-state.md`. **Machine share: 1; every lint with `CERASTES_JOBS=1`.**
1. RO1 to RO7 by positive identification against C2's emitted Viper (`build/m4.6/s5/frozen/c2c/`'s regeneration: edg-backend-c5's report
   names its directory; else regenerate the `const_array_*` tests and S61 (b)'s `s61_b_table*` programs with `scripts/regen_vpr.py
   --cerastes build/m4.6/s5/frozen/c2c/cerastes` into your own directory), each rule with its twins in a new test class, and `ro-*` classes
   in `lint_mutate.py`. C1's literal rules stay as they are (C1's lint is committed before you change anything: the orchestrator
   tells you when you may start editing).
2. Every C2 file lints clean, and the whole regenerated corpus (C1 and C2 included) with the token check; the lint's own tests.
Report `-report-1.md` and hand back. **Audit CL2** reads your rules next, bounded as Audit CL was (hand-written Viper the lint accepts
that states a read-only fact the encoder never writes, a share above `write / 2`, a group a function does not hold or drops at a return,
or a regression against the base lint).
