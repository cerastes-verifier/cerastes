# Soundness audit A: M4.6 Part A (record 0075 items 1 and 2), one full round, 60 minutes

You are the soundness-auditor of cerastes M4.6 session 2 (record 0075 "Chars and strings",
`internal/decisions/0075-chars-and-strings.md`; plan `.claude/plans/m4-6-chars-and-strings.md` §3 "Part A"). You read;
you never edit, and you never call the advisor. Your report comes back in your hand-back; the orchestrator saves it to
`build/m4.6/s2/auditor-report-1.md`.

**What to read.**
- The snapshot: `git diff 7246a705 refs/tmp/m4.6-s2-a1` (commit `61fc7e06`) in the worktree
  `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`; the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s2/audit-a` is checked out at
  that snapshot (read files whole there), with its frozen binaries in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s2/audit-a/build/` (`cerastes`, `cerastes-fe`,
  `cerastes-vir-selftest`, `build/env.sh`).
- The rule text: record 0075 items 1 and 2, "Not built", the P93 row of "Facts"; record 0061 item 1's table and item
  3 with question 261 (`internal/decisions/0061-quantifiers.md`, search "261"), which item 1's exception amends.
- The proofs and test results: in `build/m4.6/s2/` of the main worktree: `edg-backend-report-2.md` (the
  change, its predicate, its probes), `il-analyst-report-1.md` (the premise: no `conversion` row, the plain read) and
  `-2.md` (`check.cpp`'s twin, the self-test cases and their mutants), `test-mutator-report-1.md` (the 74 tests as
  written; their list `internal/pending/m4.6/s1/part-a-tests.md`). Two more arrive while you read: the proofs
  (`edg-backend-report-3.md`: `regen_vpr.py` and `vprdiff.py` against the baseline, `rejections.py`, `rejtexts.py`,
  the VIR self-test) and the first test run (`test-mutator-report-2.md`); read them if they are there when you reach
  item 5. The tests are the snapshot's as first written: an `expect:` line may still be corrected after its first
  run (question 160), never a verdict of an existing test.
- Decided by the orchestrator (fail closed, deviations, the consumer rule): a C23 `u8` literal and a C++ raw string
  literal initializing a character array are refused naming M8; a conversion of a conversion of a later class's
  read stays refused on both sides.

**What to decide (in this order; stop when the time box ends and say what you did not read).**
1. **Item 1's exception (F1)** in `encode.cpp` (`forall_later_class_arithmetic`) and `check.cpp`
   (`forall_multi_class`): both accept exactly a value-preserving integer conversion (target range contains the
   operand's) over a plain element read of a later class, and nothing else (a narrowing or sign-changing conversion,
   a conversion to or from a non-integer, a conversion over anything but a plain read, a unary or binary operator
   over a later class's read stay refused); the two predicates are the same; such a conversion emits no `conversion`
   row and lowers to the plain read, so the quantifier built is 0061 item 3's for an `int` element. Is there a
   program where the relaxed form verifies but is wrong (a value the promotion changes, a sign flip, a class whose
   binder is not the first's)?
2. **Item 2's bytes, zeros and fit:** element `k` is byte `k` of the constant (EDG holds bytes unsigned: plain `char`
   and `signed char` read a byte of 128 or more as that value minus 256, `unsigned char` as the byte), the terminator
   when it fits, zeros after it; `char s[3] = "abc"` has no terminator and nothing claims one; a too-long initializer
   is refused at its line (#1828 as an error, C mode); wide, UTF-16/32 and C++ `u8` stay refused; a C23 `u8` literal
   into a `char` array (the edg-backend's report says what it chose). Is any byte, sign or zero wrong for any of the
   three storages (local, global, `static` local)?
3. **Plain `char`** against both the signed and the unsigned reading in each new test: no positive verifies only
   because plain `char` is signed when a supported target could make it unsigned (record 0075 item 1 says plain
   `char` is signed on every supported target: check the driver or the EDG configuration really fixes that), and no
   twin fails only for that reason unless the test says so.
4. **Nothing assumed about a character cell beyond its type's range**: no new row, `inhale` or assumption; the cell
   field and its range rows as for `int` cells.
5. Anything in the diff that could change an existing program's verdict, Viper or position map (the proof says none).

Probes: on the audit worktree's frozen binaries only, at most 2 (while the test-mutator's `run_tests.py` or `viper_mutate.py` runs; check with `ps -eo args | awk '$1 ~ /python/ && /run_tests.py|viper_mutate.py/'`) or 4 (when neither runs) concurrent verifier runs, writing only under
`/tmp/claude-*` scratch or `build/m4.6/s2/auditor/`; stop every process you start. Report: blocking items (a wrong
program verifies, or a change that alters an existing verdict), then should-fix, then notes, each with file:line and,
for a blocking item, the program. Start with one line: PASS, or BLOCKING with the count.
