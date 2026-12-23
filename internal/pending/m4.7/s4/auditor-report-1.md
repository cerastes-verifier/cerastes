# Audit M (M4.7 session 4): the merge commit b0b4fb58 (parents ea9af945, ff30f999; base 6e27aaf7)

Auditor, 2026-12-23 02:07 to 02:22 UTC. Binaries: `$S/frozen/base1/cerastes` (the merge) and `$S/frozen/base0/cerastes` (the branch before it), sources read in
`$S/base1-wt` and through `git show`; nothing read or run from `$W/src` or `$W/build/cerastes`. [R] = read in code or in output I produced; [I] = inferred.

## Verdict

**No blocking issue. No defect of the merge found.** One should-fix (a coverage gap, no wrong behaviour seen), four notes.
Every false claim I planted in a program that joins a form of each side was reported by the merged binary; every correct such program verified, apart from one whose
failure is the same before the merge (note N2) and one that was my own mistake (p8_ok, corrected as p8b_ok).

## Blocking

None.

## Should fix

**S1. Nothing in the suite pins a program that has a form of each side** [I: the branch's tests predate S11 and main's tests hold no function pointer; I did not grep the
suite for a counter-example]. The merged binary's verdicts on such programs are right in every probe below, but no test would notice a later change that breaks one.
Candidates, all under `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/audit-m/`, with the verdicts I observed in `--std=c23` (the test owner
pre-registers the expectations; mine are observations, not `expect:` lines): `p1_ok.c`/`p1_bad.c` (19b beside a call through a contract type in the loop),
`p4_ok.c`/`p4_bad.c` (19a's one-cell place of a cell that a call through a contract type returned, a `static` local held), `p5_ok.c`/`p6_bad.c` (19a, a `static` local,
a callee without a body that keeps the cell: `less_kept_statics`), `p2_ok.c`/`p2_bad.c` (S11's loop inside an implementer), `p8b_ok.c`/`p8_bad.c` (a heap array, a
maybe-null range, a lend to a contract type in the loop).

## Notes

**N1. `cell_suffix` now meets S11's one-cell place (for Parts C and R; fail-closed today).** S11 took `whole_place` out of `cell_less`
(`src/vir/lower.cpp:26740-26741`), so `pl.suffix = cell_less ? std::string() : cell_suffix(c.type)` (`lower.cpp:26756`) now asks `cell_suffix` for the pointee of a
pointer local of an array-allocated type, which before S11 it never did [R]. The branch's `cell_suffix` (`lower.cpp:3675`) is an internal error for an `is_fn` type
(`lower.cpp:3708`) [R]. Unreachable at this commit: `check_program` refuses every position that holds a pointer to a function (`src/vir/check.cpp:1440-1458`, "M4.7, not
built yet") [R, read only; not probed]. When Part C opens the pointee of a pointer and Part R the arrays, this call and S11's suffix comparisons (`old_suffix`,
`pl.suffix == h.cmp`, `lower.cpp` around 28494-28511 and 29008-29013) see the new `v_fn_...` suffix: a must-fail test of an array-allocated block of function pointers in a
loop belongs with that work.

**N2. Not the merge's: a cell handed back by a callee cannot be written in a loop unless its type is array-allocated somewhere in the unit.** `p7_ok.c` (S11's
`tests/memory/heap_array_loop_cell_callee.c` without its unrelated function `g`, no function pointer, no `static`) is refused by base1:
`p7_ok.c:20: error: permission: writes `*r` without owning it: ...`; `p3_ok.c` (the same through a contract type) fails the same way on base1 and on base0, and `p4_ok.c`
(= `p3_ok.c` plus a function that calls `malloc(n * sizeof(int))`) verifies on base1 [R]. A false alarm, fail-closed, older than the merge. Whether it is a known limit:
**not determined**; record 0065 (`internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md:1041`) says that decision 0047 item 10 gives such a local the one cell
`*B`; what would settle it is that record's text on a cell that a callee handed back (no token) and one run of `p7_ok.c` on main's own binary.

**N3. The two sides both created `src/viper/selftest_cases75.inc`.** The merge keeps main's under that name (identical to `ff30f999`'s: no hunk against it) and the
branch's as `src/viper/selftest_cases80.inc`, byte-identical to `ea9af945:src/viper/selftest_cases75.inc` (`git diff` of the two blobs is empty), included at
`src/viper/selftest.cpp:1623` after 75 and 76 [R]. No case name of 80 occurs in 75 or 76 [R, by a regular expression over the first string argument of a call at the start
of a statement: partial]. The self-test itself: not run by me.

**N4. A verdict that the merge moves, as S11 intends.** `p5_ok.c` (a `static` local, a cell from a callee without a body, `int` array-allocated) is an error on base0
(`p5_ok.c:23: ... writes `*r` without owning it`) and verified on base1 [R]; the program is correct, and its wrong twins (`p5_bad.c`, `p6_bad.c`) fail on base1 at every
planted line.

## 1. Function bodies that both sides changed

Method: for each file changed on both sides, the hunks of `git diff -U0 ea9af945 b0b4fb58` (main's edits) and of `git diff -U0 ff30f999 b0b4fb58` (the branch's) mapped to
the enclosing definition of the merged file (`audit-m/both.py`, `audit-m/both_py.py`) [R].

- `src/vir/lower.cpp`: one body, `loop` (27894). Main at 28494-28511, 28800, 28844-28852, 29008-29013 (the guards and case splits of the places); the branch at
  28700-28702 only (no range invariant for an `is_fn` local). Disjoint statements; the branch's line reads nothing that S11 changed [R].
- S11's other edits are `Place::whole`, `apart_unless_null` (26176), `loop_places` (26185-26996) and `flag_follows` (32623); the branch changed none of them [R]. No
  call of `cov_of`, `may_cover`, `less_kept_statics`, `in_dispatcher`, `rooted_at_static` or `static_of_implicit` stands inside any of the four bodies (their call lines:
  7533, 12538-13766, 15600, 15604, 18848-19248, 20466, 22545, 23262, 24567, 36307, 36349) [R]. So S11's edits do not rest on the branch's covers, dispatcher or
  `static` atoms through a call; what they share is run-time state, which the probes of section 2 exercise.
- Helpers the branch changed that S11's bodies call: `site_pointee` is now `atom_pointee` (`src/vir/vir.cpp:3872`), the same three statements as before [R];
  `cell_suffix`: note N1.
- `src/backend/encode.cpp`: no body changed by both (main: 15 lines in `verify_encode`). Merged order there: the four text gates (47038, 47043, 47048, 47053), then
  `vir::check_program` (47059) [R].
- `src/backend/annotation_checks.cpp`, `src/backend/diagnostics.def`: no definition changed by both; the 101 diagnostics are the branch's 99 plus main's 100 less the
  base's 98 [R].
- `src/viper/selftest.cpp`: the include list only (note N3).
- `scripts/run_tests.py`: `parse_header` (the branch's `function-type:<row>` arm at 570-579, main's `rejected <tag> @ none` arm at 597-599: two arms of one chain) and the
  class `Expectation` (fields of each side) [R]. The 123 top-level functions are complete [R].
- Hand-resolved files: no conflict marker in `src`, `scripts`, `include`, `tests/README.md` [R]. Test methods, as multisets of (class, name): `scripts/test_lint_viper.py`
  2585 = 2531 + 2494 - 2440, `scripts/test_run_tests.py` 1470 = 1453 + 1457 - 1440, nothing lost, nothing doubled [R]. **Not run:** these two suites, the self-test, any
  `run_tests.py` run (none was given to me).

## 2. A rule of one side against a form only the other has (merged binary, `--std=c23` only)

Each wrong file holds one false claim per function (after `p5_bad.c`, see below). "Reported" = the driver printed an error at that line [R for every line below].

| probe | forms joined | observed |
|---|---|---|
| `p1_ok.c` | 19b (a maybe-null structure parameter beside a local block) + a call through a contract type in the loop | verified |
| `p1_bad.c` | the same, five false claims | all reported: 32 `invariant-preserved` (the callee gets `o`), 67 and 70 `check` (vacuity in the loop; a value the callee may have written), 90 `null-dereference` of `o`, 111 `null-dereference` "calls `b`, which may be null" |
| `p2_ok.c` | S11's loop inside an implementer of a contract type, called through the dispatcher | verified |
| `p2_bad.c` | the type promises more than the implementer; a block used after the hand-over to the type | 52 `function-type: [postcondition]`, 62 `permission` |
| `p3_ok.c` | a cell returned through a contract type whose implementer hands out a `static` local, written in a loop, `int` not array-allocated | **error** `p3_ok.c:28 permission` on base1 **and on base0**: note N2 |
| `p4_ok.c` | `p3_ok.c` with `int` array-allocated: 19a's one-cell place | verified |
| `p4_bad.c` | the same, false claims | all reported: 33, 36, 57 `check`; 75 `permission` (the `static` local `s` passed to a callee that keeps it), 76 `permission` (read after the hand-over), 94 and 95 `check` (a `static` local's value after calls through the type) |
| `p5_ok.c` | 19a + a `static` local held + `put(r)` without a body, which keeps the cell (`less_kept_statics`) | verified on base1 (error on base0: note N4) |
| `p5_bad.c` | five claims in ONE function | 24 and 27 reported only: my probe's fault (a failed `check` is assumed afterwards, so the later lines were unreachable); redone as `p6_bad.c` |
| `p6_bad.c` | the same, one claim per function | all reported: 26 `check` (the loop writes the `static` local), 47 `check` (its value after a callee without a body), 68 `permission` (read after `put`), 85 `check` (a value the invariant does not carry) |
| `p8_ok.c` | a heap array + S11's maybe-null range + a lend of `&p[i]` to a contract type in the loop | error `uninitialized` at 28: my probe's fault (the cell was never written); `p8b_ok.c` (with `p[i] = 0;`) verified |
| `p8_bad.c` | five claims | all reported: 29 `check`, 52 `null-dereference`, 78 `lifetime`, 94 `permission`, 117 `check` (beside the `uninitialized` row of the probe's own mistake in each function) |

Their Viper holds the forms meant [R, by count]: `p1_ok` 4 conjuncts `(O != null) ==> (block_of(..) != block_of(O))` and 2 lines naming `fnptr_call_`; `p4_ok` 36 lines
naming `tk_` and 2 naming `fnptr_call_`; `p5_ok` 31 lines naming `tk_`.

M4.6's text refusals against a contract on a typedef (base1; rejected before any Viper) [R]:
- `t1_typedef_linux.c` (`linux` read inside the `requires` of a contract type): `line 5: error #cerastes-config_macro_read`; the routine twin `t1_routine_linux.c`: the same
  tag at its line 5.
- `t2_typedef_optimize.c` (`#ifdef __OPTIMIZE__` choosing a macro that only the typedef's contract reads): `line 4: error #cerastes-config_macro_read`.
- `t3_typedef_ambiguous.c` (the `1'0 /*` text, the value read only by a contract type's `ensures`): `line 5: error #cerastes-ambiguous_source_text`.
- The three rules read the files' text and macros, not the entities that carry an attribute [R: the lists that main's new code in `annotation_checks.cpp` walks are
  macros, source files and scan results], so the contract's place on a `tk_routine` type entry does not take it out of them [I beyond the three probes].

## 3. The lint

- The only top-level definition of `scripts/lint_viper.py` that both sides edited is `_lint_vpr_once` (the order of the calls: the branch's `lint_kept_static_lends`,
  `lint_fnptr`, `lint_static_atoms` at 22266-22279, main's `lint_cell_place_chains` and `lint_carried_exemptions` at 22423 and 22452); no list, regular expression or class
  was edited by both [R]. Top-level functions: 677 = 664 + 641 - 628, none lost [R].
- Main's widening and its binding stay together: `null_tested_alias` is admitted only through `carried_term_family` (5478), whose callers are `forperm_exemption_problem`
  (one call, 9313, with `lineno in loop_rows`) and `carried_binding_problem` (run by `lint_carried_exemptions` over the same `loop_rows`, 22452); the branch added no caller
  of either [R].
- The base lines the branch rewrote are the method-name forms (`_WITNESS_METHOD_PREFIXES`, now with `fnptr_call_` and `fnptr_ext_`, 18021; the `f_` call form; two
  `__wf` filters). Main's added lines hold no `f_` prefix test and no call form of their own [R, by grep of main's added lines]; its new rules select
  `d.kind == "method" and d.has_body`, which includes a dispatcher, where they find no loop and no `tk_` ghost [I].
- The merged lint, `CERASTES_JOBS=1`, over the Viper of thirteen probes that join the two sides' forms (`base1.{p1_ok,p1_bad,p2_ok,p2_bad,p3_ok,p3_bad,p4_ok,p4_bad,p5_ok,
  p5_bad,p6_bad,p8b_ok,p8_bad}.c23.vpr` in `audit-m/out/`): `1 files clean` each [R]. This shows no false alarm of the lint on the joined forms; it does not show that the
  lint refuses a wrong joined form.

## Not reached

- `--std=c++20` for every probe; cell chains through a structure member and nested loops (`cell_chain_nested*`), a `static` local of structure type, a dispatcher with
  two or more implementers one of which holds S11's loop.
- The lint in the refusing direction on joined forms (no mutant of a probe's Viper was linted), and base call forms that S11's rules may reach through helpers other
  than the one the branch widened.
- `scripts/test_lint_viper.py`, `scripts/test_run_tests.py`, `cerastes-vir-selftest`: counted, not run. The regeneration: not mine.
- `tests/README.md`: read for markers and lost lines only (each side's changed lines are replaced by a merged text; I did not check that text against the harness).

## Housekeeping

- Files I wrote: the probes, three small scripts and the logs under `audit-m/` (`out/` holds the `--keep-vpr` files), this report, and
  `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/auditor-state.md`. The last one follows rule 7 of `common.md`, but my task named the report
  as the one file besides the probes: delete it if it is unwanted.
- One command of mine began with `cd /tmp` by mistake (against the rule of `common.md`); it wrote nothing there and touched no worktree.
- Processes: every run was one `cerastes verify` at a time under `nice -n 10 timeout 300`; none is left (`pgrep -af audit-m`: nothing).
- The four `t*` probes on base0 ended with `cannot write ... (--keep-vpr)` (the `out/` directory did not exist yet): no base0 verdict for them, and none is needed.
