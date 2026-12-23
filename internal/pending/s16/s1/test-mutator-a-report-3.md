# test-mutator-a, report 3 (S16 s1, lane A): the advisor's Needs runs

**Outcome: all three hold for the narrower rule** (by hand edit of the emitted Viper, c23; no build has the rule). [R]
Details and the logs' names: `S/test-mutator-a/needs.md`; hand edits `S/test-mutator-a/hand/` (`hand.py`).

1. **Two-leaf cover** (`_leaf`, `_leaf_leak`): the contract is well-formed with the clause reading `*r` through record
   0054 item 7's routing; positive verified, twin reports the leak row alone. No routing change needed.
2. **Mixed cover** (`owning_cover_mixed_{nobody,body}` and twins): both positives verified, both twins report one
   error. **Two-call callers: 41 s without a body, 38 s with** (one run each, 1-min load 7 to 8; base 15 s, 24 s).
   Not the 170 s the advisor feared, but two thirds of the 60 s.
3. **Carried, no body** (`requires(p == NULL)`): a must-verify candidate exists: base `invalid-free`, narrower form
   verified. Its no-free twin **verifies on the base** (727's shape through a carried closure) and reports `leak` by
   hand. Both in `S/test-mutator-a/candidates/`, not in the set: your call. I would add the pair: it is the only
   end-to-end test of the bodiless carried conjunct on this base (A6 has a self-test text pin only).

## For the record text
- A contract without a body over a mixed cover passes its own pairwise row only if the carried term is ruled out
  (`requires s->a == NULL`, with the tie on `s->a`). A6's "the carriers fail unless requires rules the cover out"
  applies to mixed covers too.
- With a body, a mixed cover whose carried member may hold a block at the return of the plain member reports **two**
  errors at one line (the hold row and "returns `s->a` and `*r` ... may be the same object").

## The set now: 24 files (9 positives, 15 negatives), every positive with a twin
- Restored `_double_free`, `_false_check`; added the mixed two pairs. `_calls` as drafted.
- Three real-cell calls: `S/parked/owning_param_nobody_three_calls.c` (il-analyst-a's `p6.c`), for the timing.
- My own draft errors, changed after a first run and logged in `prereg.md` (question 160): the mixed body caller
  leaked `v.a` (added `ensures s->a == cerastes_old(s->a)`); the interior twin reported two rows (added
  `requires s->a == NULL`, now L26 once).
- The first hand edit of the body form left the rows inside an `if` under `false` (indentation); caught by a check
  before any run of it, fixed: 27 rows. `classify_va.py` should not assume two-space rows.
- Not run: c++20 by hand; lint; `--check-headers`. Positives pass gcc, g++, clang, clang++ `-Werror -fsyntax-only`.
