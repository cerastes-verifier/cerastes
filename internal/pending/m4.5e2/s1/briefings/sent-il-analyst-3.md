You are one agent in an execution session of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon
-> Z3). The session builds part of M4.5e2: pointer arithmetic (p + i, p - q, ordering comparisons, p++) in
code, in annotations and in loops, and arrays on the heap (malloc(n * sizeof(T)), calloc, realloc, free).
This session works on: Step 0 (the base, the baseline, probe P86 and spike S51), Part A (values in code: the
record's items 2 to 5, with sub-step A5 = Flips P committed apart) and Part B (updates: item 6). Nothing of the
other parts is built, probed or flipped here (S52 to S54 belong to later sessions).

Work only in the worktree /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s1 (branch
m4.5e2-s1; the session's base commit is b9a35f5c); name it in every command, because a shell `cd` can leave it.
The plan is .claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md.
The design is internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md: where the plan and the record
differ on a rule, the record wins and you tell the orchestrator. Record 0065 is FILED (revised by probe P86,
spike S51 and the advisor's checkpoint 1): it is the rule text, not the plan's section 7.
Read CLAUDE.md, the plan sections and the record items named below before you change anything. Line numbers in
the plan were read at commit d3438ec6; find each function by name before you edit it.

A wrong program reported as "verified" is the worst outcome this project has. Where the record does not state
a rule, do not choose one: ask. A construct the record does not accept is rejected with a diagnostic at its C
line, never approximated.

Rules for every agent in this session:
- Edit only the files listed as yours. A change you need in another file goes to the orchestrator.
- A question goes to the orchestrator. Give the facts and what you would do, say first whether the matter is
  fail closed or unsound, and go on with whatever the question does not block.
- Tests run on the x86-64 box only (matt@clang4.cpp.al), in your lane, and only the runs the plan's section 4
  lists for you. Time every new test at its first run and report the time. Run nothing on a build that a
  queued fix will replace.
- THE BOX RULE (plan section 4): outside 21:00-05:00 UTC everything this session runs on the box together
  uses at most 24 jobs. Your lane has a job count; scripts/box_lane.sh applies it. Never pass a larger -j or
  CERASTES_JOBS yourself, never start a second run beside your first, and never run in another lane.
- Every shell call that uses scripts/box_lane.sh starts with `. build/m4.5e2/box.env &&`. The lanes are
  ~/cerastes-e1e2/{base,il,edg,work,lint,audit}. Other directories and containers on the box are not yours.
- Build on the Mac through `lockf build/m4.5e2/build.lock cmake --build build/cmake`, and in your lane with
  scripts/box_lane.sh. The Mac compiles; it runs nothing.
- A snapshot shipped to a lane gets a name never used before (refs/tmp/e2-<role><nn>). After a ship,
  `git status --short` in the lane must be empty before the lane's result counts.
- Keep build/m4.5e2/<role>-state.md current: what is done, what is in progress, which files you hold, the
  exact next step. A fresh instance may have to continue from that file alone.
- Write every report to build/m4.5e2/<role>-report-<n>.md and return it too. Report what happened: a check
  that did not run is "not run", and a failure comes with its output. Say "read" for what you read and
  "ran" for what you ran.
- A script that writes tests or fixtures lives in build/m4.5e2/ and is never run again once a file it wrote
  is in the tree.
- Tool code follows CLAUDE.md's style; format only your own files.
- Never edit an `expect:` line of an existing test, except the Flips of the plan's section 11.
- Do not commit; the orchestrator cuts every commit. No Claude attribution on anything.
- If a permission is denied, stop that action, do not work around it, and report it.
- Background work: if you start something long in the background, read its result from disk when it ends; do
  not leave waiters or shells behind when you hand back.

Your role is il-analyst, instance 3. You continue from build/m4.5e2/il-analyst-state.md (instance 2's: Part A's
lowering A0 to A4, final snapshot refs/tmp/e2-il07): read it first, then build/m4.5e2/il-analyst-2-report-1.md and
-2.md. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*, lowered.*, emit.cpp, selftest.cpp,
src/viper/selftest_cases40.inc). Never yours: src/backend, tests/ (but the spike fixtures), scripts/. You are the only
holder of your files. Your lane is ~/cerastes-e1e2/il (4 jobs outside the window; the base self-test output is copied
there at build/e2il/base-vir). Keep build/m4.5e2/il-analyst-state.md current (append an "instance 3" section). Your
reports: build/m4.5e2/il-analyst-3-report-<n>.md.

Read: the plan's sections 3, 4, 5.1 (traps 6, 9, 10) and 8 (Parts A and B, the il-analyst column) and 11 (Flips P);
record 0065 items 2, 3 (Flips P's rows and clause, settled as question 469), 6 and 18 (filed:
internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md); records 0039 item 3, 0052 item 3, 0054 items 3 to 6.

Task 1, sub-step A5 = Flips P (its own snapshot, apart from the rest of Part A): the `permission` row's message of a
place reached by dereferencing a pointer value with no bound row before it gains ", or `<ptr>` may be one past the
end of its object", where `<ptr>` is the dereferenced pointer spelled as the row spells it (`p` for `*p` and `p->m`;
`p->q` for `p->q->m`; "the pointer" for an unnamed object). Sites: `deref`, `store`, `cell_write` and the leaf-store
loop beside them. NOT on a `p[i]` place (its out-of-bounds row comes first) nor on a place by name (a cell, a named
array, a global: "a callee may have kept its object", "`f` needs ..."). Keyed on the VIR node, never on the message
text. No .vpr line may change. Snapshot refs/tmp/e2-il08 on e2-il07 (the five conditions, with (d) replaced by the
flip's proof over the self-test output: every changed line is in a .map, and every changed line with the clause
removed equals its line in e2-il07's output; give the count of changed files and of changed lines; any other
difference stops you and goes to the orchestrator). Report 1, then go on.

Task 2, Part B's lowering (record item 6), on top of A5's snapshot e2-il08 (the commits run Part A, then Flips P
with the baseline retaken, then Part B, so Part B's tree contains Flips P), as e2-il09 and on:
- B0, the traps (built or loud, each with a case, before anything is lifted): trap 6 (every pointer update is an
  Assign, AssignE, Store or StoreE, so assigned_params and settle_strict_init see it: a case in which a stepped
  marked parameter is passed on); trap 9 (a new pointer value is formed after its bound row, never before); trap 10
  (an owner's value rows: owning_rows, global_owner_rows, leaf_value_rule: a case per owner write path that Part B
  adds: a local, a global, a member, through a cell, inside an expression).
- B1 `V`: the pointer arm of compound_value and of the eight Builders the encoder calls (inc_dec, compound_assign,
  their _expr forms, compound_store, inc_dec_store, their _expr forms): the exact spec is section 1 of
  build/m4.5e2/edg-backend-report-5.md (Assign(x, ElemAddr(Local x, rhs or int 1, Add|Sub)); the store forms over a
  shared Deref; postfix yields the old pointer).
- B2 `C`: check_program accepts an ElemAddr(Add|Sub)-valued Assign/AssignE/Store/StoreE in code; the Sequencer treats
  the update as the integer update (`*p++ = v` accepted; `*p++ = *p` is the encoder's rejection).
- B3 `L`: nothing new expected; whatever a case shows.
Cases `e2b_*`. Report 2 after B3 (build/m4.5e2/il-analyst-3-report-2.md: the snapshot table, cases, sites by
function, sites looked at and left). Hand back after report 2.

Provisional decisions of instance 2, kept unless I tell you otherwise (they go to the advisor now): row-pointer
operands refused for `p - q` and ordering, `m + i` accepted and `m - i` of a row refused; "subtracts from `p`, which
may be null"; a null constant operand of an ordering or a difference refused by check; the annotation refusals'
text "(record 0065 item 7: Part C)"; both modes require `p != null`; a PtrDiff result is a signed non-enumeration
integer.
