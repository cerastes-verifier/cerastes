# il-analyst-spike report 1 (M4.6 session 4, question 617): phase 1, no Silicon run

**Outcome: ready for phase 2.** Starting Viper generated for eight `strcmp` shapes, three candidates written as hand-made Viper
or flags, a run plan below. **No Silicon run was made**, so no candidate is validated, not even for syntax. No process of mine
is alive. Lead hypothesis [I, from session 3's numbers and Silicon's source]: the cost is the application of `__vlibc_bytes_equal`
(a heap function with quantified wildcard-read preconditions) in `strcmp`'s `ensures`, evaluated after the call on a heap already
fragmented into quantified-permission chunks; two Viper-level changes and one Silicon option go at it.

## Method [R]
- Viper: `build/m4.6/s4/frozen/s3end/cerastes verify <test> --std=c23 --keep-vpr=<out> --cerastes_verify_selftest=silicon_timeout`
  (rc 3, "Silicon did not finish within 0 seconds"; the base binary's README did not exist). Tests: `tests/long/vlibc/string_strcmp_equal.c`
  (two local arrays), its twin `tests/long/vlibc/negative/string_strcmp_equal_wrong.c`, `string_strcmp_range.c`,
  `string_strcmp_differ.c`, `string_strcmp_and_strlen.c` (strcmp+strlen over two string parameters), `tests/vlibc/string_strcmp_string.c`
  (two string parameters), `string_strcmp_same.c`, `negative/string_strcmp_range_unterminated.c`. Output: `build/m4.6/s4/il-analyst-spike/vpr/<test>.vpr` (+ `.map`),
  120 to 142 KB each. None of these Viper files declares a predicate, so the driver would not add `--exhaleMode=2` (`src/driver/silicon.cpp:75-93`).
- Hand-made variants: `il-analyst-spike/v/<test>.<variant>.vpr`, all made by `tools/mk.py <variant> IN OUT` from the real file, **full unit** (all
  `__wf` methods and the helper kept: the Go row is about the unit's wall time, not the caller alone). Only `f_strcmp__5`, its call sites and one `var` line change.
- Runner: `tools/run.sh LABEL FILE CAP [silicon args]` = `java -Xss128m -jar silicon.jar --z3Exe .. --numberOfErrorsToReport 0 --numberOfParallelVerifiers 16 [args] FILE` as the driver
  (`src/driver/silicon.cpp:75`), under `setsid -w` + GNU `timeout -k 10`, the process group killed after, the load before and after and `UB` for load >= 4 recorded in `times.log`.
  `bash -n` passes; not run.

## What the real Viper shows [R, `vpr/string_strcmp_equal.vpr`]
- Callee `f_strcmp__5` (line 344, trusted contract, no body): per string 4 quantified rows in `requires` and the same 4 in `ensures`
  (`acc(v_schar, amt)`, `acc(d_schar, amt)`, `d_schar`, the range row) plus `acc(lvloc(..).lv, amt)`; its last `ensures` (line 392) applies
  `pf___vlibc_bytes_equal__0(s1, s2, 0, sl1)` under a guard: `(... ? pf___vlibc_bytes_equal__0(p___s1__0, p___s2__1, 0, sl___s1__0) : false)`.
- The helper (line 40) requires per array `acc(loc(block_of(a),k).v_schar, wildcard)` and the range row, i.e. 4 more quantified rows consumed at every application, and carries
  its two `ensures` with the negated quantifier (lines 59-60).
- Caller `f_equal_strings__4` (line 206): per array a wildcard `assert` + `str_fz_schar` application, then (lines 273-290) four quantified `assert`s that repeat the call's own
  preconditions, the call (line 310), and after it `assert`/`exhale` of the array's rows.
- The ensures of `f_strcmp__5` and the wf method already know a pre/post pair: `hva_f_strcmp__5__pf___vlibc_bytes_equal__0_post/_pre` with `post == pre` required
  (lines 525-545): the lowering already treats the post-state application as equal to a pre-state one.
- Session 3's numbers (`build/m4.6/s4/from-s3/il-analyst-spike-report-1.md`, `-2.md`): one call, two local arrays: 132.9 s with `bytes_equal` in the contract, **17.9 s without it** (`a0`);
  two calls 36.6 s without it (M1) and over 300 s with it; two string parameters 8.5 s (no `str_fz`). So the `bytes_equal` application is about 115 of the 133 s [R: ablation, not rerun this session].

## Silicon facts read in `third_party/silicon` (pinned `v.26.08-release`; the jar contains `exhaleModeQP`: `unzip -p silicon.jar 'viper/silicon/Config*.class' | strings | grep -c exhaleModeQP` = 2) [R]
- `--exhaleModeQP` (`src/main/scala/Config.scala:563`): "0 (greedy), 1 (standard complete exhale, **default**), 2 (greedy, retrying with the complete exhale on failure). The greedy modes also enable tag- and original-condition-based merging of quantified chunks during state consolidation."
  Silicon's own `SiliconTestsGreedyQP.scala` runs a QP test subset with `--exhaleModeQP=0`.
- The same mode as a per-member annotation `@exhaleModeQP("0")` (`supporters/AnnotationSupporter.scala:19,59`). `@` is not a lint token (`scripts/viper_tokens/allowed.txt` has `old` but no annotation token): the annotation would need a lint change, the option only a driver command-line change (`silicon_arguments`).
- Other options read, not chosen: `--stateConsolidationMode` (0..7), `--disableValueMapCaching`, `--disableISCTriggers`, `--disableChunkOrderHeuristics`, `--qpSplitTimeout` (500 ms default), `--conditionalizePermissions` ("experimental"),
  `--unsafeWildcardOptimization` ("very very rarely unsafe": **rejected, unsound by its own text**), `--proverConfigArgs`. Tier 2 only if K1 helps partly.
- `old(e)` in a method postcondition at a call: `Executor.scala:600-602` sets the old heap to `getEvalHeap(s1)`, the caller's heap **before the precondition is consumed**
  (after the arguments are evaluated); in the callee's own check (`MethodSupporter.scala:100`) it is the heap after producing the preconditions. `old` is a lint-allowed token and the emitter already prints it
  (`src/viper/emit.cpp:126-127`); VIR already has `OldValue` (`cerastes_old_value(apply)` of a getter, `src/vir/vir.h:654,1865`: `ensures` and loop invariants; whether `__vlibc_bytes_equal` is such a "getter" I did not check).

## Candidates (three measured at most; why)

**K1. Silicon option `--exhaleModeQP=0` and `=2`, the unchanged Viper.** Why: session 3 put 79 % of 6.8 M instances in `qp.psmValDef*` (Silicon's value definitions for QP snapshot maps) and about 20
program quantifiers at 36 000 to 44 000 instances each; the default QP exhale is the *complete* one, whose cost grows with the number of chunks of a resource; the greedy modes also merge chunks. It is the only
candidate that is "an option of the pinned Silicon". Cost if it works: every program's Silicon command line changes (a corpus timing, and a verdict check on programs the greedy mode might fail to verify: fail closed but
verdicts move); an owner question under the outcome table's second row. One file: `v/string_strcmp_equal.base.vpr` (+ `.base.ann0.vpr`, the same Viper with the annotation on the caller, to check the annotation spelling only).

**K2o. `old` form: the helper's application in `strcmp`'s `ensures` is evaluated in the pre-call state** (`v/*.old.vpr`). The one changed line (`ensures`, was line 392): `... && old(<GUARD> ? pf___vlibc_bytes_equal__0(..) : false)`.
Why: the application happens today after the call, on a heap that the call has exhaled and inhaled again (several chunks per array); in the pre-call state each array is one unfragmented chunk. No inhale, assume, axiom or new trusted text.
Equivalence argument [I]: `strcmp` and `memcmp` hold only read permissions (`amt < write`) over the cells, so the values at the call and at the return are the same, and a body-less trusted contract reads the same either way; the record's meaning
("the bytes are equal") does not change, but its encoding does, and V2's verification of vlibc's own `strcmp`/`memcmp` bodies (record 0075 item 15) must then prove the relation for the entry heap: **a risk to measure (S61's hand-written body, 17.2 s, 13.5 s)**, not part of this spike's table.

**K2g. ghost-argument form** (`v/*.ghost.vpr`; measured only if K2o does not verify or is not faster): `f_strcmp__5` takes `eq_g: Bool`, its **first** `requires` is `eq_g == (GUARD ? pf_bytes_equal(..) : false)`,
its `ensures` uses `eq_g`, each call site computes `eqg_N := <the same expression over the actuals>` before the call (the application is then evaluated twice in the pre-state, never after the call). Same equivalence argument; changes the
callee signature (every `strcmp`/`memcmp` call and `__wf`), so heavier than K2o.

**Diagnostic, not a candidate:** `v/*.noapp.vpr` = session 3's `a0` shape (the helper's conjunct dropped from the `ensures`; weaker contract, would be unsound as a design) to re-anchor the baseline against the
application's cost on this binary.

**Considered and not chosen (on paper)** [I]: (a) `str_fz` as a verified prelude method (M1): session 3 measured 133 s -> 62 s with the marked row kept and it does not touch the helper; (b) the helper over a `Seq[Int]`: building the sequence from the heap needs the same quantified wildcard reads (a recursive function or an axiom), so the application cost moves, it does not go; (c) dropping the caller's four duplicate quantified `assert`s before the call or replacing the share expression
(`perm(..)` minima): changes the error rows of existing negative tests (`str_call_array_handed_away`: `permission @ L29`): an `expect:` change (invariant 1), a STOP, only a diagnostic if K1/K2 leave a gap;
(d) merging the string atoms' rows with the helper's: Silicon splits `&&` of two `acc` into separate chunks anyway, and `v_schar` and `d_schar` are two resources (record 0032), so no merge is possible without the memory model changing;
(e) `unsafeWildcardOptimization` (unsound by its text).

## Run plan for phase 2 (one run at a time, `tools/run.sh`, load noted, group killed after each; cap in s)
Order and stop rules. The time box (3 h) starts at run 1. "Clean" = load before < 4; otherwise the row is an upper bound.
| # | Label | File (in `il-analyst-spike/v/`) | Extra args | Cap | Reads |
|---|---|---|---|---|---|
| 1 | base | `string_strcmp_equal.base.vpr` | - | 450 | the baseline on this binary (recorded: 215 s clean) |
| 2 | old | `string_strcmp_equal.old.vpr` | - | 300 | K2o; a parse or type error shows in seconds |
| 3 | qp0 | `string_strcmp_equal.base.vpr` | `--exhaleModeQP=0` | 300 | K1 greedy |
| 4 | qp2 | `string_strcmp_equal.base.vpr` | `--exhaleModeQP=2` | 300 | K1 greedy + retry |
| 5 | ghost | `string_strcmp_equal.ghost.vpr` | - | 300 | K2g, only if 2 failed to verify or is not under 60 s |
| 6 | noapp | `string_strcmp_equal.noapp.vpr` | - | 300 | anchor: expect about 20 to 40 s on the full unit |
| 7 | old+qp | best of 2/5 with the best of 3/4's flag | | 300 | only if each helps and neither is under 60 s |
Then, for the best row under 60 s (or the best row, if none is):
| 8 | twin | `string_strcmp_equal_wrong.<variant>.vpr` (+ flag) | | 450 | must **fail**; the failing assertion must be `assert ((res == 0) ? 1 : 0) != 0` in `f_equal_strings__4` (the C line-16 row: the map row for that Viper line is `postcondition.violated` at C line 16 in `vpr/string_strcmp_equal_wrong.vpr.map`); the base twin once (`.base`, 276 s recorded) only if the failing row cannot be read off the map |
| 9 | string params | `string_strcmp_string.base` and the winner | | 300 | "no slower" (recorded 15 s / 42 to 65 s) |
| 10 | strcmp+strlen | `string_strcmp_and_strlen.base` and the winner | | 300 | recorded 102 to 226 s |
| 11 | range / differ | `string_strcmp_range.*`, `string_strcmp_differ.*` | | 300 / 450 | recorded 104.6 s / 435 s |
Outcome row decided by: Go (encoding) = a K2 variant verifies #1's shape under 60 s clean, #8 fails at the same row, #9 no slower, no inhale/assume/axiom (none in either variant: checked by reading the diff
`diff v/string_strcmp_equal.base.vpr v/string_strcmp_equal.old.vpr`: one line); Go (option) = a K1 row does; else No-go. Memory: a `strcmp`-heavy Silicon run takes 4 to 5 GB; I will not run two at once.

## What I need from the orchestrator
1. The go for phase 2 when the machine is quiet (the load is 4 to 6 now: `uptime` 07:49 local, 6.18).
2. Nothing else blocks. A question for later, not for phase 2: if K2o or K2g wins, the encoder change and V2's body proofs are a design (record items 6/14, lint pins) to be asked of the owner with its cost.

## Not done / not checked
No Silicon run: the syntax of `old(...)` over the guarded application, of `@exhaleModeQP("0")`, and the `eq_g` form is untested; the variants' paren balance on changed lines was checked by eye only
(`v/*.noapp.vpr` line 392, `v/*.ghost.vpr` lines 347, 395). Whether `__vlibc_bytes_equal` is an `OldValue` "getter" in VIR is not checked. C++ forms (`string_cxx_strcmp.cpp`) not generated.
Files: `build/m4.6/s4/il-analyst-spike/{vpr,v,tools}/`, `build/m4.6/s4/il-analyst-spike-state.md`, this report.
