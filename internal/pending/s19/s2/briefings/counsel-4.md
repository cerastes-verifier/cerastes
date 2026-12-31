# counsel, S19 session 2, call 4: question 2226 (blocks one item of Part C, not a commit in hand)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19; S = W/build/s19/s2. Plan: W/.claude/plans/m4-8-c-parity-close-out.md §3 (Part C, entry E2; "Settled by the planner" 2208). Record: W/internal/decisions/0086-repairs-at-calls.md item 10 (a). State log: S/orchestrator-state.md. Your report: S/counsel-report-4.md (also hand it back).

**Kind of call:** one question; it fails closed (a crash gives no verdict; a refusal gives none either). No soundness content.

**Question 2226. What is the limit for a structure passed by value?** The plan's rule was "the largest of 256, 512, 1,024 cells whose pair of tests ends within 60 s".
Facts, each with its evidence:
- No candidate ends within 60 s: 32 cells take 54 s, 40 take 115 s, 48 take 155 s, 64 no verdict in 300 s, all as a *parameter* (W/internal/pending/s19/s1/test-mutator-report-1.md, `-2.md`). So the plan's rule names no number.
- The crash (SIGSEGV, stack overflow of `viper::expr`, src/viper/emit.cpp:62, over a left-nested `&&` chain; 8 MB stack) begins between 384 and 448 cells for a result or an argument, near 2,016 for a parameter, and lower when structures nest deep: at 32 levels 288 to 320, at 48 levels below 256, a chain of one `int` a level at 58 levels (S/edg-backend-5-report-1.md; table and backtrace there).
- 512 and 1,024 are therefore ruled out: results and arguments crash below them.
- The tool is a plain bootstrap build; frames are about 4 KB.
Options:
(a) at most 256 cells **and** at most 32 levels of by-value nesting; both refused at the line, `unsupported_type`, the text naming the number, the limit and the way out (pass a pointer). My recommendation. Consequence: no crash was measured under it. The nesting limit is not in the record's item: I would amend item 10 (a) as a fail-closed addition. A structure of 33 or more levels with few cells may answer today, and would be refused.
(b) 256 cells alone, as the record's item says; deep nesting still crashes; stated in "Not built" with an M8 home.
(c) print `&&` chains without recursion (`emit.cpp`, in no row's column of the plan's table): no limit needed for this crash, but whether another recursion (the lowering, Silicon's parser) follows is not known; the plan asks for a diagnostic, and the owner's answer to question 393 for "a stated number".
What I would do: (a), with a pair of tests at the limit's edge on the refusal side only (257 cells refused; 33 levels refused) and one small structure of the same shapes that verifies.
Please also say whether the limit should bind a *declared* function that nothing calls, and a structure type with that many cells that is never passed by value (I would refuse only where it is passed, returned or given as an argument).
