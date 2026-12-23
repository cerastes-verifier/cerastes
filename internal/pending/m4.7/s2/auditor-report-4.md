# Audit X, round 2 (M4.7 session 2, Part X before Commit 2): report

Written 2026-12-22 06:11Z (started 05:44Z; 27 of the 40 minutes).  Snapshot x2 = 1fecbadf (`$S/audit-x2-wt`, binaries `$S/frozen/x2/`).
Everything of mine is under `$S/audit-x2/`: probes `p/` (115 files), runners `v.sh` (frozen x2, real Silicon, c23 for `.c`, c++20 for `.cpp`),
`vb.sh` (frozen base), `vx.sh <build>` (frozen c1, x1, base), outputs `out/`, `out-base/`, `out-c1/`, `out-x1/`, `out-rerun/`, Viper `vpr/`,
the self-test's files `st/` with `st.log`.  [R] = run or read by me this session; [I] = inferred.

## Outcome
- **No new wrong program that verifies** against the claim, in about 100 probes over the six attacks.  [R]
- **Round 1's W1 (three forms) and the advisor's forms are closed in this unit**: each is refused at the local or is `error: check`.  [R]
- **Question 726's two programs verify, on the new build and on the base alike** (for the owner's file; older, not this round's).  [R]
- **Two of the part's own tests fail on x2** as they stand in the snapshot and in the tree (issue 1): the pair that pins "a formal is a
  handing output".  So that rule has no passing must-fail test, and `check.sh` is not green on them.
- **A correct program of a very common shape is an error since Part X, and the record states it too narrowly** (issue 2): any call of a
  declared-only function that takes an object for good, in a unit with any escaped `static` local.  Fails closed.
- Nothing of mine is running.  Three slips, at the end.

## Wrong programs that verify
None new.  For the owner's file, question 726 (older than this row; all exit 0) [R, 05:53Z]:

| file | new build (x2) | base (fa759b07) |
|---|---|---|
| `p/q726_where_twice_other.c` (`where` declared only; `a = where(); b = where(); CERASTES_CHECK(a != b);`) | `verified (1 function ...)` | `verified (1 function ...)` |
| `p/q726_where_unit.c` (the unit that defines `where`: `static struct s v; return &v;`) | verified | verified |
| `p/q726_poke.c` (the draft's text: `requires(owns(*p))`; `p->k = 1; where()->k = 2; CERASTES_CHECK(p->k == 1);`) | `verified (2 functions ...)` | `verified (2 functions ...)` |
| `p/q726_poke_ens.c` (advisor-report-4's text, with `ensures(owns(*p))`) | verified | verified |
| `p/q726_poke_other.c` (the other unit: `poke(where());`) | verified | verified |

Both programs of question 726 are wrong programs that verify, in two units that both verify, before and after Part X.  The draft's
`<RUN-RESULT>` for the second program: verified on x2 and on the base, in both spellings.

## Issues

1. **Two of the part's tests do not give their `expect:` lines on x2.**  **Blocking for the commit's gate (check.sh), not unsound.**  [R]
   - `tests/memory/negative/static_local_ext_formal_hand_out.c` (`expect: error check @ L28`): x2 prints
     `:17: error: pointer-comparison: compares `p` and `&n`, which may point into different objects, one of them one past its end` and
     `:28: error: check: this `check` may not hold`.  One error more than expected: tests/README.md:72-75 fails a test on an unexpected error.
   - Its twin `tests/memory/static_local_ext_formal_no_output.c` (`expect: verified`, `native-ok`): x2 prints the same
     `pointer-comparison` error at L16, exit 1.
   - Both modes, run twice (`out-rerun/`); the snapshot's file equals the tree's (diff).  The body `if (p != &n) abort();` under
     `requires(cerastes_live(p))` is not accepted, so the record's own example of a formal that hands out (item 8; briefing item 2) has no
     verifying body in this form.  The computation is by type and still counts such a function as handing out (`static_handed_out`,
     src/vir/vir.cpp:4009-4035; the self-test's `fnptr_decl_handed_formal`), so nothing unsound follows: the rule is conservative here.
   - Not determined: whether any body can hand a local out through a formal at all (would settle: a `requires` that puts `p` inside an
     object, so that the comparison is accepted).  If none can, the two tests want another shape or the bullet says so.
   - My own `p/c01b_formal_leaf.c` met the same error; `p/c01_formal_part.c` (a part of the local through a formal) is an error in the body.

2. **Every call that gives an object to a declared-only function for good is now a `permission` error, in any unit with an escaped
   `static` local, whatever the types.**  **Should fix, or the owner's with its true reach; fails closed.**  [R]
   - `p/r6e_param_consumed.c`: `void obj_delete(struct obj* p) requires(owns(*p)) ensures(true);`, an unrelated `int counter(void)` with
     `static int n`, and `void use(struct obj* p) requires(owns(*p)) { obj_delete(p); }`.  x2: `:21: error: permission: returns without
     owning the `static` local `n` of `counter`, which its contract promises`; Commit 1: verified.
   - `p/r6a_ctor_dtor_other_type.c` (`p = obj_new(); p->v = 3; obj_delete(p);` beside the same counter): x2 and x1 the same error; base
     and Commit 1 verified.  `p/r6c_...` (the local has the structure's type): the same error.  Without any `static` local
     (`p/r6b_...`): verified.  When the callee gives the object back (`p/r6d_get_use_keep.c`): verified.
   - Cause [I, from reading `vpr/r6e_param_consumed.c.vpr`, method `f_use__2`; Silicon's failing line not looked up]: the call passes a third of the liveness of each block, with
     `(lvloc(block_of(v_p)) == lvloc(block_of(n))) ? ... : none` for the case that both are one cell; the callee returns only the
     local's share, and the caller cannot show that `p`'s block is not the local's, so `perm(lvloc(block_of(n)).lv) >= amt_1` fails at
     its return.  It is the limit `static_local_ext_get_put_consumed.c` pins, not the cover.
   - The record's Consequences name it as "`p = get(); put(p);` with `put` taking the object for good" beside a local: the shape needs
     no `get` and no type in common (`r6e`, `r6a`).  How common: every destructor, `close`, `release` or sink declared in a header
     (`requires(owns(*p))`, nothing back), called from any function of a unit in which an exported or converted function has a `static`
     local.  The message names a local of another function and no way out.  Nothing pins the wider shape.

3. **Rule (C) has must-fail tests for `owns` outputs only.**  **Should fix (invariant 2).**  [R]  The nine
   `static_local_ext_reject_*` tests all have a declared-only function whose output is `owns` (grep of their `ensures`).  The refusal
   has three kinds (src/backend/encode.cpp:19308-19310, `reads`, `live`, `owns`) and these shapes of mine are refused on x2 and are ready-made: a `reads` output
   of a part (`p/a05b_reads_handout_nested.c`, `p/a05c_owns_handout_reads_get_nested.c`), a `live` output of a part and of a leaf
   (`p/b12_live_get_part.c`, `p/b12b_live_get_leaf.c`), `owns(*r->b)` (`p/a04_load_member.c`), a structure result that holds the
   pointer (`p/e21_struct_result.c`), a pointer member's pointee (`p/b06_ptr_member_pointee.c`).  The self-test has a `live` case
   (`fnptr_rej_decl_unclear_live_member`) and no `reads` one.  The leaf cover of an enumeration, a `bool`, a typedef and a pointer leaf
   (`p/b04`, `p/b05b`, `p/b11`: each `error: check`) has no test either.

4. **`live` of a `static` local's address is accepted by a declared-only function.**  **Note; consistent with the record, sound in what
   I tried.**  [R]  `p/d12_live.c`: `ping(&st)` under `requires(live(p)) ensures(live(p))` is no error at the call (the value of `st` is
   unknown after it: `error: check`).  The record forbids `owns` and `reads` only.  Followed up: after it a `live` result may be the
   local (`p/d20_live_then_get.c`: `CERASTES_CHECK(a != &st)` is `error: check`); kept for good it is an error at the return
   (`p/d19`, `p/d21`); an `owns` result is believed different (`p/d22`: verified, and right, since no permission on `st` left).

5. **The message for an element or an array is the old one.**  **Note.**  [R]  `p/d14_elem.c`, `p/d15_arr_elem.c`, `p/d16_arr_range.c`:
   `passes `st.arr[1]` and `st.arr` to `init_int`, which may be one object, once to own it`: no `static` local named, no call-back,
   no way out, where the whole object and a scalar member get the new text (the new text is src/vir/lower.cpp:18820-18838; the row for an element or a range is 18880, unchanged).

6. **A pointer `static` local cannot be read after a call of a declared-only function.**  **Note; fails closed; narrow.**  [R]
   `p/r7a_static_ptr_read_after_call.c` (`last = &z; fire(); return last == NULL;`): x2 `error: lifetime: uses `last` after the object
   it points to may have ended`; Commit 1 verified.  The wider idiom was an error before the part (`p/r7b_...`: the read at entry is
   the same error on Commit 1).

7. **The unexplained Silicon row of round 1's issue 8 is still there (exit 3).**  **Note.**  [R]  `p/r1_c05_two_members.c`,
   `p/r1_k02_loaded_beside_static_alias.c` on x2: the right `permission` error and `Silicon reported assignment.failed at line 205
   (162) of the program, which the position map does not explain`.

8. **Record against the briefing.**  **Note.**  Consequences say "Two `static` locals that both cover one output, an internal error
   before, are read right since Part X"; the briefing lists "an internal error with two handed-out locals of one type" as known.  What
   I ran reads right [R]: `p/f10_two_handed_out_one_type.c` (two `static int`, each handed out, a declared-only `int*` result):
   `error: check`, exit 1; `p/r1_f01_two_statics_cover_body.c` and `p/r1_f02_two_statics_cover_decl.c`: verified.  Not determined
   which shape the briefing means.

## What held, by attack  (all [R] on frozen x2 unless marked; "refused" = `unsupported_declaration` at the local, naming the function that hands out)
1. **W1 and the advisor's forms.**  Refused: the nested structure (`r1_e02`, `r1_e02b`, C++ `r1_e02_cxx`), the array element
   (`r1_e12`), the whole object through a load (`a03`: `owns(**r)`; `a04`: `owns(*r->b)`), a `reads` hand-out with a part (`a05b`), an
   `owns` hand-out with a `reads` part (`a05c`).  `error: check`: a `reads` hand-out of the whole (`a05`), a `live` hand-out (`a06`,
   both checks).  The other units of round 1 verify on x2 (`r1_g02`, `r1_g12`).  **Not established: a verifying other unit for the
   load form** (`g03` has an error of its own program: the holder's block is not handed over); this unit refuses whatever it does.
   My own: an array of structures, a two-dimensional member, a structure in a structure in an array (`b01`, `b01b`, `b02`, `b03`) are
   refused EARLIER and at `where` (`unsupported_annotation`, 0064 item 15: such a structure cannot be given by an `ensures` at all);
   an enumeration and a `bool` leaf (`b04`), a typedef leaf (`b05b`), a pointer leaf (`b11`), a leaf handed out alone (`b13`):
   `error: check`; typedefs of structures (`b05`), a pointer member's pointee (`b06`), a C++ class member (`b07b`), C++ `inline`
   (`e25`; `e25b` leaf: `error: check`): refused.  A base class, an anonymous member, a union, a reference result, `owns` of a `const`
   place: refused by older rules (`b07`, `b09`, `b10`, `e26`, `b08`).
2. **Another way out.**  A member of a returned structure, an out-parameter, a global: `error: permission: returns ... without holding
   it` in the body (`c03`, `c04`, `c05`).  A part through a formal: error in the body (`c01`).  An `owning` result: refused (`c06`);
   `&n` to an `owning` parameter: the new `permission` error (`c06b`).  A range atom on a result or as an output on a formal, and a
   predicate instance in a contract without a body: refused by 0060, 0065 and 0069 item 4, as the record says (`c02`, `c02b`, `c02c`,
   `c02d`, `c07b`); a predicate over `owns(*p)` is no predicate of this version (`c07`).  An implementer that hands out, reached only
   through `reg(impl)`: `error: check` (`c10`), a part: refused (`c10b`).  A `static` function behind an exported one: `error: check`
   (`c11`), refused (`c11b`).  Recursion between two that hand out: refused (`c14`).  The wrapper and the uncalled function: the
   tree's tests (`counter_wrapper` run: `error: check`; `uncalled` not run).  A declared-only output on a formal, a global or through
   an out-parameter is refused by 0052 item 2a (`e22`, `e23`, `e24`); through a structure result it is refused by (C) (`e21`).  A
   `pure` declared-only function cannot be called (`e20`).  Casts that would change the pointee type in the other unit are refused
   (`g20` to `g23`), so the type test is exact for what verifies.  A call of `main` is refused (`d04`).
3. **"Handed out" against `cov_of`.**  Read: `cov_of` asks `implicit_cover` and `cover_leaf` and nothing else (src/vir/lower.cpp:
   12560-12632); its second reader of leaves has `may_cover` too (12647); its callers (13122, 13278, 15547, 23197) and
   `closure_cover` (24502) go through it, so all follow; `static_handed_out` runs the same test over every function with a body
   (the dispatcher apart).  The lowering and `check.cpp` compute it on the finished program (src/vir/check.cpp:5498, 5522; lower.cpp:12534); the encoder calls it after
   the atoms are added (src/backend/encode.cpp:19224).  `check.cpp` and the encoder call one helper (`static_refused_on`), so their
   answers are equal by construction; no disagreeing case was built.  **Not determined: the dispatcher.**  A plain type has no
   output atom, so nothing can be covered on it today; whether its wider cover is right is Part B's question.
4. **(B) and (A) after the narrowing.**  A `static int*` nobody hands out beside `int** get()` with a block below: double free,
   use after free and a dropped block are each reported (`n01`: `invalid-free`, `permission`, `leak`).  An `owning` pointer nobody
   hands out: the old block freed after the call (`n21`), passed to a declared-only function (`n22`), freed twice (`n23`, whose
   right `check(fresh != cache3)` is accepted), read after the call (`n24`), used after a free over the call (`n25`): each an error.
5. **`init_state(&st)`.**  An error at the call under `owns` (`r1_e10`), `reads` (`d11`), a member under `reads` (`d13`), an element
   of an array member, of an array local, the whole array as a range (`d14`, `d15`, `d16`), through a structure argument (`d17`),
   through a pointer to a pointer (`d18`), in a `static` function that an exported one reaches (`d02`), through a helper of this unit
   and through `where()` (`d03`, both lines).  Accepted: `live` only (issue 4), and a `static` owner reached by `main` alone
   (`r1_e10b`, as the tree's `address_arg_internal`).
6. **Correct programs round 1 saw rejected.**  Accepted now: the constructor beside an `owning` local (`r1_e05`), `get` then a
   function of the unit (`r1_e11`), two `static int` beside a declared-only `int*` (`r1_f02`; no internal error).  Still errors:
   `init_state(&st)` (by the rule, now with a message that names the way out), `get` then `put` for good (`r1_e03`; issue 2: far
   wider than that shape), two declared-only calls in one expression (`r1_a08c`: `unsequenced`, naming a local of another function;
   every `a() + b()` over declared-only functions in a unit with a written escaped `static` local).  The slow shape: not re-run;
   my `n02` (four `owning` locals in four functions of one unit) ended at the 300 s cap; each function alone gave its verdict (`n21` to `n24`, not timed).

## Reproduced, and not
- **Reproduced:** `cerastes-vir-selftest` of frozen x2: "4849 lowering cases written ..., 1474 rejection cases checked, 0 problems"
  (`st.log`).  Eight of the part's must-fail tests, c23: `reject_loaded` L20, `reject_nested` L26, `reject_array_elem` L19,
  `reject_leaf_and_array` L27 (each `unsupported_declaration`), `reads_hand_out` L24, `live_hand_out` L23, `counter_wrapper` L32
  (each `error: check`) give their lines; `formal_hand_out` does not (issue 1).  No `inhale` or `assume` in the 74 Viper files of my
  probes (grep, 0 files).
- **Not run:** the rest of the part's tests (I ran 9 of them); `run_tests.py`; the lint; Silicon on the self-test's files; `vprdiff` and
  `rejections.py` against the base; C++ mode but for 6 probes and the two tests of issue 1.
- **Not determined:** the dispatcher's cover (attack 3); a verifying other unit for the load form; issue 1's and issue 8's questions.

## Tests the issues ask for (invariant 2)
Issue 1: the pair rewritten so that it gives its lines, or the bullet changed.  Issue 2: a pin of `p/r6e_param_consumed.c` whatever
is decided.  Issue 3: must-fail tests for a `reads` and a `live` output of a part and for `owns(*r->b)`.

## Three slips
- For about two minutes (06:00Z) four verifier runs of mine were live, not two: I started a foreground batch while a background one
  still ran.  I stopped one (`d01`, by its own process id; its `java` and `z3` were gone 3 s later, looked) and started nothing until
  the count was back.
- Two runs ended at their cap or by my hand and gave no verdict: `d01_init_state_forms.c` (eleven functions, split into `d11` to
  `d19`, all run) and `n02_owning_not_handed_out.c` (split into `n21` to `n24`, all run).
- A third: I copied this report to `$S/auditor-report-4.md` (common.md rule 6) although my task said that nothing is written outside
  `$S/audit-x2/`; I removed the copy at once (it was identical, and no such file existed before).  The report is here only.
