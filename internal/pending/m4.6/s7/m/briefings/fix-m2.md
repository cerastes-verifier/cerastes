# fix-m2 (M4.6 session 7): Audit M's should-fix items in the code (two agents)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s7`). Audit M (`$S/auditor-m-report-1.md`, read its
should-fix 1 and 2 and notes 3 and 9) passed Part M's code with no blocking item. Part M's code is in the worktree,
frozen as `$S/frozen/m/` (snapshot `refs/tmp/m4.6-s7-m`). Read record 0075 item 17 with its paragraph "Amended before
Part M's code" (`internal/decisions/0075-chars-and-strings.md`) and the implementers' reports
(`$S/edg-backend-m-report-2.md`, `$S/il-analyst-m2-report-1.md`; their state files `$S/edg-backend-m-state.md`,
`$S/il-analyst-m2-state.md`). Builds only through the flock, `-j 6`; build only when the tree compiles (the other agent
may be mid-edit: coordinate through your state files). No change to any existing test, self-test case or existing
program's Viper.

**edg-backend-m2** (`src/backend/encode.cpp`, `internal/encoding.md`; report `$S/edg-backend-m2-report-1.md`, state
`$S/edg-backend-m2-state.md`, scratch `$S/edg-backend-m2/`; share 1):
- Audit M S1: a measure (`CERASTES_DECREASES`) on `main(int argc, char **argv)` reaches the checker's backstop with an
  untrue text (`$S/auditor-m/r/a30_decreases.c`). Refuse it in `give_main_entry_args` with its own text (tag as the
  parameterless `main`'s measure refusal uses, at the measure's line; say the text in your report). Look for any other
  contract clause on this entry that reaches the backstop (the auditor found only this one) and refuse each the same way.
- Note 3: the marker refusal says "on a parameter of main" when the marker is on the function
  (`$S/auditor-m/r/e10_owning_fn.c`): make the text say what is marked. The tag and line of
  `tests/memory/negative/main_args_reject_marker.c` must not change (its text may).
- Note 9 (an array bound on a prototype reported at the definition's line, `$S/auditor-m/r/h01_lines.c`): report
  whether the declaration's line is reachable cheaply; change it only if it is a one-line fix.
- When il-analyst-m3's cases are in and the tree builds: **freeze** into `$S/frozen/m2/` (three binaries, `SHA256`,
  README last with the `src/` hash `find src -type f | sort | xargs sha256sum | sha256sum`), and report the probes of
  the three programs above on `frozen/m2`.

**il-analyst-m3** (`src/viper/selftest_cases71.inc`, and `src/vir/check.cpp` only if a case shows a missing check;
report `$S/il-analyst-m3-report-1.md`, state `$S/il-analyst-m3-state.md`, scratch `$S/il-analyst-m3/`; share 1):
- Audit M S2: add the four backstop cases go-m.md item 2 listed and il-analyst-m2 did not write: a synthetic-looking
  `entry_args` clause with a third operand (`c != nullptr`, the offset form), one with `string_atom`, one with
  `implicit_atom`, and an entry that is a `predicate`; each must be refused by `check.cpp`'s `entry()` (if one is not,
  that is a finding: fix the check and say so). Show each case kills its mutant (drop the check, the case fails).
- Proof: the VIR self-test into `$S/il-analyst-m3/st/` (directory argument, never `--help`): 0 problems; `diff -r`
  against `$S/il-analyst-m2/st/`: only the new case files differ or are new; `scripts/format.sh --check`.
