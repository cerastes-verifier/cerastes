# Re-read PL (M4.5f5 session 3): the lint fixes after Audit PL (SNAP 42d817cc against 50b6d599, oracle e3ce20d3)
(saved by the orchestrator from the auditor's hand-back, in substance; mutants in
/tmp/claude-1000/s/204128943183/scratchpad/rr-pl/)

## Verdict
Acceptable: both blocking holes closed for every variant built; nothing the encoder writes refused; the 128-bit range
exact; the duplicate gone and the count right (2059). No blocking issue; one should-fix, five notes.

## Answers
(1) Holes closed: Audit PL's shallow/cross files refused (cross at both predicates); N13, M13, N31, Q1 refused; of Audit
PL's 64 mutants only the listed admissions (id_*, N00, M09, M10, M13b) lint clean; 142 mutr verdicts identical to OLD;
102 new mutants (a payload type set to every link type, a unit replaced by a payload entry, a nested unit anywhere in a
clause, a payload entry inside a clause): none that should be refused lints clean (OLD admitted 22); a typedef cannot
give one structure two field types (lower.cpp:3451-3481; probe enc/x1.c). (2) 0 refused: p2's 9912 files (1028 with
PL_, 106 with payload entries), lint-owner-regen 386 files, the 382 base files (identical to the oracle), 70 fixtures;
two predicates sharing one payload type lint clean (enc/x2.c); a pointer to the node type inside a payload structure
clean. (3) i128/u128 exact (bounds +-1, other widths and suffixes refused; the fixture byte-identical to probe k8).
(4) The duplicate gone (e3ce20d3's text plus two insertions; 171 classes once each; the same for all 11 scripts/test_*.py;
1937 -> 1948 bound methods; Ran 2059 tests). (5) The twins test what they say (nine weakenings, each killed by its twin).

## Issues
1. Should fix (test gap): no real output exercises the 128-bit path (no v_i128/v_u128 in p2's regeneration; no tests/
   case with an owning `__int128 *`): add a tests/memory case from probe /tmp/claude-1000/s/204128943183/scratchpad/
   pp/k8.c.
2. Note: test_lint_viper.py:27765 asserts a count with no fragment; the payload-to-link message (lint_viper.py:5435-
   5438) is pinned only by the synthetic twin (:27773); in file-level twins the unit-side check fires first.
3. Note: the fragments at test_lint_viper.py:27610-27613, :27635 are the generic prefix "payload clause".
4. Note: the hygiene check sees top-level classes only (OLD's duplicate also redefined 7 top-level functions; none at
   SNAP).
5. Note (inherent, listed): the type rule needs a unit of some PL_ predicate over the type in the file; a shallow
   payload entry over a node-typed member with no predicate for that type is the correct encoding of another legal
   program (check.cpp and the encoder stand behind it).
6. Note (the auditor's conduct): with `pgrep -c java` at 20 it started one token-check JVM (~15 s): over the 12 cap.
