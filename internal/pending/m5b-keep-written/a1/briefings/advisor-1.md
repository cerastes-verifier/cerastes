# Advisor call (Fable; the session's one): record 0084 before it is filed

**Session:** M5b keep-written, half A, a1. **Plan:** W/.claude/plans/m5b-keep-written.md (approved 2026-12-26; §1 the decisions, §2 the approved rule text, §7 the stop rules). W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written, S = W/build/m5b-keep-written/a1, F = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork (the front end's source at 9a224d16f2). State log: S/orchestrator-state.md.
**Kind of call:** the design read of a record before it is filed. It blocks Commit R and with it the fork's code. **Text:** S/record-0084-draft.md, all of it.
**What it is about:** the front end folds a constant and drops what was written; the constant then looks like a literal and a wrong program verifies. The fork marks what was written as one literal; cerastes will accept a constant only by a positive sign. A miss refuses. **The unsound direction: a mark on a constant that stands for more than its name says, or a clause of C1 that accepts one.**

**What changed against the approved §2, and why** (each is listed as a deviation; judge whether one needs the owner before it is built):
1. Value 3 of the field: "an enumerator as named" in place of "an address as written" (T-O F6: 84 bare uses of enumerators in 42 test files, 20 verified, met no clause; no test reads a bare address).
2. C1 (f), (c), (d), (e), (g) reworded; "last gate only" rows that no reader may use; the gate walks the expression at a constant that meets (a).
3. C3: array types without a written bound (question 2011, found today, unsound, older; the owner answered (a): half B closes it).
4. M5: two carries of value 1 (enumerators of a fixed underlying type are ordinary C++), further forms cleared, containers cleared with their members.
5. M9: the operand, not the constant, remembers the range.
**Evidence:** S/tables/{tv1,to,tc,tn,td,tu}.md, S/counsel-report-1.md, S/counsel-report-2.md, S/counsel-report-il-analyst-1.md, W/internal/pending/m5b-keep-written/planning/ (surveys, two cold reads), W/internal/pending/m5b-keep-written/wrong-programs.md (the 62), W/internal/decisions/0020 (its amendment of 2026-12-26), 0024.

**Questions, in this order:**
1. C1, clause by clause: is there a constant with a computed value, or with a value that a compiler could compute otherwise, that a clause accepts? What each clause leans on in M1 to M9, and what happens if exactly that M-rule is broken at one site.
2. M1 to M5: a path by which value 1, 2 or 3 stands on a constant that is not what the value says; the two carries; "the braces of an initializer"; value 2 through conversions (`E{}`, a pointer's `{}`); value 3 where two enumerations have one name or a class template's instance has the enumerator.
3. M9 as changed: is it a net at all where it claims to be? What would you test to see that it bites?
4. K: the walk stops only below a file-scope constant whose own expression is absent or lies in file scope. What does a tree look like that is recorded now and dangles?
5. C3 and the sentence on array types: precise enough to build, and does it accept anything by absence?
6. What a must-fail test should exist for that Tables O and C do not ask for.
**Your report:** S/advisor-report-1.md (at most 90 lines), blocking points first, each with the wording that would settle it. Hand back at most 40 lines.
