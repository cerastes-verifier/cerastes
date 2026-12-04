# test-mutator report 2 (session 3 of M4.5e2, Task 3: R2, the settled answers, the restores, the new files), 2026-12-03 21:17 to 21:27 UTC (`date -u`)

Worktree `.claude/worktrees/m4.5e2-s3`, base `aeffe16c`. I touched nothing under `src/`, `scripts/` or `tests/`; nothing was committed; no `expect:` line of an
existing test was edited (every file below is a copy under `build/m4.5e2/partC-tests/`). **What I ran: ONE `run_tests.py -v -j 6` in lane work (the lane's `build/cerastes`; at the end of the task I ran `md5sum` of it and of `build/e2s3-frozen/cerastes` over ssh: both `8a4e719c24839c5c98a43152daf61f2b`, so it is the frozen build; the `window` table is in force in box.env and I passed `-j 6`, lane work's capped count) over two copies, both modes, 2 s; nothing else on the box.** Three attempts were needed to get
the copies past the harness's header rules (a dangling `twin:` and `twin-exempt:` on a rejected test are bad headers: the copies carry
`// twin: tests/memory/range_struct_past_end.c`, an existing positive); the first two failed at header parsing before any `cerastes verify` ran, the third is
the run reported here. Box load: `uptime` read 3,472 / 2,938 / 2,287 (1-minute) at the three attempts (the other tenant), so no time is reported. The lane's
`git status --short` is empty, the two copies are deleted from it, nothing of mine runs on the box. Output: `build/m4.5e2/s0/r2-run.log`.
What I only read: record 0065 items 1 and 7 to 10 with their amendments, report 1, the files.

## R2: what the frozen binaries print today (the same in c23 and c++20)

`ptr_spec_reject_new_forms.c` (draft rows were all guesses):
| line | construct | today (tag @ line) | draft row | action |
|---|---|---|---|---|
| L23 | `g + 1 != p` (global base, requires) | unsupported_expression @ L23 | same | none |
| L30 | `&s->a[1] != p` (array member) | unsupported_expression @ L30 ("the address of an element, `&p[e]`, in a contract") | same | none |
| L39 | `r + 1 != p` (result) | unsupported_expression @ L39 | same | none |
| L46 | `m + 1 != m` (row pointer) | unsupported_expression @ L46 | same | none |
| L53 | `*(g + 1) == 0` (read at an offset over a global) | unsupported_expression @ L53 | same | none |
| L60 | `decreases(q - p)` | **unsupported_expression** @ L60 (the old "a difference of pointers ... a measure" text) | annotation | **row corrected to expression** |
| L72 | loop `decreases(n - (q - p))` | **unsupported_expression** @ L72 | annotation | **row corrected to expression** |
| L80 | `owns_range(p, k) && owns_range(p + k, n - k)` | unsupported_annotation @ L80 | same | none |
Three extra errors printed that were no row (the harness: "unexpected error"): L48 `(void)m;` (a row pointer used as a value: a refusal of its own), L59 `p <= q` in measure_fn's requires and
L71 `p <= q && q <= p + n` in measure_loop's invariant (item 7's forms, refused today, accepted once Part C lands). **Fixed in the copy without moving a row:** `(void)m;` became `(void)n;`, the
ordering conjunct was dropped from the requires, and the invariant became `0 <= n`, so the file holds one refusal per marked line. Part C is expected to **re-point the texts** of L23, L30, L39, L46 and
L53 (the old pointer-arithmetic text becomes item 1's base text) and to keep their tags; the tag of the two measures after Part C is UNSURE (the record says only that the text names Part D; it states no
re-tag, so the corrected `unsupported_expression` stands until a run says otherwise: this is a question for the orchestrator only if the joined build prints annotation there).

`ptr_spec_reject_pure_forms.c`:
| line | construct | today | draft row | action |
|---|---|---|---|---|
| L15 | `reads_range(p + 1, n)` in a pure's requires | unsupported_annotation @ L15 | same | none |
| L21 | `reads(p[1])` in a pure's requires | unsupported_annotation @ L21 | same | none |
| L27 | `p + 1 == q` in a pure's requires | unsupported_expression @ L27 | same | none |
| L33 | `q - p == 1` in a pure's requires | unsupported_expression @ L33 | same | none |
| L39 | `r == (p < q)` in a pure's ensures | unsupported_expression @ L39 | same | none |
| L47 | `return *(p + 1);` in a pure body | unsupported_expression @ L47 ("pointer arithmetic ... in a `pure` function's body or in the function of a quantifier (M4.5f1, decision 0065 item 1)") | same | none |
| L52 | `return q - p;` in a pure body (`body_diff`) | **no error at all** ("missing error") | expression | see below |
L52: the frozen build does NOT refuse `q - p` in `body_diff`. `body_diff` had no contract and nothing calls it; my reading (not confirmed) is that the frozen build makes no Viper function of it (record 0062: a function
that is called or carries a contract), so no body rule ran. I gave it a `requires(reads_range(p, 3) && reads_range(q, 3))` on its head line (the shape of `body_add`, no line moved) and left the row
`unsupported_expression @ L52`. **This corrected shape was NOT run** (one run was listed): the row is UNSURE (whether the frozen build refuses it with a contract, and whether Part C's pure-body rule covers a
difference). If the joined build prints nothing at L52 the refusal for a difference in a pure body is missing (record item 1 rejects it; M4.5f1): report it, do not weaken the row. Part C is expected to change
nothing in L15, L21 (the same annotation refusal, text re-pointed) and to refuse L27, L33, L39 with item 1's pure-own-contract text (tag kept).

## Task 3 items 2 to 7: what changed (all under `build/m4.5e2/partC-tests/`; counts at the end)
2. `ptr_spec_range_offset_var.c`: three functions appended, `zero_add` (`owns_range(p + 0, n)` / `owns_range(p, n)`), `zero_addr` (`owns_range(&p[0], n)` / `owns_range(p + 0, n)`) and a caller `use_zero`; header
   comment added; still `verified`. Native: clang 23 and gcc 15, both modes, clean. The held file `ptr_spec_range_offset_zero.c` stays in the reserve (superseded).
3. Restored, on top of the cap: `negative/ptr_spec_range_result_wrong.c` (twin now `ptr_spec_result_order.c`; `postcondition @ L13`: the return `p + n` against `r < p + n`: the rule of `last`) and
   `negative/ptr_spec_range_offset_read_below_wrong.c` (twin `ptr_spec_range_offset_get_set.c`; `permission @ L14`: a read of `p[0]` below the range at `p + 1`, which fails only if the LOWER bound lost its offset).
   The set was 46 with them.
4. Question 510: the held pin is a positive now: `ptr_spec_global_const_offset.c` (`static int g[4]`, `main`: `check(q == g + 1)` alone, `check(0 <= i && q == g + 1)`, a loop invariant `... && q == g + 1`,
   `forall(nonneg, g + 1, 3)`, `sum_to(g + 1, 3) == 9`, `sum_to(&g[1], 3) == 9`; `g = {-1, 2, 3, 4}` so that `forall(nonneg, g + 1, 3)` holds only over the offset base; verified, native-ok, re-run after the change) with its twin `negative/ptr_spec_global_const_offset_wrong.c` (`sum_to(g + 1, 3) == 4`, the value of the sum over the base WITHOUT its offset, so a lowering that drops the constant would verify the false claim: `check @ L20`). Pin rows in existing pin files: `ptr_spec_reject_quantifier_bases.c` gains `a_nested_global` (`sum_to((g + 1) + 1, 2)` in a check, both modes,
   `unsupported_expression @ L130`, UNSURE tag: its cond neighbours are annotation, its nested neighbour `q_nested` is expression); `ptr_spec_reject_forall_addr_deref.cpp` (c++20 only) gains `null_test`
   (`check(g + 1 != NULL)`, `cerastes-array_address_null_test @ L26`, UNSURE: the orchestrator's wording, never run). A `// mode:` line cannot hold a per-mode tag, so the C23 half of `g + 1 != NULL` is a new c23-only pin file
   `negative/ptr_spec_reject_global_null_c.c` (`unsupported_expression @ L12`, `c-only:` reason, twin `ptr_spec_forall_addr_deref.c`, UNSURE tag: C23 may print `array_address_null_test` too, as `g == NULL` does in
   `global_array_reject_expressions.c`). In a contract a global base stays refused: `ptr_spec_reject_new_forms.c` L23 and `ptr_spec_reject_quantifier_bases.c` `q_global` already hold it.
5. Question 515: pin file `negative/ptr_spec_reject_diff_operands.c`, one function per form: `owns_range(p, q - p)` (`unsupported_annotation @ L17`), `owns_range(p + (q - p), n)` (`unsupported_annotation @ L25`),
   `0 <= p[q - p]` in a requires (`unsupported_expression @ L33`), `forall(nonneg, p, q - p)` (`unsupported_expression @ L40`); ALL FOUR TAGS AND STAGES UNSURE (not probed on the frozen build: it was not in the listed run;
   the tags are guessed from today's tags for the old refusals). The case pair, kept apart: `ptr_spec_check_index_diff.c` (`a[q - p] == 0` in a check, q and p into one array, verified, native-ok) and
   `negative/ptr_spec_check_index_diff_two_arrays_wrong.c` (p into `a`, q into `b`: `pointer-comparison @ L15`), both headers say "DECIDED BY ITS FIRST RUN (question 515)" and that, if the tool rejects the positive, both become
   one pin row and are deleted. UNSURE in the twin: a second error (`out-of-bounds`, the index's bound row) at the same check.
6. The leak test `negative/ptr_spec_order_check_no_leak_wrong.c` (twin `ptr_spec_order_statement.c`), two functions: **`leak_negated` carries the audit's requirement cleanly** (two local arrays, `check(!(p < q))`, true over two arrays, must give no one-object fact, then `if (p < q)`: exactly one `pointer-comparison @ L30`, no check error); `leak` (its failed check could make the later row unreachable if the prover carries a failed check's formula forward, in which case a missing L17 row would say nothing about a leak) has two local arrays `a`, `b`, `p = a`, `q = b`, `check(p <= q)` at L16 (`error check @ L16`: the statement is false, as in
   `ptr_spec_order_negation_wrong.c`), then `if (p < q)` at L17 (`error pointer-comparison @ L17`): the code comparison must still report. Two rows in `leak` (Silicon is run with `--numberOfErrorsToReport 0`, so both
   print if the check does not stop the path or leak). UNSURE: all three rows; if `leak` prints only its check row, look at the Viper before reading it as a pass; the requirement is met by `leak_negated` alone.
7. The C23 positive for `&*(p + 1)` keeps its error twin (`ptr_spec_forall_addr_deref_wrong.c`): no twin-exempt, nothing changed.

## Checks that ran after the edits
`check_here.py` over every changed or new negative: ok. `native.sh` (clang 23 / gcc 15, `-Wall -Wextra -Werror`, both modes) over the three new or changed positives: all 12 cells rc=0 (the box's clang-21/gcc-16 decide).
`--check-headers` over the whole set in a scratch copy of the harness (scripts/, `src/backend/diagnostics.def`, the 53 files in `tests/memory`; the scratch is deleted), re-run after the last edit: **53 of 53 headers ok**, which includes the twin rule.
Final count: **53 files = 15 positives + 38 negatives** (44 + 2 restored = 46, + 7 on top of the cap: `global_const_offset` and its `_wrong`, `reject_global_null_c`, `reject_diff_operands`, the case pair (2) and the leak test).
The `.cpp` pin counts as a negative (it was already one of the 44).

## Registered rows (every `expect:` row of every new or changed file, written BEFORE any verify run but R2's; `@ L` = the `// <- here` line)
| file | rows | UNSURE |
|---|---|---|
| ptr_spec_reject_new_forms.c (changed) | expression @ L23, L30, L39, L46, L53, **L60, L72**; annotation @ L80 | tags of L60/L72 after Part C; the texts re-point |
| ptr_spec_reject_pure_forms.c (changed) | annotation @ L15, L21; expression @ L27, L33, L39, L47, L52 | L52 (run only without the contract; see above) |
| ptr_spec_range_offset_var.c (changed) | verified (+ native-ok) | `zero_add`, `zero_addr`, `use_zero` unprobed |
| ptr_spec_range_result_wrong.c (restored) | error postcondition @ L13 | no |
| ptr_spec_range_offset_read_below_wrong.c (restored) | error permission @ L14 | a second error (the bound row) |
| ptr_spec_global_const_offset.c (new) | verified (+ native-ok) | C23's folded spelling as a later conjunct and as an application argument; the whole file is unprobed in this shape |
| ptr_spec_global_const_offset_wrong.c (new) | error check @ L20 | one error only |
| ptr_spec_reject_quantifier_bases.c (changed) | the added row moved every old row by +1: expression @ L29, L36, L43, L51, L57; annotation @ L66; expression @ L79, L87; annotation @ L95, L102; expression @ L110, L117; annotation @ L124; **new: expression @ L130** (`a_nested_global`) | the tag of L130 |
| ptr_spec_reject_forall_addr_deref.cpp (changed) | annotation @ L16 (was L14: lines moved by the `#include`), array_address_null_test @ L26 (the file's two rows) | the tag of the new row |
| ptr_spec_reject_global_null_c.c (new, c23 only) | expression @ L12 | the tag |
| ptr_spec_reject_diff_operands.c (new) | annotation @ L17, L25; expression @ L33, L40 | every tag and stage |
| ptr_spec_check_index_diff.c (new) | verified (+ native-ok) | decided by its first run (question 515) |
| ptr_spec_check_index_diff_two_arrays_wrong.c (new) | error pointer-comparison @ L15 | a second error; decided by its first run |
| ptr_spec_order_check_no_leak_wrong.c (new) | error check @ L16, error pointer-comparison @ L17 (`leak`), error pointer-comparison @ L30 (`leak_negated`) | all three |
Note on the two shifted files: the ROWS of an old file whose lines moved were rewritten to their `// <- here` markers (by `fixrows.py`, on the copies under partC-tests only), the constructs and their tags are unchanged.

## Flips C list (what is applied in ONE step when the orchestrator names the joined build; NOT in the tree)
| file in tests/ | row | what happens | positive and twin(s) |
|---|---|---|---|
| tests/memory/negative/array_reject_element_atom.c | unsupported_annotation @ L9 | **file deleted** (section 11) | ptr_spec_elem_atom_get_set.c; ptr_spec_elem_atom_caller_wrong.c, ptr_spec_elem_atom_other_element_wrong.c |
| tests/memory/negative/range_reject_address_in_contract.c | unsupported_expression @ L10 | **deleted** (section 11) | ptr_spec_result_add.c (`neighbor`); ptr_spec_result_add_bound_wrong.c |
| tests/memory/negative/range_struct_reject_later.c | @ L26, L33, L45 | the three rows leave, each line keeps a comment in place of its `expect:` line; L39, L58, L67, L74 keep theirs (section 11) | ptr_spec_offset_struct.c; ptr_spec_offset_struct_range_short_wrong.c, ptr_spec_offset_struct_addr_bound_wrong.c |
| tests/memory/negative/forall_reject_base_address.c | unsupported_annotation @ L15 | **deleted** | ptr_spec_forall_offset_args.c; ptr_spec_forall_offset_index_wrong.c, ptr_spec_forall_offset_caller_wrong.c |
| tests/memory/negative/forall_reject_base_arithmetic.c | unsupported_expression @ L15 | **deleted** | same as above |
| tests/memory/negative/reject_pure_argument_address_in_check.c | unsupported_annotation @ L19 | **deleted** | ptr_spec_check_base_offsets.c (`use_apply`); ptr_spec_apply_offset_check_wrong.c (L20) |
| tests/memory/negative/reject_pure_argument_address_in_contract.c | unsupported_annotation @ L18 | **deleted** | ptr_spec_check_base_offsets.c (`tail_sum`, `use_tail`); ptr_spec_apply_offset_check_wrong.c (L32) |
| tests/memory/negative/global_array_reject_expressions.c | L47 | row unchanged, text/`Pins:` re-pointed (M8, a global base) | rows are the same family as ptr_spec_reject_range_forms.c's `g[1]` |
| tests/memory/negative/array_rows_reject_forms.c | L17 | row unchanged, text re-pointed | n/a |
| tests/memory/negative/array_struct_reject_loop_pointer.c | L18 | row unchanged, text re-pointed | n/a |
| **tests/memory/negative/reject_contract_pointer_add.c** (owner, question 501) | unsupported_expression @ L10 | **deleted** | ptr_spec_result_add.c (`at`, `neighbor`); ptr_spec_result_add_bound_wrong.c |
| **tests/memory/negative/reject_range_at_offset.c** (501) | unsupported_annotation @ L10 | **deleted** | ptr_spec_range_offset_get_set.c; ptr_spec_range_offset_caller_short_wrong.c (+ `read_below_wrong` for the lower bound) |
| **tests/memory/negative/reject_range_at_element_address.c** (501) | unsupported_annotation @ L10 | **deleted** | ptr_spec_range_offset_var.c (`at_addr`); ptr_spec_range_offset_neg_k_wrong.c |
| **tests/memory/negative/ptr_arith_reject_pure_arg.c** (501) | unsupported_expression @ L17 (`pick(p + 1, 0)` in a check) | **loses its row** (owner: "keeps its others"; the file has ONE row: ORCHESTRATOR DECIDES); [older text follows:] **its other rows stay** (R1 above: none other in the file by the R3 record, which lists L17 only: if the file then has NO row left, the harness will not accept a rejected file without a row, so it is deleted instead; the orchestrator decides when applying) | ptr_spec_check_base_offsets.c (`use_pick`: that pin's program with an unnamed parameter); ptr_spec_apply_offset_check_wrong.c |
Flagged: the owner's wording says `ptr_arith_reject_pure_arg.c` "keeps its others"; the R3 record of the frozen build lists exactly ONE row for it (L17). That conflict is the orchestrator's to settle (I do not pre-decide the deletion). Confirmed by `grep -c '^// expect'` on the tree file: 1 (line 1, `@ L17`); its marker `// <- here` is on the `pick(p + 1, 0)` check only.

## Rows still UNSURE (the first run on the joined build decides, question 160)
Every row of `ptr_spec_reject_diff_operands.c`, the case pair (one error or two; and the whole positive), the leak test's three rows, `ptr_spec_reject_pure_forms.c` L52, the tags of the three global-null and nested rows
(`reject_global_null_c.c`, `.cpp` `null_test`, `a_nested_global`), the tags of the two measure rows after Part C, everything listed in report 1 that is still unrun (the structure rows, `result_add_bound_wrong`'s three rows,
`range_offset_neg_k_wrong`), and all functions I added inside positives (`zero_*`, report 1's list).

## For the orchestrator
1. R2 changed two rows (L60, L72 of new_forms: annotation to expression) and one construct (pure_forms L52: a requires added, not run).
   **QUESTION (UNMEASURED whether fail closed or unsound): is a pointer DIFFERENCE in a `pure` function's body refused at all?** The frozen build's texts for `p + i` and for an ordering comparison name "a `pure` function's body"; the `q - p` text printed at L33 (a requires) does not, and `body_diff` (no contract, never called) printed nothing. If the body rule covers `+` and orderings but not `-` of two pointers, record item 1's refusal of a difference in a pure body (M4.5f1) has nothing behind it, and a called or contracted `pure` function with `return q - p;` might be encoded. edg-backend can settle it by reading the body rule before the joined run. The row is kept as it is. No flip is blocked.
2. `ptr_arith_reject_pure_arg.c`: see the flagged line above (one row only: the orchestrator decides).
3. A `.cpp` pin file and a c23-only `.c` pin file carry the two modes of `check(g + 1 != NULL)` because a header cannot hold a per-mode tag.
4. Nothing is in `tests/`; `fixrows.py` (rewrites rows to markers in the copies) and `check_here.py` are helpers; `merge_pins.py` is never to be re-run.
