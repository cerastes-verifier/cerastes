# Audit A1 (M4.5f3 session 1): Commit R and Part A1 — soundness-auditor report

(Saved by the orchestrator from the auditor's hand-back, 2026-12-10 ~19:16 UTC; agent a8ca020d6e1ab1350. Probes copied
from `/tmp/claude-1000/audit-a1-probes/` into `build/m4.5f3/s1/audit-a1/`.)

**Verdict: no blocking issue. 2 should-fix, 13 notes.** All four attacks held.

- Start 18:51:06 UTC, end about 19:15 UTC (24 minutes). One round.
- Marks: [R] = read or run by me (file:line or command), [I] = inferred.
- Probes: `/tmp/claude-1000/audit-a1-probes/` (124 KB; build products and regenerated trees deleted).
- Nothing edited in either worktree; the audit worktree is clean (`git diff --stat`, `git ls-files --others` both empty). The advisor was not called. Every process I started has exited.
- **One breach of the machine-share rule, mine:** my full-corpus regeneration (`regen_vpr.py -j 4`) ran while the il-analyst's `run_tests.py -j 2 build/m4.5f3/s1/il-analyst/a3/st/seq_a3_*` was active. My pre-check printed that run but did not gate on it. I stopped my run when I read the output (about 19:09:10 to 19:10:40 UTC, up to roughly 85 s of overlap, at most 4 extra hook runs). A timeout in that il-analyst run during that window is mine.

Paths: `AW` = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit` (snapshot A1, all line numbers below), `SW` = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`.

## The four attacks

**1. No site is missed: held at A1, with a list for A3 (SF2, N1 to N6).**
- **Fresh scan** [R]: my own scanner (`switches.py`, strips strings and comments) finds 139 switches in `src/vir`, `src/viper`, `src/backend`.
  - Run on base `fff1fa2f`, it finds 73 real switches in the survey's five files. The survey lists 76; the 3 extra are the word "switch (" in a comment or string (`check.cpp:5248`, `lower.cpp:20560`, `vir.h:719`).
  - The 16 `Expr::Kind` and 1 `Stmt::Kind` default-arm switches in `AW/src/backend/encode.cpp` equal the survey's section 5 list.
- **Default arms** [R]: I read all 43 default arms over `Expr::Kind` (`defaults.py`). Each is a positive shape test that answers false or empty, an allow list that errs, or a break followed by recursion over `a`, `b`, `c`.
- **No numbering or ordering of kinds** [R]: no `Type::Kind` is compared outside `vir.h`/`vir.cpp`, and nothing casts or orders a VIR kind. `LType` is switched only in `type_name` (`AW/src/viper/emit.cpp:247-264`), and every printed type goes through it.
- **Generic walkers** [R for 14, I for the rest]: I read 14 in full (calls_in_expr, collect_applications, has_apply, both mentions_old, value_reads_memory, expr_has_call, mentions_state, both has_effect, reads_cell, touches_cells, mentions_result_or_local, reads_heap). All recurse over `a`, `b`, `c` and `args`. The other roughly 45 walkers, and the 430 `||`-chain lines over `Expr::Kind`, I did not read.
- **The gate, by probe** [R]: I compiled A1's `src/vir` and `src/viper` myself and ran two probes through the self-test `Kit`.
  - Sequence-typed entities with no sequence node (`probe/probe.inc`, output `probe-types-out.txt`): `check_program` refuses all 14 (parameter, result, uninitialized and initialized local, `?:`, call argument and result, `pure` function, pointer to sequence, struct member, `old`, conversion, `to_bool`, `+`, array of sequences).
  - A `SeqLen` or `SeqEq` node in 17 positions (`probe/probe2.inc`, output `probe-positions-out.txt`): requires, ensures, decreases, pure body (two forms), return, call argument, initializer, loop invariant, loop measure, loop condition, `if` condition, assignment, `old`, an application's argument, switch scrutinee, a `?:` arm. In all 17 the check reaches the A1 backstop arm (`AW/src/vir/check.cpp:6436-6446`), and raw lowering reports the A1 internal error (`AW/src/vir/lower.cpp:16197-16207`).
- **Lowering never runs unchecked in the product** [R]: `skip_check` is set only at `AW/src/viper/selftest.cpp:2045`; `lower_program` runs the checker itself (`AW/src/vir/lower.cpp:34744-34754`).

**2. `Type::operator==` and identity: held** [R, probe "identity"].
- Seq(int) differs from Seq(unsigned) and Seq(long). A sequence never equals `int[0]`, `int*`, `int`, `bool` or `void`, in either order.
- `str()` gives `cerastes_seq(int)`, `cerastes_seq(unsigned int)`, and so on.
- `fkey` (`AW/src/vir/lower.cpp:14761-14765`) gives `seq(<bits><s|u>)`, consistent with `==`. Every other type key (`cell_suffix`, `elem_fkey`, `range_suffix`, and the rest) ends in `cell_suffix` or `fkey`. No map, set or hash is keyed by a `Type`.
- Only `Program::seq_of` builds the kind (`AW/src/vir/vir.cpp:674, 678`).

**3. Behaviour-neutral: held** [R].
- Viper: `diff -rq SW/build/m4.5f3/s1/base/vpr SW/build/m4.5f3/s1/a1/vpr` shows only `MANIFEST`, `.regen.lock` and two empty directories; 9974 `.vpr` and 9974 `.map` on each side.
- My own regeneration with the frozen A1 binary: 22 tests of my choice (40 `.vpr` + 40 `.map`) are identical to both trees. The stopped full run wrote 3358 `.vpr` + 3358 `.map` (doc examples, `tests/long`, 2620 of `tests/memory`), all identical to base.
- Self-test: the frozen binary re-run gives 4332 lowering cases, 1060 rejection cases, 0 problems, outputs identical to `base/selftest`. My own build of A1's sources gives the same.
- Rejections: `base/rejections.txt` against `a1/rejections.txt` has 0 lines removed or changed and 197 added, every one from a `seq_*` test.
- Rejection texts, which the session did not prove for A1: I ran `rejtexts.py` with the frozen A1 binaries over 3399 runs. Past the command line, 3397 are identical to R's; the other 2 are N11 (not A1's doing).
- `scripts/format.sh --check` at A1: 118 files conform. A `-Wall -Wextra -Werror -fsyntax-only` pass over A1's vir and viper sources prints no diagnostic.
- No `inhale`, `assume` or `axiom` in the added source lines. No test, doc, script or header changes between R and A1.

**4. Commit R is string-only: held** [R].
- 53 hunks, each one line for one line at the same line number (`rdiff.py`, output `rdiff.txt`): 17 inside string literals, 29 in comments, 7 page or notes sentences, 0 in code.
- No `expect:`, `mode:` or `twin:` line is touched. Every changed test line starts `// Pins:`, `// Left out:` or is another comment.
- `git grep "M4\.5f3" R -- src scripts doc tests` is empty; base had 50 such lines, plus 3 in `internal/notes/m8.md`.
- Each home agrees with the table, the plan's "Not built" (lines 101-113), `AW/internal/notes/m8.md:405, 581-590` and `s14.md:1`.
- Proof outputs: `rejections.txt` is byte-identical to base. In `rej-out`, 15 files and 35 lines differ past the command line, and each old line holds "M4.5f3" where the new one does not. `commit-r/vpr` equals `base/vpr`.

## Should fix

**SF1. Nine of A1's new branches are pinned by no test** [R, mutant].
- One mutant removes all of these, and prints `Int` for `SeqInt`: `ltype`'s sequence branch (`AW/src/vir/lower.cpp:196-199`); `dummy_value` (`:3394-3400`); `cell_suffix` (`:3479-3484`); `use_cell_type` (`:3543-3546`); `element_range` (`:5994-6001`); `inv_dummy` (`:6304-6311`); `fkey` (`:14761-14765`); the eight labels in `closed_expr` (`:30896-30904`); `type_name`'s `Seq[Int]` (`AW/src/viper/emit.cpp:259-260`).
- The whole A1 self-test passes on it: 4332 cases identical to base, 1060 rejection cases, 0 problems (`mutant-all-branches.diff`, `mutant-selftest-out.txt`).
- `selftest_cases61.inc` pins only the two dispatcher arms, `operator==`, `str`, the builders, `reads_heap` and `same_pure_expr`.
- Fix: add cases to `selftest_cases61.inc`. My probe cases reach four of them and can be the start: Ta and Tb (emitted text holds `: Seq[Int]`, which pins `ltype` and `type_name`), Tc (`dummy_value`), Tg (`cell_suffix`, `use_cell_type`). `inv_dummy`, `fkey`, `element_range` and `closed_expr` each need a case of their own.

**SF2. Seven type-kind sites silently skip a sequence and got neither a branch nor an internal error** (the survey's T4f, deferred knowingly).
- The sites, each an `is_int()` guard in `AW/src/vir/lower.cpp`: `:26587-26591` the range invariant of a local changed in a loop; `:31585` a method formal's range `requires`; `:31621-31623` a method result's range `ensures`; `:32109-32111` a `pure` formal's range line; `:33264-33268` a `pure` result's tag; `:33583-33586` the range fact of an application in `__wf`; `:34529-34540` the `__wf` formals and results.
- Evidence [R, probe Ta, Tb, Te, Tf]: with the check skipped, a sequence parameter, result, local and `pure` function lower to well-typed Viper (`function pf_id__0(p_s__0: Seq[Int]): Seq[Int]`) with no element-range fact or obligation and no error.
- Why not blocking for A1: unreachable today (`value_type` refuses at `AW/src/vir/check.cpp:2616, 2662, 4828, 889, 531, 5562`, all positive tests [R]).
- Why it matters for A3: these are exactly where record 0074 item 4 attaches `sq_in`, and A3 lifts the gate for them by design. A skipped fact is a false alarm. A skipped obligation (`:31623`, `:33264`) is caught by no C test, because item 4 says no C program can violate it.
- By the briefing's literal rule this is blocking for A3's first commit. Either add an `internal_error` for `is_seq()` at each now (behaviour-neutral), or carry the seven lines into A3's briefing with one test per site.

## Notes

- **N1** `ToBool` lowering reads a non-pointer as an integer (`AW/src/vir/lower.cpp:16095-16100`). Raw lowering emits `assert v_s__0 != 0` over a `Seq[Int]` with no error [R, probe Tk]. Unreachable: `AW/src/vir/check.cpp:6380` admits only an integer or pointer operand [R].
- **N2** `convert` dereferences a null `int_type` (`AW/src/vir/lower.cpp:16895-16896`): SIGSEGV in raw lowering [R, probe Tj, gdb backtrace]. Unreachable: `AW/src/vir/check.cpp:6369` [R]. This is the T4 class (a crash, not an internal error) at a site A1 left.
- **N3** Comparisons skip the type guard (`AW/src/vir/lower.cpp:16642-16650`). A raw integer `Eq` of two sequences emits Viper `==`, which is sequence equality, bypassing `SeqEq` [R, probes Tc2, Td, Ti]. Unreachable: `AW/src/vir/check.cpp:7737`, pinned by `seq_a1_rej_integer_eq_of_sequences`.
- **N4** The survey says base lines 34305 and 34510 are "guarded by `is_int()`". They are not: both are `else if (!t.is_bool())` followed by `*t.int_type` (`AW/src/vir/lower.cpp:34366-34369`, `:34569-34574`). The conclusion still holds: their types are those of contract reads of memory, set only at `:14573` and `:14601` [R], and a sequence is never a cell.
- **N5** Cell-only "not bool, so integer" sites keep their null dereference: zero fills at `AW/src/vir/lower.cpp:1342, 1440, 1557, 1712`; ranges at `:9017, 9087, 9471, 11185, 12819, 30759`. Unreachable for a sequence: pointer to sequence, struct member and array of sequences are refused [R, probes Tg, Th, Tm]; a global at `AW/src/vir/check.cpp:889` [R, read only].
- **N6** `ltype` still maps Void and Array to `Int` (`AW/src/vir/lower.cpp:200`). Pre-existing, not about sequences.
- **N7** The builders type only the first operand (`AW/src/vir/vir.cpp:1524-1570`): `seq_concat(s, 1)` and `seq_eq(Seq(int), Seq(long))` build. By design the rule is A3's check. A3 needs a must-fail test for an element mismatch at `SeqCat` and `SeqEq`; today only the `?:` arms variant exists.
- **N8** `seq_of` and `seq_one` throw `std::logic_error` for a bool, enumeration or pointer element (`AW/src/vir/vir.cpp:665-669, 1497`). Nothing in `src/driver` or `src/backend` catches it [R, grep], so it aborts the process: fail closed, but no C line. A2's reader must refuse first with `sequence`.
- **N9** VIR identity is by bits and signedness: Seq(char) equals Seq(signed char), Seq(long long) equals Seq(long). `str()` prints the first-interned name (`cerastes_seq(long)` for a `long long` sequence) [R, probe]. Same range, so sound; messages may name a sibling type, as for pointers today.
- **N10** `closed_expr`'s internal-error text changed for the old kinds too (`AW/src/vir/lower.cpp:30905-30907`, "… side effect or sequence in …"). Seen only inside an internal error.
- **N11** For A2, not A1: under the live `SW/include/cerastes.h`, two warning texts changed, "declared at line 148/150" to "154/156" (`tests/annotations/negative/macro_define_cerastes_old_value.cpp`, `macro_define_cerastes_unfolding.cpp`; see `rej-texts-a1-vs-r.txt`). A2 inserts lines above existing macros, so "new names only" still moves existing positions in the header.
- **N12** `AW/src/vir/vir.h:105-106`: the reflowed `element {` / `nullptr}; // …` member. Format-conformant, hard to read.
- **N13** A hand-built `Type` of kind Seq with no element is unequal to itself and prints `cerastes_seq(<?>)` [R, probe]; `fkey` would dereference null. Only `seq_of` builds the kind.

## Reproduced, and not

**Reproduced [R]:** vpr tree identity for A1 and for R; my own regeneration (80 files, then 6716 more); the self-test, by the frozen binary and by my own build of A1's sources; rejection tag and line (diff of the two corpora); rejection text for A1 (my own run of 3399) and for R (35 lines, all rewordings); the format check; a warning-clean compile of vir and viper; the survey's switch list; R's line-by-line classification; the 122 missing regeneration entries (all `seq_*`, none tracked at A1).

**Not reproduced:** a build of `cerastes` and `cerastes-fe` from snapshot A1 (that the frozen binaries are A1's is [I], from marker strings); `scripts/rejections.py` itself (I diffed its outputs); R's self-test run (I read the empty `selftest.diff`; R changes only comments in vir and viper); the last 6616 `.vpr` of the full regeneration (stopped); the roughly 45 generic walkers and the `||`-chains I did not read; `scripts/check.sh` and `run_tests.py` were not run. Not determined: whether any `Expr::Kind` if-chain outside the switches treats an unknown kind as "needs no check" (settling it means reading the 430 chain lines in `AW/src/vir/{vir,check,lower}.cpp`, or an A3 mutant per sequence kind).

**Probe files** (`/tmp/claude-1000/audit-a1-probes/`, copied to `build/m4.5f3/s1/audit-a1/`): `switches.py`, `switches.txt`, `switches-base.txt`, `defaults.py`, `rdiff.py`, `rdiff.txt`, `rej.diff`, `rej-texts-a1-vs-r.txt`, `probe/probe.inc`, `probe/probe2.inc`, `probe-types-out.txt`, `probe-positions-out.txt`, `mutant-all-branches.diff`, `mutant-selftest-out.txt`.
