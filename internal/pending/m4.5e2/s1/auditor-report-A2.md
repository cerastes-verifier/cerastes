# Audit round A2: M4.5e2 Part A, snapshot refs/tmp/e2-j2 (7480628821)

**Result: nothing blocks.** No wrong program verified in 261 `cerastes verify` runs of 134 probe files (118 new, 16 of round A's), or in 147 harness runs of the `ptr_arith` pins (50 negative, 97 positive). There was no exit 3 and no internal row. `check.cpp`'s refusals were never reached from C. Both items the brief marked blocking hold:
- item 1: `gm[0] + 4` is `out-of-bounds`;
- item 7: neither dangling-return probe verifies.

There are three should-fix findings and three notes. Every verdict is for e2-j2. The session worktree's `src/` differs from e2-j2: `encode.cpp` by the gate constant, and also `lower.cpp`, `vir.cpp` and `selftest_cases40.inc`.

## How I worked
- **Lane `audit`.** HEAD is 7480628821 and `git status` was clean. `build/cerastes` was built at 20:02 UTC; it contains the j2-only strings "from a pointer formed by arithmetic" and "a row pointer (", and the self-test binary contains `e2a_a2c_copy_source_by_sum_refused`.
- **How the probes ran.** I shipped them with scp to `build/audit-A2/` and ran `build/cerastes verify --std=<mode> --keep-vpr`, 4 at a time. Then:
  - `run_tests.py -j 4` on the negative and the positive `ptr_arith` pins;
  - `cerastes-vir-selftest`, and `run_tests.py --expect-passed 21` on the new `e2a_a2c_*` cases;
  - `lint_viper.py` on every kept `.vpr`;
  - `cerastes-fe.sh --c23 --il_display` on `w01`.
- **What I wrote on the box.** `run_tests.py` wrote the lane's `build/vpr`, as the harness always does. I deleted my own `build/audit-A2/vir` (81 MB) when I was done. I wrote nothing in either worktree.
- **Read:**
  - the `src/` diff e2-a01..e2-j2;
  - in `encode.cpp`: `pointer_offset`, `pointer_pointee_ok`, `element_base`, `address_constant`, `address_target`, the global pointer initializer and the struct copy (guard, `stable()`);
  - `vir::member_root`;
  - in `check.cpp`: the `ArrayCopy` and `ElemAddr` cases;
  - in `lower.cpp`: `copy_relation` and `site_call_text`;
  - how `run_tests.py` handles `VERIFY_WARNING_TAGS`;
  - record 0065 items 1 to 5, round A's report, and il-analyst-3 reports 1 and 2, edg-backend 7 to 10, lint-owner 3.
- `edg-backend-report-11.md` does not exist yet.

## Findings
**1. Should fix: question 480's copy rejection does not cover two routes, and both give Viper the lint refuses.**
- **Where:**
  - the encoder's guard, `src/backend/encode.cpp` about 23404 to 23431;
  - `vir::member_root` (`src/vir/vir.cpp:1994`), which strips only `MemberAddr`;
  - the `check.cpp` backstop, `src/vir/check.cpp:3767` (`arith_form_in_chain`).
- **(a) A rejected form is accepted when a macro writes the source.**
  - Program: `#define PREV(p) (*((p) - 1))` then `struct Q t = PREV(p);` with `struct Q { int a[2]; int k; }`. Probes `c16`, `c16b`, `c19`, `c19b` and `c19e` (the last is a self-copy through `v[0] = *BACK(p)`).
  - Cause: `macro_expr` wraps the source in `ReportAt` (`encode.cpp:12674`), and the guard's loop stops there. `stable()` then hoists the `ReportAt` root into a `copy_base` local, so `check.cpp` sees `MemberAddr(Local copy_base)` and passes it.
  - Verification is right: the wrong twins `c16c`, `c19c` and `c19f` fail.
  - The lint refuses the Viper: "`t__11` is bound to `loc(member(v_copy_base__3,0), 0)` … neither `GB_g()` … nor `member(<chain>, k)` over the canonical chain".
- **(b) An ordinary pointer local is outside the rule.**
  - Program: `struct Q *r = p - 1; struct Q t = *r;` (`c20`). It verifies, its twin `c20b` fails, and the lint refuses it (`v_r__2 := loc(block_of(v_p__1), offset_of(v_p__1) - 1)`).
  - The same class exists without Part A: `struct Q *p = &v[1]; struct Q *r = &p[-1]; struct Q t = *r;` (`c25`, `+ (-1)`) is also refused.
  - The lint is unchanged since b1344a78 (`git diff --stat b1344a78 refs/tmp/e2-j2 -- scripts/lint_viper.py` is empty). So (b)'s class predates Part A by inference; I did not run the base binary.
  - `c24` (`r = p + 1`) is lint clean.
- **Consequence:** item 2's ground, "no accepted shape may be one no test can hold", is not met. Verdicts are right (fail closed); a test holding either shape would fail `check.sh`'s lint.
- **Recommendation:** do not widen the encoder's rejection. A pointer's history is not visible at the copy. Either take lint-owner-3's option (b), the slot rule admitting `-` and a nested base, with its proofs, or amend the record to list these accepted shapes as unpinnable until S9. For (a) alone, the guard could look through `ReportAt` so that the rule as written is total.

**2. Should fix: e2-j2's `ptr_arith_global` pair fails four harness runs.**
- `void take(int *p) { (void)p; }` draws `lifetime` ("uses `p` after the object it points to may have ended") at `tests/memory/ptr_arith_global.c:38` and at `tests/memory/negative/ptr_arith_global_add_past_end.c:36`, in both modes.
- The row is right: the function evaluates a pointer whose liveness it does not hold. The test is wrong.
- The session worktree already has `void take(int *) { (void)0; }` in both files. The joined proof of this tree (report 11) needs that version.

**3. Should fix (invariant 2): no C pin for the widening on a row, member or scalar base.**
- Pinned: `ptr_arith_global.c` and `_add_past_end.c` cover `g + 2` and `g + 5` over a 1-D global, which is a named base with the bound row only.
- Not pinned: a folded row (`gm[0] + 4`, `gm[1] + 3`), a member (`gs.a + 3`) and a scalar (C++ `int *e = &g + 1;`). These take another path: read as a pointer value with null and liveness rows (`w01`'s `.vpr`, lines 65 to 67). Each has probe evidence only.
- Candidate pins:
  - `w01` (`out-of-bounds` L7) and `w03` (`permission` L8);
  - `w16` and `w17` (a positive and its twins);
  - `w12` and `w13` (C++);
  - `w10` and `w11`.
- **Warning for whoever writes them:** a file that declares an `int` array global and a structure global with an array member is refused by the lint whatever its code. Examples: `v01`, and `v08`, which has no pointer arithmetic: "the rows of `GB_ga__0` … no type witness entry names `GB_ga__0`" (the type witness of decision 0064 item 17). This predates Part A by inference (the lint and the Viper of globals are unchanged). Keep such pins in separate files, and send the lint gap to the lint owner (S9).
- The Add form of the copy rejection is pinned only in the session worktree (`ptr_arith_reject_copy_array_member.c` L28). e2-j2 pins L18, the Sub form.

**4. Note: message texts.**
- **"Beyond one past the end" for an offset before the start.** Examples: "forms `ga - 1` beyond one past the end of `ga`" (`w08`); `p - 1` (`g05`); `(&gm[1][0]) - 1` (`w09`); `p - 2` (`c19d`). The row is right; the words are wrong for a negative offset.
- **Folded initializers are spelled from the rebuilt expression, not as written.** `(&gm[0][0]) + 4` for `gm[0] + 4` (`w01`), `(&gs.a[0]) + 3` (`w11`), `(&g) + 2` (`w13`), `((&gm[0][0]) + 1) + 3` (`w25`). The call-argument form spells `gm[0] + 4` (`w02`).
- **`(<pointer>)->k` in a user message.** `c19d` L9: "reads `(<pointer>)->k` without owning it". The text is `stable()`'s hoist text, and a macro source reaches it. The path is older than Part A; this is invariant 7.
- **A wrong reason for a scalar.** C++'s file-scope `int *gp = &g + 1;` (`w21`) is refused with "the address of an array member of `g` …" although `g` is a scalar. This is `address_target`'s subobject branch, unchanged in this diff.
- **One-past reads without Flips P's clause.** They say "…: the object it points to may have ended" (`w03`, `w07`, `w10`, `w12`, `w14`, `w15`, `w27`, `r11`). Expected: Flips P (e2-il15) is not in e2-j2.

**5. Note: artefacts of composing the snapshot.** `scripts/run_tests.py` is mode 100644 in e2-j2; it is 100755 at b1344a78 and in the session worktree's index. `check.sh` calls it through `python3`, so this is harmless.

**6. Note: question 479's update arms are not determined on this tree.** Part B's gate is closed, so `m++` (`r05`) and `m += 1` (`r13`) stop at today's texts.

## Item by item
**1. The widening: holds.**
- **The constant's bytes would land inside owned memory, and cerastes does not use them.**
  - The IL (`--il_display` of `w01`): `int *q = gm[0] + 4;` folds to a `ck_address` of `gm` with `address.offset: 16`, which is `gm[1][1]` by bytes. Its `expr` is an `eok_padd`.
  - The Viper (`w01`, `.vpr` line 66) bounds against `len(block_of(loc(member(loc(block_of(gm),0),0),0)))`, row 0's member block of 3. No byte offset appears.
- **The blocking probes do not verify.** In both modes:
  - `w01` (`int *q = gm[0] + 4; return *q;`): `out-of-bounds` @ L7;
  - `w02` (`set(gm[0] + 4)`): `out-of-bounds` @ L13, with #170-D.
- **Crossing a row:**
  - `w03` (`gm[0] + 3` read, claiming `r == gm[1][0]`): `permission` @ L8;
  - `w04` (`set(gm[0] + 3)`): `permission`, "needs to own `*(gm[0] + 3)`";
  - `w09` (`gm[1] - 1`), `w25` (`(gm[0] + 1) + 3`) and `w26` (`&gm[0][2] + 2`): `out-of-bounds`;
  - `w33` (`q = gm[0] + 2; q + i`, `i ≤ 2`): `out-of-bounds` @ L8 and `permission` @ L9.
- **One dimension:**
  - `w05` (`ga + 4` formed, then `q - 1` read) verifies;
  - `w06` (`ga + 5`): `out-of-bounds` with #170-D;
  - `w07` (`ga + 4` read): `permission`;
  - `w08` (`ga - 1`): `out-of-bounds`.
- **Members and scalars:**
  - `w10` (`gs.a + 2` read) and `w14`/`w29` (`&gs.x + 1`, C and C++): `permission`;
  - `w11` (`gs.a + 3`): `out-of-bounds`;
  - `w15` (`&gp[0].y + 1` read): `permission`;
  - C++ `w12` (`&g + 1` read): `permission`; `w13` (`&g + 2`): `out-of-bounds`;
  - `w32` (C++ `int *e = &g + 1; return e == &h;`): `pointer-comparison` @ L7;
  - `w27` (a one-past read of a `static` local array): `permission`.
- **Values:**
  - `w16` (stores through `ga + 2`, `gm[1] + 2` and `gm[1] + 3 - 3`) verifies; its twins `w17` fail @ L10 and L18;
  - `v01` (`&ga[1] + 2`, `(ga + 1) + 2`, `&gs.a[1] + 1`, `&ga[3] - 2`) verifies; each twin `v02` to `v05` fails;
  - `v06` (`&ga[3] + 2`): `out-of-bounds`; `v07` (`&gs.a[1] + 2` read): `permission`;
  - `w28`: `set(ga + 2)` verifies, `f_bad` fails, and `set(ga + 4)` gives `permission` with "`*(ga + 4)`".
- **Still refused:**
  - global initializers (`w18`, `w19`, C++ `w21`) and a `static` local's initializer (`w20`), by `address_target`'s offset test;
  - a string literal (`w22`), `(int *)gm + 4` (`w23`) and `*(gm + 1) + 2` (`w24`);
  - `ga + 2` in a contract (`w31`) and in `CERASTES_CHECK` (`w30`), with item 7's text.
- **Read:** only the `padd`/`psubtract` case passes `pointer_arithmetic_position(true)` (`encode.cpp:19335`). The ordering (12949) and `pdiff` (19341) use `const_depth == 0`.

**2. The narrowing: holds.** Each of these is rejected at its line in both modes:
- `n01`: `ga + (&ga[3] - ga)`;
- `n02`: `&ga[&ga[1] < &ga[2]]`;
- `n03`: `ga + (int)(&ga[2] - &ga[0])`;
- `n04`: `ga + (ga + 1 < ga + 2)`.

**3. Row pointers: holds for every form reachable here (the update arms are note 6).**
- **The row-pointer text is reached by:**
  - `m + 1` compared (`r01`) and `m1 - m2` (`r03`);
  - an ordering of a local matrix's rows (`r07`);
  - `(m + 1)[0][1]` (`r14`), `&(m + 1)[0][1]` (`r15`) and `m + 1 == m2` (`r16`);
  - `(m + 1)[0][1]` over a local matrix (`r18`);
  - the folded constant `rowf(gm + 1, 1)` (`r19`).
- **Stopped by older rules:**
  - `*(m - 1)` (`r02`), `(*(gm + 1))[1]` (`r08`) and `Row *m` through a typedef (`r12`): the generic element rule;
  - `m1 < m2` (`r04`): record 0064 item 13;
  - `&(gm + 1)[0][1]` (`r17`): `unsupported_type`.
- **`m[i] + j` is built and bound to its row:**
  - `r09` verifies: `*(m[1] + 2)` with `r == m[1][2]`, over a row parameter and over a local;
  - `r10`: `out-of-bounds`, "whose second index may be outside `m[0]`";
  - `r11` (a local `m[0] + 3` read): `permission`.
- **The `check.cpp` backstop:** the `e2a_a2b_row_*` cases are among the 637 rejection cases (0 problems, reproduced). It is not reached from C.

**4. The copy rejection: holds as written for a direct source, but is not total (finding 1).**
- **Rejected at the C line with the encoder's text:**
  - `c01` (Sub, a declaration), `c02` (Add, an assignment);
  - `c13` (`w.q = *(p + 2)`), `c15` (`*(v + 1)` over a named array);
  - `c17` (a global destination), `c18` (`*(gv + 1)`);
  - `ra_t_arrmember_copy_sub_ok` and `_bad`.
- **Never reach the rule:** nested array leaves (`c03`, `c04`) stop at record 0064's element rule, and `(p + 1)[0]` (`c05`) and `*(&v[2] - 1)` (`c14`) stop at question 396's depth rule.
- **Built and correct, each with a failing twin:**
  - no array leaf (`c06`);
  - `p[-1]` (`c07`, and round A's `c3_copy_subscript_neg`);
  - a Sub destination (`c08`);
  - `ra_t_copy_sub_ok` and `ra_t_copy_sub_param_ok`;
  - a by-value argument `use(*(p - 1))` (`c09`) and `return *(p - 1);` (`c10`), a structure with an array member read by leaves; both are lint clean.
- **No exit 3.** `check.cpp`'s copy text appears in none of the 261 outputs.

**5. The gaps sub-step: holds.**
- **Sequencing:** `ra_q_seq_sub_local_bad` (L6), `ra_q_seq_row_sub_bad` (L6), `ra_q_seq_member_sub_direct_bad` (L7) and `g06` (a parameter, L7) are `unsequenced`; `ra_q_seq_sub_local_ok` verifies.
- **`copy_relation` from C:** `g07` verifies and is lint clean; its twins `g08`, `g09` and `g10` fail. `g07` covers:
  - `*(v + 1) = v[0]`;
  - the self-copy `*(v + 1) = v[1]`;
  - `*(p - 1) = p[-1]`.
- **Two-step destinations do not reach it from C.** `(v + 0) + 1` destinations (`g01` to `g03`) are refused by question 396's depth rule, which counts each form as an index step. The rule "a step is a dimension only over an array" is therefore exercised for two steps only by the VIR case `e2a_a2c_copy_destination_two_sums_one_element`, which passed.
- **Call argument:** `g04` (`set(p - 1)` writes `a[0]`); its `f_bad` fails.
- **Return:** `g05`: `return p - 1` is `out-of-bounds`; `return p + 1` is accepted.
- **`lb_chain`:** read only. It is unreachable; the refusals are in the self-test.

**6. The call's permission message: holds.**
- `m01`: `*(p + 2)` (L13), `p[2]` (L19), `*(ga + 2)` (L23).
- `m02`: `(p + 2)->x`.
- `w04`: `*(gm[0] + 3)`.
- Round A's `l_call_onepast_bad` gives `*(p + 2)`, `t2_struct_call_bad` gives `*(p + 3)`, and `x_call_text_sub` gives `p[2]`.
- "No older message changed" holds by reading only (`lower.cpp` about 9939 to 9950: the parenthesis needs an `ElemAddr` of form Add or Sub). I did not re-run the `.map` identity.

**7. Round A's two unrun probes: holds; neither verifies, in either mode.**
- **What each prints:**
  - `lifetime` @ L10, "uses the pointer after the object it points to may have ended", at `int *r = g();`;
  - `null-dereference` @ L11.
- **The L10 row does not single out a dangling pointer.** It is the general liveness row on an uncontracted pointer result: `assert (t__0 != null) ==> perm(lvloc(block_of(t__0)).lv) > none`.
- **The discriminating evidence is two more probes:**
  - `d03`, with `ensures owns(*r)`: "permission: returns `*r` without holding it" @ L7;
  - `d04`, with `ensures live(r)`: "returns `r` … without holding its liveness" @ L7, plus `permission` @ L12.
- A callee with no contract that returns `e - 1` is accepted, by design (item 2, trap 7).
- No positive control ran (a valid pointer result read by its caller).

**8. The must-fail map: ran in the lane.** 48 PASS and 2 FAIL over 28 files.
- **PASS in both modes:**
  - `add_after_free`, `add_bounds`, `add_null`, `add_param_past`;
  - `call_interior_wrong`, `copy_sub_wrong`, `deref_add_one_past`, `deref_one_past_pointer`;
  - `diff_two_objects`, `member_past_eq_other`, `operand_types_wrong`, `order_two_objects`;
  - `reject_copy_array_member`, `reject_folded`, `reject_pointee_add`, `reject_pure_arg`;
  - `reject_row_add`, `reject_shapes`, `seq_sub_bad`, `struct_elem_past_end`, `sub_before_start`.
- **PASS in their one mode:** `addr_of_deref_past.c` [c23], `global_past_eq_other.c` [c23], `reject_addr_of_deref.cpp`, `reject_int_minus_ptr.c` and `.cpp`, `reject_pointee.c` [c23].
- **FAIL:** `ptr_arith_global_add_past_end.c` [c23, c++20], an unexpected `lifetime` @ L36 (finding 2).
- **Positives:** 95 PASS and 2 FAIL (`ptr_arith_global.c` in both modes, `lifetime` @ L38). `lint_viper.py build/vpr` over that run: 31 files clean.

## Summary lists
- **A wrong program that verifies:** none.
- **An internal error:** none.
- **A rejected form that is accepted:** the macro-written copy source (finding 1a). It verifies correctly, and the lint refuses it.
- **An `internal` row a wrong program can reach:** none seen. I did not re-run round A's finding 3.

## Reproduced, and not reproduced
- **Reproduced:**
  - the VIR self-test, "3695 lowering / 637 rejection, 0 problems";
  - the 21 `e2a_a2c_*` cases: 21 passed;
  - the lint over the self-test output: clean, except a "no MANIFEST" line, since the directory was not made by the harness;
  - the lint unchanged since b1344a78;
  - the folded byte offset in the IL.
- **Not reproduced:**
  - `regen_vpr` and `vprdiff` byte identity;
  - `rejections.py`;
  - any mutation;
  - edg-backend-11 (absent);
  - S51's timing.

## What I did not read
- In `encode.cpp`: around line 2881, `index_address`, `is_array_decay_constant` and `decayed_array_variable`.
- `lb_chain`.
- Part B and the `doc/` changes.
- The bodies of the `selftest_cases40.inc` cases (names only).
- Record 0065 from item 6 on.

## Probe files
- **Mac copies:**
  - sources, `run.sh` and the lists `list0` to `list5`: `/private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/fc57f3f1-de7e-440e-a861-2a521fdcaeb5/scratchpad/roundA2/`;
  - outputs and harness logs: `/private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/fc57f3f1-de7e-440e-a861-2a521fdcaeb5/scratchpad/roundA2-out/`.
- **The scratchpad's `audit-A2/` directory is round A's**, a name clash. My files are only in `roundA2/`.
- **The lane:** `~/cerastes-e1e2/audit/build/audit-A2/` (sources) and `out/` (outputs, kept `.vpr` files, `negatives.log`, `positives.log`, `w01.il`).
