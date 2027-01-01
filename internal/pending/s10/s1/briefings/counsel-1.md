# Counsel, batch 1 of S10 session 1: the two reserve spawns, and two classifications

Session: S10 session 1; the plan `.claude/plans/s10-security-evaluation.md` (§3.1, §3.4 "The budget", §3.7). State log: `build/s10/s1/orchestrator-state.md`. W is the worktree
`/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10`. Your report: `build/s10/s1/counsel-report-1.md` (and your hand-back). None of these blocks a commit.

**What there is:** ledgers and confirmations of six areas: `internal/pending/s10/eval/A<n>/{ledger,handback,confirm}.md`; the bug files `internal/cerastes_bugs/0001` to `0009`; the corpus `internal/pending/s10/corpus/{table,confirm}.md`.
A5's confirmation is still running. Six of eight Mythos spawns are used (about 250,000 to 370,000 tokens each, and about as much again for each confirmation on Opus).

**Q1. A reserve spawn for the class "the front end reads the program or its environment otherwise than gcc and clang, and nothing says so"?**
Facts: six of the seven unsound bug files are of this class (0001, 0002, 0007, 0008, 0009; 0003 beside them as a wrong message); only 0005 is a missing row. They were found by CH2O's programs, an Opus auditor and A6.
Open, by A6's hand-back and its confirmation: the macro, value and type differentials in C++ mode (values were compared in C only); what EDG drops or changes *without* a warning (covered by nobody); EDG's other C-mode warnings
(the table in `corpus/confirm.md`, "Second step", was made by a text search and is not shown to be complete); SDK declarations that change with the missing `__STRICT_ANSI__`; `-D` forms; the `__wf` gate through dispatchers (H24).
Condition (i) of §3.4: A6 handed back at its limit (349,000 tokens) with open hypotheses. Condition (ii): the class of confirmed unsound findings beyond what `sweep.py` reached.
Options: (a) spend one spawn on it, briefed from A6's `state.md` and the auditor's lists; (b) leave it to the fix part, whose holder must close the class anyway (regular agents; the differentials are scripts); (c) both reserves on it, one for C and one for C++.
My recommendation: (a).

**Q2. A reserve spawn for the class behind 0005: what cerastes itself decides and Silicon never checks?**
Facts: in five areas everything that ends in a permission held (A2, A3, A4, A5: no unsound finding in 138 hypotheses). 0005 lies in the sequencing records (`register_access`, `src/vir/lower.cpp` 21416 on), which Silicon does not back. A1
handed back at its limit (366,000) with H08 and H11 open, and "record 0041 items 7 to 9 and 12; record 0042's markers; 0045 beyond its sweeps; argv; 0088 item 1e; orderings in contracts; walking pointers in loops". Its auditor ran the breadth of 0005 over
ten positions. Nobody has asked systematically which accesses of a full expression are *not* registered (an initializer, a compound literal, a structure copy, a condition, a `return`, a call through a pointer, an automatic fold), nor the other rows that have nothing of Silicon's
behind them (`internal/notes/s22.md` names them: null tests of formed addresses, `unsequenced`, leak rows, overflow, liveness amounts, unread flags).
Options: (a) spend the second spawn on "rows that only cerastes decides", starting with the sequencing records; (b) an Opus auditor for the same with a narrower brief; (c) leave it.
My recommendation: (a), since this is where the one missing row was, and the owner approved eight spawns for exactly this.

**Q3. Bug 0009 (types of the compilers' headers): F-row or F-rule?** No record names a type; record 0011 item 4 speaks of macros. The page promises that a verified program built in the verified mode is right. My reading: the *promise* covers it and the rule text is silent, so it is an F-rule:
an owner question with the fail-closed default "refuse `sizeof`, `alignof` and every object of a type of a system or compiler header that is not on a list measured on this host; `va_list` and `max_align_t` first". Or is it an ordinary omission that the fix part may close by refusing the two names (F-row), with the general rule as a
question for M8?

**Q4. Question 2416 (pointer identity in a `requires` of a function with a body):** see `internal/notes/s10-fixes.md`, "F-rule, question 2416", the program `A1/confirm-programs/p2/id_requires.c`, record 0037 item 12 and `annotations.adoc` 212 to 260.
Options: (a) keep the meaning; the page on contracts that run says that such a contract can stop there, and names the program; (b) at a call, and where an `ensures` is proved, ask code's `pointer-comparison` row (one past the end) for `==` and `!=` between two pointers of the clause: a program like this one is reported; verified programs may gain errors.
Not fail closed as it stands: the contract that runs is false in a verified program. My recommendation for the owner: (b) is the stricter reading, its cost is measured by the fix session before it lands; (a) is the default until he answers, since nothing changes then. Is that the right default under the project's rule (the recommended answer is the fail-closed one)?
