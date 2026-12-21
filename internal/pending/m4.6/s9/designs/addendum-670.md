# Addendum to design 668: question 670 (a pointer local initialized from a parameter's own place)

Author: il-analyst-668b, M4.6 session 9, phase A (nothing under `src/` edited). 2026-12-20, 14:45Z. [R] = read in code or output I produced this
session (file:line or command); [I] = inferred. `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, `S=$W/build/m4.6/s9`, `X=$S/il-analyst-668b`
(my scratch: `X/p/` the probes and the Silicon outputs, `X/scan3.py` and its outputs). My worktree: `$S/wt-668` (detached at 663's snapshot `47d7fc3a`, own
`build/cmake`, `cerastes cerastes-fe cerastes-vir-selftest` built there before any edit, `X/build.log`: 118 steps, exit 0; its `src/` is untouched).
The owner's answer: `internal/questions.md` question 670, "Answer (a): a pointer local whose one initializer is a parameter's own place and which is never assigned
(`int *r = p; set(r);`) gets the same own amount, in session 9." The record's text of it is already in `internal/decisions/0075-chars-and-strings.md` item 9, "Amended in
session 9 (question 668 ...)", and wins over this file where they differ.

## 0. Outcome

* **The extension is sound by the design's own argument and is byte-identical on the whole suite.** Hand-verified under Silicon (five programs, section 2): the own amount
  on a pointer local that copies a parameter verifies the five forms (a cell, a member `&s->a`, an offset range `p + 1`, a `reads` `char` cell, and probe `c8`); the
  keeping-callee twin fails with the user's one `permission` error (no internal check); a pointer local TIED TO A LITERAL, given the same subtraction, FLIPS a verifying test to a
  failure (section 4), so the predicate must be positive.
* **Rescan (section 3), all 12380 Viper files of `$S/base/vpr`:** 367 perm-bearing lines (145 of them lends, the rest loop snapshots and loop-exit rows) in 73 test and doc sources are rooted at a pointer local beside a group; **none** has a
  parameter's copy as its one initializer; there is no pointer local initialized from a parameter in any method that holds a group (0 of the 286 such locals in the
  c23 files), nor in an entry beside a group. So the extension changes no existing program's Viper or map. Pre-registered byte-identical: all of them (list in `X/byte_identical_670.txt`).
* **No stop rule trips, no decision for the owner is needed.** One wording point for the orchestrator (section 1.3): the record says "never assigned"; the predicate also
  needs "its address never taken" (a cell), which the record paragraph does not say. One more point (1.1): the owner's "one initializer" is a Decl of the variable with an
  expression, found by a walk of the body; nothing is added to the encoder.

## 1. The predicate (positive, to be built in `lower.cpp` beside `literal_rooted`, 13697)

The design's `formal_rooted(const Expr* a)` (design 2.2 (c)) answers "the argument, as written, is an unassigned parameter's own place". The extension adds ONE
alternative at its root. Everything else of design 2.2 ((a) the function holds a group; (b) a plain `requires` site: `via` and `path` empty, not `synth`, no array part,
not a string argument; (d) the kind table: `Owns` and `OwnsRange` always, a `Reads` cell when a held group has its field or the caller holds the place by `owns`, a
`ReadsRange` that no read amount of the caller bounds) is unchanged.

### 1.1 The root alternatives

After stripping `ReportAt`, the chain of `ElemAddr` (offset `p + k`, `&p[k]`, a row of `row_base(..)`, `Subscript`/`Add`/`Sub` alike), and `MemberAddr` (`&s->a`) nodes that the
design already walks, the root node is exactly one of:

1. **(the design's)** `Local v` with `v->is_param_copy`, `v->param_index >= 0`, `fn_.assigned_params.count(v->param_index) == 0U`, `!v->address_taken`; or `Formal`.
2. **(new, question 670)** `Local v` such that ALL of:
   * (i) `v->type.is_ptr()`, `!v->is_param_copy`, `!v->address_taken`, `!v->owning`, `!v->ref_to_uninit`, `!v->compound_literal`, `!v->ghost`;
   * (ii) `v->id` is NOT in `assigned_vars(f)` (`vir.h:1480`, `vir.cpp:596`: the set of Vars the body writes by an `Assign` statement or an `AssignE`; a `Decl`'s own initializer is not a write:
     `vir.cpp:489-492`: a `Decl` records `declared` and scans its expression, it never inserts into `assigned`; the comment at `vir.h:1463`), so a step (`r++`, `r += k`) disqualifies it;
   * (iii) the body holds **exactly one `Stmt::Kind::Decl` of `v`** (`Stmt.var == v`), and its `expr` is non-null (a declaration without an initializer, assigned later, is refused by (ii) anyway);
   * (iv) that initializer, after stripping `ReportAt` and walking the same chain, has as ITS root a root of alternative 1 and **never alternative 2**: **one level only** (`int *r = p; int *s = r;`
     does not qualify `s`: probe `loc_two_level.c`).

   The decision is made once per function: a map `fn_.local_init` (`Var*` to the initializer `Expr*`, or null when a variable has no or several `Decl`s) built in one walk of `f.body`
   next to `fn_.assigned_params` (`lower.cpp:33669`), and a set `fn_.assigned_vars` from the same `assigned_vars(f)` call (the lowering already computes `assigned_params` from the same scan,
   `vir.cpp:576-594`). No encoder change: the VIR carries every fact ((i) are `Var` flags, `vir.h:890-930`; (ii) and (iii) are the body). [R] for the flags and `assigned_vars`; [I] that one walk suffices
   (no pass of the lowering rewrites a `Decl`).

What the encoder does for strings (`encode.cpp:35519-35535`, `settle_string_params` 22131-22170) is the model, not the code: it records `cx_.str_roots[var]` where the pointer local is DECLARED
(`string_shape(x, .., true)` on its initializer, positive identification of the initializer's shape), refuses after the body when the local is assigned (`str_written`, `str_nonstep`) or address-taken (`22153-22166`), and
follows a chain of locals through `str_parent` (`35532`). **Differences, on purpose:** (1) no steps: `q++` qualifies a string root (the encoder's `own` case) and does NOT qualify here (a stepped pointer is
a different offset, and the design's snapshots of a walking pointer are the loop code's, not the lend's); (2) one level only (the briefing), the encoder follows `str_parent`; (3) an unqualified local is not refused: it keeps its text and
its internal check (exit 3), as the record's listed limit says.

### 1.2 What does NOT qualify (each keeps its text; each is today's behavior)

A local initialized from a literal or a literal's element (`LiteralAddr`, the group's own block: section 4), a global, `AddrOf` of a local, a call's result, a load, a conditional (`c ? p : q`), a cast, `NULL`; a local
initialized from another local, parameter or not, whose own initializer is a parameter's place (two levels); a local with two `Decl`s of it (impossible in C/C++ scope, kept as a guard); an assigned, stepped or address-taken local; an
`[[cerastes::owning]]` local; a local whose parameter is assigned (`r = p` but `p++` elsewhere: the root's alternative 1 fails). Probes: `loc_assigned.c` (`int *r = p; r = q; set(r)`) and `loc_two_level.c` (`int *s = r`) on the baseline both end in
`cerastes: error: ...:10: internal check: Silicon's own check of the precondition of `set` (cerastes bug: ... insufficient permission to access lvloc(block_of(v_r__3)).lv ...)` (`X/p/loc_assigned.base.out`, `X/p/loc_two_level.base.out`, exit 3);
after the change they keep exactly that.

### 1.3 Wording point for the record (orchestrator)

The record's paragraph says "a pointer local whose one initializer is such a place and which is never assigned". The predicate requires **also that its address is never taken** ((i): an address-taken pointer local is a cell,
`Var::address_taken`, `vir.h:913`; a store through its address changes what a read of it means). Suggested: "a pointer local whose one initializer is such a place, which is never assigned and whose address is never taken".
The listed-limit clause "a pointer local that is assigned, or initialized from anything but such a place" is right as written (another local is not "such a place"); I would add "or whose address is taken". [I] this is a wording
completion, not a narrowing of the owner's answer: `int *r = p; ... &r` is not what he described.

### 1.4 Why the extension is sound (design 2.3 carries over unchanged)

Design 2.3's argument never uses what the root is: `perm(lvloc(B).lv)` sums the chunks whose receiver may equal `lvloc(B)`; each held group's chunk contributes at most `Sk`; subtracting
`ite(lvloc(B) == lvloc(Gk), Sk, none)` for every group leaves at most what the non-group chunks hold, whatever term `B` is (point 1), the new amount is pointwise at most the old (point 2), a non-positive
amount fails the call's own `none < amount` row (point 3), and the exhale at the call is Silicon's own check (point 4). **So no pointer-local form can lend more than before, in any model; the predicate is not
a soundness condition but a completeness condition** (section 4: where the root is a group's own block the subtraction lends nothing and a verifying test fails). What the extension needs of the local is only that its value equals the
parameter's place, so that the chunk Silicon draws from (the parameter's own, named by the caller's contract) is the one the subtraction leaves: (ii) and (i)'s `address_taken` make `r` constant after its `Decl`, (iii) and (iv) make
its value the place's `p`, `p + k`, `&p[k]`, `&s->m` (the solver sees `v_r := v_p` or `v_r := loc(block_of(v_p), offset_of(v_p) + 1)` in the same method). [R] probes in section 2.

## 2. Probe `c8` and its relatives, hand-verified under Silicon (my 1 run, sequential)

Each probe: a C file in `X/p/`; the baseline's Viper from `$S/frozen/base/cerastes verify <f> --std=c23 --keep-vpr=<f>.vpr --cerastes_verify_selftest=silicon_timeout` (no Silicon; the
file is the encoder's, `X/p/*.hook.out` says exit 3 "Silicon did not finish within 0 seconds", the hook's own message); the `_own.vpr` is the same text with the ONE lend binding line replaced by the own amount
(the diff is that line); Silicon by `$S/668/tools/sil.sh` (`-Xss128m ... --numberOfParallelVerifiers 1`, foreground). Silicon 1.1-SNAPSHOT 6b540aa4.

| probe (`X/p/`) | the local's lines | baseline | hand-edited Viper | Silicon |
|---|---|---|---|---|
| `c8` (the design's probe `$S/668/p/c8_owns_cell_assigned_lit.c`: `p`, `q` both `owns`, `int *r = p; set(r);` beside a literal) | `int *r = p; set(r);` | `c8.out` of the design: exit 3 `... precondition of `set` ... insufficient permission to access lvloc(block_of(v_r__3)).lv (program.vpr@125.3--125.68)` | `c8_own.vpr` line 120: `t__0 := perm(lvloc(block_of(v_r__3)).lv) - ((lvloc(block_of(v_r__3)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)` | `c8_own.vpr.sil`: "Silicon finished verification successfully in 19.65s." exit 0 |
| `loc_cell` (the same with one parameter) | `int *r = p; set(r);` | `loc_cell.base.out`: exit 3, `lvloc(block_of(v_r__2)).lv (program.vpr@119.3--119.68)` | `loc_cell_own.vpr` line 114 (the same replacement on `v_r__2`) | "finished verification successfully in 15.24s." exit 0 |
| `loc_member` (`struct S {int a; int b;}`, `owns(*s)`) | `int *r = &s->a; seta(r);` (`v_r__2 := loc(member(v_s__0, 0), 0)`) | exit 3 expected as `g4` (hook run only) | `loc_member_own.vpr` line 115 | "finished verification successfully in 15.33s." exit 0 |
| `loc_range_off` (`owns_range(p, n)`, `fill(r, n - 1)`) | `int *r = p + 1;` (`v_r__3 := loc(block_of(v_p__0), offset_of(v_p__0) + 1)`; the lend roots at `t__0 := v_r__3`) | exit 3 expected as `g2` (hook run only) | `loc_range_off_own.vpr` line 151: `t__2 := perm(lvloc(block_of(t__0)).lv) - ((lvloc(block_of(t__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)` | "finished verification successfully in 20.78s." exit 0 |
| `loc_reads_char` (`reads(*p)` of a `char`, the group's field, `get(r)`) | `char *r = p; return get(r);` | exit 3 expected as `b7` (hook run only) | `loc_reads_char_own.vpr` line 119: every `perm(v_r__2.v_schar)`, `perm(v_r__2.d_schar)` less `((((block_of(v_r__2) == block_of(LIT_1())) && (offset_of(LIT_1()) <= offset_of(v_r__2))) && (offset_of(v_r__2) < (offset_of(LIT_1()) + 4))) ? (write / 2) : none)` and `perm(lvloc(block_of(v_r__2)).lv)` less its liveness term (design 2.1 verbatim) | "finished verification successfully in 20.90s." exit 0 |
| `loc_cell_keep` (the twin: `keep(int *p)` requires `owns(*p)`, no `ensures`) | `int *r = p; keep(r);` | hook run only | `loc_cell_keep_own.vpr` line 102 (the same replacement) | `Silicon found 1 error in 16.64s: [0] Assert might fail. Assertion perm(p_p__0.v_int) == write might not hold. (loc_cell_keep_own.vpr@114.10--114.37)`: ONE error, the user's `permission` at the return (line 114 is the `ensures` row `perm(p_p__0.v_int) == write`), as the no-local twin (`$S/668/e/d1.vpr.sil`), no unmapped second error |

Before-the-change baselines that I ran WITH Silicon (not the hook): `loc_cell`, `loc_assigned`, `loc_two_level` (`X/p/*.base.out`, all exit 3 as quoted). Total Silicon runs of mine in phase A: 11, sequential (the table's six, the tied-literal control's two, three baselines; never two at once); no process of mine is left (`ps` shows none with `il-analyst-668b`).

The `loc_member` and `loc_range_off` probes' baselines were not run with Silicon; their exit 3 on the unchanged lowering is [I] from the same cause (`g4`, `g2` of the design: `$S/668/p/g4_member_cell_lit.out`,
`g2_owns_range_offset_lit.out`). The test-mutator measures them when it writes the C tests.

## 3. Rescan of `$S/base/vpr` (12380 files, 6106 `.c23.vpr` and 6274 `.c++20.vpr`): every lend of a pointer local beside a held group

Tool: `X/scan3.py` (`python3 -I X/scan3.py $S/base/vpr/`), a successor of the design's `scan/scan1.py`/`scan2.py` that closes two gaps of them: it reads every statement line of a method that holds a group (a
`requires` row on a `LIT_n()` or `GB_*` block, or an entry method that calls `program_start` of a file whose `program_start` names `LIT_`/`GB_`: an over-approximation, since a writable global is `GB_` too), not only
`t__N := ...` bindings (a read-only holder's amount is inline in the call), and it resolves a temporary's root through the chain of `t__ := ...` definitions. It prints each such line with the root
variable's definitions.

Result [R] (`X/scan3.out`, 367 lines of kind "pointer local"; `X/scan3.err`: `{'literal': 302, 'local': 367, 'global': 771, 'formal': 154, 'formal-copy': 10, 'other': 151}`; the other kinds are literal-, global- or formal-rooted lends, or a heap temporary):
* **367 lines, 73 sources** (both modes counted once: `X/byte_identical_670.txt`) have a perm-bearing line (an assert, `requires`, `ensures`, `invariant` is skipped) rooted at a pointer local: **145 lend lines** (109 `t__N := ...` bindings and 36 calls with an inline amount;
  58 sources), 136 loop snapshots (`kl_`, `kv_`, `kd_`, `kt_`: question 657's code, not touched) and 86 loop-exit rows. By the local's one definition, in the 58 sources that have a lend line: a literal (`v_q := LIT_n()`: 21 sources, among them
  `tests/memory/lit_reads_star_param_pointer_local.c` and its `_wrong` twin), a pointer into a literal (`loc(block_of(LIT_n()), ...)`: 7), an element of a const array (2), the address of a global (1), a heap allocation or a call's result (`alloc_*`,
  `f_malloc`, `f_calloc`: 28; the doc examples `strings_heap_copy` and `result_separating` among them; some sources have several kinds). **0 of the 367 is initialized from a parameter's copy** (the scan's `WOULD-QUALIFY` is 0: its test is "exactly one definition, its first identifier is a `v_x` defined once as `p_x`, and the
  definition names no `LIT_`/`GB_`/`ga_`").
* Independently of the lends: the c23 files hold 286 pointer locals defined exactly once from a parameter's copy (`v_r := v_p`, `loc(block_of(v_p), ...)`, `loc(member(v_s, k), ..)`); **none of them is in a method that holds a group** (by its
  `requires` rows), and none in an entry whose `program_start` names a group (a second one-off scan, run in this session, printed `0`).
* Question 657's tests (`tests/memory/{heldgroup_loop,main_args_loop}_*` and the negatives, 50 sources): their formal-rooted rows (`X/scan3f.out`, 164 lines) are the loop snapshots (`kl_p_..`, `kv_p_..`, `kd_p_..`, `kl_p_argv..`: 154 lines) and ten `reads_range` lends of
  the caller's own atom (five sources, the design's three formal-rooted classes plus the two entry cases); they declare only pointer locals tied to a literal (`const char *s = "x";`, `"prog"`) and one heap `char *h = (char *)malloc(1)` (`negative/main_args_loop_literal_free_heap.c:14`); no pointer local is initialized from a
  parameter. **There is no "walking pointer" local in these tests** (they walk an index; `scan3f.out`): the briefing's list of them is a registration of the whole family, and they are byte-identical under the extension.
* `tests/memory/lit_reads_star_param_pointer_local.c` (`const char *q = "abc"; f(q)`; `X/p/lit_local_tied_base.vpr` is its c23 Viper): initializer a literal: not qualified, byte-identical.

**Pre-registered: every `.vpr` and `.vpr.map` of `$S/base/vpr` is byte-identical under the extension and the design together, except the new tests' (the regeneration compared with `scripts/vprdiff.py`: 0 differing, 0 only in the base).**
The design's own 3 formal-rooted lends and its other classes are unchanged by this addendum. If the regeneration shows ANY difference in an existing file, that is a STOP for the orchestrator (the extension is wrong, or this scan is incomplete): not narrowed by me.

Limits of the scan [I]: it reads Viper text; a lend with no `perm(` in its amount would be missed (none exists: every lend is `perm`-based, and the `from_literal` string lends, which the design leaves alone, are literal-rooted). The regeneration
in phase B is the exhaustive check; this list tells which result to expect.

## 4. Why a pointer local tied to a literal must never qualify

Probe `lit_local_tied` (`X/p/lit_local_tied_base.vpr` is the c23 Viper of `tests/memory/lit_reads_star_param_pointer_local.c`, expectation `verified`; `h`: `const char *q = "abc"; int v = f(q);`, `f(const char *s)` with `reads(*s)`):
the baseline verifies (`lit_local_tied_base.vpr.sil`: "Silicon finished verification successfully in 15.00s." exit 0). The same text with the lend's amount `t__0` (the binding before line 108: the least over `v_schar`, `d_schar` and the liveness of `v_q__0`) replaced
by the own amount of design 2.1 (`perm(v_q__0.v_schar) - ((((block_of(v_q__0) == block_of(LIT_1())) && ...) ? (write / 2) : none)` and the liveness term) FAILS:
`Silicon found 1 error in 15.86s: [0] Assert might fail. Assertion none < (t__0 < write / 2 ? t__0 : write / 2) / 2 might not hold. (lit_local_tied_own.vpr@108.10--108.66)`. The reason is structural: `v_q__0 := LIT_1()`,
so `lvloc(block_of(v_q__0))` IS `lvloc(block_of(LIT_1()))` in every model, `perm` there is the group's `write / 2` and nothing else, and the term removes all of it: the call's own `none < amount` row (design 2.3 point 3) fails. So a pointer
local tied to a literal (or to a const array or a read-only global: the same, the group's own chunk) lends nothing under the subtraction and a verifying test would flip to a `permission` failure: **a STOP** (a verifying program changed), not a
soundness risk. That is why alternative 2 identifies the local by "its one initializer is a parameter's place" and never by "is not tied to a literal": the tied-to-a-literal locals fall out because their initializer is a `LiteralAddr`, an `AddrOf`,
a `GlobalAddr` or a call, none of which is a parameter's place, and every form the predicate does not name keeps its text.

## 5. What phase B builds from this (for the self-test and the C tests; the orchestrator's go file still gates `src/`)

`selftest_cases74.inc` gets, beside the design's section 7 rows, one `mc_lend_*` case per row of this table (the printed form of each in a `has` line: the same terms as the design's, on the local's name):
1. `mc_lend_local_copy_owns_cell` (`int *r = p; set(r);`): `has` `- ((lvloc(block_of(v_r__N)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)` on the lend binding; verifies; its twin `mc_lend_local_copy_keep` (callee keeps) fails at the postcondition row.
2. `mc_lend_local_copy_member` (`&s->a`), `mc_lend_local_copy_range_off` (`p + 1`, the lend rooted at the bound temporary), `mc_lend_local_copy_reads_char` (cell terms, `offset_of(LIT_1()) + 4`), a read-only global holder with the amount inline (`GB_K__0()`).
3. **Must keep text (`lacks "? (write"` on the lend, the plain line present, verdict as today):** `mc_lend_local_tied_literal` (`const char *q = "abc"; f(q)`: `v_q := LIT_1()`), `mc_lend_local_assigned` (`int *r = p; r = q;`), `mc_lend_local_stepped` (`r++`), `mc_lend_local_two_level` (`s = r`), `mc_lend_local_addr_taken` (`&r`),
   `mc_lend_local_from_assigned_param` (`p` assigned elsewhere), `mc_lend_local_cond_init` (`r = c ? p : q`), `mc_lend_local_heap`. The ones that end in exit 3 today (assigned, stepped, two level, address taken, conditional) are builder cases that print the lowering's text, as `mb_*` do; their verdict is the lowering's, not Silicon's.
C tests (the test-mutator's, invariant 2, names `heldgroup_lend_local_*`): positives `local_copy_owns_cell_lit` (probe `loc_cell`), `local_copy_owns_cell_ro` (a read-only global holder), `local_copy_member_lit`, `local_copy_owns_range_offset_lit`, `local_copy_reads_char_lit`, and `local_copy_two_params` (`c8`'s shape);
negatives `local_copy_keep_lit` (one `permission` error at the return, as `loc_cell_keep_own`) and `local_copy_wrong_check` (a wrong `check` after the call: `check`), each with its vacuity twin. The tied-to-a-literal and assigned/two-level forms are listed limits (exit 3 for the assigned and two-level ones: no test pins an exit 3; the literal-tied one is an existing positive).
The lint (design section 6): the own amount on a local reads like the one on a parameter (`X` is "the same identifier in the `perm` and in every term", any identifier); no new rule, one more fixture (`loc_cell_own.vpr`) for `lint_held_lends`.
