# Audit T, M4.7 session 6: a table as a function type's parameter (record 0076 item 21)

Snapshot 6509541d87 against 7dcd94e45d, binaries `frozen/t1` (hashes match its SHA256SUMS); "before" is `frozen/a1`. 2026-12-24 02:23Z to 02:40Z.
Probes in `audit-t/p/`, outputs in `audit-t/o/`, scripts `enc.sh` (encoder only) and `sil.sh` (Silicon). [R] = run or read by me, [I] = inferred.

## Verdict
**Sound as built; nothing blocking.** No wrong one-file program verified. The diff adds no inhale, assume or axiom. [R]
Open until the tests land: the snapshot has no C test of the new form (issue 1).

## Blocking
None.

## Should fix
1. **No C test of the encoder's half in the snapshot** (invariant 2; known, being written). Only the five VIR cases of `selftest_cases91.inc` cover the part, one of them must-fail. `src/backend/encode.cpp:27425`.
   Must-fail programs that gave the right error here and can be taken over:
   - recursion: `rec_table.c` (an implementer calls `t[0]`), `r2_foreign.c` (only K1's contract gives the table), `r3_onward.c` (through K2's own contract), `r8_const.c` (`const` table), `r6_decl_impl.c` (declared-only implementer);
   - contents: `c1_owns_forget.c` (a call under `owns_range` forgets the table: `null-dereference`), `c2_reads_write.c` (K1 gives `reads`, the implementer needs `owns`: `function-type:permission`), `t5_k2_requires.c` (K2's own `requires` at `t[0](x)`), `w3_quant_ens.c` (`function-type:postcondition`);
   - refused: `t3_arg_contract.c`, `t4_member_k1.c`, `w17_param_redecl.c`, `k1b_const_owns_only.c`.
2. **A function typedef declared twice with the same contract and tables of different K2 is accepted silently; the record says it is an error.** `internal/decisions/0076-function-pointers.md:302` ("A function typedef declared twice so is an error: item 12"). The front end reports #3607 only where the contracts differ (`d3`, `d4`); with equal contracts the first spelling is kept (`d7_same_b.c` verified).
   Can a wrong program verify through it? **In one file, none found:** every use reads the first K2, and a table, implementer or designator of the other is refused or fails its own check (`d1`, `d2`, `d6`, `d7_same_a`, `d8_same_c`, `d8_same_d`, `d9`).
   **In two files, yes:** `e1_unit_a.c` and `e1_unit_b.c` hold the two declarations in opposite order. Each verifies, gcc 15.2 links them with no warning, and `go()` returns -1 where unit a's `check(r >= 0)` was proved.
   It is not a new kind of hole: unit b verifies with only its own declaration too (`e2_unit_b.c`), so it is the limit of trusting another file's contract, as question 744. Correct the sentence and state the limit for function typedefs.
3. **Stale sentences in record 0076:** "Not built" (line 408) still lists the `K **` parameter, and item 10's last point (near line 333) still says "not a function type's". The coder reported both.

### Older than Part T, but its tests will meet them
4. **A correct program ends in "cerastes bug"** (exit 3, fails closed). A caller that holds a `static` local's atom and lends a local array whose cells have another type than that local: Silicon's own precondition check of the call reports insufficient permission on the static's liveness cell.
   `i4_reads.c` is the shortest with a table through K1. Not Part T's: on `frozen/a1`, `i3_direct.c` (direct call with a table) and `i2_long_ok.c` (a `long` array through K1) fail the same way. An `int` array beside a `static int` does not (`s3_int.c`).
   I found no entry for it in `internal/handoff.md`, `questions.md` or `notes/` (a short grep). Cause not determined; the `int` variant differs by an extra "not the same object" assert before the call, which may supply the missing fact [I].
5. **Lint false alarm** (two reports) on a type contract that has a range atom and an `owns(*r)` output beside a handed-out `static int`: the clause `(!(loc(GB_where__s) == res)) ==> (none < out_0)`. `l4_tab_noT.c` with a table; the same two reports on `frozen/a1` with an `int` range (`l1_int_range.c`). A test of that shape will fail the lint.

## Notes
6. **The signature fallback has no probe because I see no way to reach it** [I, from `granted_objects`]: it needs a predicate instance or an atom over `void *`, and both are refused in such contracts. A `void *` parameter of a function type is refused (`xd_voidp.c`) [R]. An atom kind added later could reach it.
7. A K1 contract that takes `cerastes_live(x)` and does not give it back, beside a range atom, gets "returns without the permission ... (cerastes bug ...)" at the typedef. Same on `frozen/a1` with an `int` range (`u7_ok_int.c`). Fails closed.
8. The comment in `complete_fn_types` ("An implementer of a type takes and returns no function pointer by value, so no function without a body in a branch of a dispatcher does") no longer gives the whole reason: such an implementer can now take a table. The result holds, because K1's `requires` must give what the implementer's needs, so K1's own grants count K2 (`r6`, `r7` refused).
9. The refusal of `K2 ***` and of a `K2 **` result says "specification functions, predicates and ghost code take none", which does not describe a function type.

## The attacks of the briefing
| Attack | Result [R] |
|---|---|
| recursion through the table | refused in every form tried: by K1's grants, by an implementer's `t[0](x)`, through K2's own contract, a `const` table, a range of a variable count, a declared-only implementer (an atom under a real guard: the coder's probe, not rerun) |
| a table or callback inside a structure; types that lead to each other | refused: `r1_struct`, `r1b_slot`, `r4_mutual`, `r4b_mutual_elem`; a global table and a K2 result: `ra`, `rb` |
| `static` locals' atoms | a wrong `check` of a counter after a call through K1 fails, with a contract type and a plain type (`s1_static`, `s1_static_plain`); a `static` table given to K1 is an error (`s5`, `s6`) |
| rule (C) beside a table | another type refused (`w9b`); same type: the wrong `check` fails (`w9c`) |
| a table K1 does not grant (plain type) | reading it in the implementer is an error (`c9`) |
| `const` against mutable | `K2 **` and `K2 *const *` are one VIR type, so the front end is what keeps them apart: errors #144 and #167 in both modes, both directions (`k2` to `k5`); `owns` and `owns_range` over `const` cells refused (`k1b`, `k1c`) |
| K2 with a contract against plain K2 | refused at argument, assignment, `?:`, `==`, member, `typeof`, unnamed array parameter, nested function type, redeclared function, parameter and variable (`t1` to `t7`, `w16` to `w19`) |
| what stays refused | `K2`, `K2 *`, `K2 ***`, results, `K2 *const *const *`, rows, `[static N]`, `volatile`, `_Atomic`, `restrict`, `void *`, a structure by value with a cell, C++ references of every kind (`x*`, `y*`) |
| lent tables | the same table twice, too short, uninitialized: errors (`w7`, `c6`, `c8`, `c7`) |

C++ references matter because `check.cpp` no longer refuses the VIR shape `ptr(K2)`: the reader alone refuses them, and it does.

## Claims of the agents
Reproduced [R]:
- self-test 5176 lowering, 1586 rejection, 0 problems (`check.sh` at the snapshot has `VIR_CASES_MIN=5174`, a minimum, so it passes; raise it to 5176);
- the two flips: `fnptr_tab_reject_grant_type.c` is `function_pointer_recursion` at L34 and `fnptr_kconst_reject_fn_type_param.c` is accepted, both modes (encoder only);
- unchanged output, on a part: of the 987 `fnptr*.c` tests, c23, `a1` against `t1`, 738 have identical Viper (maps not compared), 247 the same refusal, and only the two flips differ;
- the refused forms and their texts, the K2 mismatches, `const` table to `K2 **` a front-end error.

Not reproduced: the full regeneration of 1645 runs with its maps, `rejections.py` over 5806 runs, c++20 output identity, Silicon on the second flip, `format.sh`. Not run: `run_tests.py`, `check.sh`, mutants of `table_parameter`.

## Runs
At most two at a time, all C/C++ verifier runs through `memrun`; Silicon in c23, three probes also in c++20. Verified, as they should: `c3`, `u4_string`, `u8_nolive`, `s4_direct`, `d7_same_b`, `e1_unit_a`, `e1_unit_b`, `e2_unit_b`. Vacuity: `check(false)` or a wrong `check` fails in the implementer and after the call (`v1`, `v2`, `w1`).
Lint over my 55 kept Viper files: 4 reports, all issue 5 (`w9_handed`, `w9c_handed`). A few first drafts of probes were refused for a reason of their own (a range atom over a member, an unowned global) and were rewritten or are not counted above.
No process of mine is running; nothing in the worktree outside `audit-t/` was written.
