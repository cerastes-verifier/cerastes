# edg-backend-x3 report 2: Audit X2's over-refusals fixed in the walk: frozen/x6; (a), (b), (c), notes 3 and 6 done

2026-12-15 (about 10:45 to 11:15 New York). Nothing running; nothing committed; advisor not called. [R] = run this session.
Files changed since report 1: `src/backend/encode.cpp`, `internal/encoding.md` (the lemma bullet rewritten). src/vir, src/viper, src/driver, scripts, include: untouched. build/ = frozen/x6 (`cmp` equal; `sha256sum -c` OK): cerastes `0d775862...`, cerastes-fe `08a8471a...`, selftest `c69ccce5...` (unchanged), cerastes-fe.sh `8d3bf804...`. No rebuild without your word.

## What changed (encode.cpp, the walk of report 1)
| item | change |
|---|---|
| (a) `enk_field` | a leaf in `lemma_walk_expr` (it holds a field, no variable: the field operand of `eok_field` / `eok_points_to_field`) |
| (b) `eok_question` | new `lemma_walk_binding(n)`, used at both binding places (the object operand of a member call, the source of the header's copy constructor): it reads through the compiler-generated `eok_lvalue_adjust` / `eok_class_rvalue_adjust` (at most 4), counts the target variable there as the binding, and for an `eok_question` of exactly three operands walks the condition as an ordinary expression and each arm with `lemma_walk_binding` again (nested `?:` too). A `?:` anywhere else is walked as an ordinary expression, so an arm that is the target there still fails: the arms are bindings only because the conditional itself stands where a binding stands. A conditional with another operand count falls to the ordinary walk (fail). Tied positively: the IL of `b01` and `a13b` (`tree.py` listing in `edg-backend-x3/`): `eok_question`, 3 operands, arms plain `enk_variable`; the conditional is the object operand (under a compiler-generated `eok_lvalue_adjust`) or the copy source |
| (c) depth | `lemma_walk_depth` 64 -> 1000 (the reader's own bound); above it the walk fails closed |
| note 3 | binding (1) only for `seq_class_routine(callee) != none && != SeqMember::assign` (the read-only members) |
| note 6 | `LemmaUseWalk` records the first failing position and whether it is a reference to the target; `lemma_class_variable_excused(v, r, &where, &at_target)`; the sweep reports a class variable at that position (the use's line) with "the parameter "t" is used here in a way this version does not read: its address is taken, or the use is not the object of a member of cerastes::seq<T> or the source of its copy constructor ..." (or, if the stopping node is not a reference to the variable, "an expression of a kind this version does not read in a lemma whose parameter "t" the front end flags as address-taken ..."). No change for a non-class variable (decl position, old text). **Not exercised**: I could not build a program that reaches this text; the reader refuses every such program first (`p/s1.cpp`, `s2.cpp`: refused by `sizeof`/operator texts). It compiled and no existing test reaches it [I: the proof shows no rejection line changed]. |

## The audit's probes on x6 [R] (`frozen/x6/cerastes verify`)
Verify now (x5 refused): `c3_field_contract`, `c4_field_check`, `c6_field_code_nobind`, `e1_list_lemma_class_local`, `b01_cond_init`, `b03b_cond_lemma_arg_lv`, `a13b_cond_obj`, `b02_cond_check`, `g6_depth` (70 terms); `g6b_depth20` still verifies.
**`g10_list_step` no longer reports the false "address" refusal, but does NOT verify, and that is not the walk's:** it reports `g10_list_step.cpp:23: error: fold: folds nodes(n) while nodes_count(n->next) < 2147483647 may not hold` (L16 note), a real incompleteness of that lemma (it lacks the `nodes_count(...) < INT_MAX` fact). Its C spelling gives the same error: `edg-backend-x3/p/g10_c.cpp` and `g10_c2.c` (the same text with `cerastes_seq(int)` for `S`), both exit 1 with that message. `e1_list_lemma_class_local` (the real `tests/memory/lemma_nodes_count_values.c` shape) verifies.
My own probes (`edg-backend-x3/p/q1..q7.cpp`): `S w = c ? t : u` with `t.size()==1`, `u.size()==2`: `w == t`, `w.size() == 1`, `x == u` (for `t.size()==2 ? t : u`) verify (q1); `w == u` fails with check at its line (q2); `(c ? t : u).size() == 2` in a `check` fails (q3); `&t : &u` and `const S& r = c ? t : u` refused by the reader (q4, q5); arms that are temporaries (`c ? t : S(5)`) verify (q6); a nested `?:` whose result is wrong fails (q7). The one-sided check is right in both directions, so the arms are read as the selected value, not just let through.

## Proof (`proof.sh x6`, logs `edg-backend-x2/x6-*.log`, outputs `build/m4.5f3/s6/x6/`; the tree now has no bad header: `--check-headers` 9378 of 9378 ok)
| check | vs the Q1 commit (q1x) | vs x5 |
|---|---|---|
| regen_vpr | 10731 expected, written, 0 missing | |
| vprdiff | 10605 in both: **10605 identical, 0 differences**; 126 only new | 10710 in both: **10710 identical, 0 differences**; 21 only new (tests added since x5) |
| VIR self-test | 4441 + 1162, 0 problems; directory identical | identical |
| rejections (3935 runs) | **0 MISMATCH**, 0 bad header; 25 added tests, none changed or removed | `diff x5/rejections.txt x6/rejections.txt`: only 3 added lines of 2 new tests (`seq_class_lemma_reject_address.cpp` L11, L14 `cerastes-sequence`; `seq_class_reject_lemma_local_no_initializer.cpp` L13 `cerastes-ghost`) |
| rejtexts (3935) | the same 4 files (`seq_macro_define_{ghost,lemma}.c`, both modes) | **0 text differences**; 2 only-new (those tests) |
| cmpwalk | 3 files differ (as x3 to x5) | |
| `format.sh --check` | 124 files conform | |
**Newly accepted outputs (x5 -> x6): none in the repository's tests** (every existing and new test's Viper and map identical). The only programs whose outcome changed are the audit's probes above.

## The 114 class tests, run directly as the auditor did [R]
`edg-backend-x3/trun6.sh x6` (the auditor's `tests_all.txt`, 3 at a time, with the x6 binary, `--keep-vpr`), outputs `edg-backend-x3/tout-x6/`, `tvpr-x6/`; compared with the auditor's x5 outputs (`audit-x2/tout`, `tvpr`): 114 of 114 outputs identical (one differs only in how EDG prints the header path, relative from my cwd and absolute from the audit's: `seq_class_reject_null_constants.cpp`); 90 .vpr identical; 5 `.vpr.map` files differ in line numbers only (`seq_class_{count_types, integer_types, lemma_inductive, lemma_locals, shapes}.cpp`): the test-mutator deleted each file's `// twin:` header line since the audit snapshot (`diff` of the two worktrees' tests: `4d3` in each), shifting every source line by one; the `.vpr` of the same five are byte-identical. `tchk6.py` (the auditor's `tchk.py` on my outputs): 112 match, 2 mismatch, the same two the auditor read by eye (`seq_class_reject_null_constants.cpp`: EDG's own error numbers; `pred_seq_class_seq_sum_no_guard.cpp`: a duplicate expect line; its output is `conversion`, `overflow` at L34 as expected).

## Not done
- No test pins (a), (b), (c) or note 3: tests are the test-mutator's (candidates: `p/c4_field_check.cpp`, `p/b01_cond_init.cpp` with `q1.cpp`/`q2.cpp` as the pair, `p/g6_depth.cpp`). No program only the walk refuses is known to me (the reader refuses every address form first), so no must-fail test of the walk's own refusal text exists.
- Records and the page (record 0074 item 12, `[#seq-class]`) are the orchestrator's; `internal/encoding.md` is updated.
- No process of mine is running. Scratch: `build/m4.5f3/s6/edg-backend-x3/` (probes `p/`, `trun6.sh`, `tchk6.py`, `tree.py`, `tout-x6/`, `tvpr-x6/`).
