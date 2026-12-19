# Audit L1L (M4.6 session 7): the lint's rule for question 657's snapshot form, one full round, 40 minutes

You are the soundness-auditor, read-only. **Never call the advisor tool or spawn the advisor agent.** Time box: 40
minutes from your start (`date -u`). **Machine share: 2** (`CERASTES_JOBS=1` for every lint run; Silicon only to show
an accepted escape verifies, under `setsid -w timeout 300`; never `scripts/run_tests.py`). Write your report to a
scratch file and hand back its path, the verdict (PASS, or BLOCKING with the list) and the blocking list.

**Why it matters.** The lint (record 0067) is the only check of the rows the encoder writes as trusted text; a
`Perm` local's snapshot decides how much permission a loop's automatic invariant carries. Decision 0038 item 9 forbade
any arithmetic in a snapshot for a stated reason (a havocked or computed amount could exceed `write` and make the body
vacuous). Question 657's fix (record 0075 item 9's paragraph "Amended in session 7 (question 657 ...)", decision 0038
item 9's amendment) now emits, for a formal's or the entry's place in a loop that carries a held group (a literal's or
a read-only global's), `kl := perm(lvloc(block_of(X)).lv) - ((lvloc(block_of(X)) == lvloc(G)) ? S : none)`, one term
per carried group, and the same for `kv`/`kd` with a cell-in-group condition. The lint's new rule must admit exactly
that and nothing else: **this is the session's first loosening of a lint rule**, so it gets a full round.

**Materials** (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s7`): the rule in a
private copy `$S/lint-owner-m3/tree3/scripts/` (run the lint from `$S/lint-owner-m3/tree3`), its diff
`$S/lint-owner-m3/phase3.diff` against the committed lint (`refs/tmp/m4.6-s7-mlint` = Commit 9's scripts); the
implementer's report `$S/lint-owner-m3-report-3.md`; the emitted text `$S/il-analyst-l1-report-2.md`; real output of the
final build `$S/frozen/l1b/`: the self-test `$S/il-analyst-l2/st/` (`mb_*` cases) and the regeneration
`$S/l1b/vpr/` (with the 52 tests of `$S/l1-tests.txt`); Audit L1's report `$S/auditor-l1-report-1.md`; Audit ML's
escapes `$S/auditor-ml/esc/`.

**Questions** (hand-write Viper from real `mb_*` and `heldgroup_loop_*`/`main_args_loop_*` files; an accepted escape
that Silicon then verifies wrongly is blocking):
1. The form where it may not stand: in a loop that carries no group; outside any loop; a snapshot assigned inside the
   loop; for a local, heap or global place; for a place whose method holds no group.
2. A wrong term: a block or share that is not one of the method's own groups (another method's, a `LIT_` the method
   does not hold, a share changed: `write / 2` for `write / 3`, `write`); a group twice; a term missing; the order
   swapped; the condition's `X` not the `perm`'s; `+` for `-`; a nested or extra arithmetic; the `kv`/`kd` condition
   loosened (offset bounds dropped).
3. The companions the report names (`_cap_local_ok`, the `blank_ok` change in the loop row rule, anything else the
   diff relaxes): can they admit anything else?
4. Audit ML's stray-clause escapes on a real program that has globals, literals and the entry together (re-read ML2 had
   no clean control for that case; the l1b regeneration has such programs with read-only blocks): every stray clause
   of `program_start` still refused.
5. Real output: does the rule refuse any file of the `mb_*` cases, the l1b regeneration, or the base corpora (sample)?
Report: the verdict, each blocking item with its Viper and runs, should-fix items, notes, what you did not get to.
