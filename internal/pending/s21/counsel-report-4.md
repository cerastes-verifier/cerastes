# Counsel report 1 (S21 session 2)

**3 answered, 0 sent back. Q1 PROCEED with (a). Q2 PROCEED with (b), after changes 1 to 3. Q3: write it down as the recommended direction, with conditions, not as a settled design.** Nothing must go to the owner before you act; Q1 goes to him as a question that does not block.

L = S/f3b-wt/src/vir/lower.cpp. Base = 288adb303d.

## Q1. F3 to M8
- **Soundness first:** fails closed.
- **Answer: settled, (a)** (log as 2312). Both pins stay. It holds without his word, and you recommend it to him.
- **Why:** the written limit (`internal/notes/s21.md` step 2; `f3/README.md`). His 2308 (1) let F3 land only once an audit confirms that nothing else is refused, and O7 refutes that. Tell him because plan §8 names `chain_null_owner` as S21's end-to-end proof, and his 1706 (d) asked for F3.
- **The brief understates (b), so say this to him:**
  1. Two conditions are not enough. O7's Question 3 (p1, p1c, p1d: base exit 1, f3b **exit 3**) has another cause: the broad test is true and the new one false, so entry ghosts appear where the base had none. A third change is needed.
  2. p1 shows a class not yet searched: a user's guard (`i >= 2 || ..`) can turn false while the pointer never moves, and entry ghosts demand that the site stays. The base refuses p1; whether it verifies another of this kind is not measured.
  3. The repair gives up most of 2303 (a) (O7, B10, "Cost").
- **Alternative (b):** a sixth build and audit for two flips, only on his word.

## Q2. F5 with v's live places only
- **Soundness first:** fails closed. A place frames a read; the carrier still holds the permission, and Silicon proves both conjuncts.
- **Answer: settled, (b)** (log as 2313). It is the plan's Part 3 (§5 table, "F3 (B) gives `v`'s cells live places") and his 1706 (d), not a new design. It narrows the rule the advisor read.
- **Is the gate exact? Yes, for "no loss".** The base checker refuses the shape: `rooted` needs `!broot->var->address_taken` (`src/vir/check.cpp`, `owns_block` arm), so the whole program is exit 2 today. As coded the gate is not exact yet: changes 1 and 2.

**Changes**
1. **Key everything on `written_through`, not on "has places".**
   In `resolve_blocks`: `written` = the **base's** `site_pointer_written` (the broad test); places where `!written || b.written_through`. Then `closures_taken_in`, `block_cells_read`, `site_pointer_may_move`, the new `site_pointer_written`, `added`/`held_places`, `hdb_`, `nul_`, `path_cells` and `stmt_member_use` all stay out.
2. **`wblock_dependent` (L:39954): ask by variable, not by expression.** f3b's clause for a user's site uses `wblock_reads_through`, which compares lowered terms with `same_expr`. `v`'s own pointer is lowered before its cells join the chain, the user's after. If the structure also has a plain member of `v`'s type (`struct buf *peer;`), the second read has one more arm (`inv_read_at`, L:8146) and the terms differ. The site is then not dependent and its pointer is read before `v`'s rows: a body that freed `v` could be exit 3.
   - Use: site k is `written_through` and `site_written_through(*b.site) == site_cell_var(*wbs[k].site)`.
   - It must hold for entry ghosts (`epb_`) as well as `lpb_`. `wblock_reads_through` then stays out too.
3. **Exit splits (L:37359 to 37387): guard them for any `written_through` site,** not only where `lpb_` is set. A loop that writes nothing by name gets entry ghosts; a `goto` out or a `do` exit after `free(v)` then reads `v->data` in plain splits.
4. **What F5 does take from F3:** the fields `lpb`, `lob`, `has_places()`; the `lpb_`/`lob_` branch of `resolve_blocks`; `wblock_ghost_pointer`; the two conjuncts (L:40315); the reassignment after the site's rows (L:40569); the pair-split line (L:40719, which keeps the user's site's splits); `exit_guarded` with `leaves_by_goto`. Nothing of F4: `written_through` drops `v`'s fill flag.

**Before the audit**
- No old F5 verdict carries over: q1 was built on the first F3 and F4. Run all of `programs/f5` and `p3` again, and the six `lown_taken_` cases in Silicon.
- Add as pairs: the `peer` structure with `v` freed; `goto` and `do` exits after `free(v)`, with and without an address-taken `z`; the user's site held **across** a back edge (both positives hold it only at `i == 0`; advisor-report-1, finding 2); two address-taken owners; a second owning member that the invariant does not name (`two_members_one`).
- Proof: Viper **and refusals** unchanged. O2 compared Viper only.
- `data` pointing to a structure with owning members: keep it refused, with a true text; not `q1dp`, which admits a user's `v->data->x`.
- Lint: from `2L.patch` only the `lpb`/`lob` rules, `lint_bound_exemptions` if its mutants need it, and their tests. The loosening in `lint-owner-6-report-1.md` ("Outcome" 1) names `lob`, so its owed audit falls due here.

**Write the limit now, before the build:** one build, one audit, one repair. F5 goes to M8 if a wrong program verifies that the base refuses and the repair does not close it, or if no positive verifies within 300 s on a quiet machine. A right program still refused is a pin, not a stop, since the base refuses it too.
- **Alternative (a):** also sound; 1706 (d) then gets none of F3, F4, F5.

## Q3. Try today's lowering first, then the other
- **Soundness first:** sound only under conditions 1 and 2. A program verifies if **either** lowering accepts it, so a hole in the second is a hole in the tool.
- **Answer: settled as text for `m8.md`:** "recommended direction for F3 and F4; needs its own record, the advisor's read and a measured prototype". It cannot lose against today; a static choice could, five audits running.

Conditions to write with it:
1. The second lowering gets the full audit, lint and mutation lane. A mutant counts as killed only if **both** refuse it.
2. Everything outside the function's body (contracts, functions, predicates, axioms, other methods) is byte-identical in both, and a check says so.
3. The trigger is the **function**, not the loop: B10's `leak` stands at the function's end. Any error in a function that has a loop the new lowering changes.
4. **Exit 3 or a time-out in the first run ends the run, as today.** A second "verified" would hide a defect of ours, and today's outcome is the same.
5. Both fail: show the first run's errors only.
6. Two loops: try "all old", then "all new". A function that needs old in one loop and new in the other stays refused. F3 and F4 as separate switches make four combinations: the record fixes the list and order.
7. Time: a failing function costs up to twice, in every must-fail test with such a loop. Say whether the 300 s are per run or in total.
8. One file with two copies of the method keeps one map and one file for the lint, but verified functions pay twice too. Two files pay only on failure, but `--keep-vpr`, the regeneration, the lint and the lane must learn of the second.

## Not in the brief: the working tree still says that F3 is in
**Blocking for the next commit.**
1. Both pins are deleted: `tests/memory/negative/owning_field_loop_chain_null_owner_false_alarm.c` and `tests/long/memory/negative/owning_field_loop_chain_cell_write_false_alarm.c`. Restore them from HEAD (invariant 1).
2. These documents state F3 as built: `memory.adoc` ("setting it to null instead is accepted"), 0056 ("they verify since then"), `encoding.md` (the F3 sections), `m4.8.md` ("Done by S21"), `m8.md` (the 2308 entry: "is refused"). Take them out by hand: the same files, 0087 and `questions.md` also hold true texts of F4.
3. `lower.cpp`, `selftest.cpp`, `selftest_cases123.inc` and 86 untracked tests are F3's. Take them out before F5's patch, after checking that `f3b-src-tests.patch` (91 files) gives them back.
4. `AGENTS.md` and `.codex/` are untracked and not in your log: neither commit nor delete them; ask the owner.

## Checked
Read: the state log, the reports of O7, O6, O2, V, both READMEs, 0087, plan §2, §5, §8, questions 2300 to 2311, `part3-src.patch`, L and its diff against the base, `pipeline.cpp`, the tree's diffs.
Taken unverified: every run's outcome. Q1's points 1 and 2 and Q2's changes 2 and 3 are by reading, not run.

## Needs
None.
