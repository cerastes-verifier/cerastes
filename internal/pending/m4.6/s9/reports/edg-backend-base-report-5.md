# edg-backend-base report 5 (session 9): proofs of question 663's rule, final build frozen/p5

S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9. Outputs in S/proof-p5/. [R] = from commands I ran.

**Outcome: all three proofs pass as pre-registered, no STOP.**

Method as for p4 [R]: frozen/p5 SHA256SUMS verified OK; run from $W; S/proof-p5/bin/ holds `cerastes` and `cerastes-fe` symlinks to frozen/p5 and `cerastes-fe.sh` (a copy of $W's script with ROOT fixed to $W and the final `exec` pointing at frozen/p5/cerastes-fe), passed as `--bin-dir`. At most 2 runs at a time, no run_tests.py.

## (1) Rejections and raw texts [R]
- `rejections.py -j 1 --bin-dir proof-p5/bin --base base/rejections.txt`: 4731 runs, 6873 lines (base 4602 / 6742), exit 1 only because of additions: 129 `added:` entries, **0 removed, 0 changed, 0 MISMATCH**. 127 are `tests/memory/negative/reject_trusted_ptr_cmp_*`, 2 are `tests/memory/negative/trusted_ptr_cmp_ord_null_string.c` (both modes); nothing else (0 not named *trusted_ptr_cmp*). Tags of the added lines: 116 unsupported_expression, 8 unsupported_annotation, 4 cerastes-string, 2 spec_only_bad_form, 1 unsupported_annotation_expression. (631 s; rejections.log, rejections.txt)
- `rejtexts.py proof-p5/rej-out proof-p5/bin -j 1`: 4731 files, every run exit 2 (240 s). Against base/rej-out (`python3 proof-p5/cmp_rej.py`; normalizes the base-wt, $W, frozen and bin paths and the relative `build/` command prefix of base): only in new 129 (the same files), only in base 0, **text differs 0**. Every existing rejection test is identical in tag, line and raw text.

## (2) VIR self-test of p5 [R]
- proof-p5/st/: 4755 lowering cases written, 1418 rejection cases checked, **0 problems** (16 s; st.log).
- BASE lint (S/base-wt/scripts/lint_viper.py, CERASTES_JOBS=1, `st/*.vpr`): **"4755 files clean", exit 0** (573 s; st-lint.log).

## (3) Base lint over regen5 [R]
- il-analyst-663c/regen5/: entries named *trusted_ptr_cmp* plus the 4 `old_loop_entry_given_(equal|plain)` files: 116 files (proof-p5/lint-list.txt). Base lint, CERASTES_JOBS=1: **"116 files clean", exit 0** (16 s; new-lint.log).

Nothing of mine is running (ps checked); nothing under $W src/tests/scripts/internal/doc touched.
