# Audit X (M4.7 session 2, Part X before Commit 2): report

Written 2026-12-22 04:56Z (started 04:20Z; 37 of the 60 minutes).  Snapshot x1 = cf213989 (`$S/audit-x-wt`; binaries `$S/frozen/x1/`, sha256 of
`cerastes` checked against `audit-x-wt/build/cerastes`).  Everything of mine is under `$S/audit-x/`: probes `p/` (107 files), runners `v.sh` (frozen x1,
real Silicon, c23 for `.c`, c++20 for `.cpp`) and `vb.sh` (the same on frozen Commit 1, `$S/frozen/c1/`), outputs `out/` and `out-base/`, Viper `vpr/`,
the self-test's files `st/`, the linked program `native/`.  [R] = run or read by me this session; [I] = inferred.  At most 2 verifier runs at a time; three
runs ended by their 300 s cap, no process of theirs was left (looked each time); nothing of mine is running.

## Outcome
- **One wrong program verifies (W1, three forms), in two units that both verify.**  It is older than the part (Commit 1 verifies it too), and the part's
  new cover of a declared-only output is the rule that should catch it: it catches the whole object and a scalar member, not a nested structure or an
  element of an array member.
- Nothing else unsound found in about 100 probes over the seven attacks: X1's atoms, vacuity, X2's rows and both refusals, X3's edges.
- Five kinds of **correct programs that verified at Commit 1 and are errors at x1** (all fail closed), two of them plain C that the record does not name;
  one **internal error** (`cerastes bug`, exit 3) now reached from a plain declared-only contract; one **correct program without a verdict in 300 s**.

## Wrong programs that verify

### W1. A part of a handed-out `static` local comes back as the result of a declared-only function  [blocking by the project's rule; not a regression]
`p/e02_sub_object.c`, frozen x1: `e02_sub_object.c: verified (2 functions; ...)`, exit 0 [R]:

    struct buf { int n; int m; };
    struct outer { struct buf in; int k; };
    struct buf* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
    struct outer* where(void)
        CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    {
      static struct outer s;
      return &s;
    }
    int use(void)
    {
      struct buf* a = get();
      a->n = 1;
      struct outer* q = where();
      q->in.n = 2;
      CERASTES_CHECK(a->n == 1);
      return 0;
    }

- The other unit, `p/g02_other_unit.c` (`where` declared with the same contract; `get` defined as `struct outer* p = where(); return &p->in;`), verifies on
  x1 too [R].  `p/e04_sub_object_body.c` is the step alone: a body may return `&p->in` or `&p->k` under `ensures(r, owns(*r))` from `owns(*p)` [R].
- Linked and run, `native/w1_unit_a.c` + `native/w1_unit_b.c` (gcc-16 -std=c23): `a->n == 2 (the verified check says 1)` [R].
- In C++ too: `p/e02_sub_object_cxx.cpp` (the same text as c++20) verifies on x1 [R].
- Two more forms that verify on x1 [R]: `p/e02b_sub_object_two.c` (`a = get(); b = get(); CERASTES_CHECK(a != b);`, both `&s.in`); `p/e12_array_member.c`
  (the local is `struct wrap { int arr[4]; }`, `get` returns `int*`, the other unit `p/g12_other_unit.c`, verified, returns `&where()->arr[1]`;
  `*a = 1; q->arr[1] = 2; CERASTES_CHECK(*a == 1);`).
- Controls that are reported, as they must be [R]: the result of the local's own type (`p/e01_two_results.c`, `p/e01b_two_results_value.c`,
  `p/j02_struct_cover_member_write.c`), a scalar member (`p/e07_leaf_two.c`), a nested scalar member (`p/e13_nested_leaf.c`), a pointer local
  (`p/j03_ptr_to_ptr_cover.c`): each `error: check`.  Without a function that hands the address out the program is right and verifies (`p/e14_sub_object_no_where.c`).
- Cause [R]: the cover is by type.  `static_can_cover` (src/vir/vir.cpp:3872-3896) and `cov_of` (src/vir/lower.cpp:12576-12610) take the atom's pointee type
  equal to the local's, or a leaf of the local's structure with `!l.array && l.type == pointee` and a non-structure pointee (vir.cpp:3886, 3894).  A nested
  structure and an element of an array member are neither.
- Relation to the known finding (advisor-report-2, finding 4) [I]: the other unit owns `s` because it reads `where` as fresh, so the root is the same
  exported covered output.  But record 0076 item 8 says of this very case "An output atom of a declared-only function can now be covered by a `static`
  local of its pointee type ... since an escaped function may have handed the address out": the sentence promises the case and the rule covers two of its
  four shapes.  `p/e02_sub_object.c` verifies on frozen Commit 1 as well (`out-base/`) [R]: not introduced by the part.
- What would close it, fail closed [I]: refuse (or cover) a declared-only output atom whose pointee type is the type of ANY sub-object of a `static` local
  the function carries and a function of the unit can hand out: a nested structure at any depth, the element type of an array member.  Or the record says
  that only the whole object and a scalar member are caught and puts the rest with finding 4 for the owner.  Either way a must-fail test of the shape.

## Issues

1. **W1** above.  src/vir/vir.cpp:3872-3896, src/vir/lower.cpp:12576-12610; record 0076 item 8, the "can now be covered" bullet.  **Blocking** (a wrong
   program verifies; the record's sentence does not hold as written), unless the orchestrator files it with finding 4.

2. **The address of a `static` local can no longer be passed to a declared-only function that takes `owns(*p)`, in any exported function.**  **Should fix
   (or the owner's, stated in the record and the doc); not unsound.**  `p/e10_addr_of_static_arg.c` [R]:

       void init_state(struct state* p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p));
       int api(void) { static struct state st; init_state(&st); return st.a < 0; }

   x1: `e10_addr_of_static_arg.c:12: error: permission: passes `st` to `init_state` twice, but one of the two places is to be owned and they may be the same
   object`; Commit 1: verified; with `api` declared `static` and called by `main` (`p/e10b_...`): verified on x1.  It follows from 717 (a) (the function
   carries `owns(st)` and is handed `owns(*p)` with `p == &st`), but record 0076 item 8 does not say it, and it is a common C idiom (`static` buffer or state
   handed to an external routine).  The message (src/vir/lower.cpp:18811) says "twice" of one argument and names no implicit atom: a user cannot tell why.
   The part's claim "one test in 12,696 files changes" was not re-run by me; if it holds, no existing test has this shape, so nothing pins it.

3. **`cerastes bug` (exit 3) for a plain declared-only contract beside two `static` locals of one type.**  **Should fix; fails closed.**
   `p/f02_two_statics_cover_decl.c` [R]: `int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));`, two exported functions with a `static int`
   each, `int* p = get(); *p = 1;`.  x1: `internal check: well-formedness of the contract of `get` (cerastes bug: Contract might not be well-formed. There
   might be insufficient permission to access res.d_int ...)` and `Silicon reported call.failed ... which the position map does not explain`; Commit 1:
   verified.  One `static int` (`p/f03_...`) and one structure with two `int` members (`p/f05_...`) verify on x1.  Cause [R, `vpr/b06_vacuity_cover.c.vpr`
   line 263]: the cover is `!(n == res || m == res) ==> acc(res...)` and the facts `res.d_int && range` stand outside it; two locals give a disjunction
   that Silicon cannot frame (`cov_of` sets `*leaf`, which routes the read, only for a leaf cover of ONE local).  The defect is older: a body with two
   `static int` and a covered output gives the same internal error on Commit 1 (`p/f01_two_statics_cover_body.c`, `out-base/`) [R]; the part makes it
   reachable from any declared-only function with an `int*`-like output.

4. **A correct program without a verdict in 300 s.**  **Should fix or state its cost; fails closed.**  `p/i01_owning_both_correct.c` [R]: an `owning`
   `static` pointer in `next`, a `static` structure with an `owning` member in `next2`, each calling `fire()`, and `int both(void) { next(); next2(); fire();
   return 0; }`.  x1: `interrupted (the program was not checked)` at the 300 s cap (twice more with a false `check` added: `p/b03_...`, `p/b03c_...`);
   Commit 1: verified.  With `both` making two calls (`p/i04_...`): verified on x1 in 56 s.  Each owner alone is fast (`p/b03a_...`, `p/b03b_...`,
   `p/i03_...`).  So three calls that carry two block-bringing locals are beyond 300 s.  Not determined: which rows cost it (would settle: Silicon's
   per-method times on `vpr/i04_owning_both_two_calls.c.vpr`).

5. **The cover of a declared-only output rejects correct programs: how common.**  **Note (the record states the effect, not its reach).**
   `p/e03_correct_rejected.c`, `p/e11_get_then_local_fn.c` [R]: `int* p = get(); *p = 3; put(p);` with `put` declared-only (or a function of the unit
   that calls any declared-only function) and ANY exported function with a `static int`: x1 `error: permission: passes `*p` to `put` twice ...`, Commit 1
   verified.  The shape: a `static T` local in an escaped function, a declared-only function that returns `T*` under `owns`, and the result passed on with
   ownership to anything that carries the atom, which is every declared-only function and every caller of one.  For `T = int` that is any unit with a
   `static int` counter or flag; for a structure, a module with a `static struct T` fallback and an external constructor and destructor of `T`.

6. **Refusal (A) is by type over every function of the unit.**  **Note.**  `p/e05_ctor_rejected.c` [R]: a `static struct buf s` with an `owning` member in
   an exported function, one declared-only call, and an unrelated constructor `struct buf* buf_new(void) ensures(r, r == NULL || owns(*r))` that never
   touches `s`: rejected at `s` on x1, verified at Commit 1.  By the leaf rule an `int*` (or `int**`) output atom anywhere in the unit does the same to a
   structure with an `int` member.  Fails closed; the message names the function, so the user can see why.

7. **Two declared-only calls in one expression are `unsequenced`.**  **Note (the part pins it; reach).**  `p/a08c_two_calls_ok.c` [R]: `return val() +
   val2();` in a unit where an unrelated exported function has a `static int n`: x1 `error: unsequenced: the calls to `val` and `val2` may both access
   `n``, Commit 1 verified.  Every `a() + b()` or `f(a(), b())` over non-library declared-only functions, in every unit with a written-to `static` local
   in an escaped function.  The message names a local of another function.

8. **An unexplained Silicon row beside the right error (exit 3).**  **Note.**  `p/c05_two_members.c` (a structure with two `owning` members, a write
   through the pointer kept over `fire()`) and `p/k02_loaded_beside_static_alias.c` [R]: the right `permission` error at the write, and also `Silicon
   reported assignment.failed at line 205 of the program, which the position map does not explain`.  The part's one-member test is clean
   (`static_local_ext_owning_member_old_block.c`, run by me: one `permission` error, exit 1).  [I] After the failed assert the pointer may be either of two
   blocks, and Silicon cannot pick one.  Not determined whether it is older than the part (would settle: the same stale write with two candidate blocks and
   no declared-only function, on Commit 1).  A must-fail test of "two owning members, stale write" would fail the harness on it.

9. **Nothing in `check.cpp` stands behind the PRESENCE of X1's atoms.**  **Note.**  `bodiless_statics` (src/vir/check.cpp:5431-5508) checks the shape of
   what a function without a body holds (whole locals, a set, `requires` equal to `ensures`, the block clause, the two refusals); which locals it must hold
   is the encoder's alone (the escaped set is linkage, check.cpp:2110's comment says so).  A declared-only function left without an atom by a later change
   to `escaped_functions`, `contract_only` or `atom_edges_` (src/backend/encode.cpp:26528, 11350, 27012) is caught by the tests only.

10. **Trusted, as the record says, and seen to be so** [R]: `p/a22_main_static_callee.c` verifies (`main` apart, record 0041 item 3 (d): in C another
    unit may call `main`, so this is the record's trust, not a proof); `p/d06_fire_limit.c` verifies (`cb` calls `fire()`, which may call `cb` through the
    pointer `set(cb)` gave away: item 8's "Not detected").  No `inhale` or `assume` in any of the 68 Viper files my probes had produced by 04:44Z (grep, 0 files).

## What held, by attack  (all [R], frozen x1; "error" = the wanted report at the wanted line)
1. **Escapes of X1.**  Error for: a `static` helper reached only through an exported function (`a01`); C++ `inline` (`a02`), a named namespace (`a03`),
   an unnamed namespace whose function is converted (`a04`); a function converted only in a contract's comparison (`a05`); a redeclared function, before
   and after the call (`a12`); through a `static` function that calls out (`a19`); a structure result (`a24`); a `static` array and structure (`a25`,
   `a26`); a pointer result (`a23`).  Values kept over the call: a loop body (`a06`, `a06b` invariant), a loop condition (`a09`, `a09b`), a `for`
   increment (`a10b`, `a10c`), a callee in a loop (`a27`), `?:` (`a07`), `&&` (`a10`), a comma (`a20`).  Rejected: a block-scope declaration (`a11`), a
   variadic function (`a14`), two calls in one expression (`a08`, `unsequenced`).
2. **Vacuity.**  `CERASTES_CHECK(0)` is reported at every place tried: 8 of 8 in `b01_vacuity.c` (entry of a caller, behind `fire()`, behind `set(cb)` of a
   function both exported and converted, behind a returned pointer and a call through it, behind `apply(cb2, x)`, behind a call through a parameter), 4 of 4
   in `b01_vacuity.cpp`, `main` (`b04`), an `owning` pointer and an `owning` member (`b03a`, `b03b`, `i03`), a covered output (`b06`: both, beside issue 3's
   internal error), a written closure beside the implicit clause (`k01`: both).  The dispatcher is feasible: `b02` gives `function-type: [precondition]`.
3. **X2.**  A written contract of the same shape still draws 0054's row beside the implicit clause: `k01`, `k02` give `the contract of `refill` returns the
   block of `p->data` without saying it is the one its `requires` took`.  Read: the skip is keyed on the root's `Global::owner` (lower.cpp:12700-12704) and
   the pair is skipped when either site is such a root (36162, 36204).  Every way I tried to get a covered `static` local past the refusal fails closed:
   a member's address (`c06b`, `c06b2`: rejected at `s`), a second function (`c06f`: rejected), a loop (`c06k`: rejected), the part's own (`owning_field_
   cover_fresh_leak.c`: rejected at L20; its `static` twin keeps `error leak` at L31); a nested structure (`c06a`), a pointer parameter (`c06d`), a global
   (`c06e`), a structure result that holds the pointer (`c06g`): `error: permission: returns ... without holding it` in the body; an element of an `int`
   array (`h01`): the same; a `reads` output is not refused and gives its caller no block (`c06l`: `invalid-free`).  A covered local without a block is
   unknown after the call (`c06j`, `h04`, `h06`: `error: check`).  The block after the call is another one: its old value is not known (`m01`: `error: check`), and
   overwriting the local drops it (`m02`: `error: leak`).  A `static` local with a dynamic initializer that calls out is rejected (`l01`, C++).
4. **X3.**  A recursion through a declared-only function is refused in every shape of the list: a call in an initializer (`d01`), a condition (`d02`), a
   loop condition (`d07`), an argument (`d08`), a C++ default argument (`d17`), through a helper (`d03`), K in the result only and the result dropped
   (`d04`), K under two typedefs and a parameter of function type (`d05`), the result kept and called (`d23`), two types and two declared-only functions
   (`d24`), an implementer by a contract's comparison (`d14`).  The result is neither known nor non-null: 4 of 4 `check` errors in `d12`, `d22`.  Another K:
   a cast is rejected (`d20`), a comparison is the front end's error (`d21`).  A member that holds a function pointer is rejected (`d09`, `d09b`, `d09c`).
   `d18` verifies and is right (the owner is `static`, no escaped function reaches it).
5. **The covered output.**  W1; issues 3, 5, 6.
6. **Trust.**  Issue 10.
7. **The builders' three.**  The pairwise skip: read as reported (36204), and sound by the part's argument in what I tried (item 3).  The predicates,
   read against the lowering: `static_can_cover` equals `cov_of`'s test for an `owns` output (same `via` rule, same leaf list `struct_object_leaves`, same
   array rule: a whole array's atom is a range atom, which `cov_of` skips) and is narrower for a `reads` or `live` output, which `cov_of` also covers
   (lower.cpp:12561, 12576): no harm found (`c06l`).  `static_can_hide_block` repeats `closure_cover`'s conditions (root, the atom's path as a prefix, a last
   step that is a load, an `owns` output; lower.cpp:24453-24471).  Not determined: whether every block site the lowering draws under an output is in
   `contract_block_atoms` (would settle: a self-test rejection case per kind of closure site).  `fn_callers_`: item 4; the first loop of `complete_fn_types`
   reads `atom_edges_` before the escaped functions are added to it (encode.cpp:26556-26585), as its comment says.

## Reproduced, and not
- **Reproduced:** `cerastes-vir-selftest` of frozen x1 into `st/`: "4841 lowering cases written ..., 1468 rejection cases checked, 0 problems" (26 files
  of `fnptr_decl_*`).  `owning_field_cover_fresh_leak.c` -> `rejected cerastes-unsupported_declaration` at L20, `owning_field_cover_static_leak.c` ->
  `error leak` at L31 (c23 only).  Of the part's tests, c23 only: `static_local_ext_cover_result_aliases.c`, `static_local_ext_cover_result.c`,
  `static_local_ext_owning_member_old_block.c`, `static_local_ext_reject_hidden_block.c` give their `expect:` lines.  il-analyst-c's reading of the
  pairwise skip.
- **Not reproduced / not run:** Silicon on the 13 `fnptr_decl_*` self-test files (il-analyst-c: 38 of 39 not re-run after its last edit); the scan "one
  test in 12,696 files"; the other part-x tests and the six the test-mutator repairs; C++ mode but for 7 probes; the lint (not this audit's); `run_tests.py`.
- At the snapshot the tree's `tests/memory/negative/owning_field_cover_fresh_leak.c` still reads `expect: error leak @ L31` (the edited line is in
  `$S/part-x-tests/`): until that lands the tree's own test fails on x1.

## Tests the issues ask for (invariant 2)
W1: a must-fail for a nested-structure result and for an element of an array member (`p/e02_sub_object.c`, `p/e12_array_member.c` are ready-made), or the
refusal's pin.  Issue 2: a pin of `p/e10_addr_of_static_arg.c` whatever is decided.  Issue 3: `p/f02_two_statics_cover_decl.c` must verify.  Issue 4:
`p/i01_owning_both_correct.c` must verify (or go to the long tier with its time).

## One slip
In one read-only `grep` at the start I ran `cd` into `$S/audit-x-wt` inside the command (common.md: never `cd` into another worktree).  Nothing was
written there; every later command used absolute paths from `$S/audit-x/`.
