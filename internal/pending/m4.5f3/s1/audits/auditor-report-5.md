# Audit A4r (M4.5f3 session 1): scoped re-read of the three fixes for Audit A2r — soundness-auditor report

(Saved by the orchestrator from the auditor's hand-back, 2026-12-10 ~21:32 UTC; agent a160e9cfdfadde61b. Probes copied
from `/tmp/claude-1000/a4r/` into `build/m4.5f3/s1/audit-a4r/`.) The third round on these items.

**Verdict: 0 blocking, 1 should-fix (a test and a record clause, no code change; it may be pinned), 6 notes.** All
three fixes close their A2r probes, and none refuses anything the encoder writes or the record admits. No wrong
"verified" was found. The lint has no regression against AL or A2. Start 21:16:43 UTC, end about 21:31 UTC. Audit
worktree at `7c401d05` = `refs/tmp/f3-a4`; binaries equal to `frozen/a4`. Every run gated, at most 4 at a time.

## Should-fix

**1. The `warn_unused_result` arm of the new `seq_shape` check is live and has no test** (`src/backend/encode.cpp:4616-4627`,
`x->result_should_be_used`). This arm alone turns an accepted program into a refused one: `n9b/wur.c` and
`new/n10_wur_ptr.c` in both modes, and `new/n11_nodiscard_xx.c` (`[[gnu::warn_unused_result]]`), go from accepted on a2
to `pure_function` at L4 on a4 [R]. No test mentions it; deleting the term leaves the suite green. EDG's
`f_identical_types` does not read the flag, so this refuses the header's own type under another spelling: fail closed.
Record 0074 names only the tag, the qualifiers and the exception specification. Fix: one test (c23 and c++20,
`pure_function` at the function's line) and a clause in the record; or pin it. The other new arms (`noreturn`,
`aligned`, `const`, `pure`, `nonnull`, `nothrow`, `ms_abi`, `stdcall`, `sysv_abi`, `format`) cannot be reached alone:
they stop at the attribute gate or EDG error #1138 [R]: defence in depth.

## Notes

- N1. `noexcept(false)` is the header's own type and is now refused (`new/p08_noexcept_false_xx.c`: accepted on a2,
  `pure_function` on a4; EDG treats the two as one type: #3369 "already defined"). The check is
  `exception_specification != nullptr`; EDG's is `different_exception_specifications`. Fail closed; pin.
- N2. The reason given for accepting `extern "C"` is wrong; the conclusion holds. `routine_linkages_are_identical`
  (`third_party/edg/src/types.c:7324-7358`, read at `:8281`) answers "identical" only while
  `c_and_cpp_function_types_are_distinct` is FALSE; the cerastes configuration's default is 1 but the mode set-up
  forces it FALSE (`cmd_line.c:2848`, `:5737`) [I]; in the mode `cerastes verify` runs the two are one type
  (`new2/k01_linkage_overload_xx.c`: #3369) [R], and the driver refuses the ten mode options that would change it [R].
  The acceptance rests on decision 0007's Clang emulation mode: pin one sentence (a strict mode would make an
  `extern "C"` typedef a lookalike).
- N3. Two claims of `edg-backend-report-9.md` are not what `frozen/a4` prints: r04 in c23 is accepted and verified (an
  identical C redeclaration after the include is the header's routine), not `sequence`; q14 reports L4 only.
- N4. `spec_call_in_code` is now reported on annotation lines: r03 in c23 (L10, L12) and r04 in c++20 (L8, L10) get
  "cannot be called from ordinary code" on a `CERASTES_REQUIRES`/`CERASTES_CHECK` line where a2 gave
  `call_in_annotation`. The line is right and it fails closed; the wording is wrong. Pin.
- N5. The name-alone rule refuses a program's own routine with a reserved name (u01, u03, u04, u06). Still accepted:
  such a routine only defined (`new/o04`), a `pure` one used in an annotation (`new2/o03b`). Not determined: whether
  `doc/` tells users the `cerastes_*` names are reserved.
- N6. The lint's skip and its dispatcher coincide only through two older rules (a clause continued on a second line is
  refused by the token check's rule; `requires(` by the keyword-spacing rule); with the token check off, `w07a`–`w07d`
  pass the structural rules, as on AL and A2: no regression.

## The attacks

(1) R4a by name: held. 117 A2r C probes on a4: 199 runs, 183 the same as a2, 16 different, all toward refusal; r01
(c23), r02 (c++20), r06, r07, r08 (c++20) closed; no over-excusal possible (`is_sequence_header_routine` has one
caller, whose three uses only report); no escape (`__typeof__(&cerastes_seq_len_)`, a `using`, token pasting, a function
reference, `_Generic`, `sizeof(&…)`, a dependent `decltype`); e01–e05, e08 still accepted; the five new R4a tests
discriminate. (2) `seq_shape`: held; q07, q13, q14 refused; `noexcept(true)`, a `noexcept` result, alias and function
typedef, `throw()` refused; the real type accepted in every spelling probed; the three `#if` guards are on. (3) The lint:
held; no file AL or A2 refused is accepted on A4; w05b, w05d, x2, w05c, y2–y4 refused; 26 new probes refused but the
controls; 202 real programs of `a4/vpr` lint clean; no `hva_` formal anywhere in `a4/vpr` or `a4/selftest`; 42
`SequenceTests` OK. (4) Nothing else changed: four files between f3-a2 and f3-a4.

## Reproduced / not reproduced

Reproduced: everything marked [R]; six `.vpr` regenerated with the frozen binary byte-identical to `a4/vpr`;
`base/rejections.txt` against `a4/rejections.txt`: 0 removed, 148 added, all under `tests/annotations/negative/seq_*`;
the header identical in both trees. Not reproduced: the full regeneration and the other proof steps; the whole
`test_lint_viper.py` (read: 2101 OK), `srcmut3`, the full-corpus lints (the `final4` lint was still running).
