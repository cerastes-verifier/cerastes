# il-analyst-P, instance 3: report (M4.8 session 1)

## Verdict
1. PASS. `S/tools/unorder.py` takes a complete-object test back only with C's order of the same two operands; both of the auditor's mutants FAIL.
2. PASS. p1's proof counts hold with the new rule, and the pairing is the auditor's: the same statements and code rows.
3. **An accepted `keeps` clause CAN hold a pointer ordering** (contrary to the earlier finding). `classify_stmt_orderings` already walks it.
   Record 1c's sentence is not vacuous, but every accepted form compares the walking pointer with itself (or null), where the two meanings are equal.

## Item 1: the pairing rule (`pair_check`, called in `apply` after `inverse_line`)
- Statement: every occurrence of the test must be `(test) && (C's order of the same a, b)`.
- Code: the row is the whole of an `assert` line, and C's order of (a, b) follows it in the same method, one value to a row.
- C's order without its test, a row with no value, any other use of the test: the file FAILS.
- Stricter than the auditor's `paircheck.py` for code rows: both operands (it checks the first) and one value to a row. A guarded row
  (`assert g ==> (test)`) does not occur in the proof and would FAIL.
- Self-test (`--test`: ok, `S/il-analyst-P-3-selftest.log`): added, with `rank` declared, 1 and 2 uses, as statements and as code, as lowered
  and with one compared by plain offsets; and C's order with no test. The self-test's own sample changed: its inner ordering is now a statement,
  and the "other rule's text" no longer stands on the row line. Old copy: `S/il-analyst-P-3-unorder.before.py`.
- `unorder.py S/audit-P/out/mut S/audit-P/out/mutbase` and `.../mut2 .../mut2base`: each `restored 0, failed 1`, rc=1, "a complete-object test that
  does not stand with C's order of its operands" (`v_q__1, v_p__0`; `v_p__2, v_q__3`).
- Not mine and unchanged: `scripts/lint_viper.py`'s draft, which B1 says accepts the same shape. Text still cannot tell a position of today's
  meaning emitted as C's order (the auditor's point).

## Item 2
- `unorder.py S/p1proof/vpr S/base/vpr`: 19893 programs, 19841 identical, **52 restored, 0 failed**, none only on one side (`S/il-analyst-P-3-tree.log`).
- `unorder.py S/p1proof/st S/base/st`: 6216 in both, 6199 identical, **17 restored, 0 failed, 14 new** (`S/il-analyst-P-3-st.log`).
- The restored lists are the auditor's (`cmp` of the sorted lists: same 52, same 17).
- `S/il-analyst-P-3-cmp.py` runs `audit-P/paircheck.py` with each hit recorded: same (file, line, operands). 52 files: 86 statements, 28 code rows.
  17 files: 16 and 12. The auditor's 18 and 9 "ODD" lines are `lvloc` equalities that are no complete-object test; the inverse leaves them, and the base has them.

## Item 3: `keeps`
Programs (p1, C23; copies `S/il-analyst-P-3-keeps-ordering.c` and `_wrong.c`, no `expect:` headers):
`CERASTES_KEEPS((n == NULL || (i == 0 ? n : n) >= n) && nodes_count(n) <= INT_MAX - i, (n == NULL || (i == 0 ? n : n) <= n) && cerastes_whole(nodes_count(n)) == i + nodes_count(n))`
- good: rc=0 `verified (2 functions ...)`. Twin with `!((i == 0 ? n : n) <= n)`: rc=1, `invariant-entry: the fact of this loop's CERASTES_KEEPS may not hold when the loop begins`.
- Emitted (`S/il-analyst-P-3-probes/ok.vpr`): the condition's ordering has C's order (l. 120 `lvloc(block_of(t__1)) == ...`, l. 145), the kept statement's one block (l. 133, 148): record 1c as written.
- C++20: the good one is accepted up to Silicon (zero timeout); not verified.
- Also accepted (reach Silicon, `probes/k9,k10,k11,k13,k25,k28.c`): `(i == 0 ? n : NULL) <= n`, `n <= (const struct node *)n`.
- Refused: `n <= n` and `&*n <= n` by `self_comparison` (by the expression's form, so `(i == 0 ? n : n) <= n` passes); `head->next <= head->next` as a memory read.

Walk: `lower.cpp:8940-8944` classifies `when` (C) and `then` (today's). `ghosts` are subnodes of the two (`encode.cpp` `keeps_split`, `clause.ghosts.push_back(&e)`;
`check.cpp:13368` checks they are the maximal parts), so they are covered; `whole` holds getter applications over the cursor Local only. **No walk is owed.**

Why the two meanings cannot be told apart: no second pointer value is admitted. Probed, all refused:

| second value | refused by | probe |
|---|---|---|
| another pointer variable or parameter | holder rule, record 0070 item 11 (`check.cpp` `predicate_loop_rules`) | k3, k4, k7 |
| a parameter held by reference, `p` | needs `owns(*p) && nodes(*p)` in the invariant; then two instances, and `keeps` needs exactly one (`encode.cpp:54059`) | k32-k35 |
| memory read, global pointer | "reads memory in CERASTES_KEEPS" | k8, k22 |
| getter returning a pointer | decision 0062 | k19-k21 |
| ghost pointer local | decision 0074 | k18 |
| `cerastes_old`, `cerastes_old_value` | pointer conversion; decision 0069 item 10 | k23, k24 |
| `void *`, another struct pointer | decisions 0012, 0043 | k15, k26 |
| `n + 1`, global array | "a part that it does not take" (`keeps_part_problem`, `encode.cpp:53864`) | k14, k16 |
| string literal | record 0075 items 9, 10 | k27 |

For `p` against itself (non-null) both meanings reduce to `offset_of(p) op offset_of(p)`; with null both are false (formulas: `lower.cpp` `ptr_order_statement`, `c_order`).
This list is what I thought of and probed, not a proof that no other form exists; probes ran in C23 only.

**For the orchestrator:** `tests/memory/negative/pred_walk_reject_keeps_ordering.c`'s header ("no ordering reaches lowering there") is wrong as a general claim
(its own program is rightly refused). Not my file. The two programs above can be the sentence's must-verify and must-fail tests (invariant 2); neither
separates C's order from today's. The auditor's S2 "NOT DETERMINED" is settled: yes, one can.

## What ran
Item 1-2: Python only. Item 3: p1 frozen binary; front end and lowering with `--cerastes_verify_selftest=silicon_timeout`, and 6 real Silicon runs
(ok/bad, three spellings of the condition), one at a time through `memrun`, 8-11 s each, 5 `java` processes on the machine before. No process of mine is left.
Files edited: `S/tools/unorder.py` only (new scratch: `S/il-analyst-P-3-*`). No `counsel` call. Nothing committed or staged.
