# test-mutator-b report 4: the 45 drafts landed and run on `frozen/u2` (9889b5b49d)

**All as registered: 90 of 90 runs (45 files, both modes); no line changed [R: `drafts-u/outputs/u2/results.tsv`].**
- Landed 22:55:28Z: 45 new files in `tests/memory{,/negative}`, `negative/own_via_limit_unset_link_written_unfold.c` deleted in the working tree (no git command). Headers 15371/15371 [R]. The landed files equal the drafts byte for byte.
- `condcheck.py frozen/u2/cerastes`: 0 problems. Every function with a written step has u1's conditions; no function without one has a condition [R: `test-mutator-b/condcheck.u2.log`].
  The `case` files have no u1 reference (refused there): `read_in_a_case`, `read_in_default`, `read_negated_in_a_case` hold 1 condition, `read_return_in_a_case` 2 (its two returns).
- `root_null` and `root_null_link`: `.vpr` and `.map` u2 == w0 byte for byte, both modes [R: `cmp`].
Waiting: the run through `run_tests.py`, `run_contracts`, the mutants. No processes of mine running; no counsel calls.
