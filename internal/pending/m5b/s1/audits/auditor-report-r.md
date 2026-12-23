# Audit R (soundness-auditor): fork commits c7c4769bca..m5b-r (5a68cb29c4, 37a500b974, e1d13e0be3)

Written 2026-12-23 04:10Z (started 03:47Z). [R] = run or read in this audit; [I] = inferred.
Paths: A = /tmp/claude-1000/s/398352668150/scratchpad/audit-r (probes p1..p14, cc/, runners pp.sh, ilattr.py, iltree.py; raw log report-log.md).
FR = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-r. Builds used (copied binaries): base = $S/m/base (c7c4769bca),
parent = $S/r/parent-build (37a500b974), r = $S/r/stock (e1d13e0be3; objects newer than the sources, worktree clean), merge = $S/m/stock (81af5f444b, without R).
Probe mode: `--c++20 --clang_version=210108 --instantiate=used --no_il_lowering --no_wrap_diagnostics --no_code_gen` (cerastes's mode plus the tests' options);
an accepted program is run again with `--il_display` and searched for error types/nodes; the instance's attribute argument is read from the IL.

## Verdict
**Not clean: 2 blocking items, both older than R (same on c7c4769bca), neither made worse by R.** What R changes is right in every probe I ran
(about 420 of my own programs and the lane's 440): no accepted program with an error type or node came from a shape R claims to cover, no false
refusal found among 20 candidates, no flag or count left behind. But the question of the briefing ("does any shape ... still reach an instance's IL
with an error type and without a diagnostic", "a contract that silently says something else") has the answer **yes**, twice.

## Blocking

**1. A lambda in a nested requirement of a requires-expression written directly in the attribute is not covered by R2: accepted, error types in the
instance, and the contract's value is wrong.** [R]
`template<class T> int f(T x, int n) Q(!requires { requires [] { return sizeof(decltype(x)) > 0; }(); }); int u() { return f(1, 2); }` (A/p3/w02.cpp)
at e1d13e0be3: exit status 0, no diagnostic, 20 error-type lines in the IL display, and the instance's `r_pre` argument is the constant **true**.
C++ says **false** (clang 21.1.8 and g++ 15.2 on the same expression in a noexcept-specifier: A/cc/w01.cpp, 4 static_asserts hold). Without the `!`
(w01): instance value false, C++ true. Same on base, parent and the merge build. Also with `n` (p8/y14), the result name in r_post (y16), a member
template (y19), **a non-template member of a class template** (y18: the lane's "mct: the names resolve" does not hold here), two instances (p9/z5),
`[=]` (y15), inside a concept-id's argument in a nested requirement (p12/pa20). Value right by luck, error types and an `enk_error` node in the IL:
p2/v7, p3/w04, w18, w25, p8/y07, y08, y10. A non-template function is right (y17).
- Modes [R]: silent with `--c++20 --clang_version=210108 --no_code_gen` alone (exit 0, no line) and with `--no_il_lowering` (the fork tests'
  options). With the stock back end running (no `--no_code_gen`), w02 stops in the mangler: internal error lower_name.c:10235, exit 134. Whether
  cerastes's configuration lowers names (and so would abort instead of accepting): not determined; no cerastes build was allowed here.
- Cause [R, gdb on A/p3/w01.cpp at e1d13e0be3: one stop in `copy_template_param_lambda_expr`, `attribute_expr_substitution_active` = 0]:
  the instance's declaration is scanned again from the template's tokens (`make_template_function` -> `scan_template_declaration`,
  templates.c:21650 -> `scan_attributes` -> `scan_attr_expr_arg`, attribute.c:2570 -> `scan_expr_for_attribute`, expr.c:35949), the
  requires-expression is evaluated there (`scan_requires_expr`, expr.c:44106 -> `requires_expr_satisfied_full`, exprutil.c:27878 ->
  `constraint_satisfied_full`, exprutil.c:27396 -> `copy_template_param_expr` -> il.c:21896), and its lambda is copied **outside** the window of
  `substitute_attribute_expr_full` (attribute.c:6625), the only place that sets the flag. So neither the generic-lambda refusal, nor R1's mark,
  nor R2's detection, nor the requires-expression refusal applies (p9/z1: a requires-expression inside that lambda is accepted). The lambda is
  copied once only: the later substitution of the attribute reuses the result [I: `constraint_satisfaction_cache`, exprutil.c:27356].
- A lambda with a parameter list in any requirement of such a requires-expression is an internal error instead, on base too, also for a valid one
  (`requires { requires g([](int a) { return true; }); }`, p2/v10: declarator.c:3343 `function_declarator`); with a `decltype(x)` parameter and passed to
  `g` it is the mangler's assertion at the end of the source (lower_name.c:10235 `record_substitution_for_type`, p1/r6, p2/v12 to v19): an error type
  did reach an instance and only the assertion stops it. Whether cerastes's configuration has these assertions and runs that mangling: not determined.
- Contradicted texts: plan §2 R2 ("no error type from a registered attribute reaches an instance's IL silently"), the subject of e1d13e0be3,
  FR/src/pending_changes/gh-attr-lambda-error.txt, FR/doc/source/ext_intf.rst:5081-5088, report 2 "Silent: nothing found".
- Direction: the checks at il.c:21238-21255 and expr.c:43896-43900 must hold for every lambda copied while the argument of a registered attribute is
  scanned or substituted for an instance (the flag is also needed around the rescan of the declaration's attributes, attribute.c:2570); in doubt, a lambda inside a requires-expression of a registered attribute's argument is the substitution error.
  Must-fail tests: w01, w02, y14, y16, y18, y19, v7, v10.

**2. A default member initializer of a local class in an attribute's lambda is lost in the instance: the contract silently means something else.** [R]
`template<class T> int f(T x, int n) Q([] { struct L { bool b = true; }; return L().b; }()); int u() { return f(1, 2); }` (A/p12/lc10.cpp): exit
status 0, no diagnostic, no error node. The lambda is scanned twice for the instance; in the copy the instance's attribute keeps (closure
@..48130, its `operator()` in memory region 10 of A/p12/lc10-r.ild) `L()` is `dik_zero`; in the first copy it is `dik_constructor` with
`use_field_initializer`. So the instance's contract reads false where C++ says true. With `static_assert(L().b)` in the body the front end says so
itself ("static assertion failed", once: p12/lc3, and vq3_OK with concept-ids; a union: en6). Same on base. Function templates and member
templates (en8, en10); a non-template member of a class template is right (en9); `L{}` is right (en5). Without an attribute the same lambda in a
trailing return type fails the same static_assert (lc5): upstream's rescan, but in an attribute it is silent.
- Modes [R]: the same with `--c++20 --clang_version=210108` alone (exit 0; the three copies are `dik_zero dik_constructor dik_zero`): no error type is involved, so nothing downstream can trip on it.
- This is the "local class" item of the briefing's list: concept-ids there are neither right nor wrong, the initializer is not used at all.
- Not an error in the lambda, so outside R2's words and outside R's diff; it is a hole of the same door (a lambda of a registered attribute of a
  template). Direction: until the rescan is fixed (Part U), a class definition in such a lambda is the substitution error (a local class with a
  member function body is already a row of parse errors there: p6/l1, on base too).

## Should fix

3. **37a500b974 has no test that fails on its parent** (common rule 6; report 2 says so). Its visible effect is the second instance of a
   body-error template getting the substitution error (A/p9/two2.cpp at R: two lines). Whether 5a68cb29c4 prints one line there: not determined
   (no build of 5a68cb29c4); if it does, that program is the test. Otherwise fold the commit into R1.
4. **R1's proof exists only as a recording difference.** GH-postfunc-subst-error on base: `21 ok 0 FAIL` by exit status and regex, and
   `DIFF default.10.1.txt, 11, 14` against the recordings [R]. That is a failure only where the harness compares whole outputs [I: EDG's harness
   on the box does; not run here].
5. **ext_intf.rst:5081-5088 says more than the code does**: "a requires-expression in the lambda" is the error, but one in a nested generic
   lambda is accepted (p13/ng5; the 16 value pairs of p14 are right in both polarities) and one in a lambda of a nested requirement too (item 1).
6. **Missing must-fail cases for edges that work today** (nothing holds them): a nested lambda's own parameter, return type, exception
   specification (p1/n1 to n7); the lambda in a dead conditional or short-circuit operand, in sizeof/decltype/noexcept/alignof (c1 to c12); in a
   template argument, a concept-id's argument, a cast's type at the attribute's top level (p12/pa01 to pa19); `__typeof__` (t1 to t3); the type
   failures that the skipped preliminary substitution used to find (p5/s01 to s30, 24 shapes, all fail); the flag restored after a rescan
   (p13/rs1, rs3, rs4: a generic lambda after an ordinary one is still refused); two attributes on one function (da1 to da4).

## Notes

7. **The skipped preliminary substitution loses one failure**: a zero-length array bound in the lambda's type. `[](T (*a)[N])`, N = 0 (p5/s27): base
   "bad attribute argument substitution", R accepted (no error type); `int (*a)[sizeof(T) - 4]` (s10): base internal error, R accepted. clang 21 and
   g++ 15.2 accept both by default and reject under -pedantic-errors (A/cc/z.cpp). Every other type failure I tried is still an error (item 6).
8. **"One error" does not hold for a body error that only the instance has**: `static_assert(C<T>)`, an incomplete or abstract T: the same line
   twice (p5/q26b, s21, s23, q10b), on base too (base had a third line that R1 removes). One line of each kind when two attributes fail (p7/e11).
9. Detection is in the rescan's own state first, the walk is an addition [R, read]: il.c:21239 `rescan_state.error_found` (noted at expr.c:18530
   and 43898), :21240 `expr_stack_entry.any_suppressed_error`, :21241 `is_error_since(errors_before)`, then :21242 the walk (il.c:20672). Which shapes
   only the walk catches: not determined (needs an instrumented build).
10. Nothing left behind [R, read and probes]: `curr_attribute_lambda_rescan` and the substitution flag are restored at il.c:21203-21204; the mark
    `lambdas_scanned_with_errors` is read only under attribute substitution and only makes it fail; `errors_before` in attribute.c:6771 is local to
    one argument; `diagnostic_counters.suppressed` moves only in ifc_modules_read.c, so outside modules `reported_error_count()` is the issued errors.
    A repeated diagnostic is only ever preceded by a counted one of the same code, severity and position (error.c:5713-5771).
11. Demotion and headers [R]: #1867 and #20 cannot be demoted or suppressed (`--diag_suppress`, `--diag_warning`, `--diag_remark`, `-w`,
    `#pragma diag_suppress/diag_warning`, GCC/clang pragmas: still errors, A/p10); in a system header the errors are issued (p10/s1 to s4); a first
    instance inside `decltype(k(u))` of another template's signature, in sizeof, in a concept's requirement: a hard error each time, no silent
    fall-back to another overload (p7/m13b to m13g, p9/two1). A discretionary error demoted by the user is not counted (by design; not probed
    for a case that leaves an error node).
12. Concept-ids in the lambda are right, both polarities [R]: body (q26, q26b, q26c), `if constexpr` (vq1, vq1n, vq1d, vq1dn), nested lambda (vq2,
    vq2n), a call's `noexcept` (vq4, vq4n, vq4m), a requires-clause of a called template (vq5, vq5n, vq5m), a constrained placeholder (q10, q10b),
    the lambda's own exception specification (q08, q08b, vq6, vq7). Local class: item 2. A requires-clause on a local class's member is refused.
13. Callee lambdas [R]: a generic, `auto` or ordinary lambda, one with a requires-expression or a decltype, in the signature of a function template
    called at the attribute's top level: the template is selected, value right (p8/b06, b07, b08, b10, b12, read as the folded `sizeof`).
14. Seen without any attribute, for Part U: `decltype(u)` in a lambda's parameter in a trailing return type is accepted with error types
    (p6/e07n); a local class's member function body in a rescanned lambda (p6/l2); the lost default member initializer (p12/lc5); "missing default
    rescan info" (p8/b14). After an error: scope_stk.c:12513 `find_parameter_for_pack` (p7/k05, k19, on base too).
15. Rules of common.md 6 [R]: no `cerastes` string in the diff, no change to il_def.h or il_display.c, subjects end in `[GH #?]`, no trailer;
    the pending-change note and the ext_intf paragraph are there; the `-ok` companion exists. The new tests are `REQUIREMENTS NOT MET` under
    cpfe-cp (29 lines in edg_x86_64_cp/changes.log, as their neighbours).

## Reproduced
- R2 fails on its parent: GH-postfunc-subst-error-lambda on the parent build 0 ok / 20 FAIL (12 exit 0, 7 internal errors, 1 regex), on R 20 ok
  and no difference from the recordings; `-ok` 9/9 on base, parent, R (edgyrun.py --compare, read-only). Case 1 by hand: A/p/k01.cpp.
- R1 fails on its parent: GH-postfunc-subst-error against the recordings: base differs in 10, 11, 14; parent build and R: none.
- Report 2's probe set: 440 programs in cerastes's mode at R: 350 exit 2, 90 exit 0, none of the 90 with an error type or node, no internal error.
- Across the merge the edited functions are byte-identical between c7c4769bca and 81af5f444b (`copy_template_param_lambda_expr`,
  `bind_template_params_for_lambda`, `scan_lambda`, `scan_decltype_operator`, `scan_requires_expr`, `scan_lambda_expression`,
  `requires_expr_satisfied_full`, `copy_of_attributes_with_substitution`, `substitute_attribute_expr_full`, `exprutil_trans_unit_init`;
  error.h and attribute.c unchanged by the merge). Item 1 is present on the merge build too.

## Not reproduced, not looked at
- R on top of the merge: no such build was available to me (the lane's 937 runs: not reproduced).
- "No test can tell 37a500b974 from 5a68cb29c4": not checked (no build of 5a68cb29c4).
- EDG's harness, 32-bit, cpfe-cp, any cerastes build, cerastes's EDG configuration (assertions, mangling).
- Microsoft modes, modules (the only user of the `suppressed` counter), coroutines, statement expressions, reflection, pack indexing, C.
- The look-alike binding of `visible_template_param_list` (il.c:20884), older than R.
- Whether the two scans of one instance can disagree about an *error* (they disagree about item 2's initializer).
