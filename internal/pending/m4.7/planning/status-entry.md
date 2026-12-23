## The planning of M4.7 (2026-12-21; a planning session, documents only, beside M4.6 session 10): the plan approved (nine sessions, likely eleven); questions 700 to 716; no spike run; committed on the branch `m4.7`, nothing on `main`; M4.7 session 1 is next

*(Prepared by the planning session; M4.7 session 1's close-out commit inserts it in `internal/status.md` above its
own entry.)*

**Outcome.** `.claude/plans/m4-7-function-pointers.md` is approved by the owner. M4.7 builds: a contract on a
function type, written on its typedef (a fork series and a pin move); function-pointer values in every position
(parameters, locals, results, structure members, globals, arrays, `const` tables); the call through a pointer,
checked against the type's contract; the conversion of a function to a pointer as the place where cerastes proves
that the function satisfies the type (a dispatcher Silicon verifies; one trusted method per function type for the
functions this unit did not convert); declared-only functions that take or return function pointers; a predicate
instance over the place `*n`, with `&v->m` and `&x` as its argument; the ports `byref.c` (whole) and `functions.c`
(without its predicate families); the pages and the tutorial chapter "Function pointers". Record 0076 is filed by
session 1 from the plan's §2.

**Sessions against the row.** `plan.md` had M4.7 at 1. The plan is **9 (11)**: the core 5 (6), with a first session
that only prepares; 2 from the owner's answer 700; 1 (2) from 701; 1 from 715 and 716 (told with each question;
"Against depth", rule 3). No session is used yet. If an overrun is foreseen the cuts are the owner's, in the order
the plan's Context gives.

**What the planning did.** Read the handoff, `plan.md`, the notes, the two VeriFast sources and the records' items;
ran six read-only surveys of the tree at `6e27aaf7` and of the fork at `f60b5cabed` and one advisor read of the
draft. **No spike or probe was run** (plan mode): the unspiked pieces are Step 0 tables (P94, S62, FP) with a
branch or a stop for every outcome. Nothing in `src/`, `tests/` or `scripts/` changed; no build, test run or ssh.

**Findings that shaped the plan** (`internal/notes/m4.7.md`; the reports in `internal/pending/m4.7/planning/`): the
fork refuses a contract on a typedef; termination and the implicit atoms of `static` locals rest on "there are no
function pointers"; an enumeration is the model for the value; `cerastes_seq(T)` is itself a pointer to a
function; `byref.c`'s `nodes_filter` is refused for four independent reasons.

**Questions.** Answered by the owner: **700** (every position), **701** (the by-reference form built here), **702**
(satisfaction by type), **703** (the branch `m4.7`, session 1 beside M4.6's session 10), **714** (one trusted
method per function type; a recursion only another unit could close is a stated limit), **715** (declared-only
functions accepted), **716** (`&x` of a local built after the port). **Settled by the planner with the advisor's
read, for the owner's review: 704 to 713** (`internal/pending/m4.7/planning/questions.md`), all fail closed.

**Deviations and surprises.** (1) **A correction after the owner had answered:** question 702's text said nothing
is trusted; the first draft's closed list verified a function that takes a callback vacuously in a unit that
converts nothing to its type, and the advisor's read found that another unit can hand back a pointer to one of
this unit's own functions; the owner was asked again (714). (2) The draft had refused declared-only functions
with function-pointer signatures and `&x` without asking; the advisor's read caught both and the owner chose to
build them (715, 716). (3) The plan is 54 KB against the 40 KB budget (its §2 carries a record with two subjects
and seven owner answers; said to the owner before approval). (4) The planning ran while M4.6 session 10 was
live, so it wrote nothing on `main`: its texts for `internal/status.md`, `internal/questions.md` and `plan.md`
are files under `internal/pending/m4.7/planning/` that session 1's close folds in. (5) `plan.md`'s "Running a
session" and `.claude/agents/orchestrator.md` still named the question dialog, which the handoff's §4 forbids:
the agent file is corrected in the planning's commit, `plan.md` by `plan-md-rows.md`.

**Documents and state.** New: the plan; `internal/pending/m4.7/planning/` (six survey reports, the advisor's
read, three texts). Rewritten: `internal/notes/m4.7.md`. Changed: `.claude/agents/orchestrator.md` ("Questions").
The handoff, `plan.md`, `internal/status.md` and `internal/questions.md` were not touched (answer 703). **The
orchestrator's start-up reading, measured:** the plan 54 KB, the handoff 22, `notes/m4.7.md` 10, the record items
21: **about 106 KB** (the target is 120). The workstation only: seven agents, all finished; no process,
container, ref or scratch file. Created: the worktree `.claude/worktrees/m4.7` and its branch `m4.7` from `main`
`6e27aaf7`, holding the planning's one commit, not pushed; the main checkout and session 10's worktree untouched.

**The next session's first step** (the plan's §0): `cd .claude/worktrees/m4.7 && claude --agent orchestrator
--model opus --effort xhigh`, first message `M4.7, session 1, from Step 0
(.claude/plans/m4-7-function-pointers.md)`: beside session 10 (at most 5 verifier runs, no watchdog, no touch of
its worktree), Step 0, record 0076, Commit R, the fork series; Merge M when `main` holds session 10's close.
