# edg-box, report 2a: the tip side at 26e955d4da (short; report 2 has the complete table for the later tip)

Tip `26e955d4da1febaa6a1ec73c5476c6e133de47cd` (the message said `26e955d4da4`, one character off; this was `cerastes-m5b`'s head),
cerastes `2b89274e95` (landed `788cb96544` moves nothing under `src/` or `tests/`), pin `c8a18a5c47`. All steps ran; 8 jobs. [R]

- **No must-fail test would verify.** 15,528 `.vpr` and maps identical to `pin4`; 6 gone (the three `fnptr_typedef_repeated*`
  tests, question 744, now refused). The only rejected test now accepted: `reject_pragma_gcc_diagnostic.c` (`d2a3c083a1`).
- **Ghost code and lemmas** (392 files): no verified or `error` test is refused (634 Viper and map entries identical). Two new
  diagnostic changes in the family: `lemma_reject_call_in_code_before_lemma.c` L16 and `lemma_reject_call_later_lemma.c` L18
  (c23): `cerastes-ghost` to EDG's `spec_only_redeclares` (#3640), same line, `ffe55e1e63`; both `expect:` lines would change.
- **`run_tests.py`** on the 617 files: 1,459 passed, 8 failed (the six known + those two), 2 skipped (macOS); native-ok clang
  381, GCC 381.
- **Row Pc + A:** all `.vpr` identical to the tip's: no verified or `error` test refused; 43 rejected runs, 26 files change
  (Pc 34 runs, 21 `pp_*` files; A 9 runs, 5 files); listing and page examples unchanged. The front end's `noreturn` events are
  gone (`1fb8e95a7b`): no `noreturn` event without an IL entry anywhere, so its 3 runs of the older row are gone too.
