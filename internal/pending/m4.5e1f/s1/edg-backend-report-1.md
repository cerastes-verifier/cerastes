# edg-backend report 1 (M4.5e1f session 1, Step 0)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f, S = W/build/m4.5e1f/s1.  Times UTC, 2026-12-26.

## 1. Build
S/edg-backend/boot.sh: `git -C W submodule update --init --reference <main checkout's submodule>` for edg (c8a18a5c47),
silicon (6b540aa45e), vlibc (3e4d20f8fe); silver (f02e7010) by bootstrap (nested).  `scripts/bootstrap.sh` from W under
build.lock with CERASTES_BUILD_JOBS=12: 22:58:59Z to 23:02:01Z, exit 0 (S/edg-backend/boot.log, bootstrap.log).

## 2. S/tools
README there.  memrun: slice cerastes-e1f.slice (24 GB session, 10 GB a run, no swap; MEM_ONE=16G for a runner).
No watchdog of ours: S15's and the pin move's match only worktrees/s15/ and worktrees/m5b*/, so they do NOT see our
orphans; the README gives the `ps` line to look by hand.  All .sh pass shellcheck.  boxcheck.sh is S15's re-pointed
(lane ~/cerastes-e1f, container e1f-check, 24 jobs); not run.  static-stages.sh, snap.sh, cmp*.sh/py, proof.sh: not run yet.
mkwt.sh also writes frozen/<name>/cerastes-fe.sh (rejections.py --bin-dir needs it for a frozen binary); added by hand
to frozen/base.

## 3. Frozen base and baseline
S/base-wt (57ece29be0), S/frozen/base (README written 23:03:36Z; SHA256SUMS there).  S/base/steps.txt:
build 80 s rc0; st 32 s rc0; regen -j 4 1235 s rc0, 17226 programs, 0 missing, READY-vpr 23:25:09Z;
st-lint (files, as check.sh calls it) rc0 503 s, 5497 files; rejections rc0 270 s: 6402 runs, 8954 lines
(S/base/rejections.txt); rejtexts rc0 164 s (S/base/rej-out, 6402 files); corpus-lint rc0 3336 s
(CERASTES_JOBS=1, 00:27:26Z); S/base/READY written.
One wrong step of mine, kept in steps.txt as "st-lint-directory-form rc=1": the lint of a directory wants a MANIFEST,
which the self-test's files have not; baseline.sh and proof.sh now pass the files.  The rejection runs ran at -j 4
(front end only, no Silicon), beside the corpus lint.

## 4. Trial merge
S/tools/trialmerge.sh HEAD (57ece29be0) at 23:31Z: against s15 9604346b7e and m5b 5408be799f, one conflict each,
internal/questions.md, top level (both append) (S/edg-backend/trialmerge-HEAD.log).  Exit 1 = top level only.  Its
in-function detection tested on two made-up commits (lower.cpp in call_atoms: "INSIDE function call_atoms", exit 2; two
new defs before lint_viper.py main: top level).  Not built: the plan's "within 40 lines of an S15 hunk" check.

## 5. T-U
S/tools/unleast.py, unorderd.py, invcommon.py; tests unleast_test.py, unorderd_test.py (argument: a vpr tree).
On S/base/vpr: unleast_test 9 tests OK; the statement written into 1051 emitted files (4816 statements, from the marked
row's trigger, bounds, receiver) inverts byte for byte, every first slot reproduced by the rule.  unorderd_test 10 tests
OK; order D written into 710 files (1525 atoms) inverts byte for byte; the planning's 10 order-D files give their base.
Not tested on real lowering output (none exists): copies (only a hand-written fixture).

What unleast accepts (il-analyst: print exactly this, or the proof refuses):
    var lm__<n>: Perm
    var lw__<n>: Int            [var lwj__<n>: Int [var lwl__<n>: Int]]       (all at the binding's indentation)
    inhale (C > 0) ==> ((forall k: Int[, j: Int[, l: Int]] :: { R } RANGE ==> (lm__<n> <= perm(R.f))) && (RANGE_w && (lm__<n> == perm(R_w.f)))) // cerastes:inhale-ok the least share over a range (record 0081 item 1)
R is the trigger; RANGE is a parenthesized conjunction of exactly one `(LO <= b)` and one `(b < HI)` per binder; _w is k->lw__<n>,
j->lwj__<n>, l->lwl__<n> (a witness that is a whole function argument without extra parentheses, as the printer does).
The next line that is no further least statement is the one binding, at the same indentation, using every lm.
F.f put back: R with k := k's LO and j, l := 0 (their LO must be "0"); a binding that is exactly
`(lm__a < lm__b) ? lm__a : lm__b` over `loc(block_of(B), k)` from 0 is a copy: F = B.  Record number: constant RECORD.
unorderd accepts: a run of owned marked rows (bare, or in `if (g) { }`) directly before the call's shape row, value
then flag per leaf; it puts each pair back before that leaf's flag or type-range row, and where there is neither (a
marked parameter's table of function pointers: 8 programs) before the next pair or at the end of the atom's rows.

## 6. T-K
S/tools/keepers.py (t-k-predicate.md section 3) -> S/base/keepers.txt: 233 keeping contracts; 132 marked programs
(files; 69 tests), under 200.  Marked ONLY because of a guarded pair: 2 files (1 test:
tests/memory/negative/pure_keep_fact_owns_alias.c).  ONLY because of owns given back as reads: 0.  Expected V-A (a
binding takes a first slot's perm for a range): 28 files, 16 tests.  That list is still a superset: it includes
read-only and literal bases (item 3 keeps the first slot there) and cannot tell an element atom (count 1, no inner
binder) from a range of one.  On the self-test's files (S/edg-backend/keepers-st.txt): 34 marked, 13 expected V-A.

## Commands run (main ones)
S/edg-backend/boot.sh; S/tools/baseline.sh base 57ece29be0 4 (stopped twice by me, my own process group, to move the
regeneration first and to fix the self-test lint); S/edg-backend/rest.sh; S/tools/trialmerge.sh HEAD;
python3 S/tools/{unleast,unorderd}_test.py S/base/vpr; python3 S/tools/keepers.py.
No Silicon verification run; no commit, no ref, nothing staged; no file outside build/m4.5e1f/s1 changed (the build in
W/build and the submodules apart).
