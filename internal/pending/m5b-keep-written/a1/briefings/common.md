# Rules for every agent of M5b keep-written, half A (session a1)

Names: `W` = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written (branch m5b-keep-written). `S` = W/build/m5b-keep-written/a1.
`C` = /home/matt/Documents/cerastes/edg-compiler (the EDG clone; its own checkout is the owner's). `F` = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork
(the fork's worktree, branch `cerastes-keep-written`, cut from the pin 9a224d16f2). `P` = W/internal/pending/m5b-keep-written/planning. The plan: W/.claude/plans/m5b-keep-written.md.

**What the work is for.** cerastes is a C/C++ verifier on EDG's front end. The front end folds a constant, drops the written expression, and the constant then looks in the IL like
a written literal: a wrong program is verified. Half A changes the front end (the fork): every constant that was written as one literal gets a mark ("the field"), and one upstream
commit that drops expressions is corrected. Half B (a later session) lets cerastes accept a constant only by such a positive sign. **The unsound direction is a mark on a constant that
is not a literal; a missing mark only refuses a program.** Say what you ran and what you only read or inferred ([run], [read], [inferred]); a claim without its evidence is worth nothing.

**Never:**
- `cd` into any directory outside W in a Bash call, and never into another worktree: use absolute paths, `git -C`, `( cd x && ... )` only in a subshell inside a script for S or /tmp-like scratch;
- change anything in W under src/, tests/, scripts/, cmake/, third_party/ (half A changes only documents there, and those are the orchestrator's), or any other session's worktree, lane or container;
- run any command in C itself but `git -C C worktree add|remove`, `bundle create`, `fetch .`, `log|show|diff|blame|grep` (edg-backend-A only for the first three);
- push anything, file or comment anything upstream, open an issue or PR; put an attribution trailer (`Co-Authored-By`, a session line) on a commit;
- use bare `git stash`; `git commit -a`; the question dialog (AskUserQuestion);
- build a prover run: half A runs no Silicon, no Z3, no `run_tests.py`.

**Machines.** Fork builds and EDG's suites run on the old computer (`ssh mborland@192.168.1.167`, 16 threads, 31 GB, user mborland), in the lane `~/cerastes-lanes/keep-written`; look at its load
first (`uptime; free -g; docker ps`), never touch `~/cerastes-lanes/base`; containers with `docker run --init`, a name of ours, removed after use. This workstation is shared with two live
sessions: front-end runs only (`cerastes-fe`, `cpfe`), at most 4 at a time per agent (`xargs -P 4`), `nice -n 10`; no EDG build here unless your briefing says so. Stop what you start: no waiter, shell or container
of yours is left when you report. Scratch only under `S/<your role>/`. An IL display of a file with library headers is hundreds of MB: write it to a file or filter it in a pipe, never print it, delete it after use.

**The pin's front end, frozen:** `S/pin/fe.sh <--c++20|--c23> <file> [options]` prints the IL display (`DISPLAY_OPT=--cerastes_walk` for the walker's listing; `FE=<other cerastes-fe>` for another binary).
The source of the pin: `git -C C show 9a224d16f2:src/<file>` or F once it exists. The planning's line numbers are for 9a224d16f2. Its reports are in P (surveys, two cold reads, probes, tools).

**Questions.** An ordinary "how" question: call the agent `counsel` (Opus) yourself, at most three calls in this part, with a brief that stands alone (the session, the plan's path, the facts, the paths,
every option, what you would do, the report path `S/counsel-report-<role>-<n>.md`). Rule text (plan §2), scope, an `expect:` line, anything unsound: not counsel's and not yours; put it at the
top of your report, and if it blocks you, stop that item, go on with the rest and report at once.

**Reports.** Write each report to `S/<role>-report-<k>.md` and hand back at most 40 lines: the outcome first, then what I must decide, then where the details are. List your counsel calls with their answers.
Keep a state file `S/<role>-state.md` as you go (done, running with pid/host, next), so that a fresh agent can continue from it; stop and report when your context passes about 350k tokens.
