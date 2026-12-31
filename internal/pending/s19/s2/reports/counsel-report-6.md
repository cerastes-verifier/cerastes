# counsel, S19 session 2, report 6: checkpoint before Commit 2 (Part B)

**Proceed after the changes.** Before the commit: findings 1 to 4. None needs a new build unless finding 2's probe goes against the prediction.

## Findings
1. **Blocking until done: the proof on b5.** `w2/steps.txt` had only the self-test (rc 0; 6280 + 2049, 0 problems); the regeneration was running, the refusals not begun. By reading, b5 can differ from b4 only for a quantifier in an opened position with a `cerastes_strlen` argument (both callers of `forall_uses_pointer` test `opened`, encode.cpp:39501 and 39592; the checker the same). So expect b3's result (the five programs, 0 tags or lines changed but the six flips) plus the new tests. Anything else is a stop.

2. **Blocking until measured and stated: "a dead `s` in `cerastes_strlen(s)` gives `permission`" is not true in general.** `StrLen` lowers to the ghost formal `sl_<p>` with no row at all (lower.cpp:21910, "no frame, no snapshot, no row"). In `ens_freed`, `inv_freed` and `req_call_freed` the freed `s` is also the quantifier's ARRAY, and the `permission` is that of `s[k]`. With `s` dead and another, live array nothing asks for `s`. By reading, this verifies on b5; b4 refuses it, and the base refuses it for its position:
   `void f(const int *a, char *s, int c)` requiring `cerastes_reads_range(a, 2) && cerastes_owns_string(s) && cerastes_strlen(s) == 0`; `consume(s);` then a loop with the invariant `c > 0 || cerastes_forall(none, a, 2, cerastes_strlen(s))`, where `none(i, a, n, m)` is `!(0 <= i && i < n) || m == 0`.
   - *Soundness:* not fail-closed, but no comparison of a pointer, and no false claim in the model: record 0075 item 4 defines the term as the length on entry, and the page says so for `ensures`. In C, with contracts that run, it reads a freed string.
   - *Difference from 2239:* there a `check` says `lifetime` where a loop invariant accepts. Here, by reading, a `check` has no row either, so the new positions open no gap of their own.
   - *Do:* four small runs. On b5, the program above. On the base, the same after `consume(s)` with (i) the quantifier as a top-level conjunct of the invariant, (ii) the same in a `check`, (iii) plain `c > 0 || cerastes_strlen(s) == 0` in the invariant.
   - *If the base verifies (i) to (iii):* it is older semantics. b5 stands. Say it in 2239 and put it before the owner with 2235 (b), as not fail-closed; do not log it as settled by counsel.
   - *If the base refuses (i) or (ii):* b5 opens something. Go back to b4's rule (refuse `cerastes_strlen` there, with a text that names it), which fails closed.

3. **Should fix before the commit: page and record say something false about a `check`.** annotations.adoc:1689 ("there, as in a `check`, the elements are not members of structures (`a[i].x`) and no argument reads memory") and record 0086 item 8 (c) ("there, as in a `check`, ... stay refused"). A `check` accepts both: `member_reads_under_binder` (encode.cpp:38755) and `member_argument_position` (2029) admit it, and `forall_struct_check_code.c` and `forall_argument_reads_check.c` L40 (`*pc`) verify. Strike "as in a `check`" in both. cerastes.h:113 ff. has it right. Then rebuild the docs and rerun `check_doc_examples.py`.

4. **Should fix: the message is true but incomplete.** Add:
   - a quantifier that is no top-level conjunct in the `requires` of a `pure` function is now refused at its line (exit 3 before; 2224);
   - the unindexed-read refusal also covers a ghost value and the invariant of a `do ... while (0)`, for every pointer argument (2223);
   - on the left of `||` the right side holds no ownership or reading annotation and no predicate; in a `do ... while (0)` members and arguments that read memory stay refused;
   - about 40 tests get reworded refusal texts (M4.8 to M8, the position text), tags and lines unchanged;
   - the sum row of record item 5 keeps its term for a site with steps and no derived key (lower.cpp, `own_key`): the second Part A change;
   - the lint does not read the new Viper until the next commit (2L).
   "Nothing else changes" needs finding 1's result. No Claude trailer: right, keep it so (CLAUDE.md).

5. **Should fix: `run_contracts.py`.** Plan section 7 asks for levels 1 and 2 over the new verified programs with a `main`, at each commit. `forall_pointer_loads_positions.c` has one; I found no run in the log or the reports. Also repeat `--check-headers` on the final tree: the last logged run was on b4.

6. **Should fix: wording.** `selftest_cases120.inc` ("`cerastes_strlen(s)` reads through `s`, as `*s` does"), the `// Pins:` of `forall_strlen_argument_or.c`: the term is the ghost length and reads nothing. Comments only, so b5's proof stands. 2239 and record item 8 do not name `cerastes_strlen`: one sentence each.

7. **Note: gaps in the texts.**
   - Record "Not built", the 2235 (c) bullet, names pointer elements only; add 2239's plain arguments and comparing arguments.
   - The page does not say 2229's rule: in `g || (cerastes_forall(..) && x)`, `x` is checked without the quantifier. A user meets a false alarm there.
   - The page says no argument reads memory in a `do ... while (0)`; `cerastes_strlen(s)` is accepted.
   - verifying.adoc:2233 still lists "on the left of `||`" as refused. Another row's file: name it in the handoff for the join.
   - check.cpp:9669 still says a nested `forall` is M4.8's (checker text; leave it for a later build).

8. **Note: edits outside S19's column by the letter of section 2,** none inside another row's lines: encode.cpp near 2236 (text), 16074 (contract clause), 38755, 39822 (text), 46299 (`cerastes_old`); check.cpp near 9197 and 9251 (`forall_shape`), 10680 and 10935 (the marking calls); `include/cerastes.h`; `tests/README.md` (M4.8's column, one very long line: a sure conflict). They follow from Part B's text ("`check.cpp`, the encoder's places"). List them for the join.

9. **Note: keep the evidence.** The reports of Audits Q2 and Q3 and of il-analysts Q5 to Q7 are only under `build/`; copy them to `internal/pending/s19/s2/` by the close, as session 1 did.

## The brief's questions
1. **The last fix, read as an auditor.** Can a comparison of a dead pointer get through by it? **No,** by reading: the operand is asked with `address` true, so only its own use as an address is excused. A comparison inside it is still found (a `Cond`'s condition and an index are asked as values), the operand must be a parameter anyway (encode.cpp:36560 ff.; `str_len_node`), and a comparison beside it is still refused (`fqp_rej_argument_beside_string_length`). In a predicate's body the term is refused (check.cpp:14320). `StrRest` changes only a text. The layers are the same, node by node. What does get through is finding 2: a dead string's length.
2. **Record, code, page:** findings 3, 6, 7. Otherwise they agree on the positions, the four rules, the `pure` `requires`, item 7, item 9 and the last paragraph of item 4. 2235 is right. 2239 is right on `p` and `p + 1`; it lacks `cerastes_strlen`.
3. **Scope:** finding 8. `expect:` lines: only the six flips go; in `pred_loop_reject_instance_do_while.c` the `// Pins:` line alone changed. The five self-tests are those of 2222 and 2227. No golden file, no `inhale`, `assume`, axiom, trusted row or Silicon option added (the two `k.trusted` are self-test callees without a body).
4. **The message:** finding 4.
5. **What stops it:** findings 1 and 2 until they are answered.

## Checked
In the sources: the b4 to b5 diff; the whole diff of encode.cpp, check.cpp and lower.cpp; `src/` and `include/` of W equal b5, and every untracked test and example equals b5's copy; record items 1 to 9, Tests, Not built; the plan sections 2, 3, 7; Audits Q, Q2, Q3; the q7 probes and logs. Audits Q2 and Q3 have no blocking item open.
Taken from the reports, not verified: the Silicon outcomes, the 81 + 10 test runs, the proof on b3, the docs build (none is recorded after b4; the pages are unchanged since). `viper_mutate.py` runs on after the audits: the plan allows it in the background, it does not hold the commit.

## Needs
- `w2`: the regeneration, the refusals and their comparison with b3/a2.
- Finding 2's four runs (b5 one, base three), C23.
- `run_contracts.py` at levels 1 and 2 over `tests/memory/forall_pointer_loads_positions.c`.
