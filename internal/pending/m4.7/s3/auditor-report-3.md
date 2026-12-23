# Audit B (M4.7 session 3, Part B: contract types), auditor report 3

Object: `refs/tmp/m4.7-s3-b1` (`c81118f4`), lint as in `refs/tmp/m4.7-s3-b3` (`6bcaf141`; the tree's `scripts/lint_viper.py` is byte-identical to it [R: `cmp`]).
16:50 to 17:22 UTC, 2026-12-22.

## Verdict

**PASS for the encoder (`src`): no blocking finding.** No wrong program verified: 190 probe programs, 239 `cerastes verify` runs (172 in C23,
67 in C++20). The `verified` verdicts are the 12 programs written to be correct (both modes), a constant-global variant (`h01`), the emission
probe (`h13`), and four pairs in which the type verifies exactly as its declared-only twin does, by rules older than this part (N2, N5, N6).

**One should-fix, in the lint (point 8, the coordinator's question): S1.** A dispatcher whose branch calls its implementer on its own arguments
and then returns something else lints clean, and Silicon verifies it. Neither of the two new shapes is the cause; the rule that is missing is
"the dispatcher's result is its call's result", which only a contract type makes matter. The pipeline itself is unaffected (`check.cpp` holds the
VIR to `return f(args)`).

Blocking: none.
Should fix: S1 (lint: the result of a branch), S2 (lint refuses a valid unit, older than Part B).
Notes: N1 to N6.

Binary: `$S/audit-b-wt/build/cerastes`, sha256 `0d4355dcbcc44883...`, the same as `$S/frozen/b1/cerastes` [R]; pinned tools from `$W/build/env.sh`,
`CERASTES_INCLUDE_DIR=$S/audit-b-wt/include`. Probes `$S/audit-b/p/`, outputs `$S/audit-b/out/<file>.<std>.out` (last line `exit N`: 0 verified,
1 verification errors, 2 refused), runner `$S/audit-b/run.sh`.

## Issues

### S1 (should fix; lint, new with Part B). The dispatcher's result is not tied to the implementer's call
`scripts/lint_viper.py:22821` (`n, (_targets, callee, args) = calls[0]`: the call's targets are never read) and `:22735` (`statement()` accepts any
`X := expr` whose target is no formal and no held local, so `res := <anything>`).

[R] Program `$S/audit-b/res/resk.c`: `typedef int K(int x) requires(x >= 0) ensures(r, r > 0)`, implementer `bad` with `ensures(r, r == 0)`.
The real emission is right: `resk.c:6: error: function-type: `bad` does not satisfy `K`: [postcondition]`, and Silicon on the emitted file says
`Assert might fail ... (resk.vpr@46.12)`. The emitted branch is

    t__0 := f_bad__0(v_x__0)
    res := t__0
    assert ((res > 0) ? 1 : 0) != 0

Mutants of line 45 only, map untouched (`$S/audit-b/res/r*/`), linted with the tree's lint (`CERASTES_JOBS=1`):

| line 45 | lint | Silicon |
|---|---|---|
| `res := t__0` (emitted) | 1 files clean | 1 error (the row above) |
| `res := 1` | **1 files clean** | **finished verification successfully** |
| `res := t__0 + 1` | **1 files clean** | **finished verification successfully** |
| `res := (t__0 > 0) ? t__0 : 1` | **1 files clean** | not run |
| `res := t__1` (the tail's temporary, unassigned here) | **1 files clean** | not run |
| `res := v_fp__1 * v_fp__1` | refused (a fact about a function pointer) | |

So a lowering that lost the result would give "`bad` satisfies `K`" with a clean lint. For a plain type this never mattered (no clause speaks of
`res`); a contract type's `ensures(r, ...)` is the first clause that does. The module docstring says of the body "Nothing that could skip a branch,
assume a result or change an argument stands in it": the middle claim does not hold. `lint_mutate.py` has no class for it (its `fnptr-*` classes:
`branch-dropped`, `contract-differs`, `contract-stronger`, `ext-ensures-changed`, `ext-tag-dropped`, `type-clause`) [R: grep].
Not unsound in the pipeline: `check.cpp:2284` to `2296` requires each branch to be `Return(Call(impl, own parameters))` [R: read].
What would close it: on each path (every branch and the tail), `res` has one assignment, standing after the path's one call, and it is the call's
own target or `res := t__N` with `t__N` that call's single target and assigned nowhere else; the same for every result formal that is no `Perm`
(the `out_N` amounts are held by the exhale of the `ensures`, so their value cannot be cheated); plus a mutant class. Whether Commit 4 waits for it
is the orchestrator's call: I would not land the docstring's sentence without the rule.

### The coordinator's two shapes: both hold [R]
Mutants of an emitted dispatcher with two range parameters and two implementers (`$S/audit-b/vpr/two_impl.c`, verified; `$S/audit-b/mut/`), each
changed on existing lines so the map still fits:
- an argument's temporary given the other formal (`t__0 := v_b__1`, branch and tail): refused, "not called on the dispatcher's own arguments";
- the call's arguments swapped: refused, the same;
- a second assignment of the temporary on an `assert` line or on the assignment's own line (`...; t__0 := v_b__1`): refused, `;` is outside the
  allow-list and the line holds several statements (record 0067 item 17);
- `if (true) { t__0 := v_b__1 }` on one line: refused;
- a branch's number changed to another branch's, a branch's condition written `2 == v_fp__3`, a branch calling the other implementer: refused
  ("an implementer without a branch", "two branches for one number", the map row names the other function);
- `if (!(C)) { assert false }`: by `splits_only` (`:22744`) the condition is unread, which is safe: it is an assertion of `!C`, it can only add an
  obligation, and Silicon reports it when `C` is reachable. With an `else`, or with any other statement, it is refused [I: read, no mutant run];
- `var t__0: Ref := v_b__1` placed after `t__0 := v_a__0` (the old declaration renamed): **lint clean** (`m13_var_init_after`), but it is not Viper:
  Silicon says "undeclared identifier" for a use before the declaration and "duplicate identifier" for a second one (`$S/audit-b/sil/v1.vpr`,
  `v3.vpr`), while `var t: Int := b` alone is accepted (`v2.vpr`). So no exploit, see N3.

### S2 (should fix, not Part B's; lint refuses a valid unit, point 8's second half)
[R] `$S/audit-b/vpr/h13_keepvpr.c` (a contract type `int *K(int *p) requires(owns(*p)) ensures(r, owns(*p) && r != NULL && owns(*r))`, an
implementer that returns its `static` local) verifies, and its Viper is refused by the lint at 3 lines (61 in `f_slot__0`, 172 and 239 in the
dispatcher): "the method holds no group ... so a lend of `perm(lvloc(block_of(res)).lv)` has no term to subtract (record 0075 item 9)". The line is
the output amount `out_0 := (...) ? write : ((perm(lvloc(block_of(res)).lv) - ((none + ...) + ...)) / ...)`. **Older than Part B:** the same refusal
for `$S/audit-b/plain/plain_slot.c` (no function pointer) emitted by the pre-Part-B binary `$S/frozen/s736/cerastes`. Fail closed (a test of this
shape would fail `check.sh`'s lint, nothing verifies wrongly). The four other emitted files (`k11_fill_range`, `d16_reads_output` with the
`assert false` shape, `two_impl` with the temporaries, `b14`) lint clean.

### N1 (note). The mark's stated limit is right, its named guard is not one
`check.cpp:2133` to `2167` compares the trusted method's clauses with the dispatcher's, never with what the typedef wrote (the VIR does not hold
that), and `lower.cpp` (`push_contract`) marks every clause of `type_clauses()`, that is everything but `fp != NULL` and the `static` atoms. So a
clause the reader adds to both methods is marked on both and passes `check.cpp` and the lint [I: read; no fault found in what the reader adds].
The docstring's "`check.cpp` compares the two clause lists, and the tests are the guard": the first half guards only a difference between the two
methods. The guard is the reader (one function for types and for declared-only functions) and the tests.

### N2 (note). An unused contract type, and what a use rests on
[R] `h07_unused_illformed.c` (`requires(x / 0 > 0)`, `ensures(r, cerastes_owns(r))` on an `int` result, type unused): verified; its declared-only twin
`h07_unused_illformed_decl.c`: verified too. Every use I could write reads the contract: a caller (`h08`: `division-by-zero` at the typedef's
line, as the twin), a parameter of a declared-only function nobody calls (`h09`: `permission: the contract of `K` reads `*p` without owning it`),
a conversion alone (`h10`: the same). Nothing rests on an unread contract.

### N3 (note). `var` lines are accepted unread in a dispatcher
`statement()` (`:22738`) returns for any line that starts with `var`, the assignment count does not count `var x: T := e`, and `passed_through`
exempts `var ` lines from its mention rule. `var zz__9: Ref := v_b__1` in a branch lints clean (`m14_var_init_decl_only`). No exploit found (a
declaration must precede every use, so a counted assignment always follows it), but it is not positive identification: hold the line to
`var <name>: <Type>`.

### N4 (note, the page). "Every declaration of the typedef repeats the contract"
`typedef K K;` after the contract type is accepted in C and C++ and the contract stays in effect (`b02`, `n03`: `precondition` reported at the
call). Harmless; the sentence is a little too strong. Every other sentence of "Contracts on function types" (annotations.adoc 360 to 414) agrees
with a probe: the call's rows and null row (`a01`, `e11`), the proof at the conversion, the rules' list (`g09` to `g27`), two types never mixed
(`m01` to `m21`, `c14` to `c16`), the scopes (`g12` to `g15`), declared through (`g01` to `g07`), the C++ same-name rule in another namespace and in
a block (`c07`, `n02`).

### N5 (note). Two results of one type are two objects
`t09_two_results_same_t.c` (`p = f(); q = f(); check(p != q)` with no `static` local handed out) verifies, as its declared-only twin does:
question 726's stated limit, unchanged by Part B. With a handed-out local the same check fails (`d12`, `d14`).

### N6 (note). An unsatisfiable `ensures` on a type with no implementer
[R] `t17_false_t.c` (`typedef int K(void) ensures(r, false)`, a caller that then claims `r == 12345`) and `t19_unsat_t.c`
(`ensures(r, r > x && r < x)`) verify; so do their declared-only twins `t17_false_d.c` and `t19_unsat_d.c`. It is the trust a declared-only function
has (record 0011 item 6), not a new one. As soon as the unit converts a function to the type it is owed: `t18_false_impl_t.c` is
`function-type: ... [postcondition]`.

## What was attacked, by the briefing's points (all [R] unless marked)

1. **Contract dropped or swapped** (46 programs, `b*`, `c*`, `n*`): `typedef K U; typedef U V`, `typedef K K`, `typeof(K)`, `typeof_unqual(K)`,
   `typeof(*p) *`, `__typeof__(K)` as a second typedef, a typedef of the pointer and of that, `K p`, `K *const`, `[[maybe_unused]]` and
   `__attribute__((unused))` on a parameter and a local, both typedefs inside one macro, a redeclared typedef with other parameter names (kept, by
   position) and with swapped names in the clause (front end, #3607), two types with the same parameter names (each call reports its own type),
   an implementer with renamed parameters, three declarations of a function, unnamed parameter, `(*p)(…)`, `(c ? p : p)(…)`; C++: `using U = K`,
   a namespace with a using-declaration and a using-directive, `decltype(p)`, `extern "C"`, `noexcept`, a default argument. Every one reports the
   type's `precondition` at the call, or is refused (`_Atomic`, `volatile`, references, a trailing return type, a template, a lambda).
2. **Mixing** (24 programs): `?:` in both orders and with null, assignment as an expression and chained, an argument of a declared-only function,
   contract to plain by typedef and spelled, plain to contract, casts (C and `static_cast`), `==` in code and in a contract, `K p` callee,
   `typeof(b) q = a`, a compound literal, a later assignment, brace initialization, a redeclared function: all refused with both names.
3. **The trusted contract** (type against declared-only twin, `t*` and `o01`, 31 programs): `owns` twice (refused in both), rule P
   (`r == (a == b)`: refused in both, the same text), `r == a || r == b` (accepted in both), partnerless through a load (refused in both),
   `ensures(false)` and `ensures(r, r > x && r < x)` (accepted in both: N6), a result beside a parameter's atom, `reads` kept, a global's value, a
   struct member, `cerastes_old`: the same refusal or verdict in each pair; the implementer that falls short is `function-type`. An owning member
   borrowed without the tie: `permission` at the typedef (`o01`). I found no place where a type may say what a declared-only function may not.
   Three of my probes missed their target and prove nothing: `t02` (refused for my own `p != p`; redone as `t17`), `t06` and `t07`
   (`owns_block(*r)` is my error; the block forms are held by `k04`, `o02`, `o03` and the tests), `t16` (a syntax error of mine; `k11` has a range).
4. **The dispatcher** (16 programs): three implementers that share and reach `static` locals beside one that promises less (still
   `function-type`: the implicit atoms are a set), an output atom beside a handed-out local with a value the local need not have, a declared-only
   implementer that requires more, a recursion through the type (refused, also through a second implementer), an implementer that frees what is
   lent, one that writes a global the type does not name (`permission` in the implementer), a contradictory `requires` (the caller fails).
5. **Item 8 and 737** (`d10` to `d16`, `h03` to `h06`): `&s` of an exported and of a reached internal function's `static` local through the type
   (`permission` at the call); two calls returning one handed-out local, by pointer and by value, through a wrapper, with a direct call first,
   under `reads`; rule (A) (owning member), (C) by another integer type and through a load (refused at the local); a member of a handed-out
   structure (covered: the check fails as it should).
6. **The caller** (`e*`, `f*`): substitution of arguments, an unsequenced argument (refused), a narrowing argument, the value of memory lent
   under `owns` (lost), of a global and a local through a loop of calls, of the caller's own `static` local across a call and a loop (lost),
   parameter names `fp` and `r` with user functions named `fnptr_call_0` and `fnptr_ext_0`, a structure by value, a `pure` function in the clause.
7. **Fences** (27 programs, `g*`): every form of part-b.md B4 that I wrote is refused; `typedef int D()` in C23 is `(void)` and works.
   A contract type in a header included twice works (`h11`). A system header: not reached (a linemarker is refused, `h12`).
8. **The lint**: above.
9. **Twelve ordinary programs** (`k01` to `k12`: comparison, visitor with a `reads` context over a loop, accumulator, constructor and destructor
   pair, predicate over a structure, map applied twice, optional callback, selection by `?:`, handler over a global, `cerastes_old`, a range,
   a hook registered with a declared-only function): all verify in C23 and C++20. None refused.

C++20 rerun of 65 of the C probes (`d`, `t*_t`, `e`, `f`, `h01` to `h06`, `k`): the same exit code in every file, and the same error categories
in all but `e15` and `t16`, which the front end refuses in both modes with other texts.
Emitted Viper of seven programs (`$S/audit-b/vpr/`, `res/`, `plain/`): no `inhale` and no `assume` (invariant 4) [R: `grep -c`, 0 in each]. All 77 `fnptr_ct_*` tests and the 4 annotation tests start with
an `expect:` line [R].

## Not reached, not run
- `run_tests.py`, `cerastes-vir-selftest`, `test_lint_viper.py`, `lint_mutate.py` (not mine to run); the new tests' verdicts are the box's.
- The lint beyond `lint_fnptr_body`: `lint_fnptr_contract`'s reading of unmarked clauses and the range limit for a type with no implementer.
- A contract type in a system header or in vlibc's headers; `cerastes_live` atoms, bit-fields and unions in a type's contract; 0055's cover
  guards beyond `o01`; `auto` in C++ (refused by an existing pin).
- P94 (d)'s IL evidence was not re-run (Audit F did); `encode.cpp` was read in the diff only.
- Audit F's S1 copies beyond `unused` attributes (the tests `fnptr_ct_reject_copy_*` hold the `nonnull` and `noreturn` forms; not re-run by me).

Processes: none of mine left (`ps`). No file written outside `$S/audit-b/` and this report.
