# Audit M1 (M5b session 1): the four earlier merges of the EDG fork, read as merges

Auditor: soundness-auditor. Started 2026-12-23 03:24Z, written 03:54Z, last probes added 03:56Z. Nothing was written in any repository.
Marks: [R] = run or read in this session (command or file:line), [I] = inferred.
Fork code is cited at `c7c4769bca` (`git -C /home/matt/Documents/cerastes/edg-compiler show c7c4769bca:src/<file>`).

## Outcome

**No blocking item.** On every path I checked, none of the four merges (`6cd339c21f`, `53fc340af0`, `f60b5cabed`,
`c7c4769bca`) disarms one of the five rules. No fork hunk was lost in a merge, the fork's own tests pass at the merged
tip, and about 200 new probe cases on the paths upstream changed all fail closed, with the exceptions below.

Three should-fix items were found. All three are OLDER than the merges (the same code is at cerastes's pin of today,
`f6ef17b29e`); the merges neither caused nor fixed them:

1. a virtual destructor call that is dispatched to an override with `RAF_NO_CONSTANT_EVALUATION` is evaluated;
2. the interpreter runs a spec-only statement that stands in a GNU statement expression (S16's hazard, another door);
3. the C99 lowering walk lowers the initializer of a spec-only aggregate local (a false error when C is generated).

One thing the merges did change for cerastes, and nobody has listed: **the error numbers of the 17 spec-only
messages move by +22 at the pin move** (item 4).

Not determined (one item): whether cerastes refuses item 2's program. By reading it does; no run was possible here.
The test that settles it is given under item 2.

## Issues

### 1. should fix: the destructor path does not check the override a virtual call is dispatched to (rule 1)

- Where: `src/interpret.c` `process_dtor_work`: the named destructor is checked at 26613-26622
  (`routine_has_no_constant_evaluation_attribute` at 26618); `adjust_virtual_callee` replaces `callee` at 26674; the
  body of the new callee is pushed at 26728 with no second check. The call path has the second check
  (`process_call_work`, 25609).
- Reproduced [R]: probes `r1.cpp` case 1, `r1b.cpp` cases 2 and 8, `--c++20`:
  `struct B { constexpr virtual ~B() {} }; struct D : B { [[edg::r_noconst]] constexpr ~D() {} };`
  `constexpr int f() { D* p = new D; B* b = p; delete b; return 0; }  int a[f() + 1];` is accepted, rc=0, no
  diagnostic. Control (`r1b` case 3, the named destructor has the attribute): refused.
- It contradicts the rule's own text, `internal/upstream/attribute-registration.md` 483-484 ("refused if ... the
  override it is dispatched to has it").
- Not from a merge [R, source]: the pre-merge fork `f0ed5525af` has the same shape (interpret.c 24021-24031, 24084);
  the ghost series did not touch interpret.c.
- cerastes: not reachable as far as I can read [I]: `pure` and `predicate` (the two attributes with the flag,
  `src/backend/register_attributes.cpp` 100-101) on a destructor are `spec_marker_on_special_member`
  (`src/backend/annotation_checks.cpp` 3324-3345, for a routine that is not an instance). A destructor of a class
  template instance: the front end stops with an internal error first (item 6b). Not run.
- No must-fail test: `GH-no-constant-evaluation` cases 26 and 27 cover virtual member functions only, case 18 a
  non-virtual destructor.
- Fix (for a fork lane, with its test): the same `else if` after the adjustment in `process_dtor_work`; test cases
  "delete through the base" and "explicit destructor call through the base".

### 2. should fix: constant evaluation executes a spec-only statement inside a statement expression (rule 2's series, S16)

- Where: S16 refuses spec-only code only when `in_constant_evaluable_function()` (`src/statements.c` 9423-9425: a
  constexpr or consteval function, a lambda). A GNU statement expression in a function that is not constexpr is also
  interpreted (`src/interpret.c` 35495, `case enk_statement`), and its block may hold spec-only statements (the series
  allows it: `src/pending_changes/gh-spec-only-12-stmt-expr.txt`).
- Reproduced [R], `--g++ --c++20`, probes `r6.cpp` and `r6b.cpp`:
  `int f() { constexpr int k = ({ int r = 1; [[edg::r_ghost(r = 2)]]; r; }); static_assert(k == 2); return k; }`
  is accepted (r6 case 2, rc=0; case 1 prints "the final comparison was 2 == 1"). Also: an array bound gets 2
  elements (r6 case 4), a plain `const int` is folded to 2 (r6b case 1), a constexpr lemma called from such a
  statement runs (r6b case 4). The program that another compiler sees has `k == 1`. S16's own case is refused as
  before (r6b case 5).
- Not from a merge [I]: the pre-merge interpreter has the same case (`f0ed5525af` interpret.c 32688) and S16's test
  is unchanged; no binary of the pin was available to run it.
- cerastes, by reading only [I]: its configuration parses statement expressions in both modes
  (`tests/annotations/negative/ghost_reject_stmt_expr.c`), and its sweep refuses every marked statement that is not
  directly in a block of a real function's body (`src/backend/annotation_checks.cpp` 4454-4470 `ghost_ancestor_ok`,
  4592-4604, 5325-5336); the IL walk does reach the block of a statement expression that was folded away
  (EDG `src/walk_entry.h` 3059-3063: `assoc_block` is walked for `is_stmt_expr_block`), and an assignment to a real
  local is refused on its own (`ghost_reject_assign_real_local.c`). **Not run.**
- **What settles it:** one cerastes test, at the pin of today and at the new pin, expected `rejected cerastes-ghost`:
  `int f() { constexpr int k = ({ int r = 1; CERASTES_GHOST(r = 2); r; }); return k; }` with `ensures(r == 2)` (C:
  `const int k`). If it verified, that would be a wrong program reported as verified (a native build returns 1), and
  this item would be blocking.
- Fix (fork): refuse at the source of the hazard, in the interpreter (a spec-only statement met during constant
  evaluation fails the evaluation), which closes every door at once, or extend S16's check to a statement
  expression's block. With a must-fail test; none exists.

### 3. should fix (generating configuration only, fail-closed): the C99 lowering walk has no spec-only skip (rule 5)

- Where: `src/lower_c99.c` `lower_c99_statement` (dispatch at 4670, list at 4549) and `lower_c99_stmk_init`
  (4381-4463) have no `statement_is_spec_only` test; S6 guarded `lower_statement` (lower_il.c) and `gen_statement`
  (c_gen_be.c) only.
- Reproduced [R], `--c23`, cpfe with code generation, probe `g3.c` cases 1-5, 8, 9:
  `[[edg::r_ghost(struct I gi = { x, 2 })]];` and `[[edg::r_ghost(int ga[3] = { x, 1, 2 })]];` give
  `error: variable "gi" is spec-only: its name can only be used in spec-only code`; with `--no_code_gen` rc=0.
  gdb backtrace [R]: `lower_c99_il_memory_region` -> `lower_c99_statement` -> `lower_c99_stmk_init`
  (lower_c99.c:4444) -> `lower_dynamic_init` -> `var_lvalue_expr` -> `check_not_spec_only` (il.c:24843).
- Not from a merge [R, source]: identical code at `f6ef17b29e` (lower_c99.c 4381-4463, 4665).
- cerastes is not affected (`DO_IL_LOWERING 0`). It is a valid program refused, and it says that part of spec-only
  code IS lowered in C, against 5.15's "IL lowering does not lower a spec-only statement".
- No fork test has an aggregate spec-only local with a non-constant initializer in C.

### 4. note, owed by the pin move (this one IS the merges' doing): the spec-only error numbers move by +22

- Merge `6cd339c21f` kept the fork's messages first and upstream's 22 new ones after them; merge `53fc340af0`
  appended the 17 spec-only messages after upstream's. At cerastes's pin (`f6ef17b29e`, no upstream merge) they
  directly follow the fork's older ones. [R] `error_msg.txt` (number = line - 82, calibrated on #161 and on
  cerastes's "#3628 `spec_only_name_in_code`"):
  pin: `spec_only_bad_form` #3617 ... `spec_only_name_in_code` #3628; tip: #3639 ... #3650. At the tip #3617 to
  #3638 are upstream's (#3628 is `constexpr_exception_object_not_destroyed`).
- The fork's older numbers (#3601 to #3616) do not move.
- cerastes prints the old numbers to users: `doc/modules/ROOT/pages/annotations.adoc` 1954 (#3628), 1990-1992
  (#3621, #3620, #3622), 2029 (#3618), 2051 (#3628), and one comment (`src/backend/annotation_checks.cpp` 4687).
  The test harness maps numbers to tags from the pinned tree (`scripts/run_tests.py` 1490), so tests by tag hold.
  I found no number at or above #3617 in `src/driver` or in a `--diag_error`/`--diag_suppress` list [R, grep].
- The same will happen at every upstream merge that appends messages (this session's merge lane included): say in
  the merge's report where upstream's new messages went and which fork numbers moved.

### 5. note (test tooling of this session): `tools/sft2.py` reports 60 false failures at the unmodified tip

- [R] 03:32Z, the copied tip binary, all 139 `GH-*.sft.c[pp]`: "failures: 60" in 22 files. All are the runner's:
  it drops `//options:` whenever `//options_all:` is present (`sft2.py`, the `optsets` lines), ignores the per-case
  type suffix (`//options:;fp:;fn:;fp`), runs every case under every option entry when there is no `options_all`,
  and gets another wrap of the diagnostics than the regular expressions expect.
- With those handled (my `sft3.py`: entry i for run i, the type suffix, `--no_wrap_diagnostics`) 875 of 875 `fn`/`fp`
  runs pass, without and with code generation.
- I found no way it gives a false PASS, but lanes R and Q judge "fails on the parent, passes on the commit" with it:
  a FAIL on both sides can be the runner's. An `fp` test without a `match_regex` passes on rc=0 alone.

### 6. notes: two crashes that do not depend on the fork (upstream's, by reading; not checked on upstream main)

- a. Segmentation fault: an explicit virtual destructor call on a union member in constant evaluation (`r1b.cpp`
  case 1, no fork attribute involved) [R].
- b. Internal error `il.c` 11436 `scope_for_routine_or_null`: a constexpr `delete` through a base dispatches to the
  destructor of a class template instance that was not instantiated (`r1c.cpp` case 1, no fork attribute) [R]; the
  adjusted callee in `process_dtor_work` is never given to `set_instance_required`.
  Both are fail-closed. Not chased further.

### 7. note: `src/declarator.h` 216-226 (the typedef series)

`DI_IS_TYPEDEF_FUNCTION_DECLARATOR` (0x400000) was inserted between `DI_IS_TEMPLATE_PARAM_PACK_EXPANSION` and that
macro's comment, and `DI_LAST` still names the old last bit. No value collides (upstream did not touch the file) and
`DI_LAST` is only named in `lint.h` [R, grep]. A style matter for the day the series is proposed.

### 8. notes: known limits met again, unchanged

- A using-declaration of a lemma in ordinary code that calls nothing, and a using-directive whose call resolves to
  the ordinary overload, are accepted (`r2b.cpp` cases 17, 18): the mixed-set limit (plan part O).
- Ghost statements in the body of a C++26 expansion statement are accepted and erased by both generators (`r2.cpp`
  case 12, `r5a.cpp`); cerastes accepts only `--std=c++20|c23` (`src/driver/verify_main.cpp` 218-222) and
  `template for` is a syntax error there [R].

## The merges as text

- [R] `git show --remerge-diff` of each. `6cd339c21f`: five conflicts; attribute.c takes upstream's identical fix,
  error_msg.txt and changes.log keep both, interpret.c moves the attribute check with upstream's reordered checks
  (now 26070-26074, after the arguments, directly after the `is_constexpr` test and before anything is looked up or
  run). `53fc340af0`: two append conflicts. `f60b5cabed`, `c7c4769bca`: none.
- [R] No hunk lost: for the three series merges the sorted added and removed lines of the series
  (`git diff -U0 <base> <merge>^2 -- src doc tests/tests`) equal those the merge applied to its first parent
  (14931, 3320, 10993 lines, empty `diff`). For `6cd339c21f` the two sides differ from the merge only in the two
  changes both had (the suppressed-note fix, the exact namespace match) and the re-indented check.
- [R] The ghost and typedef series do not contain the upstream merge (their merge-base with `92cf5497f3` is
  `f0ed5525af`): they first met upstream's 150 commits in the merges. cerastes's pin today is `f6ef17b29e`.
- [R] `92cf5497f3` (expected output after the merge) changes 106 `name` lines only (the pointer suffix).
- [R] IL layout: the series change nothing in `il_def.h`; the fork differs from upstream there by `ak_registered`.

## The five rules: what was checked

**1. Constant evaluation refusal.** Read [R]: every site that pushes a routine body or starts a call in
interpret.c at the tip against the pre-merge file (`push_call_work`, `push_ctor_work`, `push_dtor_work`,
`run_function_body`, `push_routine_body_work`; four attribute checks before, four after); upstream's new intrinsics
(three, exceptions only). Probed [R], all refused except item 1: 40 + 8 + 6 + 5 + 9 cases (`r1.cpp`, `r1b.cpp`, `r1d.cpp`, `r1e.cpp`,
`r1f.cpp`; the template ones also with `--instantiate=used`):
constructors (empty body, default, value, array, temporary, member and base subobject, inheriting, delegating,
converting, `new`, `new[]`, user copy constructor and assignment), conversion functions, destructors (variable,
temporary, local, member subobject), virtual calls, pointers to functions and to members, operators, literal
operators, default arguments and member initializers, generic lambda, class template member (attribute in the class
or only on the outside definition), a C++23 lambda attribute, `explicit(bool)`, bit-field, `alignas`, `noexcept`,
requires-clause, `constinit`, `if constexpr`, `if consteval`; defaulted functions (comparison, out-of-class default,
a friend defaulted then redeclared with the attribute, a defaulted member of a class template, the attribute after
the parameter list of a defaulted function); template instances (`extern template`, an instance that exists before
a later declaration or an outside definition brings the attribute, an explicit instantiation, a member template, a
friend defined in a class template, a variable template).
Not looked at: modules (`load_routine_definition_from_module`), reflection (`reflect_invoke`), coroutines, C++26
exceptions beyond reading, the first-declaration gap (lane Q).

**2. Spec-only name check.** Read [R]: all direct allocations of variable and routine nodes in `src/` at the tip
against the pre-merge tree (the same nine sites: upstream added none); upstream's one change in the identifier
scanner; `in_spec_only_code` against upstream's scope-stack changes (`depth_innermost_instantiation_scope` is still
set at every instantiation scope). Probed [R], all the error: auto casts (C++23), range-based for with spec-only
`begin`/`end` by argument-dependent lookup, structured bindings, expansion statements (four forms, C++26), 19 + 15
other routes in C++20 (`r2b.cpp`, `r2c.cpp`), 8 redeclarations and shadowings (`r2d.cpp`), 14 in C23 (`c1.c`: `typeof`, `_Generic`, compound literals,
designators, `auto`, block-scope `extern`), the GCC diagnostic pragmas.
Not read: upstream's expr.c beyond the list of new functions (75 hunks), exprutil.c, overload.c, lookup.c,
statements.c (+1539), symbol_tbl.c.

**3. Attachment and must-match.** Read [R]: upstream's declarator.c and decl_spec.c in full, decls.c (hunk list and
the first twelve), attribute.c in full, the change in `compare_expressions` (only stricter under
`CC_EXACT_EQUIVALENCE`), the flag values of declarator.h. Probed [R]: 20 + 8 + 5 cases (`r3.cpp`, `r3b.cpp`,
`r3c.cpp`): mismatches are errors on 17 declaration paths, controls accepted; statement constraints hold with a GCC
loop pragma between attribute and statement. (Two contracts that differ only inside a non-dependent
requires-expression compare equal: both fold to `true`; the dependent form is the mismatch.)
Not read: templates.c (+195), class_decl.c; Microsoft and clang modes not probed.

**4. Substitution error.** Probed only [R], 11 cases (`r4.cpp`): the error on a function template, a class template
member (called, and only declared), an unevaluated call, an explicit instantiation, an address, a result name. The
two known items were left to lane R. Upstream's substitution code was not read.

**5. Erasure.** Read [R]: the series' hooks; upstream's diff of c_gen_be.c, cp_gen_be.c, lower_il.c by search for
statement and entity walks; lower_c99.c. Run [R]: both generators on the three `rp` tests' sources, on expansion
statements, on inline functions and members with ghost statements, on ghost globals and locals with dynamic and
aggregate initializers (`g2.cpp`, `g4.cpp`): no spec-only name in any output. Item 3 is the one failure.
Not done: the generated programs were not compiled or run; inline.c, lower_eh.c, lower_init.c not read in full.

## Reproduced, and not

Reproduced [R]: the merge message's description of the interpret.c resolution; "no conflict" for `c7c4769bca`; the
fork's tests at the tip (875 runs, by return code and `match_regex`; the three `rp` tests by reading the generated
text); under `cpfe-cp` every failure is one the `edg_x86_64_cp` expectations list, plus S30's documented abort.
Not reproduced: the recordings (`.rto`) were not compared and EDG's harness was not used (no image here); nothing
was run on the pre-merge tree or on upstream main (no binaries), so "older than the merges" rests on source
comparison; cerastes was not built or run.

## Evidence

Binary: copy of `$S/q/stock/bin/cpfe` and `cpfe-cp` taken 03:25Z (sha256 of cpfe `cc395973...`), both lane
worktrees clean at `c7c4769bca` then. Everything is under
`/tmp/claude-1000/s/398352668150/scratchpad/audit-m1/`: `probes/` (r1, r1b, r1c, r1d, r1e, r1f, r2, r2b, r2c, r2d, r3,
r3b, r3c, r4, r5a, r6, r6b, c1.c, g1.c, g2, g3.c, g4), `run.sh`, `gen.sh`, `sft3.py`, the runs `sft-all.txt` (sft2.py),
`sft3-nowrap2.txt`, `sft3-cg2.txt`, `sft3-cp.txt`, and `running-notes.md`. No process of mine is left running.
