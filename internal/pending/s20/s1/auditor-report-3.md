# Audit VB, part 1 (Opus): the re-read of the added rows' trigger, `refs/tmp/s20-s1-c2a..c2 -- src` (c2 = e3209dfada), before Commit 2

**Verdict: pass. No blocking item; Commit 2 need not wait for this read.** One should-fix, in a self-test case (it does not pin what its name says). Part 2 (Audit VL of the lint) was not started. 2026-12-30, 04:48 to 05:08 UTC. Marks: [R] run or read by me this session, [I] inferred. `S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s1`.

## The questions
1. **Does a row that a loop had before change its trigger? No.** [R]
   - Code: `added` is true only where the base's `reach` was true, so where the base pushed no value row. I compared every base `reach` formula with c2's: array places keep the same `cells`/`globals` parts, so a place that is new-unreached was reached on the base exactly when `writes.fields` holds the field; for ranges the condition is the base's own formula. `reads` ranges and `const` leaves pass `false`. The flag and type-range rows never pass `by_read`.
   - Output, my own classifier (`S/audit-vb/cmpvpr.py`) over `S/base/vpr` against `S/c2/vpr`: 19,893 files on both sides, 19,711 identical, 182 changed. The changes are 174 added rows, each with one trigger set that is the read of the very cell the row equates with its `old[lh_n]` value, and 108 widened guards that map back to the 108 removed lines. No removed quantifier, no other line. Self-test: 6,216 `.vpr` on the base, 115 changed, 109 added rows with the read alone, the rest guards.
   - c2cut has the same `src/` as c2, so this holds for the candidate.
2. **Can the read alone lose a fact that a right program needs? I found no case.** 18 right functions (`S/audit-vb/p/t1, t2, t4, t6`) verify on c2 in C23 and C++20. In C23 the base reports a false alarm in every probe file, so the added rows carry the proofs; c2a agrees on t1, t2, t4 (t6 was not run on c2a). [R] The shapes: a `bool` element read only as a condition; a pointer cell whose value is a slot of another kept array, then dereferenced; pointers between elements of one array; a value used only through the address by a callee's `*p == 7`, by a callee's quantifier, by a string atom, by a recursive pure function's application; `old` in a postcondition after two loops, with index `n - 1`; a second loop, a nest; a user's quantifier in the contract only, and one beside the row in the invariant; a structure copy; a matrix and a three-dimensional array; `main` with two global arrays of structures.
   - **This closes a gap in the evidence:** every added row in the corpus and the self-test is on `v_int` [R]. The implementers' runs say nothing about `v_bool`, `v_ptr_*` or `v_schar`; these probes are the only runs of those I know of. No such test is in the tree (note 1).
3. **Is a matching loop possible? None seen, and none by the text.** The row instantiated at `k` makes only reads of the same slot, now and under `old`; a pointer cell's value gives no new `slot(k')`. [I] Two wrong programs made for it (a ring of three nodes with `next`, `prev`, `other`, and a range of them, `t5`) are reported in 25 and 26 s; the base takes 29 s. [R]
4. **Do the self-test cases assert what their names say?** 10 of 11 `lk_*` do: the six `_fail` cases expect one error at the final `check`, and `S/c2/cmp/newst.tsv` shows exactly that line for each; the four `_kept` cases are ok. [R headers and table; I did not re-run them.] The exception is should-fix 1.
5. **Is the one flip the only old expectation that changed? Yes.** Of 6,216 headers, line numbers aside, only `e1e2c1_loop_values_lost_same_field_fail` differs. [R] It is rule B's case as the record names it.
6. **Wrong programs: none verifies.** Six wrong functions (`t3`, `t5`) are reported on c2 in both modes at the base's lines (base in C23). [R]

## The implementers' evidence, checked [R]
- The 1,396 runs were made on hand-transformed texts. **Those texts are what c2 emits**: 120 of 124 corpus texts and 97 of 97 self-test texts are equal (one differs in a comment); the other four are the page example and one of its twins, which `S/c2/vpr` lacks. All texts without an added row are byte-identical between c2a and c2 (19,869 and 6,119).
- Their tables hold 1,420 rows, 1,396 without the 24 repeats. The outcomes of c2a and of the read alone differ in one program, `forall_struct_old_loop_rows_wrong.c`, by the second assert at `@236.12`, as report 4 says.
- edg-backend-2's report 5 (the proof of c2) came while I wrote this; its counts (19,711 identical, 182 changed, 174 rows, 108 guards; self-test 109 rows, one header flip) are the ones I had counted on my own. Its refusal record (7,516) I did not repeat.
- No `inhale`, `assume`, axiom or trusted row in the diff.

## Should fix
1. `src/viper/selftest_cases121.inc`, `lk_range_added_row`: the needle `{ slot.v_int }` also occurs once in c2a's rejected two-set text `:: { slot } { slot.v_int }`, so the case passes with either form and does not pin the trigger. Checked on the text: with a leading `:: ` the needle counts 1 in c2's text and 0 in the two-set one. Fix: `":: { " + slot + ".v_int }"`.

## Notes
1. Worth a test: one right and one wrong program with a kept `bool` and a kept pointer element (`t1` `bool_cond`, `ptr_slot`; `t3` `w_bool`, `w_ptr` are ready).
2. `lower.cpp` 31647 to 31654: `row_triggers` stands between `ap_quant` and its comment, which now reads as the helper's; both `_quant` comments still say `{ slot }` only; "rules A to D" names a rule that Commit 2 does not hold.
3. The flipped case keeps the name `.._lost_.._fail` and is now a verified case. Deliberate (no rename), but it misleads.
4. `S/c2/vpr` has no text for `loop_keep_page_by_name_wrong.c` and `loop_keep_page_pointer_wrong.c`: their twin, the page example, is not in c2 (it is in c2cut). I ran the three on c2 in C23: both twins fail at their lines, the example verifies. Report 5 says the same, has their texts from c2 by hand, and asks that the example be committed with its two tests: c2cut holds all three.
5. The tree's lint refuses the new rows until the lint's own commit (by report 2 and the plan; I did not run it).
6. One time I cannot explain: `t4_more.c` took 108 s on c2 against 47 s on c2a in the first run, while the machine's load rose from 30 to 56. Repeated: 29 and 30 s; its four parts one by one: 11/13, 10/9, 23/26, 11/9 s. I take it for load [I].

## Not done
The lint; a re-run of the self-test cases or of the changed corpus through Silicon; c2a and the base in C++20 on my probes; randomized seeds; heap places and `reads` ranges (their text is unchanged). `double` elements, strings inside structures and three-dimensional members are refused by the tool, so no row of theirs exists.
No process of mine is running. Files: `S/audit-vb/` (`p/`, `out/`, `cmpvpr.py`, `cmpvpr.txt`, `q1.log` to `q5.log`). No counsel call, no agent.
