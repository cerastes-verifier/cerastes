# test-mutator report 1 (M4.7 session 2, Part A): points 1 to 5 done

## Outcome
The harness reads `function-type:<row category>`, 165 `fnptr_*` tests and 35 S62 fixtures are in the tree, the two
flips are applied. **No test has been run through the verifier; every encoder outcome is a prediction** [R].
`scripts/test_run_tests.py`: **1457 run, 5 FAILED, 2 skipped** [R]. All five come from one missing doc section
(item 1 below), which is not my file.

## Needs the orchestrator
1. **`doc/modules/ROOT/pages/error-messages.adoc` has no `== function-type` section** [R] (`check_doc_examples.py`:
   that is its only problem). It needs the section and an example under `doc/modules/ROOT/examples/error-messages/`
   with `// expect: error function-type:<row> @ L<n>` (record 0076 item 18). Three failing tests print that message
   [R]; the two `DocBuildWarningsTests` copy the real `doc/`, so the same cause [I]. Related, also not mine:
   `scripts/check_doc_examples.py` (about line 1285) says "expects `error function-type @ ...`", a form that is now a
   header error; suggest it prints `function-type:<row category>`.
2. **Record 0011 item 10's row** is already in the tree (your uncommitted edit); the set and the README row agree with
   it (self-test passes).
3. **Two rows of one implementer at one conversion** (proposal, not built). Two expected lines at one line are a
   multiset, so rows with different categories, or different texts, can be stated [R]. Rows with the same category and
   the same text cannot: e.g. two `requires` clauses of one implementer both print "the precondition of `f` may not
   hold" and differ only in the note; the driver prints both (its dedup key is error plus note,
   `src/driver/report.cpp` end of `map_errors`), and the harness fails "an error is printed twice"
   (`parse_verify_output` keeps the error line only). Proposal: key the twice check on the error line plus its notes,
   which is the driver's own key. It applies to direct calls today too. No Part A test needs it.
4. **`fnptr_reject_cast_value.c` was dropped as briefed, but it is not a duplicate**: it was the only pin that a cast
   of a pointer *value* to another function type is refused (a value of one type reaching another). I recommend
   restoring it from `internal/pending/m4.7/s1/part-a-tests/` (its line is one less after the header change).
5. **Predictions most likely to be wrong on the first run** (do not edit them from the output without a reason from
   the record):
   - `fnptr_impl_needs_{owns,reads,block,global}`: one `function-type:permission`. The type grants nothing here, so a
     second row (a second permission text, or `uninitialized`) is possible.
   - `fnptr_reject_block_extern` (`unsupported_type`, at the declaration) and `fnptr_const_address_taken`
     (`unsupported_type`, declaration and `&p` on one line): the edg-backend's tags decide; please ask it.
   - The new `unsupported_expression` pins, and the older unsure tags listed in s1's `INDEX.md`.
6. `fnptr_reject_block_extern.c` pins a form Part C builds (asked for by the briefing): it flips there and belongs in
   Part C's flips.

## What the new tests require of the encoder (check against the edg-backend) [R: record 0076]
- Refused as `unsupported_expression`: `(*inc)(x)`, `(&inc)(x)`, `inc == dec`, `(**f)(x)`; the initializers
  `1 ? inc : dec`, `((void)0, inc)`, `_Generic(...)` (all three fold to `&inc` in the IL: `--il_display`, both modes,
  `_Generic` C only [R]); `?:` arms of compatible enumeration signatures (each arm compared, not the first).
- Accepted: C `apply(&*pos, 1)` read as `pos`; `int a[3]` implementer converted to `int (*)(int *)`; designators in a
  loop invariant; `const` locals and parameters.
- A cycle of two marked edges: one diagnostic, at the first conversion site in source order.

## 1. Harness
- `scripts/run_tests.py`: `function-type` in `DRIVER_CATEGORIES` (23); `function_type_row()` reads the bracket,
  anchored on the two backquoted names; plain `function-type`, `function-type:function-type`, unknown rows and a
  `:<row>` on any other category are header errors; an output message without the grammar is `unknown`.
- `scripts/viper_mutate.py`: a map entry's category is `function-type:<row>`, so a mutant that swaps one row for
  another at one conversion is not a survivor. `test_viper_mutate.py`: 76 tests OK [R].
- `scripts/test_run_tests.py`: `FunctionTypeTests` (header, output, comparison) and the pinned sets.
  `tests/README.md`: grammar, table row, the `memory/` row.
- `function_pointer_recursion` needs nothing from me; it is in `diagnostics.def` [R].

## 2 to 4. Tests
- 129 imported from s1 (139 less the ten); the "Pre-registered ... (draft)" line removed, `Pins:` remains, lines
  renumbered and each checked against its `// <- here` marker. Row categories of the 25 `function-type` tests are
  derived from record and program: `precondition` except `leaks` (leak) and `needs_{owns,reads,block,global}`
  (permission).
- 36 new: `const` (4), block `extern` (1), two spellings and `K p`/`K *p` (2), `cerastes_seq` beside a pointer (2),
  nested/argument/discarded calls (4), two calls and the unsequenced callee (3), `?:` null and mismatched arms (3),
  `requires` over a `const` global (2), array parameter (2), loop invariant (3), refused forms (7), folded `&*f` (1),
  two-edge cycle (1), the replacement twin `fnptr_designator_forms_later_needs` (1; dropping
  `designator_forms_null` left that positive without a twin).
- `tests/viper-smoke/memory/s62_a_*.vpr`: 4 positives, 31 `_fail` (the two `_unframed` controls left out);
  `ptr_weak_ens` expects two errors at one line (il-analyst: two conjuncts).

## 5. Flips
- `tests/scalar/negative/reject_function_pointer.c` deleted in the working tree, **not staged**.
- `tests/memory/negative/range_reject_function_pointer.c`: `rejected cerastes-unsupported_annotation @ L10`, its
  `Pins:` comment reworded. No other existing `expect:` line or golden changed.
- `tests/annotations/negative/seq_lookalike_const.c`: comment only (it cited the deleted file).

## Checks [R]
- `run_tests.py --check-headers`: 11136 of 11136 ok, 0 orphans; `cross_file_problems()` 0; all 40 new positives have
  an `error` twin.
- The 40 positives: 200 compiles (gcc-16, gcc-15, clang-21 in C23; gcc-16, clang-21 in C++20,
  `-Wall -Wextra -Werror`), 0 failures.
- Front end only on the 165 `fnptr_*` files (317 runs): nothing but listed diagnostics (`#137` and `#1143` by number).
- Not run: any verifier run of a test, `scripts/format.sh` (no C++ tool code of mine).
- `test_run_tests.py` took 22 min; no process of mine is left.
