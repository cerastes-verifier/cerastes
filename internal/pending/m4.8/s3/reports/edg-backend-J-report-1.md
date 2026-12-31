# edg-backend-J, report 1 (part A: the merges)

**Verdict: all five merged, no stop.** Joined tree: `fd18dc90ea` (`S/join-wt`, detached). Not built, no suite run (part B).
s15 `93e11879a8`, s19 `fb9cdb9d7a`, s20 `e93142f093`, s21 `92d16e7f21`, cxx-library `fd18dc90ea` (first parents in that order; no attribution trailer).

## Code conflicts (all resolved keeping both sides)
- s15: `scripts/test_lint_mutate.py`, two new classes at one place.
- s19: `scripts/lint_mutate.py` (class-set lines; mutant functions), `test_lint_mutate.py`, `src/viper/selftest.cpp` (includes and `define_*` calls).
- s20: `src/viper/selftest.cpp` (same kind); `scripts/lint_mutate.py`: S19 and S20 both put names at the head of `CLASSES`. Merged by hand into one tuple
  (ba, amt, rdtrig, below, ro-cast, ...), its comment line rewritten to name all four.
- s21: `selftest.cpp`, `lint_mutate.py`, `test_lint_mutate.py` (same kinds). `scripts/lint_viper.py`, `_lint_vpr_once`: m4.8's `written = src` and S21's
  `unrewritten = src` mean the same, and S15 reassigns `written` a few lines later to its view object. **One small edit:** kept the name `unrewritten` and passed it
  to `lint_pointer_order` (m4.8's one use of the text). No behaviour change.
- cxx-library: none in code.
- Git had eaten the blank lines at five union seams (`lint_mutate.py` 2, `test_lint_mutate.py` 3): put back.

## Documents
- Union (`git merge-file --union`), no line lost: `internal/{status,questions,encoding}.md`, `internal/notes/{done,m8,owner-review,s9,s10,process,README}.md`.
- Passages standing twice: **one**, `internal/notes/README.md`'s row for `s15.md` (the old "planned" row beside the "done" row); I removed the old one. No other line
  of 30+ characters stands more often than in any one side. README has no row for `s20.md` (none on any side).
- Cosmetic, left: headings appended by union have no blank line before them (`encoding.md` "Loop owners", `done.md`, `m8.md`, `process.md`, `s9.md`, `s10.md`,
  `questions.md`, `status.md`).
- `internal/handoff.md` and `plan.md`: **ours kept for every side, also where `plan.md` merged without a conflict (s20, s21, cxx)**, so no side's lines of these two
  are in the tree. Saved: `S/join-docs/{s15,s19,s20,s21,cxx-library}/{handoff.md,plan.md}.{theirs,base,diff}`.

## Checks on the joined tree (text only; tools in S/join-tools/)
- Every line a side added in a non-document file is in the joined file (only the edits named above differ). Line counts of multi-side files = base + each side's difference.
- No test file changed by two sides (so no `expect:` line in conflict); no file deleted on one side and changed on the other.
- Every `*_CLASSES` set of `lint_mutate.py` = base + each side's additions (`CLASSES` 760). No new duplicate Python definition (`WHILE_WORD_RE`, `WALK` are older).
- `HeldClassTests.COUNTS` = base + differences = S21's values (20, 20, 60, 20, 20, 32, 20, 2, 18); only S21 changed it. To be confirmed by the suite in part B.

## Owed in part B
- Floors not yet touched: `VIR_CASES_MIN=6201`, `VIR_REJECTIONS_MIN=2005` (`check.sh`; no side raised them), `DRIVER_SELFTEST_MIN=2321` (`test_run_tests.py`; m4.8's,
  the library row added checks without raising it). Set from the joined self-tests' printed counts.

## Side trees (running detached, no verifier runs beyond the refusal runs, which end in the front end)
`S/join-tools/sides.sh` (pid 465229; stop with `S/tools/stopours.sh 465229`): m48 (36cc52a7bc) and s15 building since 05:59 UTC; s20, s21, cxx queued, two at a time.
Jobs: build 8, a tree's steps 8. Progress `S/sides.log`, each tree `S/side-<name>/steps.txt` (`ALL` = done), logs `S/side-<name>-logs/`, outputs `S/side-<name>/{st,vpr,rej-out,rejections.txt}`,
binaries `S/frozen/side-<name>/`. **s19 is not started:** send the hash, or run `S/join-tools/side.sh s19 <hash>`.
