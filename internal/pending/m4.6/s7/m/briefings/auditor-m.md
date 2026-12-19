# Audit M (M4.6 session 7): Part M's code (record 0075 item 17), one full round, 45 minutes

You are the soundness-auditor, read-only. **Never call the advisor tool or spawn the advisor agent.** Time box: 45
minutes from your start (`date -u`); report at the box whatever the state. **Machine share: 3 verifier runs** (direct
`cerastes verify` or Silicon; **never `scripts/run_tests.py`**: another agent holds the session's one runner; run
Silicon under `setsid -w timeout 300`, not plain `setsid`, which returns at once; stop every process you start; after
a timed-out run kill its process group and check `ps` for its `z3`/`java`). Write your report to a scratch file and hand
back its path, the verdict (PASS, or BLOCKING with the list) and the blocking list.

**What is being built.** `main(int argc, char **argv)` becomes the program's entry (record 0075 item 17 and its
paragraph "Amended before Part M's code (session 7 ...)", `internal/decisions/0075-chars-and-strings.md`, about lines
715 to 790). The trusted `program_start` gives `0 <= argc`, a read share of `argv[0 .. argc]`, `argv[argc] == NULL`,
each `argv[i]` below `argc` non-null and well formed, and `ARGV_LIVE(block_of(argv[k]))` (an uninterpreted function, no
axiom); the use row of a pointer value in the entry's body gains `|| ARGV_LIVE(block_of(t))`. A pre-code read (Audit
M0, `build/m4.6/s7/auditor-m0-report.md`) passed with seven should-fix items, now built; its premises (i) to (iii) are in
the record's amendment. C23 5.1.2.3.2 (2) is the source of every fact.

**Materials** (W = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, S = `$W/build/m4.6/s7`):
- the code: `git -C $W diff 98316ff2 refs/tmp/m4.6-s7-m` (`src/backend/encode.cpp`, `src/vir/*`, `src/viper/*`, the
  self-test cases `src/viper/selftest_cases71.inc`, `internal/encoding.md`, the record);
- the audit worktree `$S/audit-m-wt` (a detached checkout of that snapshot; its `build/env.sh` points at the frozen
  binaries `$S/frozen/m/`; the 57 tests `tests/memory/main_args_*` and `tests/memory/negative/main_args_*` are copied
  in); the base's binaries are `$S/frozen/base/` (the tip `506c145d`) and its outputs `$S/base/` (`st/`, `vpr/`);
- the implementers' reports: `$S/edg-backend-m-report-2.md`, `$S/il-analyst-m2-report-1.md`; the designs
  `$S/design-m-encoder.md`, `$S/design-m-vir.md`, `$S/m0-decisions.md`, `$S/go-m.md`.

**Questions** (a finding is a concrete program with the run that shows it):
1. Nothing assumed beyond C23 5.1.2.3.2 (2): every row `program_start` states in the emitted Viper of a test (regenerate
   one: `$S/frozen/m/cerastes verify <file> --keep-vpr` or the `silicon_timeout` hook), and nothing else trusted.
2. `program_start` vacuity: an `assert false` (a `check(0)`) after it fails, with globals, with literals, with both.
3. The record's premises on the emitted Viper: (i) every `==`/`!=` of pointers in the entry carries the
   pointer-comparison row, unprovable for `argv[i]` against another block's pointer; (ii) no contract equality reaches
   the entry unproved; (iii) one `program_start` call with the entry's own formals. Can any program prove
   `ARGV_LIVE(block_of(q))` for a block that ends (freed, a local after its scope, a callee's local), or carry the
   disjunct into a method other than the entry?
4. The refusals: every `main` with parameters that is not the entry form is refused at its line (or is an ordinary
   function where the encoder says so, e.g. a C++ `main` in a namespace), and nothing reaches the backstop; the
   synthetic clause is never printed and no user contract reaches the entry through it (an `ensures` atom, an `ensures`
   naming `argv` under `old`, a `requires`).
5. An existing parameterless `main` stays byte-identical (sample `$S/base/vpr` against a regeneration).
6. Audit M0's note 2 (the branch where `argv` equals a read-only global of `char *` cells): is a `const` array of
   `char *` a read-only block in the encoder (record 0075 item 11 says only integers and characters), i.e. can the C
   program exist?
7. A store to `argv[i]`, a `free` of `argv` or `argv[i]`, a write or read of `argv[i][j]`: each fails.
Not in scope: the lint rows for Part M (written after this round; a separate read). Known and fail closed, not
findings unless you show more: a function with a range place, a string literal and a loop is an internal check (exit
3) on the base too (`$S/il-analyst-m2/c/litloop.c`); a predicate loop in the entry with arguments is refused.
Report: the verdict, each blocking item (a wrong verdict possible) with its program and run, each should-fix (fail
closed but wrong), each note; what you did not get to.
