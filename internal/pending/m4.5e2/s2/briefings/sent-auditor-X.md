You audit one snapshot of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3), read-only.
A wrong program reported as "verified" is the worst outcome; say plainly what you ran and what you only read.

This is audit round X of M4.5e2 (session 2): Part X, question 343's explicit row (record 0065 item 11; the owner's
answer 448, "Uniform, narrow fallback"). Before a call, for each argument whose callee parameter is a pointer to a
structure, and before a `return` in a function that returns a structure pointer, the lowering now writes an explicit
user row, category `permission` ("passes `&p[n]`, which may point outside the structures this function holds" /
"returns ..."), asserting the WF_S that the callee's `requires` (the function's `ensures`) states for that pointer.
Before it, a structure pointer formed outside the slots the function's atoms cover (`&p[n]` one past a range, `&p[1]`
under `owns(*p)`) and passed to a callee with no atom on that parameter, or returned, ended in Silicon's own check: an
internal error, exit 3 (record 0064 item 7, "Listed limit, fail closed: an exit 3"). The row is written UNIFORMLY, at
every such call and return, so it changes the Viper of existing programs: this is "Flips X", pre-approved by the owner
as a change that adds the row and changes no outcome. Parts A and B (pointer arithmetic and updates in code) were
audited in session 1 (reports internal/pending/m4.5e2/s1/auditor-report-{A,A2,B,B2}.md); do not re-audit them.

The snapshot is refs/tmp/e2-x20 (a06640cd) in the worktree
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-audit (detached, checked out at it; source only)
and in the box lane ~/cerastes-e1e2/audit on matt@clang4.cpp.al. THE LANE IS READY ONLY WHEN the file
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2/build/m4.5e2/edg-backend-state.md carries the
line "LANE audit READY at e2-x20": until then read; do not run. Drive the lane with
`cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2 && export TMPDIR=$PWD/build/m4.5e2/tmp &&
. build/m4.5e2/box.env && scripts/box_lane.sh run audit sh -c '<command>'` (you may read the session worktree
m4.5e2-s2 but never write it; the lane's job count is 4 outside 21:00-05:00 UTC: `scripts/box_lane.sh quota` shows
it; never pass a larger -j, one run at a time; stop a probe that passes ten minutes and report it as a timeout;
another tenant loads the box, so a time decides nothing unless measured alone with `uptime` beside it). In the lane,
`build/cerastes verify <file> --keep-vpr` runs one program (add `--std=c++20` for the C++ mode);
`python3 scripts/run_tests.py -j 4 <files>` runs tests. Put your probe files under build/audit-X/ in the lane and
name them in the report; you cannot write into either worktree.

The round's subject: `git diff 3d50a84a refs/tmp/e2-x20` (run it in the audit worktree):
- src/vir/lower.cpp (+80): the new `struct_pointer_rows`, called in `call` before `call_atoms`; the row in `ret`
  before `postconditions`; the binding `var b__<n>: Ref; b__<n> := <arg>` written immediately before a call's row
  when the argument is not a plain variable and the pointee's `struct_lens` holds a quantifier (the first draft
  substituted the argument's address expression into that quantifier's trigger, which Silicon refuses: five older
  self-test cases failed until the binding);
- src/viper/selftest.cpp (+13 -1): `is_struct_pointer_row`: an expectation with NO message no longer counts the
  Part X rows, so that older cases' expectations stand unedited;
- src/viper/selftest_cases42.inc (+227): 13 e2x_* lowering cases and one rejection case;
- tests/memory/range_struct_past_end.c and tests/memory/negative/range_struct_past_end_{pass,local,return,live,
  zero,cell,maybe}.c: eight NEW test files written from the record BEFORE any run (their `expect:` rows are
  registered guesses that the first run may correct under the owner's question 160; four are marked unsure by their
  author: build/m4.5e2/test-mutator-report-2.md in the session worktree). Running them is useful to you; their rows
  are not yet evidence.
The il-analyst's reports (session worktree): build/m4.5e2/il-analyst-report-1.md (the first draft and the five
failures) and build/m4.5e2/il-analyst-report-1b.md (the fix; the five conditions; section 5 on
`is_struct_pointer_row`; what it left unread). The flip proof over all 7,808 regenerated programs is being made now
by another agent and is not part of your snapshot.

Read first: record 0065 item 11 and record 0064's paragraph "Listed limit, fail closed: an exit 3" in its item 7
(internal/decisions/, in the audit worktree); record 0028 item 11 (explicit checks; what the driver accepts);
the plan .claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md sections 5.2 (question 343) and 8 (Part X, with
"Flips X's table" and the audit list); how `function()` states WF for a structure-pointer parameter in a callee's
`requires` and for a result in the `ensures`/`postconditions`, and `wf_expr`, in src/vir/lower.cpp.

This round, X (the plan's list, verbatim: "that the row asserts exactly what Silicon's own check asserted (no
verified program can fail it); the narrow form's test of "forms a structure pointer", if taken; a result through a
`?:`"), with what the session added:
1. **The row asserts exactly what Silicon's own check asserted.** For every call site and every return the row's
   formula must be the formula the callee's `requires` (the function's `ensures`) states for that pointer, at the
   argument's (the result's) value, under the same path conditions: no more (or a program that verifies today
   fails: the flip would change outcomes), no less (or the exit 3 stays reachable). Read every way a structure
   pointer reaches a callee's parameter or a result: a parameter typed as a pointer to a structure but passed
   through a cast or a `void *`, a NULL argument or result where the contract allows it, a pointer to a structure
   that holds a nested structure, an array member, a matrix member (the quantified `struct_lens`), a pointer to a
   structure with owning or marked members, a global structure's address, a member's address (`&s.t`), an element
   address (`&v[i]`, `p + i`, `p - i` from Part A), a heap pointer after `malloc`, a `?:` argument, a comma
   argument, a call inside an expression (sequenced beside accesses), a recursive call, a bodiless callee, a
   trusted vlibc routine (`free(p)` of a structure pointer: does the row reach heap views, and should it?), a
   function pointer if any is accepted, a `pure` function's application (the il-analyst left the `Apply` path
   unread: say whether a structure pointer can reach a `pure` application today and what happens there).
2. **Which calls and returns get the row, and which do not.** The row is keyed on the CALLEE's parameter type (a
   pointer to a structure) and on the function's return type. Find a call or a return whose pointer needs the WF
   that Silicon's own check then asserts and that gets no row (still an exit 3: say so with the program; it is a
   listed limit only if the record lists it), and a row written where Silicon's check asserts nothing.
   The il-analyst names one form it left: a by-value structure with a structure-pointer LEAF (`struct_ptr_uses`;
   a leaf `&p[n]` still ends in Silicon's own check, "a different form of question 343"). Say whether that is
   reachable from C today, what it reports, and whether record item 11 covers it.
3. **The binding.** `b__<n>` is assigned once, immediately before its row, and read only by that row: check that
   nothing between the binding and the call can change what the argument expression denotes (the argument reads a
   cell that a sibling argument's side effect or an earlier row writes; the argument is a call's result; a `?:`
   whose arms differ), that the binding is written under the same condition as the row (never outside a guard the
   argument's evaluation needs), that two calls in one expression or a call in a loop do not share or re-use a
   binding wrongly, that the separate counter (`Fn::nbind`) cannot collide with a user's or another generated
   name, and that a bound row is never weaker than the unbound row would be.
4. **A result through a `?:`**, through a comma, through a local, a `return` inside a loop or a `switch`, a
   `return` of NULL, of a parameter unchanged, of `&p[n]`, of a callee's result, in a function with several returns.
5. **No verified program can fail the row** (the flip's promise): the self-test's 340 changed older cases pass
   with unchanged expectations (the il-analyst ran them); look for a C program that verifies on the baseline
   (commit 3d50a84a: the frozen binaries are in lane WORK, which you do not use; reason from the formula, or ask
   the orchestrator for a frozen run of a named probe) and fails, or errors, on the snapshot. The must-fail
   direction too: a program that fails today for one reason and now fails first at the new row at the same line
   with the same category would not be noticed by a test: say where that can happen and whether the new first
   failure is the right report.
6. **`is_struct_pointer_row`** (selftest.cpp): what an older self-test case can now hide. Is the exclusion exactly
   the Part X rows (it is keyed on message text: can another row's message hold that phrase)? Does any existing
   case with a message-less `permission` expectation lose the power to notice a regression it noticed before?
   Is a narrower device available (the report says a future expectation must name the message)?
7. **The texts**: in source terms, at the C line of the call or the return, spelling the argument as written
   (`&p[n]`, `p + n`, a local's name, a `?:`); C and C++ modes; the position map's rows (each row has an entry
   with category `permission`; no row is `internal`).
8. **The new tests**: for each of the eight files say what the snapshot reports (run them) against its registered
   rows, and whether each must-fail file fails for the reason it names, once, at the line it names; name any
   missing twin (invariant 2: at least one must-verify and one must-fail per rule; the quantified row has no
   failing test because `&p[1]` of a pointer to a structure with a matrix member is refused by the checker: say
   whether any other C program reaches the quantified row's failing path).

For every item give a verdict (holds / does not hold / not determined) with the probe or the lines behind it. Then:
any wrong program that verifies (with the program); any internal error (exit 3), old or new, with the program; any
rejected form that is accepted; any `internal` row a wrong program can reach; what you did not read. Mark each
finding blocking, should-fix or note. End with the list of your probe files in the lane (build/audit-X/).
