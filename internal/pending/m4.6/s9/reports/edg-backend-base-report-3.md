# edg-backend-base report 3 (session 9): proofs of question 663's fixed rule (frozen/p4)

S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9. Outputs in S/proof-p4/. [R] = from commands I ran.

**Outcome: all three proofs pass as pre-registered, no STOP.**

## Method [R]
- frozen/p4 SHA256SUMS verified OK. Run from $W (p4 was built there: the vlibc fixture paths match, no workaround needed).
- p4 needs its own front-end wrapper: `scripts/cerastes-fe.sh` sources $W/build/env.sh, whose CERASTES_FE is the session's own build. I made S/proof-p4/bin/ with `cerastes` and `cerastes-fe` symlinks to frozen/p4 and `cerastes-fe.sh`, a copy of $W's script with ROOT fixed to $W and its final `exec` pointing at frozen/p4/cerastes-fe (nothing else changed), and passed it as `--bin-dir` to `rejections.py` and `rejtexts.py`. The runs used $W's tests (other agents write there: see (1)).

## (1) Rejections and raw texts [R]
- `rejections.py -j 1 --bin-dir proof-p4/bin --base base/rejections.txt`: 4721 runs, 6863 lines (base 4602 / 6742: +119 runs, +121 lines), exit 1 only because of additions. 119 `added:` entries; 0 removed, 0 changed, 0 MISMATCH. 117 are `tests/memory/negative/reject_trusted_ptr_cmp_*` and 2 are `tests/memory/negative/trusted_ptr_cmp_ord_null_string.c` (both modes, a 663 test whose tag is cerastes-string), i.e. the 663 family; none is a heldgroup_lend test. Tags of the added lines: 106 unsupported_expression, 8 unsupported_annotation, 4 cerastes-string, 2 spec_only_bad_form, 1 unsupported_annotation_expression. (342 s; rejections.log, rejections.txt.)
- `rejtexts.py proof-p4/rej-out proof-p4/bin -j 1`: 4721 files, every run exit 2 (254 s). Against base/rej-out (`python3 proof-p4/cmp_rej.py`; normalizes the base-wt, audit-p, $W and bin paths and the relative `build/` of base's command lines): only in new 119 (the same files), only in base 0, **text differs 0**. Every existing rejection test is identical in tag, line and raw text.

## (2) VIR self-test of p4 [R]
- proof-p4/st/: 4748 lowering cases written, 1399 rejection cases checked, **0 problems** (41 s; st.log).
- BASE lint (S/base-wt/scripts/lint_viper.py, CERASTES_JOBS=1, `st/*.vpr`): **"4748 files clean", exit 0** (304 s; st-lint.log). The case refused with p2 (`pe_ok_tie_through_owning_chain`) is clean now.

## (3) Base lint over 663's new and rewritten Viper [R]
- il-analyst-663b/regen4/: entries named `*trusted_ptr_cmp*` plus the 4 `old_loop_entry_given_(equal|plain)` files: 108 files (proof-p4/lint-list.txt). Base lint, CERASTES_JOBS=1: **"108 files clean", exit 0** (7 s; new-lint.log). The two files refused with p2 (`trusted_ptr_cmp_ni_guard`, `_claim`) are clean now; I did not check why.

## Notes
- Nothing of mine is running (checked ps). Nothing under $W src/tests/scripts/internal/doc was touched; base-wt only read.
- The 119-entry count is the whole addition: if the orchestrator expected only `reject_trusted_ptr_cmp_*`, the two `trusted_ptr_cmp_ord_null_string.c` entries are the extra (a must-fail test named without the `reject_` prefix).

## Stop (orchestrator message: Audit P2 blocked 663 again; p4 will be replaced) [R]
All p4 proofs had finished before the stop: (1) rejections + rejtexts, (2) self-test + base lint, (3) base lint over regen4 are complete under proof-p4/ and are valid for p4 only (superseded when p4 is replaced). Nothing was running: `ps` shows no rejections.py / rejtexts.py / lint_viper.py of mine, and no java, z3 or cerastes of mine (the one `lint_viper.py build/m4.6/s9/base/vpr` process is another agent's, started from $W, not mine; I did not touch it). No go-q.md yet (checked 2026-12-21); waiting for it.
