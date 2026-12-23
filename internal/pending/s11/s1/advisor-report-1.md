# Advisor report 1 (S11 session 1): checkpoint before Commit R

**Proceed after the changes** (wording in the amendment, the report copied into the tree, one test pair added to
Part A). 5 questions settled, 0 the owner's. Nothing found that lets a wrong program verify.
W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11, S = W/build/s11/s1, L = W/src/vir/lower.cpp.

## Findings (S/record/amend-0065.md unless said)

1. **Blocking for Commit R.** The record cites `internal/pending/s11/s1/il-analyst-report-1.md` as its site table;
   the path does not exist (the report is only in S/, which git ignores, and Audit A's worktree will not have it).
   T-A row 1 wants "the site and its line kind in the record". Copy the report there in Commit R.
2. **Should fix.** 19a, "the guards read entry ghosts only": false for an owner the loop writes. L:26479-26484 puts
   `!cur` (the owner's current value) in `owner_bg`, which enters `gv` at L:26559 (record 0054 item 3). The proof does
   not need the clause. Write: "the guards read the entry ghosts and, for an owner the loop writes, record 0054 item
   3's current-value term". (The plan's §2 has the same words.)
3. **Should fix.** Read-chain bullet, "where the token is held, everything is as before this amendment, but for the
   next point": more than shown. The kind-2 conjunct `R != B` on a later place is unconditional (L:26527-26546), not
   under `!tk_B`. It is fail closed (a guard only gains a conjunct). Write: "the cell place and its arms are off; what
   is left there is the conjunct on later places (kind 2) and the next point".
4. **Should fix.** 19c dropped the plan's "with the shapes tried" and now says "no program reaches it". T-C is not
   finished and one shape (an array part of a global structure) crashes on the base (question 5). Restore the words;
   add one sentence with the fix's form and condition (T-C row 2), or the record needs a second amendment before that
   code (invariant 6).
5. **Should fix.** "No line of such a program is removed or moved", "self-test cases pin it": predictions before
   code, two of them resting on the il-analyst's [I] (report §2.4, and L:29562 for vlibc). Word them as what the
   build is held to (V-A, proved by vprdiff and classify_va.py; "As built" confirms).
6. **Should fix.** "No slot is held twice" omits the state the brief names. Add: "Where the token is held and `gt`
   is false, both places of B are off, as before this amendment: the block is the carrier's whose guard turned `gt`
   off (an owner, an earlier root); if none holds the cell the loop loses it (fail closed)."
7. **Blocking for Commit 1, not R (invariant 2).** The flag clause in an array unit is a code change with an
   outcome, and no pre-registered test covers it (S/test-mutator-state.md, plan Part A's list; the s11a case is a
   text check; Part U's copies are never committed). Add the pair: S/il-analyst/p/handoff_unit.c as a positive, and
   `tests/memory/negative/owning_loop_handoff_read_uninit.c` plus the array function as its twin. Name them in the
   bullet. The evidence today is hand-edited Viper only. Kind 5 wants the same (Audit A's written-site program and
   its false check, committed).
8. **Note.** Record 0065 line 981 (T7's sentence) gets a pointer to the amendment, as 0047 item 10 does.
9. **Note.** Commit R is staged by path: the tree holds Commit 1's `doc/modules/ROOT/pages/memory.adoc` edit and 24
   untracked tests.
10. **Note (T-L; the sampling answer was given without the advisor, S/orchestrator-state.md 22:28).** The sample
   is inside T-L row 2 for guards of invariants. It does not cover one line: a framing disjunct wider than its value
   arm lets the chain yield `inv_dummy`, the constant 0 (L:6504-6512), and a false user invariant about 0 would
   prove. On the first regeneration the battery takes drop-tk and flip-tk on the framing disjunct alone, the value
   arm alone and the flag arm alone, each judged by a run against `heap_array_loop_cell_invariant_read_wrong.c`, not
   by the argument. For Part B every mutant of the leak row's exemption is run, none sampled.
11. **Note.** 19b's premise (every place of O is off where O is null) is T-B's to confirm per site before Part B's
   code; `add_token` (L:26216) and the heap place (L:26584-26593) agree with it. The text may say so.

## Questions

1. **Fails closed. Settled: (a).** `flag_follows` loses its early return: the clause is record 0054 item 3 (e)'s,
   unchanged, emitted only as a loop invariant (L:32347, `auto_invariant`) and a back-edge assert (L:32634,
   `emit_assert`), for full unkeyed owners whose invariant states `offset_of == 0` and `len == 1` (L:32316-32320),
   with the user row at L:32488. *Why:* two callers only (grep); `array_allocated` is true for integer types only
   (L:2904-2908), so only the new cell places gain the clause and no program without a `tk_h` ghost changes; the
   clause never used the place's guard (L:32413-32421), so "not under `!tk`" is the no-array form; the four runs are
   on disk (S/il-analyst/p/handoff_unit.log, .cell.slog, .clause.slog, vac.slog). T7 itself said the return "can only
   add a false alarm" (0065:981). A proved invariant can add an error, never remove one wrongly. *Alternative:* (b)
   keeps a known false alarm that Part U then reports and T-A fixes the same way. *Agrees:* yes; finding 7 added.
2. **Fails closed. Settled: (a).** The rows of a written `owns_block` site or written array part against the cell
   place are T-A row 1 (L:31385-31391, 31531-31541, unchanged; rendered as `auto_invariant` and
   `emit_ending_assert`), not the stop row; the record names them as kind 5. *Why:* the plan's §2 lists "the written
   sites' rows" among the readers and T-A's known sites include 31389 and 31531; V-A binds to "a kind table T-A
   lists"; a no-array unit has the line today (S/il-analyst/p/written.base.vpr:262). classify_va.py reports kind 5
   apart; a kind-5 line in any of the 38 programs or the 30 base self-test cases comes back here before Commit 1.
   *Alternative:* (b) asks the owner about lines no suite program has. *Agrees:* yes.
3. **Fails closed. Settled: as written.** Conjunct 2 enters the value arm, the flag arm and the framing disjunct
   alike through `Place::wg`. *Why:* arm and framing disjunct are one expression (`inv_place_disjunct`, L:7108-7115,
   used at L:7076 and L:7217), so framing cannot pass while the chain yields the dummy; the flag chain falls to
   `false`. Arm on with `acc` off (conjunct 3 or 4 false): the arm reads the same heap term, which another place
   frames or Silicon refuses. `acc` on with arm off needs `kv == none` or `q != B`: nothing held, or not the read.
   Neither matters for soundness; it is the relation of a no-array unit, whose arm has no guard. *Alternative:* no
   `!tk` leaves two arms on one read and a worse message. *Agrees:* yes; see finding 10.
4. **No soundness content. Settled: accept.** At L:28757 the condition is the base's (a `whole` place compared as
   suffix "", so `int *` against `char *` keeps its line; S/il-analyst/p/two_types.base.vpr:121) or the new suffixes
   equal; the new splits against non-whole parts stand after the part and holder splits. The proof is vprdiff with
   classify_va.py; a base line removed or moved is the plan's stop. *Alternative:* let the line go, which breaks V-A
   and is the owner's. *Agrees:* yes.
5. **Fails closed (exit 3; a crash, no verdict). Settled: not fixed in S11.** One line each in
   `internal/notes/m4.8.md` (plan.md row M4.8 takes "the internal errors and false alarms" of that file), each naming
   a reproducer copied to `internal/pending/s11/s1/` (S/ is not tracked); the owner told at the close, soundness
   first, the crash called a crash. T-C lists the global structure's array part as a shape not run. *Alternative:* a
   fix here changes units without an array, a plan stop. *Agrees:* yes, with the reproducers committed.

**19a, "no slot is held twice":** nothing wrong. Own range place: `gt && tk` against `!tk` (L:26629). Another root's:
conjunct 4, and conjunct 2 implies it because every `tk_` ghost is assigned in `heap_entry_`, which holds only
assignments (L:26291, 26459, 26481, 26627, 26648). The backstop holds: the invariants are exhaled at the entry with
entry amounts. Missing: finding 6. Overclaims: findings 2 to 5.

## Checked
Read: the amendment; plan §1, §2, T-A to T-L, Part A, Part U, §8; the il-analyst and lint-owner reports; the state
log; L at the lines cited; record 0065 item 19 and its as-built text; `internal/questions.md` lines 31-43; handoff
§4; the probe logs and Viper named above; S/lists (38, 30). Taken from the brief or the reports unverified: T-A's
other rows ("unchanged" sites, the il-analyst's grep); that no V-A program has a written site; the cold read; records
0047, 0054, 0060 and 0064 beyond what the code comments quote; the two base defects (I read `lit_heap.log` only).

## Needs
Nothing for Commit R. At the proofs: the first regeneration's kind-4 lines for finding 10.
