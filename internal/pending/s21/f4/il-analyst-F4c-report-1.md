# il-analyst-F4c, report 1: F4's last version

## Outcome: STOP, one right program outside the allowed loss; a one-line repair is proposed and NOT applied
The build does what the briefing says: the pin verifies, only it changes in the corpus, 54/54 test runs pass.
But `il-analyst-F4c/p/q01_null_giver.c` is right, the base **verifies** it, every iteration after the first gets past the store, and f4c **refuses** it
(`uninitialized` L25; C23; gcc and clang run it clean under ASan+UBSan). A user's giving function may always return null:
`CERASTES_REF_TO_UNINIT int *none(void) ensures(r, r == NULL) ensures(r, r == NULL || owns_block(r))`, then `s.data = none();`.
The claim "the new block may be non-null" rests on the callee's contract; `gives_unfilled_block` cannot see that another clause forces null.
It fails closed (a false alarm, no wrong program). It breaks the sentence of 2310 (a).

**Recommended repair** (narrower than the briefing's rule, fail closed): in `gives_unfilled_block` of `lower.cpp` accept only the library's allocator,
`if (!c.vlibc_routine || c.body != nullptr) return false;`. `malloc`'s result cannot be forced null, the pin and all my tests use `malloc`;
lost against the rule: a user's `xmalloc` wrapper keeps today's false alarm. By reading, not built. After it: rebuild, q01, the tests; only
programs with a user giving function can move.

## The rule as built (record 0087 item 3 text, without the repair)
A fill flag starts as before (record 0056), except that it starts false where all of this holds:
- the site is the encoder's own, its pointee no structure and no array, its place a chain of members (at least one; no array element) over a variable
  or global by name;
- the loop body's own list (plain nested blocks opened) has a store into that member of a block without a value: directly from a call that gives one,
  or a copy of the same member of a structure declared in the list whose member got it so earlier (the code also matches `int *x = t.data; s.data = x;`);
- from that call to the end of the iteration (step included) and in the loop's condition, only these stand: declarations, assignments, stores by name,
  expression statements and checks, none writing the site's member or a structure around it; between call and store none writes the source structure,
  and `free` of the site's own value is admitted there; no store through a pointer; a call only of a verified, returning function that calls nothing,
  has no resource in its contract and takes only integers and `bool`s. Anything else (an `if`, a jump, a loop) keeps the old value.

## Tables (C23 and C++20 unless said; base = frozen f4c0; new = f4c)
Tests in `f4c-wt/tests/memory/` (`owning_field_loop_` + name; `n/` = negative/):

| test | base | new |
|---|---|---|
| struct_copy_int (the pin, moved; old file removed) | uninitialized | verified |
| n/struct_copy_int_read | uninit at loop end | uninit L36 |
| store_direct (`for`, leaf call in step) | uninit at loop end | verified |
| n/store_direct_read | uninit at loop end | uninit L33 |
| scratch_dropped (a01), scratch_consumed (a13), store_then_break (k1) | verified | verified, same Viper |
| n/scratch_new_read (w01) | uninit L28 expected, got L25 | uninit L28 |
| n/scratch_consumed_twice (w13) | permission L34 | same |
| n/store_no_break | uninit L34 | same |
| n/store_never_passed_false_alarm (the allowed loss) | **verified** | uninit L22 |

`n/struct_copy_unwritten`: comment only (it named the old pin). From f4's 20 tests only the pin and its read twin change Viper under this rule; the rest not taken.

New programs (`il-analyst-F4c/p/`):

| program | base | new |
|---|---|---|
| p02 `continue` before the store, p03 `break` in an inner block, p04 alias taken before, p08 callee fills its argument, p09 filled after the store | verified | p02 verified (Viper differs); others same Viper |
| p05 `do`, p06 `for` + member of member, p10 `for` step call | uninitialized | verified |
| p07 callee fills through a global | permission + uninit | same Viper (my program is not right for the base) |
| p01 (the loss, long form) | verified | uninit |
| q01 null giver (C23) | **verified** | **uninit: the stop** |

Audit programs (`pending/s21/f4/programs`, emission only, both modes): audit9 `r*`, audit10 `a*`, counsel3 byte-identical to f4c0. Differ: audit10 t01 and
`w*`, audit9 w01, w02, F4b n15. All those `w*` run on new: every one refused, exit 1, mapped errors. n15 now verifies C++20 (F4b: a right program the base refuses).

## Other checks
- Regeneration (`f4c/regen.log`, 19985 files, missing 0) against b1/vpr: **0 common files differ**; only-in-b1 = the removed pin (4), only-in-f4c = the 11 new
  tests (44). The pin's one changed line: `wef_0_0__0 := false`.
- VIR self-test: 6238 lowering, 2012 rejection, 0 problems. `lown_flag_every/_under/_left` pass Silicon and lint_viper as their headers say.
- format.sh --check in my tree: 192 conform.

## Not run
C++20 of q01; lint suites, mutation, refusal texts, check.sh, clang4; anything on the tree joined with F3. counsel: not called.

## For the join
- `s2/f4c/f4c.patch` (against 288adb303d). `git apply --check` of its `lower.cpp` and `tests/*` parts passes on W's working tree as it is now. Its two selftest
  parts do not (both create `selftest_cases123.inc`): append `s2/f4c/selftest-append.inc` to F3's file and add `define_lown_flag_cases();` in selftest.cpp.
- Frozen `s2/frozen/f4c`.
- **Trap:** in an `mkwt.sh` tree `build/env.sh` sets `CERASTES_VERIFY` to the frozen binary, so `run_tests.py` there does not test a rebuild
  (my first run ran the base). I used `il-analyst-F4c/rtnew.py`.
- F3's file has a stray comment "What the fill flag of an owned block starts with" (line 665).
