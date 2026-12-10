# edg-backend report 6 (M4.5f3 session 1): step 1, N11 (the header's placement)

Outcome: DONE. Every A2 addition to `include/cerastes.h` is now at the END of the header; no existing line moved.

- [R] `git diff include/cerastes.h`: 37 insertions, 0 deletions (`git diff | grep -c '^-[^-]'` = 0), one hunk at old line 185 (after
  the `#endif` closing the C++ spec-function block). Order at the end: the sequence block (comment, `struct cerastes_seq_tag_`,
  typedef, `cerastes_seq(T)`, the four `extern "C"` declarations, the seven operation macros), then one
  `#ifdef CERASTES_ATTRIBUTES_ ... #else ... #endif` holding `CERASTES_GHOST` / `CERASTES_LEMMA` (the attribute forms; empty
  macros natively), then the existing last line `#endif // CERASTES_H` (the only existing line that moves, now at 222;
  nothing quotes it). The ghost macros left the two attribute branches at lines 71 and 89.
- [R] Build: `flock build/m4.5f3/build.lock cmake --build build/cmake`: "ninja: no work to do" (the header is read at run time, not compiled in).
- [R] The two warning texts are back to the base's: `scripts/cerastes-fe.sh --c++20 --brief_diagnostics --display_error_number --no_colors
  tests/annotations/negative/macro_define_cerastes_old_value.cpp` says "declared at line 148", `macro_define_cerastes_unfolding.cpp`
  "declared at line 150" (the frozen R texts in `build/m4.5f3/s1/commit-r/rej-out/` say 148 and 150).
- [R] Format: `$CERASTES_CLANG_FORMAT --dry-run -Werror` on src/backend/*.{cpp,h}, src/driver/*.{cpp,h}, include/cerastes.h: exit 0.
  (Not `scripts/format.sh`, which rewrites the il-analyst's files.)
- [R] Header positions quoted in goldens/maps: `grep -rIn "cerastes\.h" tests scripts/testdata` with a position pattern finds
  nothing; the only non-source file under those trees that mentions the header is `tests/README.md` (prose, no line numbers); no `.golden`,
  `.vpr.map` or `.vpr` quotes it. Prose citations of `cerastes.h:NN` exist in `internal/il-inventory.md` (e.g. :92, :134, :77-85),
  `internal/decisions/0071`, and `internal/pending/*`: all name the base's lines, which are valid again; none of my A2 text cites a header line number.
- Not run: the test-mutator's `SequenceHeaderPedanticTests` (asked to ask first): please say go, or run it yourself (it is quick).
- Processes: none running. Files changed this step: include/cerastes.h only. State file updated.

Standing by for step 2 (joint proof of Part A on the freeze you name; Audit A's fixes in src/backend).

## Addendum: the two A2 changes before the joint freeze (done; build ready for the freeze)
- (1) [R] `src/backend/encode.cpp`: `mark_exact_length(n)` after the count operand of `_take`/`_drop` is read, `mark_exact_length(i)` after the index of `_at`
  (and the comment on `mark_exact_length`). Built with flock (links clean). `build/cerastes verify tests/annotations/seq_len_as_count.c --std=c23|c++20
  --cerastes_verify_selftest=silicon_timeout --keep-vpr=...` (vpr in `build/m4.5f3/s1/edg-backend/n6/lc.*.vpr`): no "fits"/conversion row in either
  mode; the only rows are item 5's bound rows (`sq_len(a) < 0 || ...`). clang-format check on encode.cpp: exit 0. No Silicon was run.
- (2) [R] `tests/annotations/negative/seq_reject_local.c` (the `[[maybe_unused]]` spelling), `build/cerastes verify --std=c23` and `--std=c++20`:
  exactly two errors in each mode, `#cerastes-sequence` at line 13 and at line 18, nothing else.
- Header still unchanged by this (N11 result stands). SequenceHeaderPedanticTests still not run (awaiting your go).
