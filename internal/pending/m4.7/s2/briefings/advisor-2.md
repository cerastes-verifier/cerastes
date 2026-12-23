# Advisor call 2 (M4.7 session 2): one design question before Part X's code

Session: M4.7 session 2. Kind of call: a question of soundness that Part X (Commit 2) needs before its first line of code;
it does not block Commit 1 (whose checkpoint is a call of its own, soon). W =
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7, S = $W/build/m4.7/s2. Plan: $W/.claude/plans/
m4-7-function-pointers.md §4 "Part X". Record: $W/internal/decisions/0076-function-pointers.md item 8 and "Not built" ("An
`owning` `static` local"). State log: $S/orchestrator-state.md. Your report: $S/advisor-report-2.md as well as handing it back.

## Where things stand
Audit A found no wrong program that verifies (507 programs, 703 runs; $S/auditor-report-1.md); its one blocking finding (F1, a
refusal with an internal text) and two lint findings are being fixed. The regeneration: 12,696 existing files identical,
0 differences ($S/a1/logs/vprdiff.log). It is hour 2.2; Commit 1 is expected by about hour 3.5, so your gates for Part X
(your report 1, Q2) look met; Merge M is not possible yet (session 10's full check is still running).

## Q. The tie rows of record 0054 and the implicit atoms of an `owning` `static` local on a method without a body

**Fail closed today; the question is whether the rule can be lifted for these atoms without becoming unsound.** Facts:
- Record 0054 (`$W/internal/decisions/0054-block-sites-through-memory-owners-in-memory.md` lines 86 to 115, "Bodiless
  contracts"): in a function without a body, each `ensures` block site that loads or rests on a global must say that it
  names the block its `requires` partner took, because nothing checks such a contract and a contract that also ties the
  place to the caller's pointer (`*pp == q`) would give a second token for one block (its audit B1, a double free that
  verified). Code: `$W/src/vir/lower.cpp`, "Decision 0054 item 2 (audit B1 …", about 36120 to 36200.
- Record 0076 item 8 puts the implicit atoms of the escaped functions' `static` locals on `fnptr_ext_<k>` (built) and, in
  Part X, on every declared-only function. For an `owning` `static` local (or a structure with an owning member) the
  atom brings the block (the deep clause `s == NULL || owns_block(s)`), and its `f__wf` draws the tie row, which cannot
  hold: the whole point is that the value may have changed.
- Commit 1 refuses the combination for `fnptr_ext_<k>` with a clear text ($S/edg-backend-b-report-2.md). **Part X cannot do
  the same for declared-only functions:** units without any function pointer that verify today would be rejected. By
  grep over the baseline's 12,696 files, one test has a declared-only function and a `static` local of an exported
  function: `tests/memory/negative/owning_field_cover_fresh_leak.c` (`static struct buf s` with an owning member; `expect:
  error leak @ L31`): with the tie row it would gain a second error (its `expect:` line is the owner's); without the row its line
  should hold (not run).
- The argument for skipping the tie, the partner's-guard row and the pairwise rows **for implicit atoms only**: the clause is
  not a promise a user wrote. It is an invariant of this unit: every method that can touch the local holds the atom and
  proves it at its return (the escaped functions have verified bodies), and `program_start` establishes it. A foreign
  function changes the local only by calling them, so when it returns, the local holds null or a block that nobody else
  owns. The implicit clause never equates the value with anything (no `s == q`), which is what B1 needed; a user cannot name the
  local in the function's contract. If the foreign function took a block from the caller (its `requires` says so) and a
  function of this unit stored it in the local, the caller gave it up at the call.

Options:
- (a) **Skip the three 0054 rows for clauses marked implicit** on a method without a body (`fnptr_ext_<k>` and declared-only
  functions); lift Commit 1's refusal in Part X (its pins `fnptr_static_owning_*` flip inside the row, written this session);
  record 0054 gets an "amended by 0076 item 8" line with the argument; a self-test case that a USER's clause of the same
  shape still draws them; Audit X attacks it (a double free, a leak, a use of a freed block through a declared-only
  function that calls back, two owning `static` locals, a structure with two owning members, a user's `ensures` on the
  same declared-only function that hands over a fresh block).
- (b) Refuse in both places: units that verify today become rejected (one test of the suite; unknown user programs).
- (c) Put on a declared-only function only the atoms without a block, and state the rest as a limit: 717's hole stays for
  `owning` `static` locals (a wrong program verifies): not acceptable in my view.
**Recommended: (a).** If you see a hole in the argument, (b) with the owner asked about the test.
