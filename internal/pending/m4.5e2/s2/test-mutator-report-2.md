# test-mutator report 2 (Task 2: Part X's tests and Part C item 7's tests, written ahead, NO RUN), M4.5e2 session 2, 2026-12-03

All files are new and untracked; no existing `expect:` line or file changed. Nothing was run through `cerastes verify`. What ran: native
compilers on this workstation (clang 23, gcc 15; `-Wall -Wextra -Werror`, both languages) over the six positives of Part C and
the Part X positive: **clean**, and over the ten negatives of Part C: clean (the box's clang-21/gcc-16 decide; a rough signal);
`run_tests.py --check-headers` over the 24 files: **24 of 24 ok**; `build/m4.5e2/check_here.py` (the set of `@ L<n>` equals the set
of `<- here` lines) over every negative: ok. The expect rows are registered here before any run, under question 160.

Every program uses arrays of three elements, two-leaf structures, one function per expected error. Each error twin is the program
of its positive with one change (the Pins line says which).

## Part X (record 0065 item 11, question 343; cap 8, 8 written)
Only forms that exist on X's joined build (no Part C form in any annotation). The no-atom callee is `void sink(struct P *) { (void)0; }`
(an unnamed parameter: a named one used in the body draws a true `lifetime` error). The row is marked at the call or return line.
| file | `expect:` rows | unsure about |
|---|---|---|
| tests/memory/range_struct_past_end.c | verified, native-ok (`&p[0]` under `owns_range(p, n) && 1 <= n` and `&p[i]` under `0 <= i && i < n`, each passed to `sink` and returned: four functions) | none (record 0064 item 7: inside the range everything verifies) |
| negative/range_struct_past_end_pass.c | error permission @ L23 (`sink(&p[n]);`, no atom on `q`) | the category only (plan: permission) |
| negative/range_struct_past_end_local.c | error permission @ L24 (`struct P *q = &p[n]; sink(q);`: the row is at the call, not at the copy) | the line (call vs the copy: forming is accepted per record 0064 item 7) |
| negative/range_struct_past_end_return.c | error permission @ L18 (`return &p[n];`) | the category only |
| negative/range_struct_past_end_live.c | error permission @ L25 (`watch(&p[n]);` to a callee with `requires/ensures live(q)` only) | **UNSURE**: today two false permission errors (one at the call, "returns without owning" at the closing brace); with the row first, the callee's live row and the closing brace's range row may still fail (the path may go on past an assert) |
| negative/range_struct_past_end_zero.c | error permission @ L26 (`none(&p[n], 0);`, callee `requires owns_range(q, m) && m == 0`) | **UNSURE**: whether the callee's own rows add a second error at the same line (today one false error, audit C1 note 9) |
| negative/range_struct_past_end_cell.c | error permission @ L22 (`sink(&p[1]);` under `owns(*p)`) | **UNSURE** (record 0064 item 7 lists this shape beside the exit 3 without saying what it reports once the row exists) |
| negative/range_struct_past_end_maybe.c | error permission @ L24 and error permission @ L32 (`&p[i]` with `i < n` weakened to `i <= n`, passed in `pass_maybe` and returned in `at_maybe`, one function each: record 0064 item 7's "`&p[i]` with `i` only known to be in `[0, n]`") | whether a failure at the call hides the same function's closing brace (I expect one error each). **Changed from the first draft** (advisor): the draft weakened `&p[0]`'s `1 <= n` to `0 <= n`, but a structure-pointer formal's own WF covers its own slot, so `&p[0]` is probably well-formed for any `n` and that twin would have verified |
Twin relation: all seven negatives name `tests/memory/range_struct_past_end.c`.

## Part C, item 7 (values in annotations; 16 files of the cap 44)
Atom first in every clause (the bound obligation of `p + n` is proved under the clauses before it). Items 8 to 10 are NOT written:
see "Held" below.
| file | `expect:` rows | unsure about |
|---|---|---|
| tests/memory/ptr_spec_result_add.c | verified, native-ok (`ensures r == p + i` and `r == &p[i]`; caller checks `e == a + 1`, `f == a + 3`; and the bodiless `at_bounded` with `i <= n`, called by `use`: the right-value counterpart of the bound twin) | none known |
| negative/ptr_spec_result_add_wrong.c | error postcondition @ L14 (`return p;` against `r == p + i`) | none |
| negative/ptr_spec_result_add_caller_wrong.c | error check @ L20 (`CERASTES_CHECK(e == a + 2)` where the ensures gives `a + 1`) | none |
| negative/ptr_spec_result_add_bound_wrong.c | error out-of-bounds @ L10 (bodiless `at_unbounded`: `requires ... && 0 <= i` without `i <= n`, `ensures r == p + i`; the row is the f__wf obligation) | **UNSURE**: category (out-of-bounds, or permission), line (the ensures clause by 0037 item 7, or the caller's call), and a second error at the call |
| tests/memory/ptr_spec_range_result.c | verified, native-ok (`p <= r && r < p + n`; caller checks `a <= e && e < a + 3`) | none known |
| negative/ptr_spec_range_result_wrong.c | error postcondition @ L13 (`return p + n;` against `r < p + n`) | none |
| tests/memory/ptr_spec_diff_value.c | verified, native-ok (`p <= r && r - p == k`; caller checks `e - a == 2`; and the bodiless `advance_ordered` with `p <= r`, called by `use`: the right-value counterpart of `ptr_spec_diff_no_order.c`) | none known |
| negative/ptr_spec_diff_value_wrong.c | error postcondition @ L14 (`return p;` against `r - p == k`) | none |
| negative/ptr_spec_diff_no_order.c | error pointer-comparison @ L10 (bodiless: `r - p == k` with no ordering before it: the one-object row of the difference) | **UNSURE**: the line (the ensures clause) and a second error at the call |
| tests/memory/ptr_spec_order_statement.c | verified, native-ok (`requires live(p) && live(q) && p <= q`, `check(!(q < p))`) | none known |
| negative/ptr_spec_order_negation_wrong.c | error check @ L12 (`requires ... && !(q < p)`, `check(p <= q)`: `!(q < p)` does not give `p <= q`) | none (the item's must-fail sentence; swap of the positive) |
| tests/memory/ptr_spec_invariant_walk.c | verified, native-ok (`seek(p, n, m)`, requires `0 <= n && 0 <= m && m <= n`; `while (i < n) { q++; i++; }` with invariant `0 <= i && i <= n && q == p + i && p <= p + m`, ensures `r == p + n`) | none known (uses Part B's `q++`) |
| negative/ptr_spec_invariant_preserved_wrong.c | error invariant-preserved @ L15 (`i++` only: `q == p + i` is not preserved) | none |
| negative/ptr_spec_invariant_unbounded_wrong.c | error out-of-bounds @ L15 (the positive with the requires' `m <= n` dropped: the invariant's `p + m` is then not a well-formed address; `m` is never changed and the ensures does not need it) | **UNSURE**: the category (out-of-bounds, or invariant-entry) and whether the obligation also fails at the back edge (two rows on one line). **Changed from the first draft** (advisor): dropping `i <= n` from the invariant would also have failed `r == p + n` at the return (loop exit gives only `i >= n`), and the guard may make the registered row not fire at all |
| tests/memory/ptr_spec_check_add.c | verified, native-ok (`k == 3`, `CERASTES_CHECK(a + k >= a)` over `int a[3]`) | none known |
| negative/ptr_spec_check_add_wrong.c | error out-of-bounds @ L12 (`k == 4`) | **UNSURE**: the category (out-of-bounds or check) and whether the ordering statement adds a second error on the line |
Twins name their positive (`ptr_spec_result_add.c` has three, `ptr_spec_diff_value.c` two, `ptr_spec_invariant_walk.c` two, the others one).

## Held, for your decision
- **Items 8 to 10 drafts are not written** (the pending revision by S52, as you said, and the plan's cap 44 leaves 28 files for
  them): the forms are `owns_range(p + 1, n - 1)` callee and recursive fill, `owns(p[i])`/`reads(p[i])` with a caller holding an array, the
  forall and pure-application bases `&a[1]`, `p + 1`, the partner offsets differing (rejected), two atoms on one parameter (still
  rejected), and the lifted pins' replacements. I will write them under `build/m4.5e2/tests-c-draft/` when you say item 8 to 10's text is final
  (or now, from the record's present text, if you prefer).
- **The measure** (item 7 lists "a measure"): the plan gives a pointer-difference measure to Part D5 (`decreases(end - p)`), and
  a recursive example also needs item 8's range at an offset. **Question to the orchestrator** (fail closed either way: no test exists
  for it): is a `decreases` with `p + k` or `q - p` in Part C's tests, or D5's?
- Part C's staging pins (four, report 1) and the Flips C deletions are not applied.
- **For the snapshot of Part X:** the 16 `ptr_spec_*` files sit in `tests/` and expect outcomes that exist only after Part C (and Part B's
  `q++` for the invariant pair): Part X's snapshot (`box_lane.sh snap ... -- <path>...`) must be path-limited to the 8 `range_struct_past_end*` files, or they
  fail on X's joined build.
- Re-run after the advisor's corrections: `check_here.py` over all 17 negatives ok, `--check-headers` 24 of 24 ok, native compilers clean over all 24 files.
- `ptr_spec_order_statement.c` uses `live(p) && live(q)` for the pointer parameters (two plain pointers, so no `owns` atom is needed
  and `(void)p;` is not a `lifetime` error); if the first run shows that an ordering needs both operands to be held by a range, the
  twin is the same shape with one `owns_range` per parameter.

## Files held (untracked)
tests/memory/range_struct_past_end.c; tests/memory/negative/range_struct_past_end_{pass,local,return,live,zero,cell,maybe}.c;
tests/memory/ptr_spec_{result_add,range_result,diff_value,order_statement,invariant_walk,check_add}.c;
tests/memory/negative/ptr_spec_{result_add_wrong,result_add_caller_wrong,result_add_bound_wrong,range_result_wrong,diff_value_wrong,diff_no_order,order_negation_wrong,invariant_preserved_wrong,invariant_unbounded_wrong,check_add_wrong}.c;
build/m4.5e2/check_here.py, native.sh (read-only helpers). Not shipped to any lane.

Token count: not known (about 120,000 estimated).
