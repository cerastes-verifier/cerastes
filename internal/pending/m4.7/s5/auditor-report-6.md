# Audit N (M4.7 session 5): a predicate instance over the place `*n` (object 59695f2f, frozen n1f)

**Verdict: no wrong program verified. Blocking list: empty.** 4 should-fix, 9 notes. Read-only audit, 16:53Z to 17:35Z.

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7, S = W/build/m4.7/s5, P = /tmp/claude-1000/s/390942999864/scratchpad/audit-n.
Every run: `P/run.sh <file> <std>` = `S/tools/memrun timeout 300 S/frozen/n1f/cerastes verify <file> --std=<std>` under `S/n1f-wt/build/env.sh`. No-Silicon: `P/gen.sh` (the `silicon_timeout` hook).

## What ran [R]
- 232 probe programs of my own in C23 (28 verified, all of them correct programs; 135 with errors at rows; 69 refused), 206 of them in C++20 too (P/src/a .. t; a line marked `// WRONG` must be reported, `// OK-PROGRAM` must verify). **0 wrong programs verified.** Every C++20 verdict and line=category set equals C23's, but `c07` (`nodes(*&*n)`: accepted in C, refused in C++20, as the record says).
- 12 pre-registered files in both modes (24 runs): 8 positives verify (byref, filter, filter_ct, frame, measure_seq, passed_on, requires_only, ensures_only); keep_self_cell `permission` L62, clear_extra_null `leak` L71, filter_no_shorten `termination` L75, filter_ct_bad_implementer `function-type` L104: all as the index predicts.
- Regression: 380 existing tests (ptrptr, owns, old, result, cell, lemma, ghost, pure, call, block and a random sample of memory/, memory/negative/, annotations/, pred_*) in their first mode, k1 against n1f, no Silicon: 354 Viper files and maps byte-identical, 26 refusals with identical output.
- The Viper of 150 probe files: 85 calls of a method whose `requires` holds a place unit and 484 return snapshots, each with its separation row (on `lvloc`, after the cell's `perm == write` row, before the held row) (`P/scan.py`); no `inhale` or `assume` in any emitted file; `P(null)` only in `fold acc(P(null))`, never in a contract (no chain dummy in a predicate argument).
- `git diff 93c75ed0 59695f2f -- src`: no added `inhale`, `assume` or axiom. The object touches `src/` and two files of `internal/` only: no CMake, no `third_party/`, no test, no page.
- IL claims of `internal/il-inventory.md` re-run with `scripts/cerastes-fe.sh --il_display` (P/il/q.c, both modes): `*n` = `eok_indirect(enk_param_ref)`; `n[0]` = `eok_subscript`; `*(n + 0)` = `eok_indirect(eok_padd)`; `*&*n` folded in C23, kept as `indirect(address_of(indirect))` in C++20. Error 167 for another pointee type and for a dropped `const`; with `#pragma diag_suppress 167` the pragma is refused and the encoder's own exact-type refusal fires (P/src/k/k02).
- Lone-atom rows (il-analyst-f's table) on my own program (a29): at the create's call the atom rows and the lend, no separation and no instance row; at the destroy's return the atom rows, `*n == NULL`, `forperm x [P(x)] :: false`, no snapshot.

## Attack list, by the briefing's numbers (all [R] unless marked)
1. Vacuity: `check(1 == 0)` fails at entry, after fold and unfold (e08, e09), after each call, in callers with the cell in a global, an array element, a `static` local, a heap cell, a local structure (a20 to a26, i04), in `&s->head` of an unfolded `stack` (d31), in a block-atom and a member-atom caller (g05, g07), for a predicate that does not hold for null (d22), a predicate over `int *` (n04).
2. Liveness cells: self cell `permission` at the separation row (b53, d25, keep_self_cell); a two-node cycle fails at the held row (n01).
3. Which value: old list kept, two returns, store back, branch return, `goto`, `switch`, `break`, `return` inside a loop: `leak` each (a01 to a08, e01, s03, d01 to d03, d09 to d11); old value against current (b31 to b33, e24); stale pointers after a call (a27, a30, e07, e26).
4. Order and lists: 47 forms refused (P/src/c: order, guards, `reads`, twice, every lone-atom variant, second instance in each shape, getter before its instance, `cerastes_unfolding`, `pure`, bodiless).
5. Identification: `n[0]`, `*(n + 0)`, `**pp`, `*g`, a member, `cerastes_old(*n)`, a cast refused; `struct other **` and `const struct node **` error 167; `void **` `unsupported_type`; `struct node *const *` refused (`owns` of a `const` place); accepted and verified: `struct node **const n`, `struct node *n[]`, a typedef, parentheses; C++ `node *&` `unsupported_type`.
6. Keys: the place at parameter index 1 and 2 with and without a result binder (m01 to m06): rows name the right cell; a contract on a prototype binds by position, not by name (s06).
7. Null: second null unit, kept null unit in a destroy (a06, a07), no instance of null for a non-nullable predicate (d21, d23).
8. Calls: 15 argument forms refused (c60 to c74, t03, i06, o04); through a function pointer with an atom of its own (h01 to h08): a callback that owns the link makes the return fail.
9. Termination: same list, longer, equal length, mutual, tuple, sequence length (b40 to b45, i10, r01); a measure over `*n` when the body assigns `n` is refused (b44).
10. Item 14's leaners: ordinary loops (b10 to b17): a create in a loop is `leak` at the back edge, a destroy in a loop `permission`; predicate loops refused (f01 to f05); `free(n)`, `free(*n)` `invalid-free`; a `static` local and item 8's atoms: note 5.
11. Regressions: above.

## Should fix
1. **Forms that record item 13 does not name are accepted by the encoder and `check.cpp`, and the three layers disagree** (S/n1f-wt/src/backend/encode.cpp:13030-13057 and :12896, S/n1f-wt/src/vir/check.cpp:5088 and :5115: each list is judged alone, nothing compares the two lists' instances).
   - (a) a place over `*n` in the `requires` and over another parameter `*m` in the `ensures`: `c39` reaches Silicon; `e04` (`requires(owns(*n) && nodes(*n) && n == m)`, `ensures(owns(*m) && nodes(*m))`) verifies, callee and call, and only my false `check` after the call fails.
   - (b) a place pair in one list and a plain instance with no atom in the other: `l01` (`requires(owns(*n) && nodes(*n))`, `ensures(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(*n)))`) **verifies**; a43, a44, a45, l02, l07 reach Silicon and fail at rows.
   - (c) the pair in one list and no other list: l04, l05, l06 reach Silicon and fail at rows.
   - Soundness: no wrong verdict in these 12 programs [R]; sound by argument, since every unit is Viper's own and the cell that is taken is never given twice [I].
   - The lint in progress (W/scripts/lint_viper.py as of 17:08Z, not in the object) refuses the Viper of (a) ("has instances over 2 places") and of (b) ("an atom beside an instance over a place") [R].
   - By common.md a form the record does not name is refused: refuse (a) and (b) in `predicate_use` and `instance_rules` with pins, or write them into item 13 with a verify and a must-fail test each and teach the lint. (c) follows from "one clause list at a time"; one sentence would say so.
2. **The lint in progress refuses three shapes that are in the record and that n1f verifies** [R; lint state of 17:08Z, run with `python3 -B`, `CERASTES_JOBS=1`]:
   - a predicate that does not hold for null, at a call with `&v->m` (`d20`: "the nested instance of a declared predicate over its link leaf");
   - a predicate over `int *` with the place `int **n` (`n03`: `_PLACE_FIELD` is `v_ptr_struct_...` only);
   - a place function that reads a string literal (`t04`: the snapshot assignment stands between the holder's return rows and `label l_end`, which record 0075 item 10 (i)'s rule does not pass over; the plain-instance twin `q03` is clean).
   Not a defect of the object; it blocks the lint's gate as soon as a test has one of these shapes. Full list per probe: P/lint_probes.txt.
3. **Invariant 2: the separation row at a return has no must-fail test**, in the pre-registered set or in `selftest_cases85.inc` (the one case, `place_instance_self_cell`, is at a call). The index says no C program fails it; three do, with its text at the return: `e20` (P/src/e/e20_return_separation.c: `*n = m;` under a create contract: `lifetime` L86, `permission` L87 "promises `nodes(*n)` on return, but `*n` may point to the object that holds it", and the held row), `d11` L96, `h04` L91. The row never fails alone (the held row fails with it), so a mutant that drops it survives by verdict; the text can be pinned.
4. **The object carries no test and no page.** Invariants 2 and 8 hold only through what lands with it. Record item 13 says the conversion of a function with an instance is "probed": no pre-registered file is that test. Five programs of mine are: `b20` (create shape: `function-type: [leak]`), `b21` (plain result instance: `[leak]`), `b22`, `b23` (`[permission]`), `b24` (plain type: `[permission]`), all at the conversion's line, C23 and C++20.

## Notes
1. Item 13's parenthesis "(`function-type`, `permission`)" is `function-type: [leak]` for a function whose instance is in the `ensures` only (b20, b21).
2. Where the instance is simply not held, the separation row fails first and its text misleads ("`v->head` may point to the object that holds it"), followed by the held row: g11, b12, b22, d11, h04, e20.
3. The dispatcher's text reads "`nodes(*the argument)`" (b22, b23).
4. `b44` (a measure over `*n` in a function that assigns `n`) is refused with "an application of a `pure` function outside a `check` ...", which does not name the cause.
5. A function with an instance (place or plain) that has a `static` local, calls a function that has one, or calls through a function pointer in a unit with an escaped `static` local is refused by `check.cpp`'s text alone (check.cpp:5104, "an atom beside an instance in the contract of 'walk'", `unsupported_expression` at the function), which names no `static` local: f06, b59, p01, p05. Same on the base for a plain instance (k01, p02 on k1). Fail closed. So `nodes_filter(struct node **, int_predicate *)` is refused in any unit that has an exported function with a `static` local: a sentence for the page.
6. The create shape needs an initialized cell: `fill(&m->next, k1)` on a fresh node is `uninitialized` (e22). Fail closed; the record does not say it.
7. A `return` inside an ordinary loop of a place function always fails `permission` (d04), as for a plain instance.
8. Older than N1: the base lint refuses base Viper of a unit that has a getter and a global or a `static` local (`pg_nodes_count__0__wf`: "a `requires` that names the liveness cell ..."; q04, p03 with S/k1-wt's lint on k1's Viper).
9. `S/n1f-wt/scripts/__pycache__/rejections.cpython-314.pyc` is newer than my first script; I never ran `rejections.py`.

## Not reached, not determined
- Not run: the self-test (5137 and 1558 cases), the other 74 pre-registered files, `viper_mutate.py`, the lint suites, `check.sh`. The builders' figures for them are taken as reported.
- The lint diff (S/lint-owner-d/n1.diff, 921 lines): read in part (the place regexes, `place_rows_problem`, the start of `lint_place_lists`) and run over my probes; not audited as a whole, and it was still being edited.
- `owning` list node types beside a place: three no-Silicon probes only (o02 to o04: refused, o02 and o03 as on the base).
- C++ member functions, templates and lambdas with a place: not probed (M7).
- Should-fix 1's "sound by argument" is not a proof; what would settle it is the decision to refuse (a) and (b), or tests of each beside the record's sentence.

## Process
- My role forbids writing into the repository tree, so the probes are under P (tmpfs: copy what is to be kept) and I wrote no `S/auditor-report-6.md` and no state file; this text is also P/auditor-report-6.md.
- For some seconds six verifier runs were up (the tail of the pre-registered sample and the start of batch N), over my share of three; 44 GB stayed available, no run was killed or timed out.
- One command began with `cd /tmp &&` (no worktree). No process of mine is left.
