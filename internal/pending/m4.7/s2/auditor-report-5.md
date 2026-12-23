# Audit X, round 3: the re-read of the last fixes (M4.7 session 2, before Commit 2)

Written 2026-12-22 07:02Z (started 06:42Z; 20 of the 25 minutes).  Snapshot x3 = 0205e252 (`$S/audit-x3-wt`, binaries `$S/frozen/x3/`)
against x2 = 1fecbadf.  Scope: `git diff x2 x3 -- src` (`src/vir/lower.cpp`, `src/viper/selftest_cases75.inc`); `scripts/lint_viper.py`
left out, as told.  Everything of mine is under `$S/audit-x3/`: probes `p/` (78 files), runners `v.sh` (frozen x3, real Silicon),
`vx.sh <build>` (x2, base), `t.sh <build> <test>` (a test of the tree, with its `expect:` lines), outputs `out/`, `out-x2/`, `out-base/`,
`out-t-x3/`, `out-t-x2/`, Viper `vpr*/`, the self-test's files `st/` with `st.log`.  [R] = run or read by me this session; [I] = inferred.
Line numbers of `lower.cpp` are the snapshot's.

## Outcome
- **No wrong program that verifies because of the fixes**, in 78 probes and 30 runs of the part's tests.  **Nothing blocking.**  [R]
- **Item 1 (the lent amount) holds**: the amount is a call argument and nothing else; every probe of the briefing's list fails or
  verifies as it should.  [R]
- **Item 2 (the pair row dropped) holds in the model**: every handed-out local beside a loaded output of its type or of a part's is
  refused, and where the unit is accepted `CERASTES_CHECK(0)` after the calls fails.  One should-fix: the outcome the fix changes for a
  handed-out local has no test (issue 1).  [R]
- **Item 3 (the message) holds**: same category, same line, new text.  [R]
- One older hole met on the way, not this diff's, for the owner's file (issue 2).  Nothing of mine is running.

## Issues

1. **The dropped row changes three shapes with a handed-out local from an error to verified, and no test pins them.**  **Should fix
   (invariant 2); sound in the model.**  [R]
   - The row was drawn by leaf field, not by type.  A handed-out local beside a loaded output of ANOTHER type that shares a leaf field:
     `p/q07a_part_type_first.c` (`static int n` handed out by `where`; `struct obj** get()` with `owns(**r)`, `struct obj { int k; int m; }`;
     `(*pp)->k = 1; *where() = 2; CERASTES_CHECK((*pp)->k == 1);`), `p/q07c_one_member.c` (a structure of one `int`),
     `p/q08_other_struct_shared_leaf.c` (local `struct obj`, loaded `struct one { int k; }`).  x2: `error: permission: the contract of
     `get` returns `n` and `**r` as owned places, but they may be the same object` (q07a, q07c at L7; q08 at L6).  x3: `verified`, all three.
   - That is the record's "a place of another type cannot alias it", and it holds for what cerastes verifies: the conversion the other
     unit would need is refused (`p/q07d_one_member_other_unit.c`: `unsupported_expression`, "a conversion between a pointer to a struct
     and a pointer to another type").  The contract is not infeasible: `p/q07b_part_type_check0.c` is `error: check` (C and C++).
   - The tree's "other type" pair does not pin it: `tests/memory/static_local_ext_loaded_other_type.c` (`long` against `int`: no field
     in common) verifies on x2 too (`out-t-x2/`), so only `static_local_ext_loaded_not_handed_out.c` (x2: the row's error at L15; x3:
     verified) tests the fix, and it has no handed-out local.  Wanted: q07a as a must-verify and a twin with a wrong `check`.

2. **An enumeration local against its compatible integer type: verified, on the base too.**  **Note for the owner's file (older than
   this row, like question 726); not this diff's.**  [R]
   - `p/q09_enum_fixed_this_unit.c`: `enum color : int`; `where` hands out `static enum color c`; declared-only `int** get()` with
     `owns(**r)`; `**pp = 1; *where() = RED; CERASTES_CHECK(**pp == 1);`: `verified` on x3, x2 and the base.  The direct result
     (`p/q10_enum_fixed_direct.c`, `int* get()`): verified on all three.  A plain `enum` against `unsigned` (`p/q09u_...`): verified
     (x3, x2).  Rule (C) and the cover are by type, and the model keeps the two in different fields, so no row was ever drawn.
   - In C23 `enum color*` converts to `int*` with no cast (compatible types), so a foreign unit in standard C can return `&c` as an
     `int*`.  A unit cerastes verifies cannot: `p/q09b_...`, `p/q09c_...` are `unsupported_expression` ("a conversion to or from a
     pointer type").  Not infeasible (`p/q11_enum_fixed_check0.c`: `error: check`).
   - **Not determined:** whether the trust statement ("functions defined elsewhere satisfy the contracts declared here") is meant to
     cover a foreign unit that cerastes itself refuses.  If it is, (C)'s type test wants "or a compatible type".

3. **An untied loaded contract still gives an internal error beside its real errors (exit 3).**  **Note; same on x2.**  [R]
   `p/e04_tied_loaded_swap.c`, `p/e05_tied_loaded_same_type.c` (`touch(struct obj** pp)` with `owns(**pp)` in and out and no
   `*pp == old(*pp)`): the right `permission` error at the declaration, and `internal check: Silicon's own check of the postcondition
   of `use`` (e05: of the precondition of `where` too).  x2 prints the same lines.  With the tie it verifies
   (`p/f04_tied_param.c`) and `CERASTES_CHECK(0)` fails (`p/f04b_...`).  Round 2's issue 7 again.

4. **il-analyst-d's older bug (report 2, b) reproduced.**  **Note; base, x2 and x3 alike.**  [R]  `p/l19_new_delete_check_ne.c`
   (`p = obj_new(); obj_delete(p); q = obj_new(); CERASTES_CHECK(p != q); obj_delete(q);`): `internal check: Silicon's own check of
   the precondition of `obj_delete`` and `error: check`, exit 3, on all three builds.

5. **A second error that names another function's local, on a wrong program.**  **Note.**  [R]  `p/i01_range_promised.c`
   (`take(buf, 8)` kept, `ensures(owns_range(buf, 8))`): the right `returns without owning `buf[0..8)`` and also `returns without
   owning the `static` local `n` of `counter``.  The cell form gives the first alone (`p/l03`, `p/l10`, the tree's
   `consume_two_locals_promised`).

6. **Liveness and an address under no permission, as round 2's issue 4.**  **Note; the same on the base.**  [R]
   `p/l18_live_after_delete.c` (`obj_delete(p); ping(p);`, `ping` under `live(p)`): verified on x3 and on the base (x2: the false
   `permission` error the fix removes).  `p/g01_guard_false_static.c` (`maybe_take(&n, 0)` under `c == 0 || owns(*p)`, `n` the
   caller's `static`): verified; the address leaves with no permission.

## What held

**1. The lent amount.**  Read [R] (`less_kept_statics`, lower.cpp:13736; used at 19174 and 19244; `vpr/l02_check0_after_wrapper.c.vpr`):
the new term reaches the call's amount and nothing else.  In the Viper the expression
`(perm(lv(p)) - (lv(p) == lvloc(GB_n) ? amt_1 : none)) / 3` stands in four rows before the call (`none <`, `< write`, and the sum row
of each of the two cells) and in the call's argument.  The method without a body has `requires (none < amt_0) && (amt_0 < write)`
and `acc(lv(p), amt_0)`; its `ensures` is `true` and the local's atom at `amt_1`: no `ensures` names the kept amount.  A false guard
lends `write / (n + 1)` (19291; a range atom at 19205), so no quotient is zero or negative without a row.  A loop carries snapshots (`kl_...: Perm`) as
invariants, which are checked.  No `inhale` or `assume` in my 105 Viper files nor in the nine self-test files of the fix (grep, 0).
- Gives away what it promises: `permission` at the return (`l03` through a wrapper, `l10` the other of two, `g03` under a true guard,
  `k02` a kept `reads`, `k04` a borrowing caller, `i01` a range; C++ `x03`).
- Use after the consuming call: `permission` (`l04` wrapper read, `k01` and `k03` write after a kept `reads`, `i02` range, `l14` loop).
- A second consuming call: `permission` (`l05`, `l06`, `l07` wrapper then direct, `l09`, `w03`; in a loop `l13`).
- `CERASTES_CHECK(0)` after the call: `error: check` (`l01`, `l02` wrapper, `l08` two objects, `l11` and `l12` loop, `w02` a wrapper
  with its own `static`, `i03` two ranges, `m01` in `main`).  After a `[[noreturn]]` one it verifies, as dead code (`m02`).
- The consumed object may be the local: an error at the call (`l15` `obj_delete(&n)`, `l16` and `l17` and `p16` `obj_delete(where())`,
  `e01` through a global), with the new message.
- Positives: `l20` (wrapper), `g02` (false guard, promised back), `f04`.  `w01` (a consumed `owning` block): `leak` on x3 (il-analyst-d reports the same of its `r6f` on the older builds; not compared by me).
- **Not run by me:** one call with two kept atoms (il-analyst-d's `k <= n`); a recursive wrapper; il-analyst-d's `two.c`.

**2. The pair row.**  Read [R]: lower.cpp:13101 skips the row when either site is rooted at a `static` local (`Global::owner`); the
rows are obligations of the contract (`obl`), never facts, so the drop states nothing.  Handed out and refused at the local
(`unsupported_declaration`, "may be a part of it"): two loads (`p01`), a loaded `reads` (`p02`), a loaded `live` (`p03`, `p03b`), a
`reads` hand-out (`p04`), a `live` hand-out (`p05`), a part's type (`p06`, C++ `x06`), a part handed out (`p08`), a pointer member to
a part (`p09`), a typedef (`p10`), a self-pointer (`p11`), a wrapper that hands out (`p14`); the tree's `reject_loaded` and
`reject_struct_result`.  Refused earlier by 0052 item 2a: a loaded output on a formal or a global (`p13`, `e02`, `q01`).  An element
handed out is an error in `where` (`p15`).  Nobody hands out: `error: check` on `CERASTES_CHECK(0)` (`p12`); an `owning` pointer
local beside a loaded output (`o02`: `error: check`; `o03`: the separation is used, rightly; both also `null-dereference` on `*cache` after the call).  A tied in-and-out atom beside a local
of its type: the value of the local is unknown after the call (`f06`: `error: check`), a wrong equality fails (`f05`).

**3. The message.**  `static_local_ext_address_arg_element.c`, `..._array.c`, `..._member_element.c`: x2 `:26: error: permission:
passes `arr[2]` and `arr` to `init_int`, which may be one object, once to own it`; x3 `:26: error: permission: passes the address of
the `static` local `arr`, or of a part of it, to `init_int`, which may call back into this file ...`.  Category and line equal, one
error each.  The diff changes strings only there (18842 to 19007).

## Reproduced, and not
- **Reproduced:** `cerastes-vir-selftest` of frozen x3: "4857 lowering cases written ..., 1474 rejection cases checked, 0 problems"
  (`st.log`; il-analyst-d report 3's count).  24 of the part's tests in c23 give their `expect:` lines on x3 (`out-t-x3/`; category and line compared by a script, one error line each): `consume_`
  `ctor_dtor`, `loop`, `param`, `two_locals`, `wrapped`, `get_put_consumed`, `loaded_not_handed_out`, `loaded_other_type` (verified);
  `consume_ctor_dtor_use` L35, `consume_loop_twice` L41, `consume_param_twice` L31, `consume_two_locals_promised` L42,
  `consume_wrapped_use` L37, `get_put_consumed_use` L30 (`permission`); the two `_checked` twins L23, L35 (`check`); `address_arg`
  L29, `_member` L29, `_reads` L29, `_element` L26, `_array` L26, `_member_element` L26 (`permission`); `reject_loaded` L20,
  `reject_struct_result` L20.  Six of them in c++20 too (`consume_param`, `consume_wrapped`, `consume_two_locals_promised`,
  `loaded_not_handed_out` and its twin, `address_arg_array`).  That the tests pin the fixes: on x2 `consume_param` is the false
  `permission` error at L31 and `loaded_not_handed_out` the row's error at L15.  il-analyst-d report 2: the consumed shapes verify,
  the promised, used-after and `check(0)` ones fail, the wrapper (report 3) verifies and its use-after fails.
- **Not reproduced:** report 3's byte comparisons (180 base files, 280 of Commit 1); "Silicon run on each new self-test case".
- **Not run:** `run_tests.py`, the lint (left out), `vprdiff`, `rejections.py`, the rest of the part's tests, C++ beyond nine runs.
- **Not determined:** issue 2's question.

## Slips
None: at most two verifier runs of mine at a time (`xargs -P 2`), nothing stopped or timed out, nothing written outside
`$S/audit-x3/`.
