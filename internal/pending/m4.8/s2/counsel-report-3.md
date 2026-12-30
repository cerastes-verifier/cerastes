# counsel, call 3 of M4.8 session 2: "what happens if the check is lost" as a reason (2347, 2212)

**5 questions: 3 answered (1, 2, 3), 1 answered but the decision is the owner's (4), 1 drafted (5). The fifth class changes what 2212 accepts, so it is the owner's. Until he answers, nothing is discharged by it.**
No verdict of the tool depends on any of this. The risk is evidence that looks stronger than it is.

**Three corrections before he gets a number**
- **1,179 is 1,099.** 85 open units are five rows times 17 string literals. `bymessage.py` folds the literal now, but `units.tsv` is older. My recount: 1,150 -> 1,070 open units, plus 29 origins without a mutant.
- **640 is an upper figure.** The pilot's 19 open units become 17 when folded (17 of 28), which gives about 590 (roughly 400 to 750). The table "redundant / C cannot reach" (method.md section 3) has not been applied, and at least one of the 17 belongs there.
- **"Exit 3" is not always so.** Since record 0088 item 2, a failed internal check beside a user error is a note with status 1. Alone it is status 3. It is never "verified" (item 2b), so the argument holds.

## 1. Is the criterion sound evidence? Yes, for a narrow claim (advice)
The claim: "if this row alone is lost, and the clause behind it stands, Silicon still refuses every program in which the row would have failed." One run shows that for one program. What it can hide, beyond your four points:
- **Sibling rows.** Silicon goes on after a failed assertion with its condition assumed (record 0088, "Internal rows"). A sibling row that also fails can report in place of the native check, or assume the spoil away.
- **The clause lost with the row.** The native check is a clause the encoder writes too. If a caller's `requires` line is lost with the row, nothing is behind. In a callee with a body, positive tests notice a lost clause; for a bodyless callee only the lint's G rules do (0067 item 12).
- **A dead path.** If the spoil contradicts the state, everything after it verifies.

What I would defend before an auditor, per unit **and per form** (`form_of`; 163 of 476 killed units already have a form without a kill):
1. Start from a program that **verifies**, so every report comes from the spoil. (M-6's `lane-m/spoil/find.py` already looks for these.)
2. *Row control:* spoil just before R; R reports its own message.
3. *Backstop run:* same spoil, with **all** user rows of that operation dropped, not R alone. Silicon must report at that operation's line (or name that `ensures`/`invariant` line), with a reason that names R's resource or condition.
4. *Live control:* as 3, with `assert false` before the operation: reported.
5. *Null control:* rows dropped, no spoil: verifies.
6. **The smallest spoil.** For `== write` or `>= a`, exhale a sliver (1/1000), not the whole share. This answers your point about amounts: if R asks more than the clause, run 3 verifies and the unit needs a test.
7. *From one program to all:* a script checks each surviving site of the unit: the next operation's clause holds the same place with at least R's amount, under a guard that R's guard implies. Sites that fail this are listed, and the unit stays open.
A unit passes only with all seven. "Verifies" in run 3 means a test, or a shown reason that C cannot reach it.
State in the record what the class gives up: the tests would not notice that a clear error became "cerastes bug" (invariant 7), and it says nothing about a row and its clause lost together.
**The alternative,** replacing R by `inhale !(C)`: works for any pure row, but in a verified program it is nearly always a dead path. Use it only after a havoc, with control 4.

## 2. What can be spoiled mechanically (advice)
| row | spoil |
|---|---|
| `perm(x.f)` against an amount; predicate instance; token; liveness cell | `exhale` a sliver (`> none`: all of it) |
| quantified permission | `exhale` one slot at a named index; needs a non-empty range |
| flag, value, range of a cell | exhale and inhale all that is held (the value becomes unknown), then `inhale !(C)` |
| null, shape, offset of a **local** | assign an unconstrained variable, then `inhale !(C)` |
| the same of a **formal**, a literal or a global's address | not mechanical: fixed by `requires` or an axiom; own program or the "cannot reach" table |
| leak (`forperm`), overflow, unsequenced, lifetime of a pointer's use, forming an address | nothing native behind: do not spoil, write the test |

The pilot's 19, **by reading the kept Viper; no run**:
- **Native check behind: 16** (14 of the 17 folded): 23552, 29792, 30228, 31203, 31204 (three literals), 31205, 37098, 23537 (both), 28810, 24528, 34234, 10931, 12190. The callee's `requires`, the method's `ensures`, the loop's `invariant` or the `fold` states the same condition.
  24528 with a single atom is also true by evaluation (`perm(lv) >= min(..)/2`), so a spoil cannot make that form fail.
- **True by evaluation: 1.** 10807 with this message is `!(g == null) ==> g != null`. It goes to "C cannot reach", not to the new class.
- **Nothing behind: 2.** 22183 (`&p[i]` with `p` null) and 20988 (unsequenced). Both need a test.
- Cannot say: none.

Over the 760 open row units I could match to a site (of 935), about 540 (70 %) are permission or initialization rows whose next operation is a call, return, loop entry or `fold`. Rough: a text scan of the next statement, not evidence for any unit.
**Order:** the evaluation/redundancy table first (cheap; `(perm/2) < write` at 24235 is always true), then the peel, then the spoil on what is left.

## 3. The fold (settled)
- **Literal text: fold it.** Item 20 says "quoted names and digits folded", and the literal is program text in quotes. It is a repair; log it with both counts.
- **The function-type wrapper: keep apart.** Item 20 counts by category, and `function-type:permission` is another one. Of 175 open wrapped units, 148 have an open plain unit, 8 have none, and **19 have a plain unit with a kill, so merging would close 19 without a run.** Merged, 1,070 would be 903.
  The rows are the same code: `function_type_rows` (lower.cpp:28718 ff.) rewrites only category, place and message. That is a fair reason to give, but accepting it is the owner's; it is in the question.

## 4. Phase 2 (right in substance; the owner's word, because 2212 and the plan say the whole corpus)
- Under item 2 as amended and item 20, its classes cover nothing. All 1,941 strengthening mutants run so far stand on a line that also has a dropped mutant, so it would add open units and no information about a lost check.
- `bound-moved` is "not decided by reading", so some may be weaker rows; item 2 gives their kills no credit either. State that.
- Before saying so: one `--count-only` comparison (no prover) that **every** phase-2 line has a phase-1 mutant. Lines without one are run.
- The 53 open strengthening units (85 before the fold) then follow the unit of their own row and are not counted separately. Do not start phase 2 meanwhile.

## 5. The text for the owner
> **Question 2348. Which unnoticed checks may M4 close with?** (No soundness content of its own: no verdict changes. It decides how strong our evidence is that a check lost from the encoder would be noticed.)
> You chose (b) in 2347 when I quoted 403 open checks, counted by message alone. Counted as (b) says, 1,099 are open. In a random sample about 4 in 10 are explained by a neighbouring check that reports the same mistake. That leaves about 590 (400 to 750) that no test makes fail.
> By reading 17 of those: 14 stand directly before a place where Silicon itself asks for the same thing. If cerastes lost such a check, a wrong program would still be refused, but with "cerastes bug" instead of a clear error. Two have nothing behind them: if lost, a wrong program could be reported as verified. One can never fail.
> **(a) Every open check gets a test.** Strongest. About four to ten sessions as large as the last one (it added about 180 test files). Some cannot be tested at all, because no C program makes only that check fail; they would still need another reason.
> **(b) Accept a fifth reason, "Silicon's own check stands behind it" (recommended).** Shown by runs for each check and each form of it, never by reading. Every other open check gets a test or one of the four reasons you have, or M4 stays open. Expect roughly 70 tests (10 to 210; the sample is small): one session, perhaps two.
> What (b) gives up: tests would not notice a clear error turning into "cerastes bug", nor a check lost together with the contract line behind it.
> **(c) Test only what could verify; list the rest for S10 without runs.** Cheapest. The sorting would rest on reading, and a wrong reading would hide exactly the dangerous kind.
> **Two smaller points, yes or no.** (1) Skip the run's second phase (66,873 changes that make a check stronger): it cannot show that a lost check is noticed. (2) 175 open checks repeat an ordinary check for function pointers, written by the same code with another message: may a kill or reason of the ordinary one count for them? I recommend yes to (1) and no to (2).
> Until you answer, 2212 and (b) of 2347 stand and M4 does not close on this point. The sorting runs go on; they commit us to nothing.

No 15-minute default: the fail-closed option is (a), which is today's rule.
Basis of the sizes: M4.8 session 1 added 183 test files; I assume one to two units a must-fail file, each with a partner. The 70 is 2 of 17 applied to 590. **Replace both with M-6's measured numbers if they arrive first.**

## Checked
- Read: record 0067 items 2, 9 to 12, 16, 20; record 0088 item 2; questions 2212, 2343, 2346, 2347; plan sections 6 and 8; M's reports 5 and 6; the pilot's records; `lower.cpp` of the base at the pilot's origins; the kept Viper of the pilot's tests at the rows cited.
- Recounted from `units.tsv` and `all-now.jsonl`: 1,150, 1,070, 903, 148/19/8, 1,941. My scan: `/tmp/claude-1000/s/495560940775/scratchpad/ctx.py`.
- Unverified: 66,873 (it agrees with `progress.txt`), M-6's pilot verdicts, the 29 origins.
- No Silicon run by me: every "native check behind" above is a reading, and by point 1 does not discharge a unit.
## Needs
- M-6's spoil results on the pilot's 19, with controls 3 to 5; they replace my sort.
- `bymessage.py` rerun on phase 1's final results, for the number the owner sees.
- The `--count-only` line comparison for phase 2.
