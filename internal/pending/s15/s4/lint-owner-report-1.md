# lint-owner report 1 (S15 session 4): Audit AL2 F1 to F3. ALL THREE FIXED; the four files and `scripts/testdata/part_sp/` are final (own commit). Counsel calls: none.

Files [R]: `scripts/lint_viper.py` (3dc96c6e), `lint_mutate.py` (3a88e151), `test_lint_viper.py` (995b2c88), `test_lint_mutate.py` (81045034), NEW untracked `scripts/testdata/part_sp/` (20 files: needs `git add`).
F1 accepts a keep row `(C) ==> (h_post == h_pre)` only if C is a range, structure/row cover, one-cell `(E == p)` or `||` of these (guards in front) over ONE address E that is `h`'s own:
 the place the ties give h; for an untied h, an E the body reads, named by no tie and no other ghost's keep row, read by the method or `pf_` function at a field h's type fits. A pointer range or cell
 also needs a `requires` share of it with its `ensures` partner, same bounds, exactly their guards (an `owns` atom lends none); a global block must be a tagged `const` one, unguarded.
F2: a tie `hvq_..(i) == h` only where h's place is element `i` (leaf steps) of the ghost function's own pointer. F3: `C ? A.v : (K ? A.v : 0)` as a whole call argument, C a pointer's cover of A, is read.
Mutants: new classes `ro-arr-keep-condition`, `ro-arr-hvq-tie` (any tagged file): 176 over the 90 baseline files with such rows, all refused (the base lint passes all 176) [R lint-owner/mut.log].
Proof [R]: baseline `base/vpr` and `base/st`, 0 reports with the final file (only line: st "no MANIFEST") [R lint-owner/final-base.log]. Whole suites on the final files: `test_lint_viper` 3438 tests, `test_lint_mutate` 219, 48+24 shards, 0 failures, 0 errors [R lint-owner/suites/r1].
 The new tests fail on the base lint (14 failures, 1 error) [R]. Not run: Silicon, `check.sh`.
Existing tests changed, please review (no `expect:`): `ElementTieTests.test_a_cover_of_a_structures_cell_needs_its_bounds` bounded a free `x`; now the element slot as emitted, two more refused forms. `RoArrClassTests`: 17 classes to 19, two files added.
For the notes, fail closed, the same on the base lint (refusals of right programs, keep rows not among them) [R lint-owner/vpr, probe]: beside a `const` array named in a contract, two or more pointer atoms; a one-cell `reads(*t)`/`reads(s[1])`;
 a guarded `reads_range`; a range at an offset; a structure's range with a table read; a `const` table of structures or a `const` structure with an array, read by a variable index (probes `m1.c`, `m3.c`).
Still admitted: F2 is held only in a file with a `const` tag (`wf_fact_verdict`, M4.5e3's, still takes a tie to the wrong ghost in an untagged file, as AL2 says); formal ghosts `hv_<n>` are not read.
Snapshot of the final files (F1 to F3 only, for the small commit if the shared files are edited since): `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/lint-owner/final/` (the four .py and testdata/part_sp).
