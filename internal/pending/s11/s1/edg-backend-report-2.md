# edg-backend report 2 (S11 session 1, phase 2): Part A's proofs on frozen a1

W = the s11 worktree, S = W/build/s11/s1. [R] = from commands of mine or files read; [I] = inferred.

## Outcome
Part A's proofs pass, with ONE open item that is not Part A's: both lints refuse 28 lines in the 4 files of the new T-C
pair `tests/memory/heap_array_loop_range_maybe_null.c` and its `_wrong` twin (base text; lint-owner-b has it). No STOP.

## A. Tools and docs
- [R] `S/tools/classify_va.py` + `test_classify_va.py`: 33 tests OK. The 7 hand edits of spike 2 classify (kind 1 only:
  the script added conjuncts 1 and 2 alone); the 3 `.vac` twins are refused (their added `assert false`).
  It also checks every base `.map` row at its line's new place, and the self-test's `// expect:` line numbers.
  Audit A's should-fix done: `--dirs` FAILS on a base-only file unless `--rename OLD=NEW` pairs it; new-only listed.
  F1's pair needs the path substitution only: its header has the same length, so no source line moves [R].
- [R] `S/tools/nulltest_pairs.py` + `test_nulltest_pairs.py`: 16 tests OK (spike 4's three hand edits and T-B's two
  probes meet the rule; wrong O, the slot as O, own root, dropped conjunct, changed operator, second edit, tested
  twice, right of `==>`, line added/removed, two-definition temporary: all refused). `--dirs` lists base-only (fail)
  and new-only files. It has no `--rename`: not asked for.
- [R] V-B re-cut (`tools/cut_vb.py`): `lists/vb-prediction-2.txt` 52, `vb-prediction-2-new-tests.txt` empty,
  `vb-selftest-2.txt` 13, `vb-selftest-2-new-cases.txt` 2 (accepted).
- [R] `W/internal/encoding.md`: the loop-place paragraph (19a) and the one `flag_follows` sentence before it. Not yet
  read by anyone else.

## B. Proofs (binaries: S/frozen/a1, the second freeze; tests of W as at 23:37Z)
1. [R] Self-test redone after the re-freeze, hashes checked before and after: 4,826 cases, 1,418 rejections, 0 problems;
   changed = the 30 of `va-selftest.txt` exactly (maps too), new = 24. Lints: new 4826 clean, base 4826 clean.
   Classified: 30 files, 0 failing, k1=1125 k2=0 k3=27 k4=53 k5=0.
2. [R] Regeneration `a1/vpr`: first run 12,762 expected, 3 missing, both causes identified and rerun:
   `global_address_in_contract.c [c23]` "Text file busy" (the re-freeze copy), and F1's old path in both modes (the
   file was moved at 23:28:48Z during the run). Reruns: 76 files, 0 differing from the first run. Final 12,768 files =
   the expected set of the tree, 0 missing, 0 extra.
   `vprdiff` against base: 76 differences = 37 programs x 2 modes + F1's 2 base-only; every other entry identical.
   `classify_va.py --rename <F1> --dirs`: **76 files of 38 programs, 0 failing**, k1=2550 k2=64 k3=76 k4=428
   **k5=0**; 72 only new (all untracked new tests). The 38 are `va-list.txt` exactly.
3. [R] Corpus lint, changed + new (148 files) and the whole regeneration (12,768), both lints: 28 refusals each time,
   the same set for both lints, all in the 4 `range_maybe_null` files; every other file clean. The frozen BASE's Viper
   of those two tests draws the same 28 from the base lint, so it is base text (`a1/tc-base-lint.log`).
   **Text mine read:** new lint `scripts/lint_viper.py` sha256 ad05a864a20881ad (the file of 23:14Z; all three of my
   new-lint runs started before lint-owner-b's 23:54:32Z change, now 0f1bcd830ce8a339, which I did not run); base lint
   = base-wt's. The base lint's whole-corpus pass started at 00:25:48Z by my running script (its second half), after
   your message; I let it finish (00:56:41Z) and started no other.
4. [R] `rejections.py --base`: identical (4,731 runs, 6,873 lines). `rejtexts.py`: 4,731 outputs identical modulo the
   binary paths. (`--bin-dir` needs a `cerastes-fe.sh`: `a1/bin/` holds one and symlinks to frozen/a1.)
5. [R] `format.sh --check` 139 conform; `run_tests.py --check-headers` 10,970 ok, 0 orphans; `build_docs.sh` ok;
   `check_doc_examples.py --html build/doc` 31 files, 578 blocks, 0 problems. (Tree as of 23:26Z.)
6. [R] Time rule, `a1/times.txt` (130 lines; `tools/time_rule.py`), one run at a time, base then a1:
   - 76 program runs and 30 self-test cases: **all "ok"** (new <= 1.5 x base + 10 s without any retry), every outcome
     as its side's `expect:` lines.
   - F1 apart: base `permission` as pinned (7.5 s c23, 5.8 s c++20), new verified (6.9 s, 6.3 s).
   - sums: short programs 630 -> 660 s; long 522 -> 510 s; self-test 200 -> 222 s. Largest ratio 1.49 (+3.7 s);
     largest increase +14.4 s (`merge_sort_array.c` c23, 92.5 -> 106.9 s). Long tests' new times at most 106.9 s
     (limit 450 s).
   - the 24 new `s11a_*` cases (a1 only): all ok, slowest 26.9 s.
   - load 4 to 10 during it, and my base-lint JVM ran beside it until 00:56Z.

## Not covered
- The proofs are of a1. W/src has changed since (Part B in progress: `sha256sum -c frozen/a1/SRC.SHA256SUMS` now fails
  on 4 files), and Part B's `heap_loop_null_root_*` tests are newer than the regeneration. No other file under
  `tests/`, `doc/` or `include/` changed after 23:37Z.
- A later lint text is not run over a1 by me (lint-owner-b's proof).

Nothing of mine is running.
