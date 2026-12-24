# edg-fork-m-2, report 6a (2026-12-24 05:39Z): the audit's fixes assembled

**Tip: `cerastes-m5b` = `6cf63d29dd7b9c7c0cc0e00b999fc8d10a705dee`**, binaries `$S/m/tip2-bin`. Worktree clean, not pushed.
- Seven clean picks (`range-diff`: all `=`): `9b9b68ac0e` `0905e6a90d` `0cb1edf820` `c6f1b39f28` `c2a98463af`
  `3974e59437` `6cf63d29dd`, on `d1357ec5e7`. 0 `warning:` lines after each. No trailer.
- Tests on parent and self (`m/pick-<commit>.txt`): friend 6 of 6 fail on the parent, block-extern 11, using-name 10; all pass
  on themselves (`cpfe`, `cpfe-cp`). `655449b6f5` (`overload.c`, behaviour) brings no test file of its own; the other
  three without tests are text, wrapping and a declaration.
- All `GH-*` (253 files, 1612 cases, `m/ghdiff-tip2-vs-*.txt`): against `tip1-bin` only block-extern, mixed-friend,
  using-name and `GH-spec-only-inst` 7 differ; against `base-bin` only tests of this session, **case 7 reads as before
  again**.
- The 24 new test files in the verifier's mode forced (`m/forced-tip2.txt`): 0 failures.
