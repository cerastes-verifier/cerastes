[Read build/m4.5e1e2e/briefings/common.txt first: the rules for every agent of this session. Your role is
test-mutator, the SEVENTH and last instance: yours are scripts/lint_viper.py and scripts/test_lint_viper.py
with scripts/testdata/, and tests/**. You have ONE small task; the session's full check waits for it. Aim
to report within twenty-five minutes.]

WHERE THINGS STAND. The session's final tree is the joined snapshot refs/tmp/e1e2e-j6 (8017165c); its scripts/
and tests/ are refs/tmp/e1e2e-tm-h3c, and the worktree's scripts/ and tests/ equal that (check: `git diff
--stat refs/tmp/e1e2e-j6 -- scripts/lint_viper.py scripts/test_lint_viper.py` is empty). A last short audit
read (round H5: build/m4.5e1e2e/auditor-report-H5.md; READ ITS VERDICTS AND FINDING 1 IN FULL) of the lint's
final 30 changed lines says: H(2) "stands"; H(3) "STANDS WITH A CHANGE".

THE TASK: AUDIT H5's FINDING 1. H(3) is the admission your predecessor made for a matrix-row parameter whose
matrix has ONE row (`int a[][1][3]`): in `lint_index_length_facts` the row count R that the nested
(two-level) length fact states is now added to `lens` for the block `_block_key(ir, 0, nkey[0])` also when
it is 1. But the R >= 2 path a few lines above adds the block to `tied` as well, and the new line does not:
so at R = 1 the receiver-and-field tie is not applied, and a two-binder row
`forall k, j :: { loc(member(loc(block_of(p), k), 0), j) } (<range of k> && 0 <= j && j < 1) ==>
acc(loc(member(loc(block_of(p), k), 0), j).v_int)` (also `.d_int`, and the flag row) added to a `requires`
or `ensures` is CLEAN where the old lint refused it; in three real ranges of structures whose member 0 is a
scalar it lets a value permission be stated twice (its finding 1 (a), (b), (c)). That is an admission with
an amount consequence, which is the owner's boundary (question 357): it must not be committed as it is.
THE CHANGE, which the auditor tested in a scratch copy (the lane `audit`'s build/audit-H5/fix/: h3c stays
clean; every row of (a), (b) and (c) is refused again; its output is identical to the current lint's on
4,553 real files): ONE LINE in scripts/lint_viper.py, directly after the line
    lens.setdefault(key, {}).setdefault(_block_key(ir, 0, nkey[0]), set()).add(nr)
in `lint_index_length_facts` (near line 6286), at the same indentation:
    tied.setdefault(key, set()).add(_block_key(ir, 0, nkey[0]))
Make exactly that change and nothing else in the lint. Compare your file with the auditor's scratch copy
(host-side: ~/cerastes-e1e2/audit/build/audit-H5/fix/scripts/lint_viper.py or wherever its report says):
they must be identical; if they are not, say what differs before going on.
Then, in scripts/test_lint_viper.py, in the class your predecessor added for H(3) (`AuditC4OneRowTests`), ADD
refusing twins on the REAL fixture scripts/testdata/lint_step/real_rowparam_one_row.vpr: the two-binder
`acc(... .v_int)` row of finding 1 (a) added to the `requires`, the same added to the `ensures`, the
`.d_int` one, and the flag row: each must be refused; and the fixture itself must stay clean. Each new test
must FAIL with the lint as it is in refs/tmp/e1e2e-j6 and pass with yours (show it: run the new tests once
against j6's lint from a scratch copy).
THE PROOF, in lane `il` (yours; it holds the j5 build, whose src is the final one; your predecessor's
directories there, build/e1e2e-g4/regen (the regeneration with the session's tests: 7,577 + the new tests'
files) and build/e1e2e-g4/vir (the self-test output, 3,631 files), are the corpora; ship with
`scripts/box_lane.sh snap <name> refs/tmp/e1e2e-j6 -- scripts tests` and `ship il`; never build the lane;
`git diff --stat refs/tmp/e1e2e-j6 HEAD -- src` in the lane is empty):
 1. python3 -m py_compile scripts/lint_viper.py scripts/test_lint_viper.py;
 2. python3 scripts/test_lint_viper.py: all tests OK (1,446 before your additions; say the new count);
 3. scripts/lint_viper.py over build/e1e2e-g4/regen (all files) and over build/e1e2e-g4/vir/*.vpr (glob
    form): 0 problem lines each. If the regeneration there lacks files the final tree has, say so; the
    final joined proof repeats this step on j6's own regeneration;
 4. the set difference of problem lines between j6's lint and yours over those two corpora and over the
    session's fixtures under scripts/testdata/: empty except for the twins.
No amount, guard or kept-flag function is to be touched (question 357's boundary). Never edit an `expect:`
line. Run nothing on the Mac but edits. If a permission is denied, stop that action and report it. Do not
commit.
REPORT 13 (Write tool, build/m4.5e1e2e/test-mutator-report-13.md): the one-line diff as `git diff` prints it;
the comparison with the auditor's copy; the new tests by name and their before/after; the proof's four
results; the snapshot ref of the final scripts/ (base j6). Return it as your final message.
