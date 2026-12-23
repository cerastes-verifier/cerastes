# Audit A (M4.7 session 2, Part A before Commit 1): soundness-auditor's report

Written 2026-12-22 03:05Z (started 02:15Z; 50 of the 120 minutes used). Snapshot 66a6db66 (`$S/audit-a-wt`, binaries `$S/frozen/a1/`).
`S=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s2`. Every program is under `$S/audit-a/<dir>/`, each with its
output beside it (`<file>.default.out` = c23, `<file>.c++20.out`, `<file>.hook.out`). Runners: `$S/audit-a/v.sh <file> [std] [options]` (the
frozen `cerastes verify`, real Silicon), `n.sh` (the regeneration hook, no solver), `run.sh <dir> [std]` (a directory, 2 at a time),
`sil.sh <file.vpr>` (Silicon at the pins under GNU `timeout`). [R] = output I produced; [I] = inferred.

## Verdict: FAIL, on one blocking finding (F1), which fails closed. No wrong program verifies.
- **A wrong program that verifies: none found**, in 507 programs (703 recorded runs, c23 and c++20; no exit 3 and no internal error in any solver run) over the 14 attack points.
- **Blocking list: F1** (by the briefing's second criterion, "an internal error on a program a user would write": check.cpp's shape backstop
  fires on a plain C program; exit 2, so it is a refusal with an internal text at the wrong line, not exit 3). If the orchestrator reads an
  exit-2 backstop text as a refusal, F1 is should-fix and the verdict is PASS.
- Should fix: L1, L2 (lint). Notes: L3, N1 to N4.

## 1. F1 (blocking as above; fail closed): a `static` local array of an escaped function, in a unit with a function type [R]
    $S/audit-a/f1/f1_min.c        command: $S/audit-a/n.sh $S/audit-a/f1/f1_min.c   (and the same with c++20)
    int counter(void) { static int a[2] = {0, 0}; return a[0]; }
    int apply(int (*p)(int), int x) CERASTES_REQUIRES(p != NULL) { return p(x); }
    == f1_min.c [c23] hook exit=2      (c++20: the same)
    "f1/f1_min.c", line 6: error #cerastes-unsupported_expression: the `requires` of the dispatcher of `int (int)` does not end with
    `fp != NULL` (record 0076 item 6) is not supported by "cerastes verify" (decision 0012)
- The line is the function type's first spelling (`apply`), not the array's; the text is check.cpp's own rule, which a user cannot act on.
- Same outcome: `f1_char_arr.c` (`static char buf[4] = "abc"`), `f1_arr_struct.c` (array of structures), `f1_impl_arr.c` (the owner is the
  implementer), `a11/t07_owner_array_static.c` (the must-fail form: `a[0] = 5; p(1); CERASTES_CHECK(a[0] == 5)`).
- Not affected: a structure with an array member (`f1_struct_arr_member.c`; `a6b/k01` shows both must-fail rows fail), a `const` array
  (`f1_const_arr.c`, `a9c/w13` verifies), an owner no escaped function reaches (`f1_static_fn_arr.c`).
- Cause [R]: `src/vir/vir.cpp:1250-1263` (`Builder::global_atom`) turns `owns(g)` of an array into `AtomKind::OwnsRange` with the literal
  count; `src/vir/check.cpp:1888-1898` (`implicit_atom_of`) accepts `AtomKind::Owns` only, so `split_implicit` (`:1970`) leaves the array's
  clause in `req`, whose last entry is then not the `fn_nonnull` clause (`:2121-2135`). The encoder (`add_static_local_atoms`) and check.cpp
  disagree about one form.
- Not a regression: before Part A every such unit was refused for its function pointer.
- Fix I would take, either: (a) `implicit_atom_of` also takes `OwnsRange` with `implicit_atom`, `a` the `GlobalAddr` of a `static` local of
  array type and `b` the `Const` equal to that type's count (positively, nothing wider), with a self-test rejection case and the pair of tests
  below; or (b), smaller for Commit 1: refuse it in the encoder at the array's declaration with a text that names the form and its home, as
  `refuse_owned_on_trusted_method` does for an owning one. Tests either way: `a11/t07_owner_array_static.c` (with (a): `error check`; with
  (b): `rejected` at the array's line) and its twin without the `check`.

## 2. L1 (lint, should fix): a dropped branch lints clean when the implementer's number reaches the called pointer only through `==` [R]
Not a wrong verification by the tool (the encoder emits the branch; check.cpp requires it). It is the lint that would not catch the emitter
losing it, in a unit that DOES call through the type: wider than the limit the lint-owner reports ("types converted to but never called
through") and against its [I] "no trusted position can hold such a one in Part A".
    $S/audit-a/a14/eqflow.c
    int needs(int x) CERASTES_REQUIRES(x > 0) { return x; }
    int fine(int x) { return x; }
    static int call(int (*p)(int)) CERASTES_REQUIRES(p != NULL)
    { int (*q)(int) = needs; if (p == q) { return p(0); } return 0; }
    int use(void) { return call(fine); }
- The real tool: `eqflow.c:8: error: function-type: `needs` does not satisfy `int (int)`: [precondition] ...` (right).
- Emitted: `v_q__1 := 1`, `if (((v_p__0 == v_q__1) ? 1 : 0) != 0) { ... t__0 := fnptr_call_1(0, v_p__0)`.
- Mutant `a14/eqflow_dropped.vpr` (+ `.map`), by `python3 -I a14/dropbranch.py eqflow.vpr eqflow_dropped.vpr 90 95` (the branch
  `if (v_fp__1 == 1) { assert ...; t__0 := f_needs__0(v_arg0__0); res := t__0; goto l_end }` removed, the map renumbered):
  `CERASTES_JOBS=1 python3 scripts/lint_viper.py a14/eqflow_dropped.vpr` -> `lint_viper: 1 files clean`;
  `sil.sh a14/eqflow_dropped.vpr` -> `Silicon finished verification successfully`; the unmutated file fails at 91.12, as it must.
- Cause [R, `scripts/lint_viper.py`, `lint_fnptr_values`]: variables are joined through assignments, arguments and results only; `v_q__1` is
  only ever compared, so its literal `1` is never held to "0 or a branch number of its K".
- Fix I would take: join the two sides of `==`/`!=` when one is an identified pointer variable (record item 2: a comparison is between two
  values of one K); the existing literal rule then refuses `v_q__1 := 1`. Add this mutant to `test_lint_viper.py` and to the
  `fnptr-branch-dropped` survivors' check.

## 3. L2 (lint, should fix, or state it as a limit): a stronger `ensures` on BOTH methods of a type lints clean [R]
`a14/two.c` (a caller that calls `q(0)` twice, then `CERASTES_CHECK(s == t)`; no implementer of `int (int)`). The honest `two.vpr` fails at
the check (57.10). Mutants by `a14/subst.py` (text replaced on the two `ensures` lines, the map unchanged):
- `m2_both_ensures.vpr`: `... && (res == 7)` on `fnptr_ext_2` AND `fnptr_call_2`: lint `1 files clean`; `sil.sh` -> `Silicon finished
  verification successfully` (the `check` now "holds" of a function nobody knows).
- `m2c_both_narrow.vpr`: `(7 <= res) && (res <= 7)` on both: lint clean.
- Refused, as the rules say: `m2b_ext_only.vpr` (the trusted method alone), `m5_nonnull_dropped.vpr`, `m7_ext_called.vpr` (a C function
  calling `fnptr_ext_2` itself).
So the lint holds "ext = dispatcher", not "the pair says no more than the type": with no implementer (or implementers that happen to meet the
clause) Silicon has nothing to refute it with. check.cpp's `!k.contracted` rule is the one guard, and it reads VIR clauses, not the range
clauses the lowering writes. Fix I would take for Part A, where every type is plain: each clause of the two methods is positively one of
(a) the range or well-formedness clause of one formal or of `res`, with bounds from the fixed list the lowering emits, (b) the block facts and
`amt_k` lines, (c) `fp != 0`, (d) an implicit `static` atom with its companions; anything else refused; Part B opens it for contract types.

## 4. Notes
- **L3 (lint):** a pointer routed through the dispatcher of ANOTHER type lints clean when no literal flows into it (`a14/m8_other_dispatcher.vpr`,
  `p` a parameter); with a literal in the flow it is refused (`a14/m8b_second_call_other.vpr`, 4 problems). The Viper text does not carry a
  formal's K; check.cpp (argument type = parameter type by `IntType` identity) is the guard. Nothing asked for Commit 1.
- **N1 (invariant 2, at the snapshot):** `refuse_owned_on_trusted_method` (`encode.cpp`, the refusal of an owning `static` local beside a
  function type) has no test in 66a6db66's `tests/`. The live worktree has `tests/memory/**/fnptr_static_owning_*` since; I did not read or run
  them. F1's form has no test anywhere.
- **N2 (wording, each refuses):** `a20/sa01_static_assert_constexpr.cpp` (`static_assert(cp != needs)` in a block, C++) is refused as
  "type "int (*)(int) (a pointer as a parameter or a result)"", which names neither the form nor a home; the three rows the builder's table
  already marks "no" (`const` global, array element, `const` array); `a12/b22`: a function without a body that takes a function pointer is
  refused even when nothing calls it (strict, by `check_signature`).
- **N3 (types, no soundness content found):** a plain type is interned by VIR types, so C++'s `int (*)(int) noexcept` and a C-linkage function
  type are the same K as `int (*)(int)` (`a12x/x14`, `x15`, `x16`: each registers the implementer and fails its must-fail row). The front end
  refuses every conversion between incompatible function-pointer types in C (`a2/`: errors #167, #513), so `peel_fn_casts` only ever reads
  through compatible ones; a user's cast is refused in every spelling tried (`a1/s20`, `a2/a2_05`, `a2_10`, `a12x/x22`, `x23`, `x32`).
- **N4:** `a9/c01`, `a9b/v09`, `v10`, `v16`: unchanged older behaviour, listed only because the output may surprise: a function that compares
  or returns its own pointer parameter without an atom draws `lifetime` in its own body (`c01b`, with no function pointer, gives the same rows).

## 5. What I attacked, by the briefing's numbers (every must-fail probe failed at a row or was refused unless said)
1. **Sites** (`a1/`, 30 programs, both modes; `a9h/`, `a20/`, `a23/`): parentheses, `&f`, assignment, `?:` arms (nested), `==`/`!=` in a
   `requires`, in code, in a `check`, in an invariant, `_Generic`, comma, `1 ? f : g`, a statement expression, a same-type cast, `*f`, `&*f`,
   a compound literal, a brace initializer, `typeof`, C23 `auto`, a chained assignment, dead code, a function never called, `static inline`,
   a `const` local and a chain of them, a default argument, a body in an included header (`a23/hdr2.c`, `hdr4.c`: verified as part of the
   unit, the row at the header's line), `static_assert` and constant expressions. Each is either converted (the `needs` twin fails
   `function-type:precondition`) or refused.
2. **Types** (`a2/`, `a9i/`, `a12x/`): `long`/`long long`, `char`/`signed char`, `const` pointee, enumeration against its compatible integer
   (designator, value, and two declarations of one function in either order: `annotation_mismatch`), `?:` of two types, no prototype, `()`
   against `(void)`, `restrict`, a typedef in one declaration and the plain spelling in the other, an array parameter against a pointer,
   `bool` against `int` result, default arguments, `noexcept`, C linkage.
3. **`seq_shape`** (`a3/q01`-`q11`): a sequence as a function pointer and back, a user function and a user typedef of the header's shape, a
   sequence in a function type's parameter or result, `cerastes_seq_new_` called directly, `cerastes_seq_any_` (`void (*)(void)`, an ordinary
   function type: `q11` fails its must-fail row).
4. **The completion point:** conversions only in a contract, a `check`, an invariant (`a1/s06`-`s08`, `s18`; `a5/r03`, `r10`, `r11`), an
   implementer that is only declared (`a9/c14`: row; `c15`: `call_without_contract`), declared after its use (`a9f/h10`, `h11`), a lemma
   (refused). All three readers of `edges_` (`calls_reach` from the measure checks, `add_static_local_atoms`) run after `complete_fn_types`
   [R, `grep edges_`; the call at `encode.cpp:45995`, before `add_static_local_atoms` and the measure checks].
5. **Recursion** (`a5/r01`-`r12`): direct through a local and a `const` local, mutual over two types, through a pointer passed on, through a
   loop, measured, through `?:` in the callee, through a conversion only an `==` or a `check` holds: each `function_pointer_recursion`; a loop
   whose condition calls through a pointer fails `termination`. No internal error.
6. **Implicit atoms** (`a6/i01`-`i10`, `a6b/k01`-`k10`, `a21/`): implementers that share a `static` local, a literal, a `const` table; two types
   over one local; one implementer calling another; nine kinds of `static` local. In each the `needs` twin still fails (the dispatcher's
   `requires` is feasible) and `CERASTES_CHECK(false)` after the call still fails (the trusted `ensures` is consistent).
7. **Enumeration sites** (`a3/e01`-`e35`): ordering, arithmetic, `++`, `+=`, `switch`, subscript, count, `bool` and integer conversions, a
   measure, a ghost local, a sequence element, a `pure` parameter, `forall`, a lemma, calls in a `requires`, a `check`, an invariant, a measure:
   refused. Accepted and right: `!p`, `p && q`, `p ? 1 : 0`, `(c ? p : 0) != NULL`, `cerastes_old(p) == p`.
8. **The trusted method** (`a6/e01`-`e12`, `a9g/`): a single implementer's `ensures`, identity (`f == one`), two calls of one pointer, result
   ranges, a pointer result, an argument's pointee: the caller learns the type's ranges and nothing else. No `inhale` or `assume` in any of the
   emitted files (0 lines over all of `$S/audit-a/vpr/`).
9. **Categories** (`a9/`, `a9f/`, `a9d/`): precondition, permission (owns, reads, live, a predicate instance, an `owning` parameter), leak
   (an owned result, a kept instance), a structure parameter's clause, two failing clauses of one implementer (one row reported, exit 1: nothing
   dropped), two implementers on one line (two rows). No row came out `internal`, none at a wrong line (`a9h/line_first_site.c`: the first
   site in source order, a contract before a body). 60 should-verify programs over exotic types and arguments (`a9b/`, `a9c/`, `a9e/`),
   both modes: no exit 3.
10. **The callee expression** (`a10/`, 35 programs, both modes): uninitialized in a call, an argument, a comparison, a copy, an arm, a
    condition, a loop, a `check`; null through `?:`, a guard inverted, `||`, a loop; unsequenced writes of the pointer or of what the callee
    expression reads, two calls that may reach one `static` local.
11. **Item 8's first two bullets** (`a11/`, `a5/l01`-`l05`, `a12x/x38`-`x42`, `a22/`): an exported owner, C `inline`, a `static` owner behind an
    exported caller, behind a converted one, through a helper that calls the pointer, a structure, `bool`, a pointer, a loop, a loop in a helper,
    a call in a loop condition, another type's pointer, an unnamed namespace behind an exported caller, `extern "C"` in an unnamed namespace
    (escaped: right), a namespace, C++ `inline`: the `check` fails in each. A `static` owner only `main` calls verifies, as the rule has it.
    One function declared in two namespaces (`extern "C"`) or through a using-declaration has ONE number (`a22/d01`-`d03`).
12. **The fences** (`a12/`, 74 C programs; `a12x/`, C++): every row of the builder's table with other spellings (typedef of the function and
    of the pointer, `typeof`, C23 `auto`, a block-scope declaration, a structure by value and by pointer, an incomplete structure completed
    later, `void *` and `long` with and without a cast, variadic, `atexit`, `qsort`, `K **` through `typeof(&p)` and `auto`, `memcpy`, a union,
    a compound literal, `thread_local`, references to pointers and to functions, `decltype`, trailing and deduced results, member pointers,
    lambdas, templates, structured bindings): all refused. `sizeof(&p)` is accepted (unevaluated: right).
13. **What the builders name:** no `lifetime` row in the dispatcher: the caller through the type draws it on a freed pointer, on one out of
    scope and on a structure's pointer leaf (`a9/c01`-`c03`, the same rows as the direct call `c01b`), the implementer on what it returns
    (`c04`). `peel_fn_casts`: N3. The folded `const` local (`a13/cl01`-`cl14`: from a parameter, redeclared in a loop, shadowed both ways,
    null, in an invariant, passed on, a typedef of a `const` pointer). `FnType::contracted`: read only (`check.cpp:2138` [R]; never set in Part A [I, from `$S/interface-notes.md`]). The owning `static`
    local: a nested owning member is refused with the new text (`a13/os03`), an array of such by the older rule (`os04`); my three probes with
    the marker on a `static` pointer had the attribute in the wrong place and prove nothing.
14. **The lint:** L1, L2, L3 above.

## 6. Claims reproduced, and not
- Reproduced [R]: the advisor's program with the owner exported fails its `check` (`a11/t01`); a `static` owner verifies (`a12x/x42`); the owner
  behind an exported caller fails (`t03`); `p(x) + g(y)` is `unsequenced` (`a10/q08`); a loop around a pointer call loses the value for an
  exported owner (`a5/l01`); every fence refuses (12); `internal/il-inventory.md`'s table of `name_linkage`, by
  `scripts/cerastes-fe.sh --c++20|--c23 --il_display` on `il/link.cpp` and `il/clink.c` (11 and 6 routines: `static`, `static inline`,
  declared `static` then defined, an unnamed namespace and one inside it, `static` in `extern "C" {}`: `internal`; `extern "C"` in an unnamed
  namespace: `C`; `inline`, a namespace, C `inline` and `extern inline`: external).
- Contradicted: the lint-owner's [I] that every dropped-branch survivor is a type never called through (L1 is not).
- Not run by me: `cerastes-vir-selftest`, `test_lint_viper.py`, `test_run_tests.py`, the lint over the corpus, the regeneration differential,
  any `run_tests.py` run, the box. Not read: `selftest_cases75.inc`, most of `check.cpp`'s `FnRules`, `lint_mutate.py`, `viper_mutate.py`.

## 7. What I did not attack
- Question 717's hole (known). A recursion or a `static` local reached only through another unit (the stated limits).
- check.cpp as an independent backstop (hand-built wrong VIR): only its effect on real programs (F1).
- The lint-owner's first two readings (`x := <expression>` in a dispatcher, the by-value copy's `exhale`): I read the code and found no way
  for an assignment to a variable that is no argument's to weaken a branch's proof [I]; I built no mutant for either.
- `scripts/viper_mutate.py`, `lint_mutate.py`, `check_doc_examples.py` and the `doc/` and `internal/` changes.
- Units of several files, `#line`, GNU `alias`/`weak` attributes, performance with many implementers.

## 8. Machine
At most 2 verifier runs at a time (`xargs -P 2`), direct Silicon under `timeout`. Nothing of mine is running. Written: only under
`$S/audit-a/`.
