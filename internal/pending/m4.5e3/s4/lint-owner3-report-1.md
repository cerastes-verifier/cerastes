# lint-owner3 report 1: the lint for Part F2 (Commit 6), M4.5e3 session 4

W = the worktree m4.5e3; S = W/build/m4.5e3/s4; X = S/f2-wt; O = S/lint-owner3. No commit. `counsel` calls: 0 of 3. No permission denied. Verifier runs of my share: 0 (every text emitted with the `silicon_timeout` hook).

## Final file
`X/scripts/lint_viper.py`, blob **12acfe9ad4**. Changed: `lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`, `test_lint_mutate.py`, `testdata/fq/` (README; new `.vpr` with maps, `git add -N` in X). Do not add
`testdata/fq/block_lemma.vpr*` for Commit 6: it is Commit 5's, untracked in X only because X's base is older.

## NOT RUN on the final file: the two suites whole
    python3 S/tools/lint_shards.py X/scripts test_lint_viper 8 <out>
    python3 S/tools/lint_shards.py X/scripts test_lint_mutate 3 <out>
(run from S/tmp with TMPDIR=S/tmp CERASTES_JOBS=1; the first took up to 50 min a shard under today's load; the second has never completed on these files).
What did run: my last whole run of test_lint_viper was on an earlier file; its failures were (a) a message I had reworded, (b) a helper of mine that shadowed the lint's `member_chain` (below), (c) the assertion of
question 1986, (d) a test that wraps `app_guard_quantifier_problem` with its old parameters. All four are mended; every class that failed was run again and passed. Classes run on the final file:
MemberArrayArgumentTests 35 OK; with PartCSecondPointerTests and PartETsarrContractTests 48 OK.

## What the lint now reads (each at its printed form)
Member block `member(C, k)` as a root of triggers, reads, antecedents, the field rule; ghosts with `_r<k>` steps; facts (a), (b), (d), never (c); framing rows in `f__wf`, loops and `check`s with bound and
flag rows asked for; applications over a member array (contract, loop, `check`, the callee's quantified clause, unindexed reads `a[r]`); the ground line `assert block_of(loc(member(X, k), c)) == member(X, k)`
(the old `perm` form is refused); binder-free reads behind their own test.

## Bug of mine, found by the suite, fixed
`member_chain` was defined twice: my helper replaced the lint's older one for matrix-member rows, so verdicts on OLD text changed. Renamed `member_block_chain`; no other duplicate name in the module. My
quantifier-only corpus re-lint could not have seen it.

## Refusals of legal text found and admitted (all fail closed before)
- a loop's framing row under a prior that reads memory, where that is word for word a clause of the loop (scalar and leaf rows too; the base binary shows it);
- a callee's `a[2]` at a global array (`fqg_app_quantified_fixed`, Commit 6's lift of item 10);
- formal class first and block class second (Audit ML 3); a ternary range in a c++20 invariant (Audit ML 4: an application's obligation line is now told by the map's words).

## Audit ML, both halves, and the mutation lane's gap
Half 1: 1 (framing row behind an application), 2 (one own test per read chain, `old` too), 3 (the tie), 4 (the end of a callee's part) taken. Half 2: 2 (trial-fix-2), 4 taken; 1 corrected in the limits; 2's L7
is no limit; 3 (L2) stays. Lane's gap: `lint_block_framing_presence` (a ghost of a global or member root with no framing row at all in `f__wf`).

## Existing assertions changed
The two of question 1985 and the one of question 1986. The mutation FILES tuple gained seven `fq/member_*` fixtures (input, no count moves; the new mutants are in the existing `fq-block-*` classes).

## Other runs
- Self-test `fqa_*` (41), F2 tests and doc examples (c23, c++20), il-analyst-l4's probes and drafts: clean; the 90 texts emitted with S/frozen/m2 (ground lines then in the OLD form): 0 problems on the file before
  the ground line's change. h1, h3, h6 emitted with X's build with the new form: clean.
- Battery: member and block fixtures, all FQ classes: the only lint-clean mutants were two over an unheld read that is the dummy, and rows my generator mislabelled (mended). member_pair (two arrays, two
  binders, both orders): 1,137 mutants, 0 clean.
- Corpus: S/m2-v0/st whole (6,050 cases) and the 1,816 distinct quantifier/table files of S/m1-v0, 7,866 files: 0 problems (only the per-directory no-MANIFEST message). On the lint just before the
  ground line's new form and the `member_app_problem` wrapper, neither of which changes a verdict on a text without a ground line. S/m2-v0/vpr (being regenerated) was not linted.

## Final limits (for record 0082 item 11)
L1 a call's row (and a scalar use in a `check`): a chain over a member or global slot is not asked to hold the array's own test (reads the dummy; Silicon's own precondition stands behind). Carrier being landed.
L2 an application's obligation lines over a member array in a loop: presence not asked (carrier: `inloop` of auditor-ml/pm/appu.c).
L3 a narrowed test of a member array's place named through a temporary (`t__`) inside a pointer class's quantifier in a loop: not judged.
L4 the same wrong member array (or the other structure's) in every place of one clause.
L5 an unheld member array's read is the dummy: its trigger and ghost's block are not judged (no verdict depends).
L6 a `check`'s `wildcard` row's index over another base of equal value (no verdict).
L8 a tie (b) of a member array's ghost to another read's scalar ghost (`hv_e<n>` names no root).
L9 an application's quantified obligation row of an `f__wf` method dropped whole.
L10 a framing row dropped where another row of the method names the same ghost (carriers: `two`, `lost` of auditor-ml/pm/pres.c).
L11 a test narrowed by a further conjunct, or negated (older).
F3's carriers (S/carriers-f3.md): limit 2 is closed only where the dropped row is the only one of its ghost (`l2_past`, `l2_struct_past` are refused now); the other rows stand.
