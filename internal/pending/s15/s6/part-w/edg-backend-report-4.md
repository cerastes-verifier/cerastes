# edg-backend report 4 (S15 session 6): the inverse tool for Part W, and encoding.md

Outcome: done. `unowned.py` gives back, byte for byte and map included, the build-before text of all five `.vpr` of T-W item 8.
No verifier run, no build, no C++ change, no counsel call. No wrong program seen.

## Files (all under /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15)
- `build/s15/s6/tools/unowned.py` (`NEW_TREE BASE_TREE [--list F]`, `IN.vpr OUT.vpr`, `--test`); line added to `tools/README`.
- `internal/pending/s15/s6/tools/unowned.py` (the same file) and `README`.
- `internal/encoding.md`: Part W's two passages and the root word, in "Members that are `const`: the VIR and the lowering";
  the old sentence "A loop invariant's written atom asks `write`" now points to them; the map word bullet names the root words.

## What was run
- `unowned.py --test`: ok (log `build/s15/s6/edg-backend/unowned/selftest.log`). Refused: one more changed line; a row for a leaf
  that is not `const`; each added line of its sample dropped; a root word with no atom; a changed map row.
- Proof over item 8: the frozen base binary, without Silicon, over `w1-wt`'s `const_mem_loop_owns_block.c`, `_decl_local.c`,
  `_decl_param.c` (`edg-backend/unowned/before5`) against the same five files of `w1/vpr` (`unowned/new5`):
  `5 programs: identical 0, restored 5, failed 0` (list `unowned/restored5.txt`).
- The `w_*.c`, `w2_*.c` probes of `hand-w`, base against `frozen/w1`, without Silicon (this reaches the `const` array part
  shapes, which item 8 does not): 28 programs, identical 2, restored 26, failed 0.

## Limits of the tool
- One added line cannot always be required: the kept-values invariant of a `const` array part under `aw_av < write`. The
  lowering writes none where a call of the loop takes the part (`unsaid`), so in a loop with any call a text without it is
  accepted. Such a text only has a weaker loop invariant. In a loop without a call, dropping it is refused.
- The scalar value snapshot that such a call removes is not put back: that program fails the comparison (fail closed).

## Not done
- The whole-tree comparison `unowned.py w1/vpr base/vpr` (w1's regeneration was still running). `check.sh`: not run.
