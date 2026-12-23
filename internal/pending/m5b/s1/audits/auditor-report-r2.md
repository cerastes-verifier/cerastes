# Audit R, scoped re-read (soundness-auditor): diff e1d13e0be3..m5b-r (15bc3c9493, a33326287d; 37694e3910 is tests only)

Written 2026-12-23 04:45Z (started 04:27Z). [R] = run or read here; [I] = inferred.
A = /tmp/claude-1000/s/398352668150/scratchpad/audit-r2 (probes q1/ q2/ q4/ q5/ q7/, runners pp.sh cmp4.sh lam.py dtree.py dep.sh, kept IL in keep/).
FR = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-r. Binary: a copy of $S/r/stock/bin/cpfe (built 04:24:16Z, after the last
source change 04:24:08Z; head 37694e3910, worktree clean) [R].
Mode of every template probe (the coordinator's correction of 04:29Z applied; the 49 probes run before it were all re-run):
`--c++20 --clang_version=210108 --no_defer_parse_function_templates --instantiate=used --no_wrap_diagnostics --no_code_gen`; an accepted program is run
again with `--no_il_lowering --il_display` and read. About 450 programs, one at a time.

## Verdict
**The two commits do what their subjects say in every probe but one form (item 1). Two items meet the briefing's "blocking" words; both are older
than this diff (same on c7c4769bca), neither is made worse by it, and cerastes's own position differs for each (below).**
In the one body form cerastes accepts (`{ return e; }`), 122 template/non-template pairs gave the same IL and nothing wrong was found.

## Blocking (by the briefing's criterion)

**1. An enumeration declared without a body in a rescanned attribute lambda is not refused, and the copy the instance keeps has template-dependent
constants.** [R]
`template<class T> int f(T x, int n) Q([] { enum E5 : int; return sizeof(E5) == 4; }()); int u() { return f(1, 2); }` (A/q4/th07.cpp; also
`enum class E6;` th08, `enum class E7 : T;` th09; A/q2/r25.cpp): exit status 0, no diagnostic, no error type. Three call operators in the IL
(A/keep/th07.ild): the template's (region 15) and the first copy (17) return the constant `true`; the copy the instance's attribute refers to
(attribute 2 -> lambda -> routine of region 19) returns `(sizeof(E5) == 4UL)`, a `ck_template_param` constant (`tpck_expression` over `tpck_sizeof`).
The non-template twin (A/q4/nh07.cpp) returns `true`. Same on c7c4769bca (Audit R's base binary).
- Why: `refuse_in_attribute_lambda_rescan` is called where an enumeration is *defined* (FR/src/decl_spec.c:5873) and where a class is defined
  (FR/src/class_decl.c:33448; default arguments: FR/src/declarator.c:4255); an opaque declaration passes neither. Declared then defined (th20) is refused.
- Contradicts a33326287d's own texts: FR/src/pending_changes/gh-attr-lambda-error.txt:19-23 and FR/doc/source/ext_intf.rst:5083-5086 ("a class, an
  enumeration or a default argument declared in the lambda").
- cerastes today: fail-closed [R, read]: the body has two statements, and `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/src/backend/expr_tree.cpp`:268-276
  refuses a lambda body that is not a single return statement.
- Direction: the same call where an enumeration is declared without a definition; must-fail cases th07, th08, th09. A forward declaration of a
  class (`struct Fwd;`, r26, th10) is accepted and its IL equals the non-template's: nothing to do there, but the texts say "declared".
- This is one miss in about 20 declaration forms tried (item 6 of "Reproduced"); the lane's own remark stands (a list, not a closure).

**2. A contract that names a concept whose definition has a lambda that names a parameter of the requires-expression gets the wrong constant, no
diagnostic, with error types in the IL. Not in this diff's words, not caused by it; it is the route the lane lists as "ordinary upstream
behaviour".** [R]
`template<class U> concept KL = requires(U a) { requires [] { return sizeof(decltype(a)) > 0; }(); };`
- `template<class T> int f(T x) Q(KL<T>); int u() { return f(1); }` (A/q7/v07.cpp): exit 0, no diagnostic; the instance's `r_pre` argument is the
  constant **false**. `int f(int x) Q(KL<int>);` (v08, not a template): **false**. `Q(requires { requires KL<T>; })` (o02): false;
  `Q(!requires { requires KL<T>; })` (o03): **true**. Each with 7 error-type lines in the IL display (A/keep/v07.ild: a call operator of type
  `()-><error-type>`, lines 2743-2801, and an `enk_error` node in that operator's body, region 7, line 7133).
- C++ says KL<int> is true: g++ 15.2.0 and clang 21.1.8 accept `static_assert(KL<int>)` (A/cc/kl.cpp) [R].
- No attribute is needed: `static_assert(KL<int>)` fails in this front end (v03), `static_assert(!KL<int>)` passes (v04). Same on c7c4769bca and on
  81af5f444b (Audit R's base and merge binaries: v03, v07, v08) [R]. On unmodified upstream main: not determined (no such build here; that run
  settles whether it is an upstream bug for internal/edg_bugs).
- Right values, for contrast [R]: a concept whose lambda names nothing (v10, v11, v12; the lane's `-requires-lambda-ok` case 4 pins only this);
  the same requires-expression with a parameter written directly in a non-template's attribute (v14 to v19: true/false as C++); a function
  template's body without an attribute (v05, v06).
- Why it matters more than item 1: the consumer sees a folded `bool` constant, nothing to trip on; a precondition read as `false` verifies a body
  vacuously. Whether cerastes accepts a concept-id in a contract: not determined (no cerastes build or run allowed; one test with
  `[[cerastes::requires(KL<T>)]]` on a template and on a non-template settles it).
- 15bc3c9493 does not reach it by design (the lambda is not the attribute's text; `in_current_attribute_argument`, FR/src/il.c:20679-20702, and
  the satisfaction may come from a cache filled outside any attribute). Direction, for the orchestrator to place: the concept evaluation itself
  (a lambda copied for a constraint that leaves an error must not read as "not satisfied" silently), or a fork rule; not a change to this diff.

## Should fix

3. **Edges that work today and no test holds** (invariant 2; all [R], error #2896 unless said):
   for 15bc3c9493: a friend (q1/a02, a03, a04; q7/m03: the lane's "[I] not tried" now tried), a member defined outside its class template (a05, a07),
   the attribute before the declaration or after the declarator-id of an abbreviated template (a09, a10, a11; q7/m05, m07, m09), a constrained
   `auto` (m04), a lambda reached through a macro (a14), a nested requires-expression (a15, a16), the lambda in a default argument, a template
   argument, a `decltype`, a requires-expression's parameter list, a compound or simple requirement (a17 to a22, b22), a statement attribute in a
   template's body (b10 to b15), a member of a nested class, of a partial specialization, of a local class (b05, b09, b04), a constructor and an
   operator template (b16, b17), `r_tpre`/`r_tany`/`r_tpost` (b19 to b21);
   for a33326287d: an unnamed struct or union and a typedef of one (q2/r02 to r05), `enum class`, an unnamed and a fixed-type enumeration (r06 to
   r08), `class` (r24), a class in an if/for initializer (r27, r28), and the places: a nested lambda's body (r09), an init-capture (r15, r16),
   the exception specification (r17), the trailing return type (r18), a template argument (r19, r20), a `sizeof` operand (r21).
4. **The texts say "declared", the code catches "defined"** (FR/doc/source/ext_intf.rst:5083-5086, gh-attr-lambda-error.txt:19-23): true for
   default arguments, not for item 1 and not for a class forward declaration (accepted, right).

## Notes

5. Loud over-refusals seen (fail-closed, left as they are): `-> T` on the attribute's lambda ("identifier T is undefined": q4/tc03, tc45, td06,
   te04; the lane knows); `sizeof...(Ts)` in the lambda (q7/k1, an odd message); a requires-clause on a lambda in a template (q7/x1 to x9, also
   without an attribute: x9); by reading FR/src/il.c:20774, any declaration scanned while a template declaration or instantiation scope is
   anywhere on the scope stack counts as templated. `sizeof...(xs)` in the lambda: an error then the assertion scope_stk.c:12513 (k2; Audit R note 14).
6. In the default clang mode without the two options, q1/b03, b04, b10, b11, b13, b14 exit 0 with no line: the body is not scanned there, so
   that proves nothing (as the coordinator said); with the options all six are errors.
7. `NS<U>` with a lambda in a default member initializer: "cannot call non-constexpr function NS<U>::NS()" (q7/o04): loud, unrelated, not chased.

## Answers to the four questions

**(1) 15bc3c9493.** Refused on every templated declaration tried [R]: 49 shapes give #2896 (q1/a00, a02 to a22, b01, b03 to b05, b09 to b24;
q7/m01, m03 to m07, m09); 7 more stop on another error first (b02, b06, b07, b25, b26, m02, m08). Accepted: only non-templates, with the C++
value (a01, b08: false; v14 to v19; o05). A declaration whose attribute comes before the front end can know it is a template (the attribute
before `int f(int, auto)`, after the declarator-id, a member, a friend, a generic lambda's body): refused in all ten probes (a09, a10, a11, b15, m01, m03, m04, m05, m07, m09) [R]; how the scan
knows in the leading case: not determined by reading. #2896 cannot be suppressed or demoted (`--diag_suppress`, `--diag_warning`,
`--diag_remark`, `-w`; also on an uninstantiated template: q7/w1) [R]. The enter/leave pair is balanced (FR/src/attribute.c:3726-3731 and
3812-3814, no jump between) [R, read]. The only other user of the token-position cache is `scan_requires_clause` (FR/src/expr.c:55364-55414),
which a lambda in an attribute of a template cannot reach without an error (x1 to x8) [R].

**(2) a33326287d.** Refused in every place tried, 22 forms with the substitution error (q2/r01 to r09, r12 to r21, r24, r27, r28) and 4 more on another error first
(r10, r11, r23, r29) [R], **except item 1**. Left alone and
right [R]: a non-template (s01, s09, s10); a member of a class template that is not a template (s02, s04, s05, s06, s11: the constant true;
s03: the default argument is the `int` 3, as in the non-template s09); a statement attribute in a template's body (s07: `dik_constructor`); a
class in a called template (r22, o06). A member template of a class template is refused (s08).

**(3) Outside registered attributes.** Nothing found. By reading: the three hooks do nothing unless `curr_attribute_argument_scan` (set only
for `ak_registered`) or `curr_attribute_lambda_rescan` is set. By probes: lambdas in requires-expressions outside an attribute, in a callee, in
the body of a function that has an attribute, are accepted as before (q7/o01, o06, o08, o09, v01, v02, v05). The lane's 884-run comparison:
not reproduced.

**(4) A single return statement.** 131 pairs, the template's two instance copies against a non-template twin (`#define T <type>`), by the
return statement's tree (kinds, types, constants, routines, the initializer of a class-typed return) and the instance's attribute tree
(A/q4, A/q4-out.txt, A/q6-out.txt) [R]: **122 the same**; 4 loud in the template only (`-> T`); 4 errors on both sides (tc08, te11, te15, tg30);
1 twin of mine was invalid (td02; its template reads right). No template-dependent marker in any instance copy of the 122. Covered: conversion
to the lambda's return type (int, bool, a class by constructor, base from derived), casts, narrowing in braces (the same warning or error on
both sides), `noexcept` (operator and the lambda's own specification), `?:` with mixed types, user-defined conversions in arguments, operands
and returns, `explicit operator bool` under `!`, `&&`, `?:`, variable templates (also one specialized after the template: q5/p07), overloads on
`T`, promotions and the usual conversions for char/short/unsigned/double `T`, default member initializers of namespace-scope classes and class
templates, default arguments of outside functions and templates, init-captures, nested lambdas, converted constant expressions, CTAD,
designated initializers, dependent names (`typename T::type`, `T::value`, `T::template g`), arguments of the lambda's own call. Two-phase
lookup is right: an overload declared after the template is not picked (q5/p01, p02, p09, p10: `int (long)`), ADL at the instantiation finds
its function (p06). `sizeof...`: refused in the lambda (k1, k2), right outside it (k3).
Limits: my trees do not compare the closure class's layout or parameter variables; values were checked against a second compiler only for
item 2.

## Reproduced / not reproduced
- Reproduced [R]: the lane's routes table rows for members, member templates, abbreviated templates, explicit specializations (b06, b07) and
  concept-ids (accepted: yes, and wrong for item 2's concept); "a member of a class template that is not a template stays accepted (its
  values are right)"; no `cerastes` string and no il_def.h change in the diff (`git diff --stat`: 9 files, src and doc only).
- Not reproduced: the lane's test counts (11/11, 8/8, 28, the 884 runs, the 1119 probes): sft2.py not run (I did not check that it writes
  nothing in the tree); EDG's harness, cpfe-cp, C, 32-bit, any cerastes build; item 2 on unmodified upstream main.
- Not looked at (told not to): the argument's own conversion to `bool` with a dependent operand; `decltype(u)` in a callee's signature.

## Second read: fe7558c42c (the answer to item 1), 2026-12-23 04:48Z to 04:51Z

Scope: `git -C $C diff 37694e3910 m5b-r -- src doc` only (three lines in FR/src/decl_spec.c:7342-7344, the note, ext_intf.rst). Binary: a copy of
$S/r/stock/bin/cpfe built 04:46:03Z, after decl_spec.c's 04:46:02Z; worktree at fe7558c42c, clean [R]. Same mode as above. Probes: A/q8 (37),
and A/q1, A/q2 and the declaration batch of A/q4 run again on this build (110 more).

**Verdict: item 1 is closed in cerastes's mode. No blocking item, no should-fix; one note (Microsoft mode only).**

- **Every opaque enumeration declaration tried is refused** [R], 25 forms (A/q8/z01 to z25, A/q8-out.txt): unscoped with a type, `enum class`,
  `enum struct`, a dependent underlying type scoped and unscoped (z03, z05); in a nested lambda (z06), an init-capture (z08), the return type
  (z10), a nested block, an `if` and a `for` body (z11, z18, z19); declared twice (z12), declared then defined (z13), defined then declared
  (z14); one that hides a namespace-scope enumeration (z15); the non-standard places the front end accepts in clang mode: with a declarator
  (z17), in `sizeof` (z21), in a typedef and an alias (z22, z23), `extern` (z25). 23 give the substitution error; a template argument and an
  exception specification (z07, z09) stop on "expression must have a constant value" instead: loud. One line each, also for z12 to z14.
- **Left alone and right** [R]: a namespace-scope opaque enumeration used in the lambda, also through `enum G` (y01, y03, y04); one in a called
  template (y02); a non-template (y05: true); a member of a class template that is not a template (y06: the instance's copy is true, no
  dependent marker); member enumerations declared in the class and used in the lambda (y11, y12); a class forward declaration (q2/r26,
  q4/th10: accepted, equal to the non-template, as the texts now say).
- **Outside registered attributes: does not fire** [R, read and probes]. The call is `refuse_in_attribute_lambda_rescan`, which does nothing
  unless a lambda of a registered attribute is being rescanned (FR/src/il.c, `in_attribute_lambda_rescan`). A template's body, a statement
  attribute in it, and a function with an attribute whose body declares the enumerations are accepted (y07 with its static_assert, y09, y10).
  A lambda in a trailing return type without any attribute is accepted too (y08), **and there upstream's own rescan leaves the same dependent
  constant** (`(sizeof(E5) == 4UL)` in one copy, A/tmp/y08.ild): no attribute, not this commit's, one more for Part U beside Audit R note 14.
- **A definition does not get the call twice** [R, read]: the new call is in the `else` of `if (is_definition)` (decl_spec.c:7335-7349); a
  definition's call is in `scan_enumerator_list` (5873, inside 5827-6457). Twice would only set the same flag twice.
- **Regression** [R]: A/q2 on this build differs from the build before only in r25 (now the error; A/q2-out.txt against q2-out2.txt); the 49
  templated shapes of A/q1 are still #2896 and the two non-templates still accepted with `false`; the declaration batch is as before but
  th07 to th09.
- **The texts say what the code does** (FR/doc/source/ext_intf.rst:5083-5088, gh-attr-lambda-error.txt:19-26) in clang, g++ and default mode [R],
  with the exception of the note below. "A declaration of a class without a definition is accepted": true.
- **The new must-fail cases** [R, by hand with the test's own options]: cases 9 to 17 of `GH-postfunc-subst-error-lambda-local` give the error
  on the lines their expression names (59, 63, 67, 71, 75, 79, 83, 87, 92). That cases 9 to 11 fail on the parent: the same three programs
  were accepted at 37694e3910 in my first read (clang mode); not re-run in the test's mode on a parent build [I]. Cases 12 to 19 of
  `GH-postfunc-requires-lambda`: not run by me; the same shapes in A/q1 are errors on this build.

**Note (Microsoft mode only).** `enum E9;` (no underlying type, no definition) is not an opaque declaration for the front end. In clang, g++ and
default mode it is the error "forward declaration of enum type is nonstandard" (z16). With `--microsoft --c++20` it is accepted in the
attribute's lambda, exit 0, and the copy the instance keeps returns the dependent `(sizeof(E9 *) == ...)` where the other two copies have
`true` [R]. So "its declaration without a definition" is not whole there. cerastes runs in clang mode, where it is an error; nothing to do
for M5b unless Microsoft mode matters to the fork's upstream text.

Not reproduced: the lane's trial on 2a4dedefe5 and its 143 files; sft2.py (not run); EDG's harness, cpfe-cp, 32-bit, any cerastes build.
Item 2 of the first read: taken by the coordinator (cerastes refuses every concept-id today; session 2); not looked at again.
