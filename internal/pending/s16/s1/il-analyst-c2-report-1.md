# il-analyst-c2, report 1 (S16 session 1, lane C, phase 2)

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16, S = $W/build/s16/s1, A = $S/il-analyst-c2.

## 0. Outcome
- [R] C1, C2 and the added "the function's `ensures` gives the place back" condition are built in $S/lane-c and frozen in $S/frozen/c1 (cerastes f76e5f10..).
- [R] **The narrowed rule still breaks correct programs on paths that do not return** (section 4). Not built; a decision for you.
- Regeneration (A/regen, A/regen.log): 12866 expected, 12866 written; 0 of the 25660 base files differ; 72 new files, all `heldgroup_pred_*`/`heldgroup_alias_*`.
- The T-C2, T-C1 and form probes that ran on the build before the promise condition were re-emitted with frozen/c1 (A/final): T-C2 and T-C1 Viper identical; forms `p`, local, loop = pre668 text;
  `&s->a`, struct pointer, `reads(p[1])`, `reads_range` = base text.

## 1. The diff (git -C $S/lane-c diff --ignore-submodules=all)
- src/vir/lower.cpp: `Fn::equated` (multiset<const Var*>); helpers beside `formal_param_of_place`: `gives_back_reads`, `past_reports`, `bare_param_var`, `group_rooted`, `equated_by`, `equated_in_then`, class `Equated`
  (scope guard); `older_text` lambda + 3 lines at the end of `own_param`; 2 lines in `stmt()`'s `If` case. `own_live_perm`, `own_cell_perm`, both `E m {...}` lines: untouched.
- src/viper/selftest_cases79.inc (new, `git add -N`): 12 cases `s16c_*`; 2 lines in selftest.cpp.

## 2. The test as built (where it differs from the record's words: please amend 0075 item 9)
Common to both: `reads` cell site; argument a **bare** parameter or its bare local copy; `gives_back_reads(k)`: at least one direct `reads` cell atom on `*k` in `requires`, each unguarded with an unguarded partner
(same `amount`) on the same place in `ensures`. "At least one" is mine: without it the condition is vacuously true for a caller holding by `reads_range` or `owns`, and a correct non-promising caller breaks.
Two `requires` atoms and one `ensures` atom do not qualify.
- C2: the variable is in `fn_.equated`.
- C1: `!out_.predicates.empty()`, pointee not a structure, a held group of the cell's field, no `owns`/`owns_range` atom on the place.
Differences: (a) C1 is narrowed to a bare argument and a non-structure pointee (section 3); (b) a call in a loop is NOT excluded (section 3); (c) the "at least one" above.

## 3. Argument forms of C1 ([R] A/forms, A/fs/{mine,base}; c23; literal and `static const char K[4]` groups; measured on the build before the promise condition, whose programs all promise)
| form | correct: base / C1 | keeping: base / C1 | decision |
|---|---|---|---|
| `p` | verified / verified | exit 3 (internal check + permission) / exit 1 permission | keep older text |
| `t = p; get(t)` | verified / verified | exit 3 / exit 1 | keep older text |
| `&s->a`, caller `reads(*s)` | verified / verified | exit 1 "returns without ... `*s`" / the same | no gain: own amount (bare only) |
| struct pointer `gets(s)`, `reads(*s)` | verified / verified | exit 1 / the same (lit group only) | no gain: own amount (pointee) |
| `&s->a`, caller `reads(s->a)` | not run | not run | never C1 (atom has a path; Viper = base) |
| `p + 1` | `reads(*p) && reads(p[1])` rejected (M4.8, 0060 item 1); `reads(p[1])` alone is no cell atom (Viper = base) | | cannot take C1 |
| row `m[0]` | `reads(m[0][0])` rejected (M8); `reads_range(m,1)`: Viper = base | | cannot take C1 |
| call in a loop that goes on | verified / verified | exit 3 loop invariant / the same | unchanged, listed in the record |
| call in a loop that returns | verified / verified | exit 3 / exit 1 permission | **why loops are not excluded** |
The briefing says narrow for a form whose keeping twin does not improve: for loops one sub-shape improves, so I did not add a loop test. `loop_stack_.empty()` is the one-line test if you want it.

## 4. Correct programs the rule still breaks ([R] A/adv/*.c, A/advout/{base,mine}; c23)
The premise "a keeping callee is wrong" holds only on paths that return. `keepr(p)` keeps, then something needs a group's share, then `abort()`:
| probe | rule | shape | base / built |
|---|---|---|---|
| n1_c1_abort_holder | C1 | keepr(p); other() (holds a literal); abort() | verified / exit 3 (precondition of `other`) |
| n6_c1_two_lits | C1 | the same with two literals | verified / exit 3 |
| n7_c1_guarded_callee | C1 | callee gives back under `c != 0`; `c == 0` path: other(); abort() | verified / exit 3 |
| n8_c2_abort_loop | C2 | keepr(p); a loop reading `q[0]`; abort() | verified / exit 3 (also an unexplained `not.wellformed`: the loop's snapshot of `p` goes negative) |
| n2 (C2 + holder call), n3 (abort only) | | | verified / verified |
| n4 (C1 + loop + abort), n5 (second alias, `p == q`) | | | base already rejects (exit 3); n5 improves to permission |
Recursion and endless loops need a measure, so non-return comes only from a `noreturn` callee or a callee with `ensures(false)` [I].
Options: (1) add "the body calls no `noreturn` function" to both (positive walk; leaves `ensures(false)` declarations, a smaller listed hole); (2) list it (fail closed, contrived: keeping callee + later group use + abort).
Recommendation: (1), since it is a correct program verified today going to an internal check, and abort after a lend is ordinary code.

## 5. Proofs
- Build under build.lock: clean. `scripts/format.sh --check`: 142 files conform.
- Self-test: 4850 lowering cases (4838 + 12), 1418 rejection cases, 0 problems; against $S/base/st no common file differs, only `s16c_*` new.
- 12 `s16c` cases through Silicon (run_tests): 12 passed.
- test-mutator-c's 18 files (heldgroup_pred_*, heldgroup_alias_*, both modes + native): 76 passed, the correct keepers and their vacuity twins included.
- T-C2's probes (A/out; on the build before the promise condition; all their callers promise): every correct one verified; `_keep` of the built shapes report permission alone (exit 1) except e_loop_keep (exit 3, as before);
  b_or, f_join, c_neg, d_early, n_while, o_ternary, k_check_global: Viper byte-identical to base.
- T-C1's probes: of 45, only r3reads (4), x_twice_ok, x_twolit (2) differ from base (no-Silicon); r3reads text = pre668; Silicon: all correct verified, all keeping one permission (c23; r3reads also c++20).
- Regeneration (A/regen, A/regen.log): 12866 expected, 12866 written; 0 of the 25660 base files differ; 72 new files, all `heldgroup_pred_*`/`heldgroup_alias_*`.
- The T-C2, T-C1 and form probes that ran on the build before the promise condition were re-emitted with frozen/c1 (A/final): T-C2 and T-C1 Viper identical; forms `p`, local, loop = pre668 text;
  `&s->a`, struct pointer, `reads(p[1])`, `reads_range` = base text.

## 6. For the auditor, attack first
1. Section 4's class, and any other way `f` does not return (a callee with `ensures(false)`, `_Noreturn` `f` itself).
2. `gives_back_reads`: the partner is matched by `atom->amount == j`; a shape where the ensures atom is unguarded but never obliges (none found).
3. `group_rooted`: the global decay is matched as `ElemAddr(GlobalAddr(read-only array), Const "0", Subscript)`, so a written `&K[0]` is accepted too (same address).
4. `equated_in_then`: the label test (`exits_of`); a goto INTO the branch is already refused by decision 0012.
5. M4.7 changed code near 2705, 13788 and the `If` case on its branch; not checked (Merge M).

## 7. Processes
No process of mine is running. Runs: one Silicon run at a time under lane-c.slot; the regeneration at -j 2. No Silicon batch above 40.
