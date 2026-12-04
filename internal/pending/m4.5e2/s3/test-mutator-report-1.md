# test-mutator report 1 (session 3 of M4.5e2: Task 1 = Step 0's R1 and R3, Task 2 = Part C's tests at the record as it stands), 2026-12-03 20:46 to 21:06 UTC (clock: `date -u`)

Worktree `.claude/worktrees/m4.5e2-s3`, base `aeffe16c`. Nothing under `src/`, `scripts/` or any existing test was touched, no `expect:` line of an existing
test was edited, nothing was copied into `tests/`, nothing of Task 2 went to a lane, nothing was committed. The tree shows one modified file
(`src/backend/encode.cpp`, edg-backend's). What I ran: R3 and R1 in lane `work` on the frozen build (capped table, work = 6 jobs; the BOX's load was not measured: the one `uptime` I took, load average 1.16 at 15:58 local, ran on this workstation), the header check of the 44 files in a scratch copy of the harness, and clang 23 / gcc 15 on this workstation over
the files. What I only read: the record, the plan, session 2's drafts and reports.

## Task 1: Step 0 (ran)

Lane `work` was at `aeffe16c` (`git log -1`), `git status --short` empty when read after R3 (not re-read after R1: R1 wrote only the untracked `build/` logs); the lane's `build/cerastes` has md5 `8a4e719c2483`, equal to
`build/e2s3-frozen/cerastes` (so the lane's own build is the frozen one). The frozen line came from edg-backend's state file ("FROZEN READY").

**R3** (`scripts/rejections.py build/m4.5e2/s0/rejected-base.txt --bin-dir build/e2s3-frozen -j 6`, 39 s round trip, rc = 0): total 2,758 runs,
4,221 lines. **The md5 is `ad12d1cc77a662edb876f228bf22f819`, the same as session 2's record**: today's rejection outcomes are byte-identical to the
base of session 2 (Part X lifted nothing). Copies: the lane's `build/m4.5e2/s0/rejected-base.txt` and `build/m4.5e2/s0/rejected-base.txt` here (md5 equal,
4,221 lines). Logs: `build/m4.5e2/s0/r3.log` (lane), `r1.log` (both).

**R1** (`run_tests.py -v -j 6` over the 14 files, 5 s): **28 passed, 0 failed** (14 files x 2 modes). The rows the frozen binaries print (from the R3 record,
the same in both modes):

| file | rows today (tag @ line) | as section 11 says? |
|---|---|---|
| array_reject_element_atom.c | unsupported_annotation @ L9 | yes: lifted, file deleted |
| range_reject_address_in_contract.c | unsupported_expression @ L10 | yes: lifted, file deleted |
| range_struct_reject_later.c | unsupported_annotation @ L26, L33, L39, L58, L67, L74; unsupported_expression @ L45 | yes: L26, L33, L45 lifted; L39 stays (M8), L58 with Part D, L67 M8, L74 M4.8 |
| forall_reject_base_address.c | unsupported_annotation @ L15 | yes: lifted, deleted |
| forall_reject_base_arithmetic.c | unsupported_expression @ L15 | yes: lifted, deleted |
| reject_pure_argument_address_in_check.c | unsupported_annotation @ L19 | yes: lifted, deleted |
| reject_pure_argument_address_in_contract.c | unsupported_annotation @ L18 | yes: lifted, deleted |
| global_array_reject_expressions.c | array_address_null_test @ L31; unsupported_annotation @ L41, L47, L52, L57 | yes: L47 stays rejected, text re-pointed (rows unchanged) |
| array_rows_reject_forms.c | sizeof_array_argument @ L13; unsupported_annotation @ L17; unsupported_type @ L24, L29 | yes: L17 stays, text re-pointed |
| array_struct_reject_loop_pointer.c | unsupported_expression @ L18 | yes: stays, text re-pointed |

**The four staging pins** (the owner's question 501; invariant 1: recorded, not touched), all pass today as written, both modes:
| file | row today | construct |
|---|---|---|
| reject_contract_pointer_add.c | unsupported_expression @ L10 | `p + 1 != p` in a requires (item 7) |
| reject_range_at_offset.c | unsupported_annotation @ L10 | `owns_range(p + 1, 2)` (item 8) |
| reject_range_at_element_address.c | unsupported_annotation @ L10 | `owns_range(&p[1], 2)` (item 8) |
| ptr_arith_reject_pure_arg.c | unsupported_expression @ L17 | `pick(p + 1, 0)` in a check over a pointer parameter, `pick` does not read through it (item 7's last bullet, item 10) |

**No difference to report** between R1 and section 11. Two facts for the orchestrator, not differences: (1) the frozen build's tags today also tell Part C's
first run what the old refusals are (value forms in a contract: `unsupported_expression`; atoms and `&p[1]`/element forms: `unsupported_annotation`);
(2) a gap in the pins that session 1 left, found while reading: **no pin exists today for pointer arithmetic, a difference or an ordering in a `pure`
function's body or in its own requires/ensures** (item 1's M4.5f1 row), nor for a value form over a global, array member, result or row base in a contract
(item 1's M8 row, question 491) or in a loop measure / `decreases` (Part D5's refusal): the only session-1 pins at annotation positions are the four above.
Session 3's new pins below cover them; their R1 on the frozen build was NOT run (the budget lists R1 and R3 only), so whether the frozen build refuses them
with today's tags is unmeasured: if you want it, one `run_tests.py` over `ptr_spec_reject_new_forms.c` and `ptr_spec_reject_pure_forms.c` copies in lane work
(not in `tests/`) would tell the tags the old refusal prints.

## Task 2: the proposed set of 44 files (desk work; copies in `build/m4.5e2/partC-tests/memory/` and `.../negative/`; nothing ran through the verifier)

Checks that ran on the 44: `scripts/run_tests.py --check-headers tests/memory` in a scratch copy of the harness with only these files in `tests/memory/`
(**44 of 44 headers ok**, which includes the twin rules: every positive named by an `error` twin, every twin in every mode of its positive; the scratch copy
is deleted); `check_here.py` (the set of `@ L` rows equals the `<- here` lines): all negatives ok; `native.sh` (clang 23 and gcc 15, `-Wall -Wextra -Werror`, both
modes, no `__CERASTES__`): the 13 positives compile clean; the box's clang-21/gcc-16 decide, and `native-ok` will run them in the first run. Session 2's
copies under `internal/pending/m4.5e2/s2/partC/` are untouched; the files I merged away or dropped are in `build/m4.5e2/partC-tests-reserve/` (29 files).

### Method, what changed from the 58, why (session 2 had 16 + 42 files: 19 positives, 23 error twins and 16 pins)
The harness wants an `error` twin in every mode of every positive (a `rejected` twin does not count), so a positive only merges with another when their twins can
name the merged file. Pins merge freely (one rejected form per function, several functions per file), but **rows whose refusing stage is unknown are in files of
their own** (a refusal by the checker stops the encoder's rows from printing, as in `array_rows_reject_forms.c`'s comment).
- **Positives, 19 -> 13.** `ptr_spec_range_result.c` + `ptr_spec_diff_value.c` -> `ptr_spec_result_order.c`; `reads_range_offset` and the `p + 0` file out of `range_offset_var`
  (the first merged in, the second held back); `elem_atom_deref_add` and `elem_atom_partner_spelled` merged into `elem_atom_get_set`; `elem_atom_struct` merged with new
  struct forms into `ptr_spec_offset_struct.c`; `apply_offset_nonread` merged into `forall_offset_args`; `forall_offset_check` + `apply_offset_check` -> `ptr_spec_check_base_offsets.c`.
- **Error twins, 23** (session 2 had 23: four dropped for the cap (`range_result_wrong`, `read_below_wrong`, `range_offset_value_wrong`, `elem_atom_value_wrong`), four new: `range_offset_neg_k_wrong`, `offset_struct_range_short_wrong`, `offset_struct_addr_bound_wrong`, `forall_addr_deref_wrong`; the other rows moved into existing twins as extra functions).
- **Pins, 16 -> 8 files.**

### The 44 with their registered rows (all registered BEFORE any run; `@ L` is the line of the `// <- here` marker)
Positives (13; every one `expect: verified` + `native-ok`; 12 in `c23, c++20`, one `c23` only with `// c-only:`):
`ptr_spec_result_add.c`, `ptr_spec_result_order.c`, `ptr_spec_order_statement.c`, `ptr_spec_invariant_walk.c`, `ptr_spec_check_add.c`, `ptr_spec_range_offset_get_set.c`,
`ptr_spec_range_offset_var.c`, `ptr_spec_elem_atom_get_set.c`, `ptr_spec_offset_struct.c`, `ptr_spec_forall_offset_args.c`, `ptr_spec_check_base_offsets.c`,
`ptr_spec_forall_two_args_one_root.c`, `ptr_spec_forall_addr_deref.c` (c23 only).

Error twins (23; `error <category> @ L<line>`, twin named):
| file | rows | twin of | UNSURE |
|---|---|---|---|
| ptr_spec_result_add_wrong.c | postcondition @ L14 | result_add | no |
| ptr_spec_result_add_caller_wrong.c | check @ L20 | result_add | no |
| ptr_spec_result_add_bound_wrong.c | out-of-bounds @ L12, @ L16, @ L19 (three bodiless declarations, each with its own caller `use_at`, `use_back` (passes `a`, so the call is out of bounds under either placement), `use_neighbor`: `at_unbounded` ensures `r == p + i`, `back_unroomed` ensures `r == p + -1`, `neighbor_unbounded` requires `&p[1] != p`) | result_add | category and line of each (f__wf row at its clause), and a second error at the caller |
| ptr_spec_diff_value_wrong.c | postcondition @ L14 | result_order | no |
| ptr_spec_diff_no_order.c | pointer-comparison @ L10 | result_order | line (clause) and a second error at the call |
| ptr_spec_order_negation_wrong.c | check @ L12 | order_statement | no |
| ptr_spec_invariant_preserved_wrong.c | invariant-preserved @ L15 | invariant_walk | no |
| ptr_spec_invariant_unbounded_wrong.c | out-of-bounds @ L15 | invariant_walk | category (out-of-bounds vs invariant-entry), back edge too? |
| ptr_spec_check_add_wrong.c | out-of-bounds @ L12 | check_add | category, a second error from the ordering |
| ptr_spec_range_offset_caller_short_wrong.c | permission @ L29 | range_offset_get_set | one error or more at the call |
| ptr_spec_range_offset_write_wrong.c | postcondition @ L15, @ L23 (`wrong`, and `bump_wrong`: `cerastes_old(*(p + 1))` + 2) | range_offset_get_set | no |
| ptr_spec_range_offset_neg_k_wrong.c | permission @ L21 (a call with k = -1 to a callee with no `0 <= k`) | range_offset_var | category (the advisor said `permission` at the shape row), caller's closing rows |
| ptr_spec_elem_atom_caller_wrong.c | permission @ L19 | elem_atom_get_set | one or two errors at the call |
| ptr_spec_elem_atom_other_element_wrong.c | permission @ L12 | elem_atom_get_set | one error |
| ptr_spec_offset_struct_range_short_wrong.c | permission @ L33 (element atom over structures), @ L42 (range at offset over structures) | offset_struct | the text of structure rows, one or more errors at the call |
| ptr_spec_offset_struct_addr_bound_wrong.c | out-of-bounds @ L15 (`&p[i]` over structures, `i <= n` dropped) | offset_struct | category and line |
| ptr_spec_forall_offset_index_wrong.c | postcondition @ L18 | forall_offset_args | no |
| ptr_spec_forall_offset_caller_wrong.c | precondition @ L24 | forall_offset_args | no |
| ptr_spec_forall_offset_check_wrong.c | check @ L16 | check_base_offsets | no |
| ptr_spec_apply_offset_check_wrong.c | check @ L20 (check position), @ L32 (contract position through the bodiless `tail_sum`) | check_base_offsets | the second row |
| ptr_spec_forall_two_args_wrong.c | postcondition @ L18 | forall_two_args_one_root | no |
| ptr_spec_forall_two_args_caller_wrong.c | precondition @ L24 | forall_two_args_one_root | no |
| ptr_spec_forall_addr_deref_wrong.c | precondition @ L25 (c23 only) | forall_addr_deref | no |

Pins (8; `rejected <tag> @ L<line>`, one rejected form per function; tags are those the gate-open build printed in edg-backend's probes unless marked):
| file | rows | probe-confirmed? |
|---|---|---|
| ptr_spec_reject_partner_offsets.c | annotation @ L14, L22, L30 (`p` vs `p + 1`, `p + 1` vs `p`, `p + k` vs `p + n`), annotation @ L39, L47 (`owns(p[0])` vs `owns_range(p, 1)` and the reverse; "a text of its own") | first three yes; last two UNSURE (tag, line) |
| ptr_spec_reject_range_forms.c | annotation @ L21, L28, L35 (`p - k`, `reads_range(p - 1, n)`, `owns(*(p - k))`), L42 (`owns_range(k + p, n)`); expression @ L49, L56 (row pointer `m + 1`, `&m[1]`), L65, L71 (global `g + 1`, `g[1]`); annotation @ L83 (offset = result), expression @ L90 (offset reads memory), annotation @ L97 (call), L104 (cast), L111 (const pointee) | yes (report 5 probes r04 to r23) |
| ptr_spec_reject_elem_forms.c | 10 rows annotation: `p[1].x`, beside `owns(*p)`, two elements, partner differs, beside a range, result index, const pointee, `live(p[1])`, `live(p + 1)`, `live(&p[1])` | yes (e05 to e20) |
| ptr_spec_reject_quantifier_bases.c | `p - 1`, conditional, global, result, memory read, `&x` of a cell for a quantifier; `p - 1`, result, `&x`, conditional for an application; conditional, `(a + 1) + 1`, conditional of addresses in checks: 13 rows (expression and annotation as in the drafts) | yes (a03 to a13, a24 to a26, a32, n01 to n04) |
| ptr_spec_reject_forall_addr_deref.cpp | annotation @ L14 (C++ `&*(p + 1)`), c++20 only | yes (a33, C++ column) |
| ptr_spec_reject_negative_constants.c | annotation @ L26, L33, L40 (`&p[-1]`, `p + -1`, `owns(p[-1])` in atoms), L47 (quantifier `p + -1`), L54 (application `&p[-1]`) | NO: new; tag and stage UNSURE on every row (own file for that reason) |
| ptr_spec_reject_new_forms.c | expression @ L23, L30, L39, L46, L53 (`g + 1`, `&s->a[1]`, `r + 1`, row `m + 1`, `*(g + 1)` in contracts); annotation @ L60 (`decreases(q - p)`), L72 (loop `decreases(n - (q - p))`), L80 (range split `owns_range(p, k) && owns_range(p + k, n - k)`) | NO: new; tags guessed; these are Part D5's refusal and item 1's M8/M4.8 rows |
| ptr_spec_reject_pure_forms.c | annotation @ L15, L21 (range and element atom at an offset in a pure's own requires); expression @ L27 (`p + 1 == q`), L33 (`q - p == 1`; each written with `reads_range` atoms only, because `live` in a pure requires is a refusal of its own: `reject_pure_live_in_requires.c`), L39 (`p < q` in an ensures), L47 (`*(p + 1)` in a body), L52 (`q - p` in a body) | first two yes (r22, e24); last five NO (new, no session-1 pin exists), tags guessed |

### What each settled answer of today became
- `owns_range(k + p, n)` rejected: `ptr_spec_reject_range_forms.c` (L42).
- `p - c` as quantifier or application argument rejected: `ptr_spec_reject_quantifier_bases.c` (`q_sub`, `a_sub`); C++ `&*(p + 1)` rejected, C23 accepts: `.cpp` pin + `ptr_spec_forall_addr_deref.c` with its twin (three files, because a C23-only positive still needs an `error` twin in its own mode: the harness rule; if the orchestrator wants two, the positive could carry `twin-exempt:` with a reason: not done, say if you want it); an atom at an offset in a pure's own requires rejected: `ptr_spec_reject_pure_forms.c`.
- `owns(p[0])` vs `owns_range(p, 1)` both directions rejected: `ptr_spec_reject_partner_offsets.c`; `owns(p[i])` vs `owns(p[i])` verifies: `ptr_spec_elem_atom_get_set.c` (`set_at`, `get_at`) with twins `elem_atom_caller_wrong` and `other_element_wrong`.
- A constant negative offset in an atom base and in a quantifier/application pointer argument rejected: `ptr_spec_reject_negative_constants.c`; the value form `result == p + -1` is NOT rejected: `ptr_spec_result_add.c` `step_back` (room from `p == q + 1`) and its twin function `back_unroomed` in `ptr_spec_result_add_bound_wrong.c`; a symbolic k that may be negative: callee `at_k` in `ptr_spec_range_offset_var.c`, twin `ptr_spec_range_offset_neg_k_wrong.c` (k = -1 at the call, `permission`).
- Question 510 (a global array plus a constant, `check(q == g + 1)`, `forall(f, g + 1, 3)`): open; its file `ptr_spec_reject_forall_global_const_offset.c` is held back in the reserve (marked "waits on 510"), NOT in the 44.

### Held back (reserve in `build/m4.5e2/partC-tests-reserve/`, not in the 44), and what the cuts cost
Waiting: `ptr_spec_reject_forall_global_const_offset.c` (510); `ptr_spec_range_offset_zero.c` (`p + 0`, `&p[0]` and `p` as partners: NOT among today's settled answers; the encoder accepts the pair
and whether the lowering does is an il-analyst sub-step: **question to the orchestrator: pair a zero offset with no offset (then it is a positive, as the draft) or reject it?**). If the answer is "pair", it is a 45th file.
Dropped for the cap, each a duplicated reason: `ptr_spec_range_result_wrong.c` (the ordering `r < p + n` in an ensures, same failing reason as `result_add_wrong`: **the range-result rule of `last` now has no twin of its own**; `ptr_spec_result_order.c` has two twins for the difference rule only),
`ptr_spec_range_offset_read_below_wrong.c` and `ptr_spec_range_offset_value_wrong.c` (the offset-range's read just below and the postcondition's read at the offset: **if the audit's mutation "an offset dropped from the read row/the framing interval" is not killed by `caller_short_wrong`, `write_wrong` and `bump_wrong`, restore them**),
`ptr_spec_elem_atom_value_wrong.c`. Merged (nothing lost): all the other draft names (list: `find build/m4.5e2/partC-tests-reserve -type f`).
Audit-requested files go on top of the 44 (plan section 10).

### Rows still UNSURE (first run decides, question 160) and what depends on them
(1) every row of `ptr_spec_reject_negative_constants.c`, `ptr_spec_reject_new_forms.c` and the last five of `ptr_spec_reject_pure_forms.c`: tag and stage; (2) the two `partner_offsets` rows of the `owns(p[0])`/`owns_range(p, 1)` directions (the settled answer's "text of its own"); (3) the `out-of-bounds` category and the line of each f__wf row in
`result_add_bound_wrong.c` (three rows), `offset_struct_addr_bound_wrong.c`, `invariant_unbounded_wrong.c`, `check_add_wrong.c`, and `pointer-comparison` in `diff_no_order.c`; (4) `permission` in `range_offset_neg_k_wrong.c` (the advisor's word; an `out-of-bounds` of the call's bound is the alternative); (5) the structure-row texts of
`offset_struct_range_short_wrong.c`; (6) the whole of `ptr_spec_offset_struct.c` (no spike: S52 (a) was over `int`); (7) the contract-position application of `check_base_offsets.c` / `apply_offset_check_wrong.c` (`tail_sum`); (8) that `p + 1`/`&p[1]` over a pointer VARIABLE `q` in a check (`use_forall`'s `q + 1`) passes the checker (probe a08). I kept the one-error-per-row discipline: if a first run shows a second error at a line, it is added under question 160 with the advisor, not silently.

### Functions I added INSIDE positives (each is unprobed: if one fails, its whole positive fails; I can split any of them into a file of its own, at the cost of one file each, on your word)
`ptr_spec_result_add.c`: `neighbor` (`&p[1] != p` in a requires) and `step_back` (`r == p + -1`, room from `p == q + 1`, `live(p)`); `ptr_spec_range_offset_var.c`: `at_k` (a symbolic k with no `0 <= k`) and the merged `second`/`use_reads` (`reads_range(p + 1, n)`); `ptr_spec_range_offset_get_set.c` (the only program S52 (a) confirmed: `get1`, `set1`, `caller`): `deref` (`r == *(p + 1)`) and `bump` (`cerastes_old(*(p + 1))`) are unprobed additions, so a failure there breaks the spike-confirmed three; `ptr_spec_check_base_offsets.c`: `use_pick`, `tail_sum`/`use_tail`, the `q + 1` check; `ptr_spec_forall_offset_args.c`: `use_id`; `ptr_spec_elem_atom_get_set.c`: `put`, `peek`, `stay`; `ptr_spec_offset_struct.c`: the whole file. A split of `get_set` (keeping `get1`/`set1`/`caller` alone) is the one I would make first.

### Flips C (prepared as a list, NOT in the tree; plan section 11)
For each file: what it loses/keeps, the replacement positive and the error twin(s), by file of the 44.
1. `array_reject_element_atom.c` (L9 `owns(p[1])`): lost, **file deleted**. Positive `ptr_spec_elem_atom_get_set.c` (`stay`'s `owns(p[1])`, `set_at`, `get_at`); twins `ptr_spec_elem_atom_caller_wrong.c`, `ptr_spec_elem_atom_other_element_wrong.c`.
2. `range_reject_address_in_contract.c` (L10 `&p[1] != p` in a requires): lost, **deleted**. Positive `ptr_spec_result_add.c` (`neighbor`); twin `ptr_spec_result_add_bound_wrong.c` (`neighbor_unbounded`, L19).
3. `range_struct_reject_later.c`: L26 (`owns_range(&p[1], n)` over `struct P`: `set_first_y` in the replacement is written with `owns_range(&p[1], n)`, `first_x` with `p + 1`), L33 (`owns(p[1])`), L45 (`&p[1] != p`) lose their rows; each keeps its line with a comment in place of its `expect:` line; L39, L58, L67, L74 keep theirs (unchanged R1 rows above). Positive `ptr_spec_offset_struct.c` (`first_x`/`set_first_y`, `get_x`/`set_y`, `addr`); twins `ptr_spec_offset_struct_range_short_wrong.c` (rows for the range at offset and the element atom) and `ptr_spec_offset_struct_addr_bound_wrong.c`.
4. `forall_reject_base_address.c` (L15 `&a[1]`) and `forall_reject_base_arithmetic.c` (L15 `a + 1`): lost, **both deleted**. Positive `ptr_spec_forall_offset_args.c` (`second` with `p + 1`, `second_addr` with `&p[1]`); twins `ptr_spec_forall_offset_index_wrong.c`, `ptr_spec_forall_offset_caller_wrong.c`.
5. `reject_pure_argument_address_in_check.c` (L19 `sum_to(&a[1], 2)`): lost, **deleted**. Positive `ptr_spec_check_base_offsets.c` (`use_apply`, `sum_to(&a[2], 1)`); twin `ptr_spec_apply_offset_check_wrong.c` (L20).
6. `reject_pure_argument_address_in_contract.c` (L18 `sum_to(&a[1], n - 1)` in an ensures): lost, **deleted**. Positive `ptr_spec_check_base_offsets.c` (`tail_sum`, `use_tail`); twin `ptr_spec_apply_offset_check_wrong.c` (L32).
7. Stay rejected, rows unchanged (R1 above), only their message text and `Pins:` re-pointed: `global_array_reject_expressions.c` L47 (`owns(&g[1])`: M8, a global base; the same family as `ptr_spec_reject_range_forms.c`'s `g[1]` row), `array_rows_reject_forms.c` L17 (a row base) and `array_struct_reject_loop_pointer.c` L18.
8. **Not in section 11, the owner's question 501 (untouched):** `reject_contract_pointer_add.c` (replacement: `result_add.c` `at`/`neighbor`, twin `result_add_bound_wrong.c`), `reject_range_at_offset.c` and `reject_range_at_element_address.c` (replacement: `range_offset_get_set.c` for `owns_range(p + 1, n)`, `range_offset_var.c` `at_addr` for `&p[k]`; twins `range_offset_caller_short_wrong.c`, `range_offset_neg_k_wrong.c`), `ptr_arith_reject_pure_arg.c` (replacement: `check_base_offsets.c` `use_pick`, which is that pin's own program with an unnamed parameter; its twin is `apply_offset_check_wrong.c`: the same construct family in a check).

### The compiler cells
**None needed, with the reason.** Every construct the 44 files refuse or accept sits inside a `CERASTES_REQUIRES/ENSURES/INVARIANT/DECREASES/CHECK` macro, which `include/cerastes.h` expands to nothing without `__CERASTES__` (read: lines 59 to 78): the compilers never see the offsets, the `p - c` arguments, the negative constants or the orderings, so no rejection of the set follows a compiler (the cells' purpose in plan section 4). The code-position forms in the files (`p + k`, `&p[i]`, `q++`, `q < p + n`, `*(p + 1)` in a pure body) are Part A and B's, whose cells were measured in session 1 (`cells-table.txt`). The only native signal is the positives' `native-ok`, which the first run measures on the box's compilers; on this workstation the 13 positives compile clean under `-Wall -Wextra -Werror` (clang 23, gcc 15, both languages; the pure functions in `CERASTES_PURE` are plain `inline` there, so their parameters are unnamed when unused). The pin files are not native-ok (their parameters are unused by design). One risk the cells would not catch: a rejected test may print no unlisted FRONT-END warning, and the new pin files were never through the front end; if `cerastes-fe` prints a `-Wall`-shape warning on one of them (an unused value, a pointless comparison), the file needs a `frontend-warning` row at the first run.

### Facts and questions for the orchestrator
1. R1 and R3 are what section 11 and session 2 say; no flip is blocked. The four staging pins wait for question 501.
2. Gap in session 1's pins (above): pure-body and pure-own-contract forms, the M8 value bases and the measures had no pin; session 3's files `ptr_spec_reject_pure_forms.c` and `ptr_spec_reject_new_forms.c` hold them with tags and stages UNSURE. An R1-style probe of those two on the frozen build (not run) would tell what the OLD refusal prints for them.
3. The three files for `&*(p + 1)` (.cpp pin, c23 positive, c23 twin) could be two if the positive carries `twin-exempt:`; your call.
4. The zero-offset pairing (`p + 0` as `p`) is open: the held-back file is a positive in the draft.
5. `ptr_spec_reject_new_forms.c` row L80 (range split) is item 1's own example of two atoms on one parameter; whether the encoder prints the same tag as the other two-atom pins is a guess.
6. Nothing of mine is in `tests/`; the copy-in is the orchestrator's after the joined build (twin paths say `tests/memory/...`). Scripts of mine, never to be re-run once a file they wrote is in the tree: `build/m4.5e2/fixrows.py` (rewrites `@ L` to marker lines) and `build/m4.5e2/merge_pins.py` (it has already moved the sources into the reserve). Helpers read-only: `check_here.py`, `native.sh` (path fixed to this worktree).
