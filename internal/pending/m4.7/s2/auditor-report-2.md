# Audit A, re-read of its fixes (M4.7 session 2, before Commit 1): soundness-auditor's report

Written 2026-12-22 03:32Z (started 03:19Z; 13 of the 30 minutes used). Snapshot a2 = f5750a72 (`$S/audit-a2-wt`, frozen binaries `$S/frozen/a2/`),
against a1 = 66a6db66. `S=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s2`. Everything of mine is under
`$S/audit-a2/`: runners `v.sh` (frozen `cerastes verify`, real Silicon), `n.sh`/`nb.sh <base|a1|a2>` (the regeneration hook, no solver),
`run.sh <dir>` (2 at a time), `sil.sh` (Silicon at the pins under GNU `timeout`); each program has its output beside it. [R] = output or code I
produced or read this session; [I] = inferred.

## Verdict: PASS on points 1 and 2. Point 3 (the lint's L1, L2) NOT DONE: `$S/lint-owner-b-report-1.md` did not exist at 03:32Z.
- **Blocking list: empty.** No wrong program verifies; no internal error; no refusal became an acceptance.
- Should fix: none. Notes: N1 to N4 below (N2 is a wording point of the message fix).
- Point 3 is open: nothing of the lint was run or judged (`W/scripts/lint_viper.py` was still being written: mtime 03:28:03Z). Two mutants I
  would build against it are described in section 4, not built.

## 1. F1's fix (`src/vir/check.cpp:1888-1904`, `implicit_atom_of`): PASS [R]
**The shape.** It accepts exactly: an `Atom` with `implicit_atom`, `a` a `GlobalAddr` of a global with an owner (a `static` local), `c` null,
no `args`, neither `string_atom` nor `vlibc_block`; and then, by the global's type, an array: `OwnsRange` with `b` a `Const` of integer type whose
text is `std::to_string(g->type.count)`; anything else: `Owns` with `b` null. That is `Builder::global_atom`'s two outputs
(`src/vir/vir.cpp:1243-1263`), and it is stricter than a1 for the scalar form (a1 did not look at `b`, `c`, `args` or the two flags).
`Reads`/`ReadsRange`, `Owns` of an array, `OwnsRange` of a scalar and a count that is not the whole array return null, fall into `rest`, and a
plain type refuses any `rest` clause (`check.cpp:2144`).
- **The count is checked** (the literal against the type's count; self-test `fnptr_rej_implicit_array_wrong_count`).
- **Equal on both methods and once:** unchanged machinery, now reached by arrays: `split_implicit`'s `held` set (`:1996`), `same_clauses` on the
  implicit lists of both methods (`:2123`). Self-test rejections `fnptr_rej_implicit_array_missing_on_ext`, `_extra_on_ext`, `_twice`.
  Emitted Viper of `f1/p03_2d_last.c` (`vpr/p03_2d_last.c.c23.vpr:107-146`): the range rows of `a[2][3]` (both dimensions, `k < 2`, `j < 3`)
  stand once in `requires` and once in `ensures` of `fnptr_ext_1` and of `fnptr_call_1`, the same text.
- **Reproduced:** `cerastes-vir-selftest` of frozen a2 into `$S/audit-a2/st`: "4828 lowering cases written, 1463 rejection cases checked, 0
  problems". Silicon on the two new lowering cases: `fnptr_ext_escaped_static_array.vpr` 1 error at 160.10 (its `expect:` says L160),
  `fnptr_ext_static_array_not_escaped.vpr` verifies.

**Does a caller through a pointer keep an element's value?** No, in none of 27 must-fail programs (`f1/`, `f1b/`, `f1c/`; each is
`x = 5; p(1); CERASTES_CHECK(x == 5)` in an exported function unless said; each `error: check` at the check's line, exit 1):
- one dimension, first and last element (`p01`, `p02`), unsized `int a[] = {1, 2, 3}` (`p14`), `bool` (`p17`), pointers (`p12`: `check` and `lifetime`);
- two dimensions: last, first, first of the second row (`p03`, `p18`, `p19`), C++ (`p27`); `char n[2][4]` braced (`p09b`);
- characters and string initializers: `char b[4] = "abc"` slot 3 (`p04`), `char s[] = "hello"` the terminator's slot (`p07`), `char s[8] = "abc"`
  the last padded slot (`p08`);
- structures: last field of the last element, first of the first (`p05`, `p20`), C++ (`p26`), an array member inside an element (`p10`);
- a large array: `static int a[100000]`, element 99999 (`p06`);
- beside other locals and callers: two arrays and a scalar (`p13`), through a `static` helper that makes the call (`p15`), another function's array
  of the same name (`p16`), in a nested block (`p22`), with an implementer that has its own array (`p24`), a `static` owner behind an exported
  caller (`p25`), two function types, the second call (`f1c/q10`).
- Controls that verify, as they must: the same `check` BEFORE the call for 2D, structures, the large array and the string (`c01`-`c04`); a
  `static` owner only `main` calls (`f1b/c05`, the rule's non-escaped twin); the first audit's four refused programs (`f1_min.c`, `f1_char_arr.c`,
  `f1_arr_struct.c`, `f1_impl_arr.c`: now `verified`); five arrays over three functions (`h01`, `f1b/c06`); `f1c/q09`.
- Refused by older rules, so they prove nothing here: `p09` (a row initialized from a string literal, decision 0064 item 6), `p11` (three dimensions).

**Is the dispatcher's `requires` feasible with it?** Yes; every probe behind it fails:
- `q01`, `f1b/q06` (C++, 2D), `f1b/q03b` (three functions with five arrays, one of 100000 elements): `error: function-type: `needs` does not
  satisfy `int (int)`: [precondition]` at the conversion's line, with its note.
- `CERASTES_CHECK(1 == 0)` after the call fails: `q02`, `q05` (large array), `f1c/q07` (two `static` arrays of one name in two blocks),
  `f1c/q08` (two function types). In the implementer's own body it fails too (`q04`).
- `f1/q03` failed for a reason of my own program (an overflow in it); `q03b` replaces it.

Tally: 48 programs, 48 solver runs (12 exit 0, 34 exit 1, 2 exit 2), no exit 3, no internal text. No `inhale` or `assume` statement in any of
the emitted files under `$S/audit-a2/vpr/`.

## 2. The message fixes (`src/backend/encode.cpp`): PASS [R]
The diff: `fn_operator_refused` (`:26629`) now returns false for `eok_dot_member_call`, `eok_points_to_member_call`, `eok_dot_pm_call`,
`eok_points_to_pm_call` and for `eok_dot_static`/`eok_points_to_static` whose second operand is a routine; `call()` (`:26692-26695`) no longer sends a
callee of that last form to `indirect_call`; a parameter of a specification routine that reaches a function pointer gets another text
(`:7204`, under `!pt.ok` only: the verdict is not touched).
- **Does a member-call operator that goes through reach a reader that accepts it? No.** `fn_operator_refused` has one caller, `operation()`
  (`:30646`), and the switch that follows (`:30648-30885`) has no case for any of the six kinds (`grep` over the range: no `member_call`,
  `pm_call`, `_static`), so each lands on the `reject` after it (`:30886`) with `describe_operation(k)`. In `call()` the excluded form has
  `direct_callee == nullptr` (`il_query.cpp:37-52`: its first operand is an operation, not a routine) and takes the `reject` at `:26698-26700`.
- **Is any refusal weaker? No.** 38 C++ programs with signatures the tool reads (`msg2/n01`-`n38`: member calls on a local, a global and
  through a pointer, as a statement, an initializer, an argument, in a `requires`, a `check`, a loop condition; static member functions called
  through `.` and `->`, in parentheses, starred, as a value in an initializer, an assignment, an argument, a `?:` arm, `==`, `!`, `!= NULL`;
  `.*` and `->*` calls; lambdas called, converted to a pointer, `+l`; `operator()`; a member that returns a function pointer; a static data
  member that is one), each under the base, a1 and a2 binaries with the hook: **exit 2 in all 114 runs**. For fourteen of them a2's whole output is the base's; eleven of these (`n01`-`n03`, `n23`-`n28`, `n33`, `n35`:
  member calls) differed at a1, which said "an operator on a function pointer other than ..." where the base and a2 say "a member function call". `x.sf(1)` now says "a call that does not name a function (through a member function or another form,
  M7)". Table: `msg2/summary.txt`.
- The specification routines (`msg3/s01`-`s05`, c23 and c++20): a lemma with `int (*)(int)` or `int (**)(int)` is refused at the same line
  with the new text ("... a lemma or ghost code: M8, record 0076"); a `pure` function and a ghost local keep their own refusals; exit 2 in all.
- My first set (`msg/m01`-`m36`) proves nothing: each takes a class by reference and is refused at its signature. Kept, not counted.

## 3. Notes
- **N1 (check.cpp, backstop only):** `implicit_atom_of` takes the count as a `Const` of ANY integer type (`global_atom` writes the signed
  64-bit one) and does not look at the atom's `amount`, `zero_line`, `elem_form`. By `grep` of `lower.cpp` the last two are read for
  `OwnsBlock` and `ElemAddr` only, and `amount` only names the liveness fraction (`acc(lvloc(..).lv, amt_0)`), so I found nothing they
  change for these two atom kinds [I]. Nothing asked.
- **N2 (wording, each refuses at the right line):** two forms that go through `names_static_member_function` end on `describe_operation`'s
  default, which prints the IL's enumerator: `(*g.sf)(1)` and `k ? g.sf : one` say "the operation eok_dot_static is not supported"
  (`msg2/n11`, `n15`). A case for the two kinds in `describe_operation` ("a static member function named through an object, M7") would do.
- **N3 (wording, unchanged from a1):** `(+l)(1)` on a lambda says "a call through a function pointer outside the code of an ordinary
  function" inside one (`n30`); `g.sp(1)` on a static data member says "an operator on a function pointer other than ..." (`n34`).
- **N4 (tests):** the five pairs `tests/memory/fnptr_static_array*.c` with `negative/..._checked.c` / `_implementer_needs.c` are there with
  `expect: error check @ L..` / `function-type:precondition` (read, not run by me: my `p`/`q` programs are the same forms). No test pins the
  three new texts; the harness reads category and line, so none can.

## 4. Point 3: not done
Not run: the lint on `$S/audit-a/a14/`'s mutants or on any honest file, with either version; `test_lint_viper.py`; `test_lint_mutate.py`.
When the lint is final, the two mutants of my own I would add:
- **against L1** (a branch number that reaches the called pointer through `==` with no variable between): an exported
  `int call(int (*p)(int)) CERASTES_REQUIRES(p == needs) { return p(0); }` that nothing calls (the literal stands in a `requires`
  comparison), and the body form with a `const` local that the encoder folds (`int (*const q)(int) = needs; if (p == q)`); in each, drop
  `needs`'s branch from the dispatcher with `a14/dropbranch.py`: Silicon verifies, the lint must refuse.
- **against L2** (a stronger clause on both methods that is still "a range"): a type whose result or parameter is an enumeration, or a
  `static` local array of an enumeration beside it, with the range narrowed on both methods to another range of the reader's list (for
  example `0 <= res && res <= 1`); the reader in the working tree as of 03:25Z (`lint/lint_a1_to_wt.diff`: `ints = {n: FNPTR_RANGES ...}`, `FNPTR_RANGES if
  t.startswith("enum_")`) takes any of its 256 ranges for an `enum_` cell and for a spelling it does not know (a typedef, an enumeration), so
  this may lint clean. Whether it does is NOT DETERMINED; running the mutant through the final lint and Silicon settles it.

## 5. Claims reproduced, and not
- Reproduced [R]: il-analyst-b report 2: F1 fixed, the element after a call unknown, the twin verifies, the self-test counts, Silicon on its two
  cases. edg-backend-b report 4: member calls, `s.sm(1)` and lemma parameters carry the new texts.
- Not reproduced: every claim about the lint (point 3); test-mutator-b's runs of its 19 files; the corpus proofs; any `run_tests.py` run.

## 6. Machine
At most 2 verifier runs at a time (`xargs -P 2`), direct Silicon in the foreground under `timeout`. Nothing of mine is running. Written: only
under `$S/audit-a2/`.

---

# Appendix: point 3, the lint (added 2026-12-22 04:14Z; 04:06Z to 04:14Z, 8 of the 17 minutes left)

Lint under test: `W/scripts/lint_viper.py` of the working tree (mtime 03:38:22Z, after `lint-owner-b-report-1.md`), every run with `CERASTES_JOBS=1`.
Programs emitted by the frozen a2 binary with the hook; mutants by the first audit's `a14/dropbranch.py` and `a14/subst.py`; Silicon by `sil.sh`,
one at a time. Everything is under `$S/audit-a2/lint/` (`a14_*.lint`, `own/*.c`, `.vpr`, `.lint`, `own/sil_l1.txt`, `own/sil_l2.txt`).

## Verdict for the lint: PASS on what was asked (L1, L2 and the loosened rule), with two residual shapes that lint clean (LR1, LR2: should fix, or state as limits). Nothing blocking from me.
Neither residual is a wrong verification by the tool: `check.cpp` holds the branches and the plain type's empty contract; the lint is the second line.

## A. The first audit's mutants (`$S/audit-a/a14/`) [R]
| File | Final lint |
|---|---|
| `eqflow_dropped.vpr` (L1) | refused: ":42: `1` is given to a pointer of the type of `fnptr_call_1` but is neither null nor the number of a branch" |
| `m2_both_ensures.vpr`, `m2c_both_narrow.vpr` (L2) | refused: ":102: a clause of `fnptr_call_2` states more than its function type" |
| `m2b_ext_only`, `m5_nonnull_dropped`, `m7_ext_called`, `m8b_second_call_other`, `m9_requires_weaker_both` | refused, as before (1, 4, 1, 5, 2 problems) |
| `eqflow.vpr`, `two.vpr`, `two2.vpr` (honest) | clean |
| `m8_other_dispatcher.vpr` (L3) | clean: the limit the docstring of `lint_fnptr_values` now states |

## B. The two shapes I described, built again by me [R]
- `own/l1a_req.c` (`CERASTES_REQUIRES(p == needs)`, nothing calls it), branch dropped: refused (":20: `1` is given to a pointer ..."); honest: clean.
- `own/l1b_const.c` (a `const` local compared with `p`), branch dropped: refused (":42"). (At a2 the encoder does not fold this local: it emits
  `v_q__1 := 1`, so this is `eqflow`'s shape again.)
- The enumeration without an implementer: see LR2's second row (the stated limit, confirmed).

## C. Third mutants of my own
**LR1 (L1 residual; should fix, or state it): a dropped branch lints clean when the implementer's number is written where no pointer of the type flows.** [R]
    own/l1c_dead_local.c
    int needs(int x) CERASTES_REQUIRES(x > 0) { return x; }
    int call(int (*p)(int)) CERASTES_REQUIRES(p != NULL) { int (*q)(int) = needs; return p(1); }
    own/l1d_ignored_arg.c   (the same `needs`)
    static int ignore(int (*f)(int)) { return 0; }
    int call(int (*p)(int)) CERASTES_REQUIRES(p != NULL) { ignore(needs); return p(1); }
- Honest `l1c_dead_local.vpr`: Silicon fails at 58.12 (the branch's `assert (v_arg0__0 > 0 ...)`), which is the tool's `function-type:precondition`.
- `l1c_dead_local_dropped.vpr` (lines 57-62 removed), `l1d_ignored_arg_dropped.vpr` (70-75): **lint `1 files clean`; Silicon "finished
  verification successfully"** for both.
- Cause: the literal sits in `v_q__1 := 1` or `f_ignore__1(1)`; neither variable is joined to a dispatcher's `fp` (never called, compared or
  passed on), and the text does not say that they hold a function pointer: the root is L3's. The unit DOES call through the type.
- The docstring overstates it: "an implementer without a branch is refused here when its value is written down" (`lint_fnptr_values`); here it is
  written down and not refused.
- What I would take: either the lowering gives the lint something to join on (for example the dispatcher's comment lists its type's numbers, or a
  function-pointer formal and local carry a marker in their names), or the limit is stated as it is ("... written down where a pointer the unit
  calls or compares flows") and pinned by a test, as the L2 limit is.

**LR2 (L2 residual; should fix, or add it to the stated limit): `char`.** [R]
    own/l2c_char.c
    int use(char (*p)(void)) CERASTES_REQUIRES(p != NULL) { char r = p(); CERASTES_CHECK(r >= 0); return 0; }
- Honest: Silicon fails at 16.10 (the `check`). `l2c_char_unsigned.vpr` (lines 26 and 32, both methods: `((-128) <= res) && (res <= 127)` ->
  `(0 <= res) && (res <= 255)`): **lint `1 files clean`; Silicon verifies.**
- Cause: `FNPTR_SPELLED_RANGES["char"]` holds both the signed and the unsigned range. The stated limit names an enumeration, a typedef's name
  and a structure; `char` is none of them. With an implementer it is refused (`own/l2e_char_impl_unsigned.vpr`: ":58: a clause of
  `fnptr_call_1` states more than its function type"), as the report says of the range source.
- What I would take: one range for `char` (the target's, as `dec.h` writes it), or `char` named in the limit's sentence.
- The stated limit itself, confirmed as a real one: `own/l2d_enum.c` (`enum e` of 8 enumerators, `CERASTES_CHECK(r <= B)`), `res <= 7` ->
  `res <= 1` on both methods: lint clean, Silicon verifies; the honest file fails at 16.10.

## D. The two false refusals fixed: is the loosened rule still tight? Yes. [R]
The change: `_fn_copy_cell` takes `loc(member(<chain>, k), j)` with any literal `j` (was 0), and `_fn_copy_exhale` takes
`exhale forall k :: { loc(block_of(t), k) } 0 <= k && k < N ==> acc(loc(block_of(t), k).<v|d>_f)` when `t` is in `cells`
(`lint_viper.py:22008-22037`). By reading: `cells` holds only temporaries assigned once whose value is a cell of a copy, a copy is a variable
assigned once from `alloc_struct_*()`, and a text that ends in a field (`... .v_ptr_int`, a pointer member's VALUE) is no cell. So what may be
released is inside the dispatcher's own copy. On the lint-owner's fixture (`own/fnptr_layouts.vpr`, `struct par { int a[2]; int* q; }` by
value; clean as it is), in the tail of `fnptr_call_2`:
| Mutant | Lint | Silicon |
|---|---|---|
| `t1_pointee_exhale`: line 533's `block_of(t__12)` -> `block_of(t__8)`, the pointer member's value (the caller's object) | refused (:533) | not needed |
| `t2_static_exhale`: line 528 `t__12 := loc(GB_one__s__0(), 0)` (a `static` local's cells) | refused (:533, :534) | not needed |
| `t5_pointee_plain`: line 532 gains `acc(loc(member(v_arg0__0, 1), 0).v_ptr_int.v_int)` | refused (:532) | not needed |
| `t3_index`: line 532's cell index 0 -> 7 | clean | fails: "insufficient permission to access loc(member(v_arg0__0, 1), 7).v_ptr_int" (532.10) |
| `t4_bound`: line 533's `k < 2` -> `k < 200` | clean | fails: "insufficient permission" (533.10) |
The two that lint clean name cells the copy does not have, and Silicon refuses the release: the looseness (any index, any bound) hides nothing.
(The fixture's own program does not verify: Silicon reports 132.10 in `f_two__1`, a pointer-use row of returning `x` with its pointer member.
It is a lint fixture; I only note it.)

## E. The self-test under the final lint [R]
- Frozen a2's 26 `fnptr_*.vpr` (`$S/audit-a2/st/`), unmarked: 29 problems in 14 files (the report says 31; the same 14 contract-type cases).
- The working tree's `build/cerastes-vir-selftest` (built 04:08:39Z, after `lower.cpp`'s mark at 04:05:53Z; `grep -c "contract type"
  src/vir/lower.cpp` = 2) into `$S/audit-a2/st-wt`: "4841 lowering cases, 1468 rejection cases, 0 problems"; 39 `fnptr_*.vpr`, 15 of them
  marked `C/C++ contract type`. **The 26 files of a2 are clean with the real mark. 3 problems remain, in cases added after a2:**
  `fnptr_decl_result.vpr`, `fnptr_decl_result_ensures.vpr`, `fnptr_decl_result_untested.vpr`, each ":33: `res` holds a function pointer, about
  which no fact is stated but equality" (the header of a declared `f_get__2() returns (res: Int)`). Not in my scope (they are not in a2), but
  `check.sh`'s lint over the self-test fails on them as the tree stands: either the three cases wait for their part, or the lint learns a
  declared function's function-pointer result.

## F. Not done
The whole self-test output and the corpus under the final lint; `test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` (not run by
me); `lint_mutate.py`'s new class `fnptr-contract-stronger` (not read). Nothing of mine is running.
