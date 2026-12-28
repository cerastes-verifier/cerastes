# lint-owner-d report 1 (S15 session 2): the red fixture, then Audit GL3's points

`S=$W/build/s15/s2`, `G=$S/g2-wt`, `L=$S/lint-owner-d`. All changes are in `$G`; nothing in `$W`, no commit, no counsel call. Claims are [R] unless marked [I].

## Outcome
The red fixture, B1, S1, S2 and the fixtures are done. **S3's position rule is not built** (below). Both whole suites pass on the final files: `test_lint_viper.py` 253 classes, 3212 tests, 12 shards, all OK (`L/tlv/`); `test_lint_mutate.py` 45 classes, 195 tests, 8 shards, all OK (`L/tlm/`). `--check-headers` 14636 of 14636.

## Take into Commit 4 (from `$G`)
- `scripts/lint_viper.py` 90308cc186420534237367bf8c9dd1abcf17427c5c036bf7d9853e7394efef85
- `scripts/lint_mutate.py` 3af994c21fc9fc039d831e530f5709cb7cd1fb20870b4ddacc42d6ccb462fe84
- `scripts/test_lint_viper.py` fdd0977243a600b9a099bb7a6980999c83999ba0d0cd64a97ad2c0d93b216359
- `scripts/test_lint_mutate.py` 2f2e53a26c316fbebf275ef5485a4b5b5b0d45db6547dbebb3d76a0c576095b2
- `scripts/testdata/part_g2/` whole (untracked; now 21 fixtures)
- `tests/memory/const_stat_struct_lend_loaded.c`, `tests/memory/negative/const_stat_struct_lend_loaded_wrong.c`: the original forms restored; both modes on `frozen/g2b` 12 passed, 0 failed; their Viper lint-clean.

## What changed, and what each rule accepts
1. **The red fixture** (`real_five_global_shapes_g2`): counsel's cause confirmed. I did not apply the tagged filter to untagged files. In a file with no tag, the witness measure ignores only the "(question 380" reports on `program_start`'s first `ensures`, which Commit 3's lint never made there; everything else it measured before, it still measures.
2. **B1:** `ro_empty_split` also accepts `A.v_ptr_<t>` of a known address `A` (a name: a method's `Ref`), and its `lvloc(block_of(..))`. New `ro_loaded_pointer`; `ro_known_address` is unchanged.
3. **S1:** `ro_struct_wf_row` refuses a condition whose `loc(..)` holds the block's name or a bare `@ad<i>` once the own addresses are out (`ro_respelled_address`); a read `@ad<i>.v_T` is allowed. The refusal's message is the "names a `const` object's .. block in a method that holds no group" one.
4. **S2:** `lint_facts_row_member_paths`, every file: a global of the facts row whose entry names a type with an allocation states that allocation's (path, N) set exactly. A line question 380 already reported is not reported twice. 0 real files refused.
5. **Fixtures:** replaced 6 that differed from `g2b` (`struct_arg`, `beside`, `contract`, `leaves`, `reads`, `split`); the other 12 are code-identical. Added `struct_lend_loaded`, `struct_nested_lengths`, `mutable_nested_lengths` (the three of items 2 and 4).
6. **Mutator and tests:** class `ro-st-facts-length-swap`; `ro-st-wf-equate` also respells an own address with an index that reads a name; `AuditGL3Tests` (on the previous lint it fails).

## For the orchestrator
1. **S3's position rule cannot be built from what the lint reads** [R]. A user's own false `requires` is the only row at its position in the whole file (`L`'s check of `lint-owner-c/s3/contra_req.vpr`: line 75, position 8:5, no other row). So "a clause's position" has no independent record in the Viper or the map, and any rule of that kind refuses that real program. A rule comment now says so. Refusing only position 1:1 would catch the auditor's one edit and nothing else; I did not add it.
2. **Two existing test expectations changed; please review them.**
   - `S16EmptySplitTests`, form "an expression" (`lvloc(block_of(v_p__0)) == lvloc(block_of(p_p__0))`): **it was already failing on the lint as handed to me** (a third red test, from Commit 4's widening). The lowering writes this form in real programs: 27 of the surveyed files need it, e.g. `audit-gl3/c/wfg.c` (`f(&a, &b)` beside a `const` structure), line 155 (`L/namesplit.txt`). The lint stays; the test now lists the form as accepted and refuses `lvloc(..) == p_p__0` instead.
   - `WitnessTests::test_an_entry_for_a_cell_only_structure..` (question 432's pinned admission): the RENAMED half is now refused by S2, the dropped half stays clean. Question 432's entry should say so.
3. **Still admitted** (not in my brief): the formal's ghost in an `(A == B)` row is tied to no side (GL3 S1, "older"); the path check reads terms rooted `loc(GB(), 0)` as written, a root index spelled otherwise is checked by (k, N) only [I].

## Proof
- Corpora, 0 files with reports: base 22,755; `pg2b` vpr + st with `orch/vl` and fixtures 23,555; lint-owner-c's new set 34,676 (`L/final-{base,new,old}.txt`). These ran before the last edit, which only drops a second report on a line already reported, so no file can become reported [I].
- Mutants on the 9 replaced or added fixtures, every `ro-*` and `held-*` class, unsampled, both scopes: 0 clean, 0 regressions (`L/mut-{contracts,trusted}.txt`).
- `witness-*` against Commit 3's lint, both scopes, 152 files (102 real untagged files with structure globals, `audit-gl2/c`, fixtures): 0 regressions (`L/wit-*.txt`). 4 of the 152 are old fixtures that all three lints refuse alike.
- 675 audit edits: none refused by the lint before this change is clean now; 12 more are refused (`L/edits.txt`). Against Commit 3's, the one `oob*` edit that is clean is `oobHK-5-othertype` (the listed older admission).
- Not run: `check.sh`; Silicon.

## Processes
None of mine is left.
