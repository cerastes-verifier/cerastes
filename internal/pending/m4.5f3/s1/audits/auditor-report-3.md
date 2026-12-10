# Audit A (M4.5f3 session 1, Part A: A2 reader + A3 lowering) — soundness-auditor report

(Saved by the orchestrator from the auditor's hand-back, 2026-12-10 ~20:34 UTC; agent a315c15236571b3b7. Probes,
outputs and runners copied from `/tmp/claude-1000/audit-a-m45f3/` (`p/`, `out/`, `il/`, `vp/`, `rej/`, the runners;
not `regen/`, `st/`) into `build/m4.5f3/s1/audit-a/`.)

**Verdict: 0 blocking, 3 should-fix, 9 notes.** No wrong "verified" found. All six attacks held. The main finding
(SF1) is a fail-open acceptance beside attack 5, not through the excusal.

- Start 2026-12-10 19:54:02 UTC, end about 20:33 UTC (39 of 90 minutes). Snapshot A = `8166480c`; the audit
  worktree's `build/cerastes` sha256 `718305ac…` = `frozen/a/cerastes` [R].
- Every verifier batch went through `xargs -P 4` and gated on `run_tests.py|viper_mutate.py`. No process left.
- One slip: a first `regen_vpr.py --help` without `PYTHONDONTWRITEBYTECODE` created a git-ignored
  `scripts/__pycache__/run_tests.cpython-314.pyc` in the audit worktree; removed (birth time 20:17:14 UTC).

## Should-fix

**SF1. A sequence expression made only of the header's macros, standing in a type in code, is accepted and the
program verifies.** Record 0074 item 3: "In code it is refused (`spec_call_in_code`)"; 0069 item 11: a `typeof` of a
specification function's call written in code stays refused.
- Evidence [R], exit 0 both modes unless noted: `p/t5_hdr_typeof_code.c` (`__typeof__(cerastes_seq_len(cerastes_seq_empty(int))) n = …;`
  in a body); `p/t5_hdr_typedef_code.c` (`typedef __typeof__(cerastes_seq_at(cerastes_seq_of(long, 1), 0)) elem_t;`);
  `p/t5_hdr_array_bound.c` (`int a[sizeof(cerastes_seq_len(…))]`); `p/c4_noexcept_xx.c` (C++ only, `noexcept(sizeof(cerastes_seq_len(…)) == 8)`);
  `p/t5_hdr_enum.c` in C++ (the enumerator `K = sizeof(cerastes_seq_len(…))` not reported; exits 1 on an unrelated overflow).
- Cause [R]: the R4a pass asks `is_spec_routine_cached` (`src/backend/annotation_checks.cpp:2770-2782`), which knows
  only `is_spec_name` (`:175-181`, the namespace-`cerastes` names; unchanged from the base). A2 added the four routines
  to `is_spec_function_name` (`src/backend/il_query.cpp:72`), which only the body and initializer walks use.
- The mechanism predates Part A: `p/d1_preexisting_r4a.c` verifies with `__typeof__(cerastes_forall(0))` and
  `sizeof(cerastes_old_value_(0))` in code. The record's twins `seq_typeof_in_code.c` and `seq_typeof_in_type.c` pass
  only because their operand applies a user `pure` function (`tbl()`).
- Why not blocking: every evaluated position is reported [R] (a function body, a VLA bound, a C++ global's dynamic
  initializer, a default argument, a lambda, a member function, a default member initializer, an unused `static
  inline`: `p/t5_hdr_vla.c`, `t5_hdr_sizeof_code.c`, `t5_hdr_global_dyn_xx.c`, `t5_hdr_default_arg_xx.c`, `f1_*.c`).
  The escaped positions are unevaluated, and the encoder reads only the resulting integer type or constant, the same
  as the native compiler. A sequence type obtained that way is still refused (`p/t5_hdr_typeof_seq_code.c`: `sequence`).
- Fix: R4a also recognises the header's own global routines (name plus declared in the real header), with must-reject
  twins made of header macros only. Expect rejection lines to appear for the same forms of `cerastes_forall` and
  `cerastes_old_value_`. Otherwise the record states the limit.

**SF2. A lookalike type is read as a sequence.** `int (*)(const struct cerastes_seq_tag_ *)` is taken as
`cerastes_seq(int)`, and a hand-written `(cq)cerastes_seq_new_(1, 5)` builds one.
- Evidence [R]: `p/e1_lookalike_const.c` verifies in both modes. Record item 1 says any other function-pointer type
  stays refused. Cause [R]: `seq_shape` drops the qualifiers of the parameter and of its pointee
  (`src/backend/encode.cpp:4613`, `:4619`, both through `skip_typerefs`).
- No wrong verdict: a second spelling of the same sequence type; EDG keeps the two apart (`p/e1_lookalike_const_mix.c`:
  #167), and values are built by the same routines with the same conversion rows.
- Fix: test that the parameter type and pointee are unqualified, or record it.

**SF3. Must-fail coverage (invariant 2) is thinner than the lowering's paths.** No C twin pins the following; probes
show each fires, so these are missing pins, not missing rows:

| Unpinned position | Probe that shows it fires [R] |
|---|---|
| A row of `_at`/`_take`/`_drop` inside a measure (pure, ordinary function, loop) | `p/a3_measure.c`, `a3_measure_fn.c`, `a3_loop.c` |
| A row inside an element index, a pointer offset, a quantifier's count or trailing argument | `p/a8_*.c`, `a9_*.c`, `b1_forall_check.c` |
| The `_of` element conversion row outside a `pure` body | `p/h1_of_conv_positions.c` (13 positions) |
| The callee's `requires` row that guards the `sq_empty()` default | `p/h2_guard_dummy.c` (5 positions) |
| Rows in a predicate loop, an owning-list loop, a `do … while (0)` invariant | `p/j1_*.c`, `j2_*.c`, `k1_once_invariant.c` |

At least the measure position (its own lowering path) and SF1's header-only twins should be added.

## The six attacks

**1. Nothing is assumed about a sequence beyond item 4: HELD.** Assumed lines are exactly: a `pf_` formal's `requires
sq_in` (`src/vir/lower.cpp:32251`); `res` and the formals in `pf__wf` (`:34719`, `:34737`); fact (i), `sq_in(hva_…)`
(`:33767`); fact (ii) under `V`, which includes the `sq_in(arg)` conjunct (`:33800`; seen in
`regen/vpr/tests/annotations/seq_wf_application_range.c.c23.vpr:149`). Each is proved where it is assumed: the implied
`ensures sq_in(result, …)` is the function's first `ensures`, checked by Silicon (`:33444`); at an application the
callee's `sq_in(arg)` is a guard conjunct, and an explicit row in `f__wf` (`:32982`), in an invariant (`:33203`) and in
a `check` (`:33240`). `has_forall`: the implied `ensures` is not in `g.ensures_`, so the skip list (`:33811`) never
meets it; it is given as fact (i), unguarded, sound because `sq_in(sq_empty())` holds for the default arm and the
function's result has it wherever its guard holds [I from the code]. Vacuity [R]: `p/d2_vacuity_elem.c` (three false
`ensures` and a false `check` over element ranges all fail; `p/d2_vacuity_ok.c` verifies); `p/a2_len_vacuity.c` (five
`len <= SIZE_MAX` claims all fail: nothing assumes `size_t`'s range for an exact length); `p/h2_guard_dummy.c` (the
`sq_empty()` default cannot be reached without the callee's `requires` row). No `inhale`, `assume` or new axiom in the
diff of `src/vir`, `src/viper`, nor in the regenerated `seq_*.vpr` [R].

**2. Places that assume a type's range against `len_exact`: HELD.** The flag is set at four sites only
(`src/backend/encode.cpp`: a measure component `:9323`, the two built operands of a comparison `:17414-17415`, the
count of `_take`/`_drop` `:24809`, the index of `_at` `:24839`); `comparison()` either rejects or builds the `Binary`
over the same nodes, no memo shares a marked node (`:17407-17474`, `:17153`). `check.cpp`'s test is structural
(`src/vir/check.cpp:8130-8158`: the immediate parent from `expr_path_` by pointer identity, or the root of `measure()`,
`:8151`, `:4766-4788`). `p/a2_len_positions.c`: the `conversion` row fires at the node in 16 non-exact positions
(return, `+`, argument, cast, `?:` test, `!`, `&&`, `_of` element, `(long long)`, `-`, `?:` arm, `>>`, `&`, `%`, unary
`-`, `~`), before the unsigned operator's own row; `p/a7_len_index.c`, `p/a2_len_wf_fact.c` the same for an array
index and inside `f__wf`; an atom's count refuses a length (`p/a6_len_atom_count.c`, `a7_len_index_contract.c`) [R].

**3. Every partial operation has its row: HELD.** Silicon really clamps (`vp/clamp.vpr`). The `out-of-bounds` row
fired at its C line, both modes, in every position probed: ordinary `requires` and `ensures`, declared-only callees
(`a3_fn_*.c`, `b2_*.c`); `pure` `requires`, `ensures` and body, 12 shapes (`a3_pure_*.c`); `pure`, function and loop
measures; loop invariants (plain, predicate loop, owning-list loop, once-invariant); `check`, 12 shapes; element
index, pointer offset, quantifier arguments. Positives verify both modes: `seq_guarded_rows.c`, `seq_len_as_count.c`,
`seq_reverse.c`, `seq_in_loop_invariant.c`, `seq_typeof_nested.c`, `seq_wf_application_range.c`, `p/g1_inv_seq_param.c`,
`j1_predloop_ok.c`, `j2_ownlist_ok.c` [R].

**4. The reader's positive identification: HELD (SF2 and notes 3, 4 beside it).** Refused both modes [R]: 24
hand-written calls (`p/r4_hand.c`); 19 operand mistypings (`p/r4_typing.c`); operators and conversions
(`p/r4_ops3.c`, `c4_casts2_xx.c`); every place (global, member, local, array, behind a pointer, ordinary parameter and
result, code, a function designator used as a sequence, the tag completed by the user, a block-scope tag:
`p/r4_place_*.c`); mismatched argument or return, `return 0` (`p/r4_mismatch_*.c`). C++: overloads on two sequence types
kept apart (`p/c4_overload_xx.c`); a reference parameter, a template, `decltype`, `reinterpret_cast`, `T{}` refused. A
predicate's value clause and a getter's value or `ensures` refuse every sequence form (`p/m1_*.c`, `a6_*.c`); a local in
a `pure` body is refused (`p/r4c_local_*.c`).

**5. The `typeof` excusal: HELD.** Reported `spec_call_in_code`, both modes [R]: a declaration's `typeof` pasted from the
same macro argument as an annotation's operand (`p/t5_macro_decl.c`, `t5_macro_sizeof.c`); a `typeof` variable named
in an annotation (`t5_decl_named.c`); a typedef used as the cast type (`t5_typedef_cast.c`); `decltype` in code and as
the cast type (`c4_decltype_xx.c`); hand-written shapes in code (`t5_hand_code.c`); five hand-written casts under an
annotation whose `typeof` names another call (`t5_hand2_annot.c`); an object-like user macro (`t5_forge_macro.c`); a
`-D` macro in code, and a `-D` macro holding a declaration plus an annotation (`t5_dash_d_code.c`, `t5_dash_d_decl.c`).
By the code (`src/backend/annotation_checks.cpp:2444-2671`): only the cast's own type is walked, a named typedef or
`decltype` stops it, marking is by node identity.

**6. A sequence cannot reach code, memory or an integer place: HELD.** `check.cpp` gates every sequence-typed node by
kind and position and refuses it under `old` (`src/vir/check.cpp:8028-8066`); arithmetic, comparison and integer `==`
rules refuse a sequence operand (`:7700-7780`). The lowering has an internal error at each site of method formal,
method result, loop local, cell, field key and ghost value; `ltype`, `inv_dummy`, `type_name` give `Seq[Int]` /
`sq_empty()` (`src/vir/lower.cpp:6302`). No kept `.vpr` has a `Seq[Int]` local, field or method formal outside `__wf`
ghosts. A heap-reading sequence function is framed across a write (`p/h3_heap_seq_frame.c`).

## Notes

1. The `-D` limit applies to the three new shapes: `-DZ=((__typeof__(mk2()))cerastes_seq_op_(1, mk(), 1))` in a
   `requires` verifies in both modes (`p/t5_dash_d_forge.c`) [R]: 0069 item 11's listed limit (question 549),
   annotation-only; record 0074 item 2 does not list it.
2. `mark_spec_body` now feeds the scan list (`annotation_checks.cpp:2705-2709`), which also widens the
   `cerastes_old_value` excusal to specification bodies; harmless: the body is exempt and the reader refuses the form
   there [R code, I harmless].
3. `sizeof(cerastes_seq(int))` and `_Alignof` in code, and `sizeof(cerastes_seq(int)) == 8` in a `requires`, are
   accepted as a type only (`p/r4_place_sizeof_code.c`, `r4_ops3.c:35`) [R].
4. `cerastes_seq_empty(volatile int)` is accepted in C and refused in C++ (`p/r4_typing.c:45`) [R]: a mode divergence,
   harmless.
5. `(size_t)cerastes_seq_len(s) == 0` is exact: the same-type cast is elided (`p/a2_len_positions.c:20`) [R]; sound, but
   item 6's "a conversion" wording does not say so.
6. Record item 4's "No C program can violate either" is wrong for the implied `ensures`: a failed element conversion
   leaves the value in the sequence, so `seq_of_out_of_range.c` and its two siblings pin `conversion` plus
   `postcondition` at one line. The record text and the "prover's miss" claim need amending.
7. An unapplied `pure` function with no contract is neither read nor checked (`p/a0_unapplied_int_pure.c` verifies
   with `1 / x`) [R]: existing behaviour, and what gave the three twins "nothing to verify".
8. `&cerastes_seq_at(…)` and `cerastes_old(cerastes_seq_at(…))` are refused, but as `spec_call_in_code` or
   `unsupported_expression`/`unsupported_type`, not `sequence` (`p/b3_lvalue_*.c`, `r4_ops2.c`) [R]; no test pins them
   (cold-read note 4).
9. Message wording: the length row says `unsigned long`, not `size_t`. A wrong program can also show a second
   `postcondition` beside its row (`p/a9_idx_ensures.c`).

## Reproduced

Regeneration with the frozen binary on snapshot A: 10110 written, 0 missing; `vprdiff.py base/vpr`: 9974 identical, 0
differences, 136 new; every file in both trees identical to the authors' `a/vpr`. VIR self-test: 4361 lowering cases,
1075 rejection cases, 0 problems; against `base/selftest` 0 differing, 58 only in new; identical to `a/selftest`.
Rejections: 3463 runs, 5440 lines; against the base 0 removed, 0 changed, 102 lines added in 64 runs; identical to
`a/rejections.txt` past its first line; no `<verified>`, `<error:` or `<frontend-ok>` line. Six positives verify in
both modes. `il-inventory`'s P91 (a) rows (`il/t.c.il`). Silicon's clamping.

## Not reproduced / not determined

The test-mutator's counted run and the 29 self-test cases in Silicon (no `run_tests.py` run); `rejtexts.py`,
`--check-headers`, `format.sh --check`; P91 (b)'s native compilers and S60's timings; the lint and its battery (Audit
AL's). Not determined: why `p/a9_idx_ensures.c` shows the extra `postcondition` (probably incompleteness over the element
read; fail closed); whether SF1's fix moves existing rejection lines for 0061/0069 forms (a `rejections.py --base` run
on the fixed build settles it).
