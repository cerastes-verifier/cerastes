# Audit round C-a (M4.5e2 session 3), snapshot refs/tmp/e2-j40 (1f4baede), gate open

(Saved by the orchestrator from the auditor's hand-back, 2026-12-03 about 23:40 UTC. The auditor's probe files are
in the box lane `~/cerastes-e1e2/audit/build/audit-C-a/`; the box was unreachable when this was saved, so they are
not copied yet.)

**Result: no wrong program verified in about 100 probes (both modes), but the snapshot should not be committed as it stands.** One form reaches exit 3, two forms the record refuses are accepted, and one annotation that is false in C verifies. The box stopped answering near the end, so two planned runs are missing (stated below).

## What I ran and what I only read

Ran, in lane `audit` (never rebuilt, never shipped):
- **98 probe files**, each in c23 and c++20 where valid, in seven batches. Box load was about 150 to 185 throughout; every probe took 6 to 18 s; no timeout.
- **The VIR self-test:** "3765 lowering cases written, 691 rejection cases checked, 0 problems". The 7476 older case files are byte-identical to lane base's `e2s3-base/vir`; 54 are new.
- **`scripts/regen_vpr.py` over tests/ and the doc examples:** 7832 expected, 7832 written, 0 missing; `vprdiff.py` against the Step 0 baseline (`edg/build/e2s3-base-regen`, run-id 20261203T205222Z): 7832 identical, 0 differences.
- **Copies of the session's 59 staged Part C tests**, through my own runner.

Read only:
- the whole `src/` diff of check.cpp, lower.cpp, vir.cpp, vir.h and encode.cpp;
- in lower.cpp: `elem_addr`, `ptr_diff`, `ptr_order`, `ptr_order_statement`, the `Check` statement, `do_once`, the clause loop of `wf_method`, the loop's invariant and condition lowering, and all 35 `cmode_ =` sites with context;
- record 0065 items 1 to 11, 0037 items 7 and 12, 0028 items 2, 3 and 16; plan 5.2 and Part C's row; il-analyst reports 2 to 4; edg-backend report 3.

Not run (box unreachable for the last 15 minutes or so):
- **`scripts/rejections.py` over the rejection corpus.** Item 6 therefore rests on my hand probes, not on the 2,758-run corpus. No corpus-wide check shows which old rejection pins are now accepted or end in exit 3.
- **`q05_510_values.c`** (value precision of folded originals). It exists only at `/tmp/claude-1000/s/074123931779/scratchpad/p/q05_510_values.c`.
- Also not run: tests/ through `run_tests.py`, `check.sh`, the lint, any mutation.

## Verdict per item

1. **Partner guards: holds.**
   - Encoder: ten wrong pairs in `z02.c`, plus `z03.c`, `e04_decl_offset.c` and the staged `ptr_spec_reject_partner_offsets.c`, are all rejected at their lines in both modes. That covers the element atom against a written range of one in both directions, another count, an offset on one side only, `reads` against `owns`, `n` against `n + 0`, and `1` against `1L`.
   - check.cpp: read (`atom_partners`, vir.cpp:2154 to 2185; its use at check.cpp:1918 to 1932), and the `e2c0_partner_*` cases pass in the reproduced self-test. I did not re-run the mutation.
   - Why no mismatched pair matches: `same_pure_expr` compares types, so a `long` 1 never equals an `int` 1. An absent offset equals only a bare integer constant 0. `1 - 1`, `n - n`, `(long)0` and `false` stay offsets and are refused (`e01_item9_reach.c`).
   - Inferred, not run alone: `p + 0u` is dropped to absent (no rejection was listed at its line in a file that was rejected for other lines).

2. **The ordering as a statement: holds for every form the briefing names; does not hold for "one object" across member blocks (finding 2).**
   - Negation, `?:`, implication, mixed with `==`, a null variable, the result: every wrong twin fails (`a04_stmt_false.c`, 9 marked lines; `g02_guard_more.c`).
   - Atom guard: the guard is the statement in every lowering of it (19 of 20 offset orderings in the kept Viper of `g02_guard_more.c` are conjoined with the block equality; the 20th is the code comparison).
   - With a body, the statement including "one object" is asserted at the return (`ens_body`, `res_order_wrong`).
   - Bodiless: the caller assumes it. `a05_bodiless_ens.c` verifies `check(0 == 1)` after `claim(a, b)` whose `ensures` says `p < q` over two arrays. This is the ordinary hazard of a trusted `ensures`; no tie row is asked. For the page.

3. **No leak: holds.**
   - Code comparisons still report `pointer-comparison` after a `check`, after an invariant and inside a function whose contract states orderings: 17 positions in `a01_leak_order.c`, 6 in `a02_leak_contract.c`, and `a07_leak_index_c.c`. The positions include `if`, `return`, an argument, `?:`, an initializer, an assignment, `&&`, `while`/`for`/`do` conditions with an invariant, a loop body, `assert`, a store, an index, `switch` and `+=`. Differences in code keep their rows.
   - Reading: `annotation()` is `cmode_ != None || annot_` (lower.cpp:7192); `annot_` is set only at lower.cpp:17892 to 17901 and restored; none of the 35 `cmode_` sites lowers a code expression.
   - Reverse: annotation positions take the statement (`a03_annot_positions.c` verifies), except the invariant of `do … while (0)` (finding 5).

4. **The value forms' rows: holds.**
   - 17 contracts in `b01_wf_rows.c` each fail at the contract. They cover: no room; a later clause or a later conjunct not assumed first; `||` and `!`; an ordering's operand; `p - 1`, `p + -1`, `p - k`, unsigned, `i + p`, `&p[i]`; and a bodiless `ensures` that is unbounded or over a possibly null pointer.
   - `f__wf` asserts each row as `prior && guard ==> row` before the clause joins `prior` (lower.cpp:30175 to 30189, 30394).
   - Callers with `&a[1]` and `a + k`, the body's use, and an assigned parameter: `b02_wf_ok_and_use.c`.
   - Invariant rows on entry and at the back edge, and check rows: `b03_inv_check_rows.c`.
   - Not built for a pointer to structures (finding 6).

5. **The difference: holds.** The one-object row is an obligation in a `requires`, an `ensures` (also bodiless, once called), an invariant and a `check`; a null operand and two objects fail (`b04_diff.c`, `b05_diff_more.c`, `b03` line 62, `r32.c`). The overflow row is finding 7.

6. **Still rejected: does not hold in part.**
   - Rejected at the C line in both modes: every base in `c01_rej_bases.c` (20 forms); `live` of an element; `p - k` bases; measures and `decreases`; the forms in a count, offset, index and trailing argument; the index in a `check` and an invariant; pure bodies and own contracts; reads through `p ± i` in a contract and an invariant (`r23.c` to `r28.c`); `check(g + 1 != NULL)`; null-constant operands.
   - `old` over a new form cannot be written: front-end error #158 in C, `enk_temp_init` in C++ (`t02a.cpp` to `t02d.cpp`).
   - Accepted against the record: findings 3 and 4. Exit 3: finding 1.
   - Inferred only: C23 accepts `&*p + 1` (no rejection listed at that line of `c01`).

7. **Question 510: the offset half holds as far as I ran it; the integer-constant half does not (finding 3).**
   - `q == g + c` gets one verdict alone, first, later and in an invariant, in both modes (`q01_510_ok.c` verifies; `q02_510_wrong.c` fails at all 9 lines, including the bound row of the folded `g + 9`, `g - 1`, `g + -1`).
   - Smuggling: casts to another pointee and byte arithmetic are rejected; another object's address keeps its own rows; an ordering or difference against a folded operand fails over two objects (`q03_510_smuggle.c`).
   - Contract: refused in every spelling (`q04_510_contract.c`).
   - The folded type check is `x->type != t.t` (encode.cpp:10708). It compares types only, never the folded byte offset against the original; `q05` was meant to test values and was not run.

8. **The encoder's item 7 sites: see the table below.**

9. **C0's loud sites: holds for range atoms; an item 10 argument reaches exit 3 (finding 1).**
   - Every atom with a non-zero offset is refused in the encoder (`e01`, `e02`, `e04`, the staged range tests). `finish_atoms` has no early return and one caller (encode.cpp:7832).
   - Quantifier argument `p + 1`: rejection. Reading application: rejection.
   - The hook is finding 9.

10. **Removed and re-pointed cases: holds.** The 12 removed cases pinned refusals of forms that are now built and have `e2c1_*` replacements with failing twins. The re-pointed atom cases rest on generic atom texts and will need re-pointing again when item 9 lands. Gaps are in the table.

11. **No old program changes: holds.** Ran: the regen and self-test comparisons above. Read: `elem_addr`, `binary`, the `PtrDiff` case and the `Check` case only replace former internal errors or checker refusals.

## Findings

1. **Blocking for any commit of this snapshot without C4: exit 3 from C.** A `pure` application whose callee does not read through its pointer argument, given `p + c`, `&p[c]`, `a + c` or `g + c`, ends in "internal inconsistency … an element address as the pointer argument of a `pure` application (apply_node) reached lowering".
   - Seen in a `requires`, a `check` and a loop invariant, both modes: `e03d.c`, `e03e.c`, `e03f.c`, `e03k.c`, `e03m.c`; `e03g.c` in C23 only (C++ rejects it as "the array `a` used as a value").
   - `pick(p + 0, 0)` does it too (`e03n.c` line 7); line 8, `pick(&p[0], 0)`, is not determined.
   - Cause: the encoder builds the top node (encode.cpp:8674 to 8790) and only `no_elem_addr_argument` (lower.cpp:2825) stands behind it.
   - That this was a rejection before is read from the record and the old text in the diff, not run on the base.

2. **Should-fix, owner's decision: an annotation that is false in C verifies.** The statement's "one object" is one block of the model.
   - Firm case: `struct G s; int *p = &s.x, *q = &s.y; CERASTES_CHECK(!(p < q));` verifies in both modes (`k11c.c`; `k11b.c` for a global, `k11d.c` behind a parameter). C 6.5.8 makes `p < q` true, and record 0028 item 16 says so itself.
   - A contract requiring `!(p < q) && !(q < p)` accepts a caller passing `&s.x, &s.y` (`k11f.c`).
   - Same family, on a less clear reading of C: elements of two rows of a matrix, and members of two elements of an array of structures (`k11e.c`).
   - No wrong program verifies: code comparisons across member blocks are reported. Item 7 and the page only say `!(p < q)` does not give `q <= p`.
   - Either define the meaning as one block on the page and in the record, or leave the statement undecided across member blocks of one enclosing object.

3. **Should-fix: forms the record says stay refused are accepted.** `check(&g[1] < &g[2])`, `check(g + 1 < g + 2)` and `check(&g[3] - g == 3)` verify in both modes when written alone (`k07a.c`, `k07g.c`, `k09a.c`).
   - As a later conjunct or in an invariant, C23 rejects them and C++ verifies them (`k07c.c`, `k07e.c`, `k09c.c`): two verdicts for one expression by position and by mode.
   - Sound: the twins fail (`k07b.c`, `k07d.c`, `k09b.c`).
   - edg-backend report 3 lists n09 and n11 as "E … stay refused"; the text that stopped them was check.cpp's blanket, which C1 removed. No pin holds them.
   - That the IL is unfolded when written alone is inferred from the verdicts, not displayed.

4. **Should-fix: `&p[e]` as a value escapes question 515.** It is accepted inside an element's index and inside a quantifier's trailing argument of a contract (`r20.c`, `r20c.c`, `r20g.c`), where `p + 1` is refused (`c02` line 39, `r20d.c`).
   - `contract_element_value` (encode.cpp:1840) has no `no_read` test, and `new_pointer_form` (check.cpp:5801) excludes the Subscript form.
   - Not unsound in my probes: the bound row is asserted (`r20b.c`, `r20f.c`) and the caller evaluates the same term.
   - Same root: in a `pure` function's own contract and in a function's `decreases`, only the encoder refuses `&p[e]` as a value (`c03` line 32, `r34.c`). That check.cpp has no rule behind is read, not run.

5. **Should-fix, fail closed: the invariant of `do … while (0)` takes the code's meaning.** `CERASTES_INVARIANT(!(p < q))` over two objects reports `pointer-comparison` (`d01_once_inv.c` line 5). `do_once` (lower.cpp:27636) lowers with no mode and `annot_` unset.

6. **Should-fix or note, fail closed: item 7's value form over a pointer to structures is refused in a contract and in a loop invariant.** The refusals are check.cpp rules of record 0064, with texts that do not name the construct ("the element of a pointer to a structure in a contract other than the read of one of its members"): `s01_struct_values.c`, `s02_struct_inv.c`, `s03_struct_check.c`. It works in a `check` (`s03a.c`).
   - il-analyst report 4 does not list it as not built, and the staged `ptr_spec_offset_struct.c` expects it to verify.
   - Consequence: a difference of structure pointers in a contract cannot be bounded and always fails its overflow row (`s03b.c`).

7. **Note, fail closed: the overflow row of a difference fails with `live` atoms alone.** The model does not bound a block's length, so item 7's own idiom "`q - p == k` after `p <= q`" reports `overflow` at the contract (`b04` line 11). It verifies under a range atom with `q <= p + n` (`b05` `in_range`).

8. **Note: decision 0040 item 2's qualifier rule is not applied to a difference.** `r - p` over `int *` and `const int *` passes the encoder and the checker (`t01b.c`, `t01e.c`). It is stopped only because its one-object row cannot be proved without a comparison the rule refuses. Orderings and `r == &p[0]` are rejected (`t01a.c`, `t01d.c`).

9. **Note: `Builder::set_test_range_offset` (vir.h:1486) is public on the production Builder.** Only the self-test calls it. Once C3 removes the loud sites and the final refusal, a set hook would shift every range atom silently. Remove it then (cases can pass the offset) or fence it.

10. **Note: the element atom at a constant zero is now accepted** as a plain range of one, through the Builder's zero drop (`z01.c`; the wrong write fails). It needs its tests at commit.

11. **Note: the snapshot is `src/` only.** The newly accepted forms have no file under tests/ and no doc page yet (invariants 2 and 8 at commit). The diff adds no inhale, assume or axiom.

12. **Note: in a `check`, value forms and differences draw the code's `lifetime` rows; an ordering draws none.** Item 7's "No liveness row" holds for contracts and loop invariants only.

## Item 8: what stands behind each encoder refusal

| Refusal | Behind it now | Evidence |
|---|---|---|
| base not a parameter, row pointer (contract) | check.cpp:4815 to 4826 and the lowering backstop at lower.cpp:14194 | cases pass; `c01` |
| measure and `decreases` (`p ± i`, difference, ordering) | check.cpp `in_measure_` | cases pass |
| pure body and own contract (`p ± i`, difference, ordering) | check.cpp `new_form_rules` | cases pass; only the Add form has a pure-body case |
| pure contract or body, function `decreases`: `&p[e]` as a value | nothing | read |
| count, offset, index, trailing argument (contract) | check.cpp `in_count_` for `p ± i`, difference, ordering; nothing for `&p[e]` | finding 4 |
| index in a `check` or invariant | encoder only; the lowering would build it as code | `c03` lines 7 to 12 |
| read through `p ± i` (contract, invariant) | the encoder builds it; check.cpp:4228 refuses at the C line | `r23` to `r28` |
| integer constant folded from addresses | encoder only, and only where folded | finding 3 |
| pointer argument `p + c` | check.cpp texts for readers; the loud site for non-readers | finding 1 |
| `p - c` and a negative constant as argument | encoder only | read |
| atom at an offset | the final refusal (encode.cpp:17305 to 17319), then the loud sites | `e01`, `e04` |
| null constant operand | encoder for an ordering; checker for a difference | `r33`, `r32` |

## Messages not in source terms

- A quantifier over `p + 1` reports first at the `pure` function's line, then "a quantifier whose body has no element read indexed by the bound variable" (`e03_item10_args.c`, `e03b.c`, `e03i.c`, `e03j.c`, `e03o.c`).
- `cerastes_old(*(p + 1))` is called "`old` of a pointer value formed by arithmetic" (`r24.c`, check.cpp:4074). That rule will also refuse the element read item 7 promises.
- `p + -1` is "forms the address of an element …", with no spelling.
- C++ prints "the index of "a" has type "char"" for a `bool` index `a[p < q]`.
- Homes such as "(record 0062 item 4: M4.5e2)" now surface from check.cpp and are stale.

## The required lists, plainly

- **Wrong program that verifies:** none found.
- **Exit 3:** finding 1 only.
- **Rejected forms accepted:** findings 3 and 4.
- **`internal` row a wrong program can reach:** none found.

## Staged tests that will fail for authoring reasons

- `ptr_spec_diff_value.c`: `overflow` at L10 and L18 (finding 7).
- `ptr_spec_order_check_no_leak_wrong.c`: no `pointer-comparison` at L17, because Silicon assumes the failed check before it. L30 carries the requirement and reports.
- `ptr_spec_check_add_wrong.c`: C++ rejects `(void)a;` of an array.
- `ptr_spec_diff_no_order.c`: also prints `overflow` at L10 and `lifetime` at L15.
- `ptr_spec_check_index_diff*.c`: rejected, as the record's later text says.
- `ptr_spec_reject_global_null_c.c`: the tag is `array_address_null_test`, not `unsupported_expression`.

## Lane state and deviations

- **Probe files** are in `~/cerastes-e1e2/audit/build/audit-C-a/`: the 98 sources (`a01` to `a07`, `b01` to `b05`, `c01` to `c03`, `d01`, `e01`, `e02`, `e03*`, `e04`, `g02`, `k07a` to `k13`, `q01` to `q04`, `r20` to `r35`, `s01` to `s04`, `t01*`, `t02*`, `z01` to `z03`), `run.sh`, `runpc.sh`, outputs `out1` to `out7` and `outpc`, `partC/` (copies of the staged tests), and `vpr-mixed/`.
- **Stray files, cleaned:** my first two batches wrote 22 `.vpr`/`.map` files into the lane's root (`--keep-vpr` defaults to the working directory). I moved them to `vpr-mixed/`; `git status --short` was empty afterwards and after every later batch.
- **Interrupted cleanup, state unknown:** I started `rm -rf regen vir` in the probe directory (about 350 MB together) and the ssh connection was reset. The item 11 evidence trees may be gone or partial. They are reproduced by `python3 scripts/regen_vpr.py --out build/audit-C-a/regen` and `build/cerastes-vir-selftest build/audit-C-a/vir`.
- **Other lanes:** I read `edg/build/e2s3-base-regen` and `base/build/e2s3-base/vir` from the host, read-only, to compare.
- **Host temp file:** one in the box's `/tmp`, removed in the same command.
- Nothing was written to any worktree; no process of mine is left.

## Not read

encode.cpp outside the diff and the functions named above (in particular `pointer_ordering`'s body, `count_expr_ok`, `invariant_atom`, and the rest of `forall_site` and `application`); the lowering's `call` and `ret` bodies, `obligation_clause`, `full_expr` and every range consumer (C-b's); check.cpp's `measure`, `forall_shape`, the application rules and `pure_body_rules`; the bodies of the cases in `selftest_cases43.inc` (names and texts only); record 0065 from item 12 on; the earlier audit reports beyond a grep.
