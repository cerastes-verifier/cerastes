# fix-m3 (M4.6 session 7): re-read M2's should-fix items (two agents)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s7`). Re-read M2 (`$S/auditor-m2-report-1.md`: read its
should-fix 1 and 2 and note 4) passed the fix of Audit M with no blocking item. The code is in the worktree, frozen as
`$S/frozen/m2/` (snapshot `refs/tmp/m4.6-s7-m2`). No change to any existing test, self-test case or existing program's
Viper.

**edg-backend-m3** (`src/backend/encode.cpp`, `internal/encoding.md`; report `$S/edg-backend-m3-report-1.md`, state
`$S/edg-backend-m3-state.md`, scratch `$S/edg-backend-m3/`; share 1; builds through the flock, `-j 6`):
- Should-fix 2: `names_formal` (`encode.cpp` about 6732 to 6757) answers false below depth 200, while the checker's
  `mentions_formal` has no limit, so `$S/auditor-m2/p/d3_deep99.c` (an `ensures` naming `argv` under 99 `!`) reaches
  the checker's backstop with an untrue text. At its depth limit `names_formal` must answer "names it" (refuse), so
  the encoder's own refusal (`an `ensures` of "main" that names `argv``) is printed at the clause's line. Probe 60, 99,
  150 levels.
- Note 4: `internal/encoding.md` about line 510 says the measure is refused "with the text of the parameterless entry's":
  say what is true (the tag is the same; the text is its own).
- Do not chase re-read M2's note 1 (a crash at about 205 levels in the checker, on the base too): it is listed.
- **Freeze** into `$S/frozen/m3/` (three binaries, `SHA256`, README last with the `src/` hash `find src -type f | sort |
  xargs sha256sum | sha256sum`); regression: the 65 `tests/memory/**/main_args_*` files in both modes with
  `silicon_timeout`, output and Viper against `frozen/m2`: identical but the deep form. Report and hand back.

**test-mutator-m2** (`tests/`; report `$S/test-mutator-m2-report-1.md`, state `$S/test-mutator-m2-state.md`, scratch
`$S/test-mutator-m2/`; share 2; you hold the session's one `run_tests.py` runner; read `$S/test-mutator-m-state.md` for
the conventions of the Part M tests and the wrapper that runs `run_tests.py` on a frozen build):
- Should-fix 1: `tests/memory/negative/main_args_reject_decreases.c` cannot tell the encoder's refusal from the backstop
  (same tag and line). Add `main_args_reject_decreases_proto.c` with the measure on a prototype (the layout of
  `$S/auditor-m2/p/a2_proto.c`: the encoder reports the prototype's line, the backstop the definition's) and, if it
  differs, one with the measure on its own line (`a4_two.c`'s layout). Pre-register from the probes on `frozen/m2`.
- A pin for the deep form: `main_args_reject_ensures_argv_deep.c` from `$S/auditor-m2/p/d3_deep99.c`, pre-registered as
  the encoder's refusal (`unsupported_annotation` at the clause's line); it passes only on `frozen/m3`.
- When `$S/frozen/m3/README` exists: run your new files and a regression sample of 10 `main_args_*` files on
  `frozen/m3`; `--check-headers` on the new files; report and hand back.
