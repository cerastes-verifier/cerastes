# auditor, report 3 (S21 session 1): re-read of the liveness row (565eca293b -> 0f7c709538)

VERDICT: PASS WITH SHOULD-FIX. No wrong program verifies, and I found no right program that the new row refuses. The exit 3
of issue 1 stays for one more shape: two groups whose blocks are one on some path. Base and g2a have it too.

SHOULD FIX
1. src/vir/lower.cpp 16758-16789 (`held_group_loop_rows`): the rows are asserted one by one, and an `assert` gives the
   permission back. The invariant exhales all groups together. On a path where two groups' blocks are the same block, each
   row alone finds enough (1/3 + 1/3 - 1/6 >= 1/3), and the invariant, which needs 2/3, fails: exit 3.
   This holds for the value and flag rows as well as the liveness row, before the loop and at the end of the body.
   Programs (C23, S/auditor-III/p). Expected for each: `permission` at the loop, exit 1.
   | program | observed on c2 | g2a | base |
   |---|---|---|---|
   | r1: a = "abc", b = "abc", `if (a == b) { watchc(a); loop reads b[0] }` | exit 3, no `permission` line | same | same |
   | r2: the same with `keepc` (a `reads` keep) | exit 3 (value row of LIT_2), no `permission` line | same | same |
   | r4: r1 with a third literal, the keep inside the body | exit 3, no `permission` line | not run | exit 3 |
   | r6: `const char K2[]` and a literal, `k = K2; if (a == k)` | exit 3, no `permission` line | same | same |
   | r7: no comparison in the source; "abc" twice, watchc(a), and the file declares an `owns_block` predicate | exit 3 beside the `permission` line | same | exit 3, internal lines only |
   In r7 the encoder writes `if (v_a == v_b) { }` itself (heap places), so Silicon has a path where the blocks are one.

   Cure, measured by hand on the .vpr (S/auditor-III/cumul.py): the row of a group is the conjunction of the earlier groups'
   rows of that kind (value, flag, liveness) and its own. The first group's rows, and a function with one group, keep their text.
   | .vpr | with the conjunction |
   |---|---|
   | r1, r2, r4, r6 (c2) | 1 error each, on a marked row, `insufficient.permission` |
   | r7 (c2) | 2 errors, both on marked rows |
   | r5, right program, three literals and a `const` array (c2) | verifies, 23 s (as built 21 s) |
   | f01, f04 of audit 1 (E4, g2b; comparisons also changed to `acc`) | 2 errors each, both on marked rows |
   So it also cures audit 1's issue 2 (E4) in the two programs I tried, before the loop and inside; f01 with the `acc` row
   alone keeps the negative fraction (3 errors). Report 1 said "No cure found": this is one.
   The lint, S/tools/unlive.py and encoding.md would have to follow. Not built, and no corpus run.
2. Tests. The fix adds one self-test case (two literals, the live keep before the loop). Audit 1 asked for the keep inside
   the body too, and there is none. No .c test holds two groups: the 14 new must-fail tests about a group's share have one
   each. Add .c tests of e52 and e62, and of r1 and r7 if item 1 is built.
3. Texts that item 1 makes untrue as built:
   - memory.adoc 1102-1105: "is reported ... as `permission` ..., whatever memory it touches": not for r1, r2, r4, r6, r7.
   - encoding.md, "Loop owners": "so that the program gets a `permission` error where the invariant alone would be an
     internal check": the same.
   Build item 1, or name the limit in both.

NOTE
4. encoding.md and the comment in lower.cpp say the failed comparison "with two groups only says that their blocks are one".
   That is so when one of the two is a literal. Two `const` objects have distinct blocks (e59 was exit 1 before the fix).

THE QUESTIONS
1. Exactly what the invariant asks? Each row is the invariant's text, but the rows together ask less (item 1). Passes where
   the invariant fails: yes, item 1. Fails where the invariant passes: none found. The invariant exhales the same text from the
   same state or a smaller one, so a failing row means a failing invariant (reasoning; r5 agrees).
2. Mapping: right wherever a row fails. r1's map has `assert.failed[insufficient.permission]`, `permission` and the loop's
   text at the entry and at the body's end. It also holds with a predicate declared (`--exhaleMode=2`): r7's row is reported so.
3. Anything else changed? No generated text beyond the liveness row, and no inhale, assume or axiom in the diff.
   `emit_assert` also writes member ground lines, which a marked row does not; they belong to noted quantifiers, and this row
   has none. The report names memory.adoc without its change: "`while`, `for` or `do`" for "`while`".
4. Texts: "What", "Map" and the example match the emitted rows of r1. The reason given for Silicon is right
   (Consumer.scala 425-433: a failed pure assertion is assumed). "`while`, `for` or `do`" agrees with audit 1's e02 and e11.
   Not true: item 3; imprecise: item 4.

REPRODUCED: the runs above, on the lane; outputs in S/auditor-III/out (r3 was rejected: `a == &K2[0]` is unsupported).
READ, NOT RE-RUN: G3's table of the 13 programs (aud.tsv: 26 rows, `permission`, exit 1).
NOT REACHED: the corpus comparison (22 / 19871), the self-test and its Silicon pass, the lint on the new row, C++20 for my
programs, c2 with the E4 patch (no frozen build; f01 and f04 are hand edits of g2b's output).
