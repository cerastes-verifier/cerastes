# Counsel report 2, S15 session 5: the checkpoint before Commit 7 (Part P's landing), 2026-12-28
**Proceed after the changes** (1 to 3 blocking). 4 questions answered, none sent back. No soundness finding against Part P.

## Findings
1. **Blocking (evidence).** `C7-PROOF` did not stand when I read. My run of `cmpunion.py` then: 18,926 of the base's 37,672 files compared, 0 differ, 9,373 `.vpr` not yet written. Commit only with: 0 differ, 0 not yet written, 0 only-base; `rejections.py` without a MISMATCH (that also covers the 39 other new refusal tests); tag and line changed in 1540's two pins only, words also in `const_array_reject_struct_member_init.c` and `const_stat_struct_reject_static_init.c`.
2. **Blocking (how it is cut).** HEAD is `8039875a42`, c7's parent is `9a8af61c23`. Start the index from HEAD and put c7's blobs in by path. c7's whole tree would revert item 10's amendment and drop `internal/pending/s15/s5/`. Record 0078 comes from the working tree, `internal/encoding.md` from c7 (the tree's has 22 lines more).
3. **Blocking (the lint).** c7's four lint files are lint-owner's final ones (`be6defddb863`), so they hold relaxations nobody has read. Do not cut the lint from c7: see Q3.
4. **Should fix.** Runs still owed for this commit: see Q1.
5. **Should fix.** `internal/notes/m4.8.md:607` lists as refused the three texts lint-owner now accepts, and the own-place tie as unseen. Correct it in the lint's commit; add the string-literal holder (`g6s.c`) and the element-ghost tie `hv_e<n>`.
6. **Should fix.** Item 11 amends 0041 items 2, 3, 5 and 0075 items 9, 11 (c), but neither record has the dated "amended by 0078 item 11" line that items 2 to 6 got. 0041 item 3 matters most: its escape rule was the hole.
7. Note. `handoff.md:31` and `:63` and `plan.md:201` say Part P is not landed (README step 3 names handoff and plan). The close may carry them; log it as owed.
8. Note. No `expect:` line is removed outside 1540's two pins; the source diff adds no `inhale` or `assume`; no `.codex/` or `AGENTS.md` in c7. Commit message without a Claude trailer; no `@@` mark left.

## Q1. Missing steps: settled (no soundness content)
- `run_contracts.py`, levels 1 and 2, on `const_ptr_init_scalar.c` (new) and the page's `const_pointer.c`, `const_pointer_switch.c`. Session 4 logged "0 stopped" for the others; the script has changed on `main` since.
- `build_docs.sh`, `check_doc_examples.py --html`, `static-stages.sh`, on the commit's own tree (`c7-wt`, with the lint of Q3), not on the working tree: it has the tutorial and Part M.
- Not owed again: the 31 other `error` tests and the page's error example. They passed on p3; the final tree's texts were the same as p3's; `encode.cpp`, `src/vir/` and `lower.cpp` in c7 equal the branch's byte for byte. p3 is deleted, so no text comparison is possible now: say in the record that their verdicts on this base wait for the joint check.
- Both lint suites: done for the branch's lint (s4 `lint-owner-d-report-1.md`: 3458 and 224, same hashes).

## Q2. The new base: settled, "no" for this commit (no soundness content)
- Between `8416b24f2b` and `9a8af61c23` nothing changed in `encode.cpp`, `src/vir/`, `src/viper/` or the EDG pin. `src/backend` has one new diagnostic row, for the `-I` refusal. `--stdlib=` and the `-I` rule change which headers are read or refuse more; Part P's C++ rules read the IL (linkage, `inline`, template, `in_verified_file`) and the address as written.
- `const_ptr_init_reject_folded_lib.cpp` is the one test that rests on the library (`sizeof(std::string) == 24`). By reading, it stays refused under libstdc++, because a `?:` is refused whatever it folds to.
- **But "the default library unchanged" ends at the join:** cxx-library session 2 makes libstdc++ the Linux default in the same joint check. Give it that test by name, and run it once with `--stdlib=libstdc++` before the join.

## Q3. The lint: settled, a third way (no verdict rests on the lint, but it is a net: no relaxation lands unread)
**Land Commit 7 with the BRANCH's four lint files and its fixtures** (`s15-part-p` = snapshot l1, `lint_viper` `29fb00ef48b9`), and all of today's lint work as its own commit after one Opus read.
- Your "else" must not mean Commit 7 without lint changes: the base's lint does not know Part P's groups. The branch's lint has had Audits PL and L1, both suites, and 1,038 texts clean (Audit L1, `const_ptr_init_*` with `_scalar` among them).
- Leave out of Commit 7: `ro_guard_rows`, `ro_guard_framed`, `ro_unknown_gp`, `wf_own_tie` (`.vpr`, `.map`).
- Cost: Audit L1 asked for S1 before Commit 7. It stays open for one commit; the encoder refuses those stores today and Silicon checks the lent amount (Audit L1). Condition: the lint's commit lands before the joined tree is cut and before Part M's lint rows.
- The read covers the whole diff from `29fb00ef48b9`, and the relaxations are FIVE: lint-owner's three and Audit L1's S3 and S4. Ask the reader for the combinations: (i) `ro_assert_block` takes any `C`, so guarded rows under `if (false)` pass (S2's fault; its fix must tie `C` to the call's own guard); (ii) S4's new regions beside `ro_assert_block`'s skip; (iii) `ro_atom_guard` accepts `(false)` and any text without `GB_`, `.` or `old`.
- Both whole suites and the lint over base, c7 and self-test texts run on the final files, after the read's fixes.
- Alternative, waiting up to an hour: Commit 7 would hang on a file not yet final and on suites not yet run, for no gain in soundness.

## Q4. The record: settled (should fix)
- "Audit PL (Opus): nothing blocking; its five points are closed (`c163df4f3b` and this commit)" is **wrong**. Audit L1 found SF3 and SF5 closed in part only. Write: "SF1, SF2 (`c163df4f3b`) and SF4 are closed; SF3 and SF5 for the plain spellings; Audit L1 (Opus) found four points more (S1 to S4), closed by the lint's own commit after this one", and put that in @@L1@@.
- "by their exact texts" is too strong until then: the guard of an own amount or of a range row may be any antecedent of the call's rows (S2), and two spellings of a stored address pass (S1).
- "(over `9a8af61c23`, ..)": the parent is `8039875a42` (documents only over it). Say both.
- "No other pin changed its tag or line" is true only once finding 1 holds; @@PROOF@@ must name the two refusals whose words changed.
- Item 11 itself: nothing that the landing makes wrong. The paragraph "NOT in this branch's history" is gone, as it must be.

**Checked:** README, state log, counsel report 3, Audit L1, both lint-owner states; the c7 diff against base, branch, HEAD and working tree; the driver diff; Part P's linkage code; the lint's relaxations (read, not run); record item 11 and "As built"; the notes and questions. **From reports, unverified:** 118 passed, the self-test counts, session 4's runs, the auditors' runs. Lint-owner-b's fixes: not read.
**Needs:** `S/C7-PROOF` complete; the outputs of Q1's runs.
