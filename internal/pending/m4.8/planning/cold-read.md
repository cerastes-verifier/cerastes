# Cold read of the plan's first text (Opus, read-only)

Kept from the planning of M4.8 (2026-12-29); the agent's final report, unedited. Lines are of `6a648313a2`; nothing was built or run.

**Verdict: proceed after the changes.** Five blocking findings, all repairable in the text. I found no rule text that would let a wrong program verify. The harm is right programs ending in exit 3, and proofs that cannot be made as written. This call said to write no file, so this answer is the only copy.

## Blocking

**B1. S20 rules A and C: a named root is not the only way to reach a cell.**
- *Plan:* "A target with a named root reaches the places of that root…"; "root (a named local or global…)".
- *Evidence:* A function may hold a global only through a pointer. `owns(*p) && p == &g` is an accepted contract (`tests/memory/init_global_row.c` 17).
  - `note_global_member_write` (32285-32330) goes field-wide in exactly that case, and its comment says why.
  - `range_places` 32253 says "the range may be that global's cell".
- *Consequence:* With `owns(*q)`, `q == &gs.x` and a loop storing `gs.x = i`, rule A keeps `*q`. The automatic invariant then fails: exit 3 on a right program, or a regression.
- *Instead:* Limit A and C to automatic locals. For a global or `static`, use the narrow reach only where `holds_global_leaf` is true; otherwise also reach every pointer-held place and range of that field. Add this twin to T-R and Audit V.

**B2. S20 rule B misses places that have no member path.**
- *Plan:* "reaches every place… of that structure type at that innermost member step".
- *Evidence:* The place of an `int *q` parameter, or of a range over `int`, has no member step, yet it can be the cell `p->x`. Example: hold `owns(*q)`, test `q == &p->x`, then store `p->x` in the loop. Today the match is by field suffix (33751, 32254), so that place is reached. (I inferred this program; it was not run.)
- *Instead:* B reaches places at that member step **and** every place of the field whose receiver is a bare pointer value (scalar parameter, scalar range). Only places known to be another member are spared.

**B3. S20's proof cannot be made as described.**
- *Plan:* "Each gains kept-value conjuncts and nothing else: the inverse tool removes exactly the conjuncts `… == old[lh_k](…)`".
- *Evidence:* That holds for array and range places (36212, 36265). A scalar place always has the conjunct, written against a snapshot local (`v == vs`). `reach` only changes its guard, from `none < kv && kv < write` to `kv > none` (36078-36090).
- *Instead:* Name two shapes, an added `old[lh_k]` conjunct and a widened guard on the `vs` conjunct. `unkeep.py` must invert both.

**B4. Part P leaves positions undefined, and its column cannot carry polarity.**
- *Undefined:* a positive ordering under `||`, `==>` or a `?:` arm; one in a `?:` condition or an operand of `==` (both polarities); one in a `pure` body, ghost statement or lemma. The last two set `annot_` (28309, 28335, 41206), so they reach `ptr_order_statement`.
- *Plumbing:* `ptr_order_statement` (8825) receives no polarity. `neg_clause_` is set only at 42909 and 43433. Passing polarity down would edit `binary`'s `||` and `do_once` (S19), and `loop()` (S20, S21).
- *Instead, the rule:*
  - In a contract or invariant, an ordering keeps today's meaning if every step above it is `&&`, `||`, `==>` or a `?:` arm.
  - Under a negation, in a condition, or as an operand of `==`/`!=`, it has C's order.
  - In a `check`, ghost statement or lemma, C's order.
  - State `pure` bodies explicitly.
- *Instead, the mechanism:* one pre-pass over the function's clauses fills a `set<const Expr*>` that `ptr_order_statement` reads. No other function is edited.
- *Assumed contradictions:* I found none between the two meanings. The strong one implies the weak one, and each clause has one meaning at caller and callee.

**B5. The machine shares are incoherent.**
- *Plan:* "4 verifier runs and a 12 GB slice for each row".
- *Evidence:* `memrun` gives 12 GB to **one** run and 34 GB to a session. Handoff §4 records one JVM at up to 14.7 GB; triage C3 took 12 to 14 GB a run. T-0 would record memory kills as "still fails". Four 12 GB slices plus two live sessions also exceed 58 GB.
- *Instead:* locally, 2 runs a row in 12 GB, light programs only. C3, C5, C10, T-A and T-C go one at a time to the row's 40 GB lane on clang4. A memory kill is "not measured", never an outcome. At 6 jobs each, the rows use all 24 day jobs there and leave the live sessions none: use 4.

## Should fix

1. **The join's proof will report conflicts.** `cmpjoin.py` calls a file changed by two sides with different texts CONFLICT. S19's Part A changes about 2,600 programs, and loops that lend overlap S20 and S21. Require the inverse tools to compose: for a multi-owner file, `unname` then `unkeep` must give the base's text. S21 needs one too.
2. **S21, F3 (A).** `w.cells` holds the written variable's id whatever its type: a named array (32461) or an address-taken structure (32522). "That variable's cell type is the type of a pointer" misses `a[i] = p` and `s = t`. Say: its type, or any leaf or element type of it.
3. **S20 rule D.** Say that `i` is declared outside the loop and that a `Decl` counts as an assignment; otherwise `for (int i = 1; …)` inside an outer loop reads an out-of-scope `i0`. "No other store" must also say "and no call that owns the leaf".
4. **E12 has no owner.** Line 29709 is in `atom_returns` (29372), in neither S19's column nor its parts. The triage's section 11 says E12 shows no user error first, so Part N cannot cover it. Send it to `m8.md`.
5. **Undefined labels.** C13, C14, C15, F21 and F22 are defined in no note on disk. 2210 names C15, but Part D's table omits it. Write triage section 12 before the sessions start, or name the programs here.
6. **S20's flips have no "otherwise".** Say that a pin that does not verify stays, and its rule stops.
7. **`prelude.cpp` is missing from the table.** Part P edits `src/viper/prelude.cpp`. Fix `rank` as `Ref -> Int` with no axiom, or §2's own stop rule fires.
8. **S19 Part B's encoder edits** go to edg-backend while il-analyst-Q works in `S/q-wt`. Put them in `q-wt` too, or Commit 1's snapshot contains them.
9. **T-F's six pins can be named now.** Each has one refusal: `forall_reject_` + `or_right_check`, `or_right_invariant`, `arm_check`, `arm_invariant`, `left_of_or`, `do_while_invariant`.

## Notes

- **1(a)** No edit inside `loop()` is needed for 2200 (i): `split_invariant` leaves a `||` whole, and `Inv` mode already lowers it. The `check` does need S19's edit in `binary`, whose tests at 22505 and 22509 ask `cmode_ != None`.
- **1(b)** F3 (A) needs only today's sets.
- **1(c)** E5 is separate. The conjunct near 35596 exists only under `heap_`; the use sites are S19's.
- **1(d)** The library row adds six lines near `pipeline.cpp` 28. No conflict.
- **S15's live diff** also touches 3188-3211, 18142 and 18436, which the table omits. No row edits them.
- **§4's soundness claim holds by reading.** The kept values go through `auto_invariant` (33764), which carries both checks. I saw no assumed copy in the parts of `loop()` I read.
- **Part N cannot hide a defect from `run_tests.py`** if the header rule lands in the same commit. Name any other tool that reads exit status 3; I did not trace them.
- **For the page:** `check(!(p < q))` over two unrelated objects still verifies, as today.
- **Missed entries, all fail closed.** I found no home for:
  - `a17f.c`, a false `division-by-zero`;
  - J2-4, the initial zeros of a global array of structures;
  - `e(K.v, &K)`, no answer in 600 s;
  - `l1.c`, several `const` aggregates;
  - `pf5.c`, and `c12t.c`, `d6s.c`, `j06t.c`;
  - `z01_two_members.c`, a wrong program with no answer;
  - triage T5.

  Some may be C13 to F22. The mutation run names every "wrong text accepted" entry of triage section 7.

## Cuts

About 7 KB by estimate:
- §9 (about 2 KB): the planning's own close, which no orchestrator needs.
- §7 (about 1.5 KB): keep the rows that differ from the protocol (mutation, `run_contracts`, M4.8's lanes).
- §2 (about 1.2 KB): "Processes", "Stop and ask" and "The close" restate handoff §4 and `orchestrator.md`; keep only the additions.
- §8 "End to end" (about 1 KB): repeats the pins and flips.
- Context (about 1 KB): "What the planning read", 2214 and 2215.
- The "As S19's" ensemble paragraphs (about 0.5 KB): keep who holds which worktree.

Also say that each orchestrator reads §1, §2, its own section and §8 only.

**Checked by reading the code:**
- `lower.cpp`: `LoopWrites` and its recorders, `range_places`, the reach sites, most of `loop()`, `do_once`, the ordering functions, `site_pointer_written`, `stores_type`.
- `report.cpp`, `pipeline.cpp`, `cmpjoin.py`, the cited pins, both live diffs.
- The functions named in the `lower.cpp` row exist at about the lines given; I spot-checked `encode.cpp` and `lint_viper.py`.

**Inferred or not checked:** the programs in B1 and B2, F5, E4, E9, the lint line ranges in detail, all program counts and all times.

**Needs:** the eight surveys on disk, for the C13 to F22 definitions.

## What the plan did with each finding (the planner, 2026-12-29)

- **B1, B2** (S20's rules A to C spared places that a pointer can reach): the rule text of §4 is turned round. It now says in which three cases a place is spared and what is never spared (a place whose receiver is a bare pointer value; a global or `static` that the function does not hold by name counts as a pointer value). The two programs are in table T-R and in Audit V's list.
- **B3** (the proof): §4 names both shapes, the added `old[lh_k]` conjunct and the wider guard on a scalar place's conjunct; `unkeep.py` inverts both.
- **B4** (Part P's positions): the rule of §6 is the cold read's, with "the consequent of an implication" for `==>`; a `pure` function's body has C's order; the mechanism is the pre-pass, so no other row's function is edited.
- **B5** (machines): §2 gives a row 2 small runs in a 12 GB slice here and 4 jobs by day in a 40 GB lane on clang4; a run killed by a limit is "not measured".
- **Should fix 1** (the join's proof): §2 asks that a row's inverse tool works on a file another row changed too, and the join applies them in turn (§6, step 1); S21 has `unlive.py`. **2** (F3 (A)'s type test): entered. **3** (rule D): the index is declared outside the loop, a declaration counts, no call may reach the leaf. **4** (E12): not sent to M8 as proposed, because the triage's rule keeps an exit 3 on a program that looks right in M4.8: S19's Part C owns it, by its table. **5** (labels): every cost entry of S19's Part D and the pins of 2209 name their programs; the triage's section 12 defines the rest. **6** (a pin that does not verify): it stays, and its rule is a stop. **7** (`prelude.cpp`; `rank` without an axiom): entered. **8** (the encoder's places of S19's Part B): written in `S/q-wt` with the rest of the patch. **9** (the six pins): named.
- **Notes:** S15's three more places are in the table; Audit N reads every script that reads the driver's status; `check(!(p < q))` over two unrelated objects is a test and on the page; the missed entries are homed (2209, 2210, S19's Part D, lane M for the triage's T5).
- **Cuts:** taken in part (§2's restatements, §7, §9, the ensemble paragraphs as one bullet of §2). The file is 53 KB for four rows; a row's orchestrator reads 25 to 30 KB of it.
- **Not done:** a second cold read after these repairs.

