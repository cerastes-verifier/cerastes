# edg-backend report 3 (edg-backend2, briefing 4 and two course changes): snapshots l1 and f2, checks on l1, V-0 on f2

W = the worktree m4.5e3; S = W/build/m4.5e3/s2; O = S/edg-backend2. No commit, no counsel call, no permission denied, no expect line touched. Nothing unsound seen.

## Snapshot l1 = b60fd51020 (refs/tmp/e3-s2-l1), S/l1-wt
src, include, cmake, third_party equal to f1's: f1's frozen binaries reused (SHA256SUMS checked). Base fceea164a0. Held HEAD's heldgroup test.
**My environment error, fixed about 14:56Z (told to you by message):** l1-wt/build/env.sh named l1-wt/include while f1's binaries have f1-wt/include compiled in, so every run with
annotations there failed with "the macro ... cannot be defined here". env.sh now names f1-wt/include (byte-equal). Noted in AUDIT-READY.

## Checks on l1 (cut short on your order)
| check | result |
|---|---|
| static stages (`O/static-stages-l1.sh`) | all green. walker_oracle, build_docs and the HTML examples check were red first (the include dir; no doc/node_modules in the worktree) and pass after both fixes (136 goldens, 1924 facts, 0 failed; 32 html files). A first attempt lost its `cd` and ran on W itself (all its stages green; it wrote W/build/doc) |
| format.sh --check / run_tests.py --check-headers / check_doc_examples.py | 177 conform / 14915 of 14915 / 594 examples, 0 problems; --html 0 problems |
| l1's lint over the Viper of f1 that base lacks (52 self-test + 48 test and example files) | 100 files clean |
| l1's lint over S/base/st | not run by me. lint-owner's run of the same script finished: 5691 files, the one "problem" is the absent MANIFEST |
| test_viper_tokens / test_viper_mutate / test_lintcmp | OK (1 skipped) / OK / 13 OK |
| test_lint_viper (4 shards) | **stopped**: shards 0 and 3 OK (830 + 829 tests), shards 1 and 2 not finished |
| test_lint_mutate, the token table's corpus | **not run** |

## Snapshot f2 = 750e51fedb (refs/tmp/e3-s2-f2), S/f2-wt (AUDIT-READY), S/frozen/f2 (own build; env.sh's include path is its own)
Base e7e3b9715d. src/, scripts/check.sh, internal/, doc/, tests/ (28 forall_struct_* files and F-1). Not in it: the lint (f2-wt has HEAD's). Self-test **5743 / 1811**, 0 problems: floors unchanged.

## V-0 on f2 against S/base (S/f2/, rejections -j 4): complete, holds
- Self-test files: 5691 base Viper and maps, **0 differ**; 52 new.
- Regeneration: 17908 base Viper and maps, **3 differ**, 51 new. The three are heldgroup (c23, c++20) and atoms.cpp (c++20), whose sources commits 0 and 0b changed: the
  **base binary on f2's sources gives the same bytes** (O/bc; atoms_ranges.cpp too, so the 51 are 48 forall_struct, 2 of the sibling file and that one).
- Rejections: 6720 base runs, **only F-1's two rows gone** (negative/forall_reject_member_array_code.c L52, both modes); raw texts differ in those 2 runs only; 8 new runs (the four pins).

## f1 against f2
- Rejections lists equal; 6728 raw texts, **0 differ**.
- Session tests and examples (`O/classify_f1f2.py`, `O/classify.out`): 16 .vpr equal, 16 differ **only in the order of trigger sets**, 16 (8 test files, both modes) differ by
  **added units only** (every f1 method, domain and function is in f2 with the same text after sorting the sets and blanking id numbers), 2 new .vpr (the sibling file). The maps
  that differ (18) belong to files whose source changed. **No other difference.** Self-test: 21 fqm_*.vpr differ against f1 (il-analyst-l3's order change), maps equal.

## encoding.md
Item 4's two unbuilt kinds of site and "own leaf's sets first" are in f2. The auditor-t2 note 3 wording (a member's address, an array's decay, an element's address over anything but a
pointer parameter; `p == &g` accepted and built) is in W **after f2**: W differs from f2 there by that sentence.

## Since f2 in W (others')
Record 0082, notes, questions.md, the lint, forall_struct_sites{,_wrong}.c, one line of forall_struct_facts_wrong.c. No file of src/.

## Left
No process of mine runs. The first instance's watchdog (pid 1463437) is still running (left as it was). On disk: S/l1-wt, S/f2-wt (worktrees), S/frozen/f2, refs/tmp/e3-s2-{l1,f2}, O/ (scratch; O/bc holds symlinks
into f2-wt and base-wt). Next on your word: l2 when lint-owner2 is done, and the committed-tree proof at the commit.
