# test-mutator report 7 (session 3 of M4.5e2, Task 8: C tests for audit round C-b's findings; desk work), 2026-12-04, instance 7

Worktree `.claude/worktrees/m4.5e2-s3`. Nothing in tests/, doc/, src/ or scripts/ touched; nothing committed; nothing run through the verifier; no background job; the local lane was not used. All work is in the staged copies under `build/m4.5e2/partC-tests/memory/` and `.../memory/negative/`. Read: the state file, report 6 and the auditor's report C-b in full; the audit's probe sources x19 x21 x22 x25 b07 b10 b11 b12, c3_m6 c3_m7 c3_r3 c3_r5, r07 r16 to r19 r38 to r40 r49 to r51; the zero-offset precedents (owning_beside_block_free.c, heap_loop_param_block_freed.c, heap_free_borrowed.c, heap_owning_caller_leak.c, owns_block_load_formal_and_load_same_block.c, return_same_block_two_sites.c, heap_borrow_then_free.c, heap_owns_block_value.c, heap_owning_result.c); ptr_spec_reject_negative_constants.c, ptr_spec_reject_partner_offsets.c and finish_atoms (encode.cpp ~17093 to 17147). An advisor read the first version; its fixes (a one-object twin that fails only on the one-object row, blocks written before the calls, the three F1 positives merged, `(void)` style and a null test where the contract says `r == NULL || owns_block(r)`) are in.

Runs, all "local" (this workstation), no verifier:
1. `sh build/m4.5e2/native.sh <the four positives>`: clang and gcc, c23 and c++20, rc=0 for 16 of 16 (after `(void)n;` in g, fr and forward for -Wunused-parameter).
2. `python3 build/m4.5e2/check_here.py <the eight negatives>`: ok for each (rows equal the `<- here` lines; several rows were corrected from my first guesses by it).
3. `python3 scripts/run_tests.py --check-headers` in a scratch copy of the tree (scripts, tests, include, doc examples, src/backend/*.def; the whole staged set, the 4 pin copies and the 6 doc examples overlaid; `. build/env.sh`): **7124 of 7124 headers ok, 0 orphan golden files, 1 skipped** (7112 + 12), after the last edit; the scratch copy was deleted.

## The 12 new files (4 positives, 8 negatives; all `mode: c23, c++20`)

DEVIATION from report 6's shape, for the record: the briefing asked for a positive `ptr_spec_range_offset_block.c` holding x19, x22, x25 or b07 and b11; that is ONE file (merged after the advisor's read; my first version had three). The three other positives of this task (wf_ties, folded, bool) each have their error twin, as `--check-headers` requires ("a positive test must be the twin of a test that expects an error"; a `rejected` twin does not count).

Task item 1 (F1: a block site beside a range or element atom at an offset on another parameter; exit 3 on the audited build, a fix is being built; every row below is what the RECORD and the zero-offset twins say):

| file | rows | content |
|---|---|---|
| ptr_spec_range_offset_block.c | verified, native-ok | x19 `g(b, p, n)` (`owns_block(b) && owns_range(p + 1, n)` in requires and ensures) with `forward` (parameters; lends 2 of n) and `use_g` (local `int a[4]`, a malloc'd `struct N` written first, `(void)g(b, a, 3)`, free, `r == 1`); x22 `g_elem(b, p, i)` over `owns(p[i])` with `forward_elem`, `use_elem` (`i == 2`); b11 `fr` (frees b, keeps the range at the offset) with `use_fr` (`r == 1`); x25 `mk` (`owns_block(r)` in the ensures) with `use_mk`; b07 `mk_owning` (`CERASTES_OWNING`) with `use_mk_owning` (tests NULL before `free`, heap_owning_result.c) |
| negative/ptr_spec_range_offset_block_freed_wrong.c | permission @ L15 (the closing brace of `fr_back`) | the callee frees `b` and still promises `owns_block(b)` and the range: the zero-offset row of owning_beside_block_free.c (permission at the closing brace; heap_loop_param_block_freed.c likewise) |
| negative/ptr_spec_range_offset_block_one_object_wrong.c | permission @ L24 | `h(b, p, k, n)` over `owns_block(b) && owns_range(p + k, n)`, called `h(m, m, 0, 1)` with `m = malloc(sizeof(int))` written first: the range [0, 1) fits the block, so only "the block and the range are one object" can fail (a fix that skipped the offset atoms at the block rows would verify it). Precedent: owns_block_load_formal_and_load_same_block.c (`f(a, &a)`: permission at the call; "the block is needed twice") and record 0047 item 4 ("never name one block") |
| negative/ptr_spec_range_offset_block_result_wrong.c | leak @ L29 (the caller's closing brace) | `use_mk_leak` neither frees nor returns the block `mk` gave it (heap_owning_caller_leak.c's row); twin re-pointed at the merged positive |

UNSURE (F1 family): all verdicts rest on the fix landing; every caller was never run in these shapes (the audit probed definitions, and x20's declared-only call exits 3 too); the blocks are written before the call so that no `uninitialized` row is expected (a block malloc leaves unwritten may draw one, as heap_borrow_then_free.c writes before its call); the category of the one-object row (the precedent is `permission` at the call, but there the second resource is a block site, here a range atom at a symbolic offset that is 0 at the call); whether `freed_wrong` prints one or two errors at the brace. No element-atom twin was written: ptr_spec_elem_atom_caller_wrong.c has that caller row at zero block.

Task item 2 (F2: five wrong contracts that must be reported):

| file | rows | content |
|---|---|---|
| negative/ptr_spec_wf_ties_wrong.c | overflow @ L24, L34, L43, L53, L64 | w_m6 (ensures line), w_m7 (ensures), w_r3 (REQUIRES line), w_r5 (REQUIRES line), w_r4 (ensures): the auditor's functions and clauses (bodies on several lines); `lt100` and `struct P` as in the probes |
| ptr_spec_wf_ties.c | verified, native-ok | ok_m7, ok_r3, ok_r5, ok_r4 exactly as the auditor's; NOT ok_m6 (its postcondition is the auditor's own error) |

UNSURE: one error or two per function (the audit saw one); the audit's mutants were text mutants of the emitted Viper (c23 only), so a mutant BUILD would show which of the five rows disappears.

Task item 3 (W1):

| file | rows | content |
|---|---|---|
| negative/ptr_spec_reject_negative_constants_folded.c | rejected cerastes-unsupported_annotation @ L11, L18, L25 | `owns_range(p + (0 - 1), n)`, `owns_range(&p[0 - 1], n)`, `owns(p[0 - 1])`; a file of its own (appending to ptr_spec_reject_negative_constants.c would shift its rows, and a spelling that is still accepted must not mask the others) |
| ptr_spec_range_offset_folded.c | verified, native-ok | `p + (2 - 1)` in requires and ensures, a caller with `int a[4] = {7, 1, 2, 3}` returning `a[0]`, `r == 7` |
| negative/ptr_spec_range_offset_folded_wrong.c | permission @ L19 | the same callee on a three-element array (range [1, 4) one past) |

UNSURE: which spellings the fix reaches (the encoder tests a literal or a negated literal, the checker a `Const`: each spelling has a row of its own so that the first run says which); the tag (the literal forms' `cerastes-unsupported_annotation` is expected); whether EDG folds `(2 - 1)` to `1` first (then it is `p + 1`); whether `p + (2 - 1)` pairs with itself (same text twice: yes by the record's structural rule).

Task item 4 (F4): negative/ptr_spec_reject_partner_respelled_long.c: rejected cerastes-unsupported_annotation @ L11 (`owns(p[i])` against `owns_range(&p[i], 1L)`) and @ L19 (`owns(p[0])` against `owns_range(p, 1L)`), at the ensures clause as the existing `elem_vs_range` row (ptr_spec_reject_partner_offsets.c L39) and with its tag. Twin: ptr_spec_elem_atom_get_set.c. UNSURE: only the tag and the line; the reverse (a range of one `1L` in the requires, `owns(p[0])` in the ensures) was not written (the audit did not probe it).

Task item 5 (bool offset, kept as built):

| file | rows | content |
|---|---|---|
| ptr_spec_range_offset_bool.c | verified, native-ok | `touch(int *p, bool b, int n)` over `owns_range(p + b, n)`; writes `p[1]` if b else `p[0]`; `use_true` (`int a[4] = {5, 0, 0, 0}`, `touch(a, true, 3)`, `r == 5`), `use_false` (`int c[3]`, `touch(c, false, 3)`) |
| negative/ptr_spec_range_offset_bool_short_wrong.c | permission @ L24 | `touch(a, true, 3)` on `int a[3]` |

UNSURE: the conditional write against a symbolic bool offset (the audit probed `p + true` with `p[1] = 0` and `p + b` with `(void)p` only); `touch`'s return value is discarded without `(void)` (the set's style; native clean). F5's open point stays open: the record's "a bool operand follows the subscript's rule" may want a bool offset REFUSED; the file expects it accepted, as built (a first run on a build that refuses it is to be reported, not corrected).

## Registered rows (none run)
| file | rows | status |
|---|---|---|
| ptr_spec_range_offset_block.c, ptr_spec_wf_ties.c, ptr_spec_range_offset_folded.c, ptr_spec_range_offset_bool.c | verified, native-ok | not run (native: ok) |
| negative/ptr_spec_range_offset_block_freed_wrong.c | permission @ L15 | not run |
| negative/ptr_spec_range_offset_block_one_object_wrong.c | permission @ L24 | not run |
| negative/ptr_spec_range_offset_block_result_wrong.c | leak @ L29 | not run |
| negative/ptr_spec_wf_ties_wrong.c | overflow @ L24, L34, L43, L53, L64 | not run |
| negative/ptr_spec_reject_negative_constants_folded.c | rejected cerastes-unsupported_annotation @ L11, L18, L25 | not run |
| negative/ptr_spec_reject_partner_respelled_long.c | rejected cerastes-unsupported_annotation @ L11, L19 | not run |
| negative/ptr_spec_range_offset_folded_wrong.c | permission @ L19 | not run |
| negative/ptr_spec_range_offset_bool_short_wrong.c | permission @ L24 | not run |

## The count
The set is now **94 files under memory{,/negative}/** (27 positives, 67 negatives; one negative is a .cpp), plus 6 doc examples and 4 re-pointed pin copies: 12 more than report 6's 82, on top of the cap of 44 (audit round C-b's requests; invariant 2 for F1, F2, W1, F4 and the bool offset). The copy step of the state file's "Task 6" paragraph (step 2) now moves 94 files; the timed run's list picks them up unchanged.

## For the orchestrator
- No new owner question. The answers of report 5's A to D and L45's leaving with Flips C are taken as the briefing gave them (the state file is brought up to date).
- Not written, on purpose: no test expects the F5 note on question 528 (`(long long)(q - p) <= n` draws no overflow row): the record says a conversion is not peeled and the build peels a same-width cast, which is a verdict for the record's owner, not a row I can register. F3 (CERASTES_SELFTEST_SKIP_TEXT) is infrastructure, not a C test.
