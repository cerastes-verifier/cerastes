# Handoff after M4.8's last session (2026-12-31): **all six rows are joined on the branch `m4.8`; the one full check is running, and `main` does not hold this tree yet**
**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04 and 12-28: at most 250 lines and 40 KB; it holds the state, the next session's first steps, the owner's steps and the open owner questions). Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**What a user gets with this tree** (six rows joined: S15, S19, S20, S21, M4.8, the C++ library row's sessions 3 and 4):
- *Calls:* ten calls over one list and a structure lent whole are verified in seconds; no "cerastes bug" on the ordinary calls that the notes listed; `cerastes_forall` under `||`, in a `?:` arm and left of `||`.
- *Loops:* a loop keeps the members, objects and elements that it cannot write; a false ownership claim in a loop invariant no longer verifies (question 2314; `main` before this join accepted it).
- *Pointers and `const`:* `check(&s.x < &s.y)` as C has it; arrays of structures with `const` members; status 1 with a note, not status 3, where an internal check fails only beside the user's own error.
- *C++:* `cerastes verify --compiler=g++ file.cpp` verifies with the library that this compiler reads; `CERASTES_BUILT_WITH_LIBSTDCXX(16);` holds a build to the verified library; `sizeof(std::string)`.
- *What stays refused, false or slow:* `internal/notes/m8.md`, "The deferred list at M4's close"; on the pages where a user meets it.

## 1. State

- **Live sessions:** M4.8's last session, in `.claude/worktrees/m4.8`, until the check has ended; look for others.
- **Git.** `origin/main` = `647a0f9f3f` (you pushed on 2026-12-29). Local `main` = `ff9789120b`. **`m4.8` = `main` and all six rows** (merges `93e11879a8` S15, `fb9cdb9d7a` S19, `e93142f093` S20, `92d16e7f21` S21, `fd18dc90ea` the C++ library row's sessions 3 and 4, `442d031b66` S19's last two commits), last code commit `16b59a7724`. The branches `s15`, `s19`, `s20`, `s21` and `cxx-library` hold nothing that `m4.8` has not. **Never merge `cxx-library-rule6`** (its audits refused it).
- **The full check:** **running** since 12:52 UTC on 2026-12-31 (7:52 New York) at `16b59a7724`, all ten parts over this workstation and clang4, expected to end about noon New York. Its first round, at `9c769c11c3`, was red in two new self-tests of S21's with a wrong expectation (question 2352) and in nothing else. **Until it is green: `main` takes nothing, no code goes on top of `m4.8`, and a planning session starts from `m4.8`, not from `main`.** M4.8's last session writes the result here.
- **CI:** nothing of these rows ran on macOS or on GitHub. Five older macOS failures: §5. **Owed on CI: `scripts/stdlib_values.py` on macOS and on the profiles with gcc 14, clang 20 and clang 22:** the sizes of their libraries are accepted and no run has compared them. A stage of `check.sh`, in the pull-request tier too (about 2 minutes). Red because a library lacks a name: give the row a condition; **red for a value that differs is a wrong size:** refuse the class (record 0083 item 7 (f)).
- **Pins:** EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`, all on GitHub. A worktree that moves to this tree runs the full `scripts/bootstrap.sh`: the table of the C++ libraries and the token checker's jar are made there (g++-16 with libstdc++ 16, libc++-21-dev, g++-15 if you want its rows).
- **The EDG fork's clone** is `/home/matt/Documents/cerastes/edg-compiler` (`~/Documents/compiler` links to it; its own checkout is yours); remotes `cerastes-verifier`, `origin` (the fork), `edgcpp` (upstream, push address disabled).
- **Machines.** Both run the check. *This workstation:* 12 verifier runs in 36 GB; another session has room for 4 runs and 12 GB in all, no build with more than 6 jobs (for probes without a build: `.claude/worktrees/m4.8/build/cerastes` and `cerastes-fe` are this tree's), nothing large under `/tmp`. *clang4:* 24 jobs in the container `cerastes-m4.8-check`; leave it alone.
- **The old computer (192.168.1.167) hard-reset again on 2026-12-27 at 19:54 New York,** a minute into a build of ours, after four idle days, with your power limits set and nothing in its journal: **no session uses it until you say so** (power supply or board first). `~/cerastes-lanes/base` is there, and a partial `~/cerastes-lanes/s18`.
- **The lane MF, formalizations and the oracle,** runs beside the critical path (`plan.md`, section MF; `internal/notes/formalizations.md`). A cerastes bug found from outside is a numbered file in `internal/cerastes_bugs/` (none yet).

## 2. Owner steps

1. **When M4.8's last session says that the check is green, not before:** in the main checkout `git merge --ff-only m4.8`, then `git push origin main`.
2. **Then look at CI's run** (Actions, the pull-request tier): it is the first evidence from macOS for all six rows and for the last push (2026-12-29, whose run no session has looked at): `scripts/shim_fingerprint.py` and `scripts/stdlib_values.py` run there for the first time and may list differences (how to read them: §1, "CI"); `--stdlib=libstdc++` is refused there.
3. **Not started: the one full check of the two references on GitHub** (your 1705; possible now: the macOS fix is pushed): `gh workflow run CI --ref main -f profiles="macos-27 ubuntu-26.04"`, or tell a session to. 26 jobs, about ten hours (13 macOS jobs, five at a time). **How to read it:** `internal/notes/side-sessions.md`, "How to read the full check of the two references on GitHub" (its section moved there by the planning of M4.8).
4. **The re-run workflow's first use:** the first run of `CI` on `main` in which a job finds no runner should get a second attempt by itself within minutes (Actions, the workflow `Re-run CI`). The run of 2026-12-28 had three jobs without a runner and two real failures and got no second attempt, as the rule says. If a run with a real failure is ever re-run, that is against record 0016 item 19: disable that workflow in the Actions tab and say so.
5. **To start next** (each a planning session of its own but A1; `cd` to the main checkout, `claude`): `Plan S10 and S23 (internal/notes/s10.md)`; `Plan S24 (internal/notes/m8.md, "From S19 session 2")`; `Plan S22 (internal/notes/s22.md)`; in `.claude/worktrees/cxx-library`, after `git merge --ff-only m4.8` there (it need not wait for the check; from `main` once `main` holds this tree): `cxx-lib session 5, planning`. A1 has its plan and its command: `internal/notes/ma.md`, section 6.
6. **The stash entry `822300fb1f`** ("Auto stash before checking out origin/main", VS Code, 2026-12-25) is an earlier state of what is committed now: delete it when you like (`git stash list`, then `git stash drop stash@{<its number>}`). Please switch branches only in the main checkout while a session runs.
7. **Review when you like: the answers taken without you,** newest first in `internal/notes/owner-review.md`, each in full in `internal/questions.md`. **New from this session: 2350** (a member array through a pointer is refused in the new positions of `cerastes_forall` too), **2351** (two of S19's tests have rewritten programs under unchanged `expect:` lines), **2352** (three new self-tests of S21's named the wrong failing row; for one of them an expected error that can never be reported is taken away) and **2353** (after that correction all ten parts of the check ran again). From the rows before it, first of all: **2340** and **2345** (M4.8), **2264** (S20), **2211** (the exit row over every cell of a `const` array: an input for S10), **1560** (S15: a block from `malloc` of several structures stays refused), **1923, 1924** (M4.5e1f: loops refused for time), **1563**, **2163, 2164** (the C++ library row).
8. **File** the EDG bugs upstream when you like: `internal/edg_bugs/0024` to `0050` (from 12-28: `0046` and `0047`, a header that is `/dev/null` or cannot be opened, with their branches on the organization's fork; `0048` to `0050`, notes without a fix); none blocks cerastes; and a GCC bug if you like: `internal/pending/s17/gcc-client-check-ice.cpp`.
9. **Delete when you like** (all of it is in `m4.8`, and in `main` after step 1): with their worktrees `s15`, `s19`, `s20`, `s21`, `mutate-locals`, `joined`, `s13`, `s17`, `m4.7`, `s14`, `ci`, `m5b`, `s18`, `m4.5e1f`; the branches `q747-main`, `q1020-main`, `q1020-m47`, `m4.5e3-texts`, `s15-part-p` (`git branch -D`), the fork's `cerastes-keep-written` in your clone. **Keep `cxx-library`** (session 5) and `m4.8` until step 1 is done. On GitHub `s16-c`, `s16-next`, `s16` if they are still there. **`AGENTS.md` and `.codex/` lie untracked in the main checkout and in 13 worktrees** (every one of these but `ci`, `joined` and `mutate-locals`): no session of ours made them and none has touched them; are they yours? A worktree that holds them goes only with `git worktree remove --force <path>`.
10. **Question and record numbers:** the older ranges and the two reserved record numbers (0079, 0080: MA): `internal/notes/standing.md`, last item. Since then: S15 used up to 1563 (closed); `cxx-library` used up to 2164, its sessions have 2165 to 2199; M4.8's planning used up to 2213, S19 up to 2243, S20 up to 2267, S21 up to 2315 (all closed), M4.8 up to 2354 (closed). The next free block starts at 2400, the next free record is 0089. Self-test files are used up to 126.
11. **The assembly lane MA:** A1 can start after step 1 (2213), A2 after A1's, A3's planning any time; the commands and what each needs of you: `internal/notes/ma.md`, section 6.
12. **On clang4, one stopped container of M4.8's session 2 and its folder (2.5 GB)** may go; nobody needs them (its results are in `internal/pending/m4.8/mutation/`): `ssh matt@clang4.cpp.al 'docker rm cerastes-m4.8-mut && docker run --rm -v ~/cerastes-lanes:/l ubuntu:26.04 rm -rf /l/m4.8-mut'`, or tell a session to.

## 3. The next session's first steps

**M4.8 closed the rest of C but for its last row, S10 Security evaluation** (deferred to M4's end, the owner, 2026-12-24). `plan.md`'s order now: S10 (with S23 beside it), and beside them, in any order, S24, the C++ library row's session 5, S22, and the assembly lane's A1; then M5. None of them has an approved plan but A1: each begins with a planning session (§2 step 5).
- **S10 Security evaluation:** an evaluation of the whole tool, pointers and memory first, at the commit `16b59a7724` (§1). **Nothing about it is designed:** its planning decides the method and who runs the agent (`s10.md`, "From handoff §4.3"). Inputs: `internal/notes/s10.md`, all of it, with what no audit of the joined tree reached; in `internal/questions.md`, the holes found so far: **832 to 841** (what reaches the linker unseen; record 0076 item 8), **1607 to 1617** (contracts and macros that change the program), **2011 to 2043** (the C++ library that the build links), **1547, 1549** (`const` objects), **2314** (false ownership claims in loop invariants, a class that three audits of older sessions had missed); the known gaps of §5 that are not fail-closed; the 1,157 kinds of check whose loss no test would notice (`internal/pending/m4.8/mutation/`).
- **S23 Live pointers in annotations** (your 2235 (b); not fail-closed today): an annotation may name a pointer whose object has ended, and what it says is then proved about the old value. In the same clauses, by your 2354 (a): `!(p <= q)` over two null pointers is proved today (§5). `internal/notes/s10.md`, "From S19 session 1".
- **S24 Arrays of wide structures** (your 2242 (b)): `struct W v[2]` with eight members has no answer in 300 s; three cheaper texts give one in 13 to 187 s; one is a contract that the tool trusts, so a record and an audit come first. `internal/notes/m8.md`, "From S19 session 2".
- **S22 Tests for lost checks** (your 2348 (a)), beside M5: `internal/notes/s22.md`; its first step is now possible (it waited for the joined tree). The mutants of the doc examples and of the mask tests ran in M4.8's last session; what they leave is in that file too.
- **The C++ library row, session 5: the program as each compiler reads it** (2040, 2154; unsound today, older; 4 sessions used of the planned 5, likely 6): a planning session, a record and the advisor's read; beside M5, closed before S10 ends. `internal/notes/cxx-library.md`, "Session 5" and "What session 4 found". Two comments to mend with it: `encode.cpp`, above `cxx_library_of_gcc` (it belongs to `cxx_library_directories`); `macro_channel.cpp`, above `BuildChecks`. The refusal of the build's check ends with an advice ("Test a macro of your own instead") that is no help there. M5's duties from this row: `internal/notes/m5.md`, its last two sections.
- **M5 Classes and RAII** comes after S10 and its fixes: a planning session, first of all for M5.0 Type traits (`plan.md`, "Before M5"). Read `internal/notes/m5.md` and `internal/notes/m5b.md`, "Owed by M5" (contracts of templates; each unsound if left out).
- **MA A1** (your 1805: after M4.8's close): `internal/notes/ma.md`, section 6, with its command. Every planning of M5 and M6 reads that file's section 2, rule 1 (the lane's places in shared files).

**Fable** (your answer 1401): twice a session at most, one read of a record before it is filed and one audit of the riskiest new semantics, both named in the session's plan; every other audit, re-read and checkpoint is Opus, and the Sonnet agents call the Opus agent `counsel` themselves. A Fable call refused for the limit is made by Opus and the same read is owed, named here with its commits. None is owed.

**For whoever changes what these rows built:** `internal/notes/s15.md` (what to ask of every new reader of a constant, an address or an amount), `s19.md`, `s20.md`, `s21.md` (their inverse tools and traps), records 0083 and 0085 to 0088, each with its "Not built". The tools of a whole-tree proof over a join: `internal/pending/m4.8/s3/tools/`.

**S17 Contracts that also run** (record 0008, "Amended by S17"; the page "Building annotated code with ordinary compilers"). A session that adds a macro or a function to `cerastes.h` adds it to `cerastes_run.h` too: `scripts/test_run_contracts.py` fails otherwise. `scripts/run_contracts.py --sweep --level 1` and `--level 2` run every verified program that has a `main` with its contracts on (minutes, no Silicon): **a verified program that stops there is a mistake of that header or a wrong verification**.

**M5b "keep what was written"** is done (record 0084; `internal/notes/m5b.md`). A new refusal that names record 0084 on another branch's test is that branch's to look at, not an `expect:` line to change.
## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **The owner's 15-minute rule (2026-12-09):** "In the future if it's more than 15 minutes waiting on me for an answer
  just proceed with the recommended one and log it": a question that waits on the owner more than 15 minutes gets its
  recommended (fail-closed) answer, built and logged in `internal/questions.md` and the status entry for review; a
  stop with no fail-closed option still waits. **An existing `expect:` line is not covered** (invariant 1): it changes on the
  owner's word only; design so that none has to.
- **Machine limits** (owner, 2026-12-06; the numbers: the next bullet): a `cerastes verify`, a Silicon JVM, a `run_tests.py` or
  `viper_mutate.py` worker each count as one verifier run; batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; the orchestrator gives
  each agent its share in every briefing and watches `pgrep -c java`. **One `run_tests.py` runner at a time.** A
  mutation lane keeps its Viper in a private `--vpr-dir`. **Run every lint with `CERASTES_JOBS=1`.** **No-Silicon
  probes go through the regeneration hook** (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`).
  If the desktop dies, resume with `--resume`. **The owner's rule (2026-12-16): "if you kill a run make sure that you
  cleanup everything"**: after any stopped or timed-out run, check `ps` for its z3/java and stop them **only through `stopours.sh`** (`internal/pending/s15/s6/tools/`; copy it and set `OURS` to your worktree; it refuses an empty id and every other group. Never `kill` with a value from `pgrep` or `ps`: on 2026-12-29 an empty one ended the owner's desktop and both sessions); run
  direct Silicon under `setsid` or GNU `timeout`; budget by memory too (about five `strcmp`-heavy runs at once on 29
  GB). The watchdog in `internal/pending/m4.6/s3/` (`watchdog.sh`) kills orphaned provers: start one per session
  (its argument is its life in seconds: a session that spans days restarts it),
  stop it at the close.
- **The machines since 2026-12-22** (the owner moved the work to a new workstation; this bullet wins over every older number, in
  this file and in the plans): *this workstation* (32 threads, 58 GB, `/home/matt`; read `/home/mborland` as `/home/matt`): at most **20
  concurrent verifier runs across all sessions and agents together, or 10 `strcmp`-heavy ones**. **The count does not bound the memory:** one Silicon JVM may
  take 14.7 GB (a quarter of the RAM), and four of M4.7's at 12 to 14 GB each got this machine an out-of-memory kill on 2026-12-23 at 03:25Z, which took that session
  down: run a batch of large programs inside a memory-limited slice (`internal/pending/m4.7/s5/tools/memrun`: 34 GB for a session, 12 GB a run, no swap; give each session its own slice name). *The old computer* (**not used since 2026-12-27, §1, until the owner says so**)
  (`mborland@192.168.1.167`; 16 threads, 31 GB): it reset under S12's full check on 2026-12-23 at 21:37Z (all cores at 5.0 GHz, 98 to 100 C, no power limit set). The owner then set PL1 to 125 W and Adaptive Boost off, and it passed
  **a full check in 13 h 48 min** (`a2c6abbe`, long tier in, 10 jobs, 24 GB; 2026-12-23, 18:07 to 07:55 EST; mean 72 C, no reset; green after a rerun of three tests killed at the memory cap): **use it for targeted test runs in development** (owner, 2026-12-24; about 60 results a minute at 10 jobs); a full check there only as a fallback, about 14 h, and
  never run `long` beside the normal tests there (together they filled the 24 GB). The lane `~/cerastes-lanes/base`; at most 12 concurrent verifier runs, or 5 heavy, over all workers together. **Workers synchronize among themselves by
  checking its load, as on the box**: `uptime`, `free -g`, `pgrep -c java`, `docker ps` before a run and again a minute into it (the later one backs
  off), a memory limit on every run, a lane of one's own (`~/cerastes-lanes/<session>`). The cause of its resets was not found: compare
  `journalctl --list-boots` around a long run and discard a run that a reset cut. *The box* as before.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line. A new test's `expect:` line may be
  corrected after its first run, each listed in the status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (a fresh instance per round; Fable for the
  one audit a plan names, `model: opus` on the call for the others: 1401, §3), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one holder of `lower.cpp` per worktree; test-mutator:
  `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the lint-owner, a test-mutator instance: the
  lint). Only the orchestrator calls the `advisor` (Fable; where a plan names a call); `counsel` (Opus) is the orchestrator's for checkpoints and questions and the Sonnet agents' own, called by them. Agents write reports to `build/<session>/<role>-report-<n>.md` too.
  Replace an agent at about 350k tokens of context, from its state file; brief a fresh instance per phase of a large
  part. Auditors cannot write files: they write their report to a scratch file and hand back its path, the verdict and
  the blocking list. **Give each pin set to one agent** (session 5 asked two test-mutators for the same re-read pins and
  got an exact duplicate).
- **Questions:** `counsel` first (Opus), an unsound one to the owner at once; a question that blocks a commit or a part goes to the owner the moment it blocks;
  the rest at the close, each in full: whether it is fail closed or unsound first, the facts, every option with its
  consequence, a recommended default. **Never the question dialog (`AskUserQuestion`): it blocks the whole session
  until answered** (session 7 lost seven hours to one at 05:43Z while the owner slept). Always, present or away: a push
  notification, the question in text in the session, a 15-minute background timer (`sleep 900` with
  `run_in_background`), work on meanwhile; at the timer, build the recommended fail-closed answer and log it (the owner,
  2026-12-19: "I still like the push notifications ... I just want them to expire after 15 minutes").
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once for a
  batch of sessions (the owner, 2026-12-29: a session closes with it recorded as owed in §1; `main` takes code only when it
  is green; `.claude/agents/orchestrator.md`); the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it) and is shared with others'
  CI (its load reached 1,300 on 2026-12-17/18 and 1,500 to 2,600 on 2026-12-19 from 29 drone containers: choose the
  machine by load, not cores; check `uptime` and `free -g` first; the owner, 2026-12-18: in the uncapped window use as
  many jobs as memory allows, not just 24, always under `docker run --init --memory <n>g`: S11 filled the box once; 2026-12-19: more than 24 at the weekend if the load is low; 2026-12-23, for S16's one run: "the 64-job check is fine. It's a holiday week so there should be extra bandwidth": ask again for another; session 6 ran 80 of 172 cores (251 GB) and three `strcmp`
  long-tier runs passed 900 s, though they finish within 459 s on a quiet machine and session 5's check at 48 jobs was
  green: the cause is not confirmed; their limit is now 1800 s; S16's check at 64 jobs, load about 290, lost two more that had kept 900 s and finish alone in 157 s and 219 s); the recipe:
  `internal/pending/m4.6/s11/briefings/full-check.md` (a bundle into the session's own lane, never another's; `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`);
  clean up wherever it ran. **With the long tier: 24 jobs and 160 GB, not 48** (2026-12-25: the harness starts all of `tests/long` at once, 47 JVMs took 139 GiB and z3 23 within three minutes, and two starts were lost to memory kills).
- **The EDG fork:** edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the owner's); a
  build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own; the EDG suites on the box by
  `internal/notes/side-sessions.md` lines 59 to 125, never beside a box full check; never rebase or force-push; the
  upstream merge and every fork rule still owed are M5b's (questions 579 and 1000; its plan); the owner pushes; nothing is
  ever pushed or filed upstream. An EDG change in any other session is a stop.
- **vlibc:** edited only in its working clone `/home/mborland/Documents/cerastes/vlibc`, by one owner at a time; a
  build against an unpinned vlibc with `CERASTES_VLIBC_SRC` only in a cerastes worktree of its own; commits local and
  without attribution; the owner pushes vlibc before a cerastes commit that pins it (`scripts/vlibc_tree.py check`).
- **Audits and commits by snapshot** (`internal/notes/process.md`): each item's snapshot cut through a temporary
  index, its audit on an audit worktree (`git worktree add --detach`, `third_party/*` and `build/edg`, `build/tools`
  symlinked to the main worktree's, the frozen binaries and a `build/env.sh` pointing at them). A lint audit's oracle
  is the base lint. Audits first, the mutation lane after. A cut script builds the commit object, the assembled tree is
  checked in a detached checkout (`scripts/format.sh --check`, `run_tests.py --check-headers`), then it lands.
- **Proofs of a reworded refusal:** `rejections.py --base` sees tag and line only; compare the raw outputs of every
  rejection run (`internal/pending/m4.5f5/s4/tools/rejtexts.py`; `internal/notes/process.md`).
- **Differentials** (session 10): run from a tree nobody edits (cut the snapshot first, hold every agent off `tests/`
  until it reports); a check over another session's lane or container never touches it (three sessions shared this
  workstation and the box on 2026-12-21: count the machine limits across sessions). A replaced agent's last report is
  read against the record before its successor starts (session 10's first edg-backend changed a rule as it went). **A frozen build is
  ready when its README is there** (written last), not when its directory is.
- **Worktrees and builds:** each execution session works in its row's worktree, serializes builds with `flock
  build/<row>/build.lock cmake --build build/cmake`, and freezes binaries per proof.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes; a
  retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature; a new
  `.inc` under `src/` keeps its `git add -N`, and so does any new source file (`format.sh --check` reads `git ls-files`).
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.
## 5. Known gaps carried

- **Open and unsound, of the C++ library row, each on the page or in records 0011 and 0083:** macros that the compilers' own headers write differently (`INT_MAX` given to a paste; 2040, 2154: session 5) and `#undef bit_SSE42` in front of `bit_SSE4_2`; reserved names that a program defines itself (`__need_NULL`, `__GNUC_PREREQ`; 2130, 2148, 2150); a build with a switch that changes the library's classes (`-D_GLIBCXX_DEBUG`), unless the program holds the line `CERASTES_BUILT_WITH_..` (2136, built; its limits: record 0083 item 6). With `-I`: an own `locale.h`, which `<libintl.h>` reads only in an optimized build; gcc's `.gch` files; clang's directory given to g++ (record 0011, last section).
- **On macOS, nightly run of 2026-12-27 (`1d95a36f9e`), read for the first time on 12-28; no session has them:** `register_asm_label_macos.c` and `register_asm_label_unread_body.c` in C (the front end's `unknown register name` where the tests expect our refusal: two `expect:` lines, your word), `pragma_gcc_target.c` in C (a warning more), `s61_c_memcmp_vacuity_fail.vpr` (Silicon over 7,200 s), one self-test of `test_check_parts.py`. The messages: `internal/notes/side-sessions.md`, "macOS on GitHub, read on 2026-12-28".
- **Open and unsound, on the page** (record 0084): functions of the C library that only one C++ library declares, with `--stdlib=libc++` (2041).
- **Open and not fail-closed, on the annotations page and the Memory page:** an annotation that names a pointer whose object has ended is proved about its old value: a comparison in a loop invariant, beside a quantifier too (`p == NULL || cerastes_forall(..)`), a `pure` function that only compares its argument, `cerastes_forall(f, p + 1, 0)` in the older positions, `cerastes_strlen(s)` after `s` was freed (2235 (b): the row S23). **And `!(p <= q)` over two null pointers is proved,** which C++ calls false (older; found by this session's audit of the pages; your 2354 (a): S23 closes it). No wrong executable program is known to verify through either.

**Where the rest stands:** `internal/notes/m8.md`, "The deferred list at M4's close", is the table of everything that M4 leaves. By subject: `s9.md` (the lint), `m5.md`, `s13.md`, `s14.md`, `s15.md`, `m4.7.md`, `m4.5f3.md`. The "Not built" lists with their homes: record 0075 (M4.6), record 0076 (M4.7).
- **Types of the C++ library that are no class** (question 1617, record 0020 item 6): `std::streamoff`, `std::ios_base::openmode` and three more are now the named library's types; with another library than the success line names, a program can pick another overload.
- **A file rewritten while a run lasts** (0017, 0074 item 18; M8); **a system header that ends in a whole `#pragma GCC ivdep`** binds it to the program's loop (0017; no installed header does); **the chain of a pragma operator's event has no operand** (0074; the gate of 0011 item 4 refuses it; the fork session); **two files that define one structure differently** are each verified (`verifying.adoc`, "The single-unit assumption"); front-end crashes with `noreturn` in odd places, fail closed (`m8.md`, "From M5b's pin move"); `cerastes-annotation_substitution_error` has no source test any more.
- **Ghost code and contracts can change real code in ways the front end does not refuse** (`internal/pending/m5b/record-drafts.md` 13; M5b session 3): an instantiation that a contract makes first, an attribute on `struct Y *` before `Y` is defined, a few more. No wrong program is known to verify through them (120 tried): the refusals of templates, of library globals, of a type with a computed template argument (record 0024 item 6) and of packed structures stand in the way. **M5 and M7 lift some of these: a rule is owed first** (`internal/notes/m5b.md`, "Owed by M5" 6 and 8).
- **What question 1020's comparison leans on and does not close:** record 0011 item 4, "What it does not close" and "What it leans on"; one of its failure paths (the time limit of 300 s) has no quick test (`m8.md`, "From M4.8 session 1").
- **Unsound where another file breaks its contract, stated on the pages:** a `static` local handed out and seen from two files (726), also when the other file passes the local back in as an argument or to a callback, with a permission or without (P3 of record 0076, Table S3); a write of another file through an address it was given no right to; a `static const` array's address; a function typedef whose table parameter the two files spell with different element types (Audit T; `m8.md`; on the page since session 8); two `.c` files that each write one contract over a `static` of their own, one file built twice, and what is left of question 842 since S18 (files that open other headers or in another order, `-D` and other options, C against C++: record 0076 item 29; M8). 841, 824 and 828 are closed, 738, 821, 823 and 827 before.
- **What reaches the linker is compared with nothing:** the forms shown to give, take or replace a name, a register or a layout unseen are refused (832, 833, 835, 836, 838, 839: ten found in one day), and nothing shows that the list is complete. The lasting answer is M8's (`m8.md`, "From M4.7 session 7").
- **A `CERASTES_CHECK` in the body of a `pure` function that nothing applies is not proved, and the file is reported verified** (older; the page says that such a body is not checked): `m8.md`.
- **Contracts that nothing uses are not read** (older; no verdict rests on them, but the file prints "verified"): an ill-formed contract of a function without a body that nothing calls, a refused form in the contract of a function type that nothing uses: `m8.md`, "From M4.5e3 session 5".
- **Trusted in C++:** an `inline` function has one definition (a file that breaks the rule can run another body).
- **Termination:** a recursion that closes only through another file (by an earlier call, by name, or through a `const` table with an external name) is not detected (record 0076 items 8 and 10; the page).
- **Unsound in principle, stated:** two files can hold one `static` structure (question 726, found by M4.7: the page is M4.7's, the fix M6's contract manifest).
- **The two readings of a program** (decisions 0074 item 18 and 0011 item 4; **unsound in principle, no known case**): the refusals rest on a table of how the three compilers read and evaluate a text, found by a comparison, the lexers' sources and five audit reads. There is no proof that no other difference exists; the lasting fix is a scan of the front end's own tokens (M8).
- **Stated, not refused:** a `__LINE__` formed by pasting; two identical headers with `#pragma once` and one modification time; a build in a GNU mode (`-std=gnu23`) or with `-trigraphs`, which is another program than the one verified.
- **Configuration macros off the list** (decision 0011 item 4; unsound in principle, stated): the feature-test and instruction-set macros (your answer 672 (ii), M8); indirect macros a language-changing flag redefines through a system header (`CHAR_MIN`, `CHAR_MAX`, `math_errhandling`: question 678 (a)); the C++ library's own configuration macros (`_LIBCPP_STD_VER` ...); a system macro's paste fed by a program macro in a system `#if`.
- **The lint** (lint layer only; `s9.md`): a loop's instance rows can be dropped unseen (Audit L); Audit QL2's D1, D2, N1; two parked tests; the grouping pass (your answer 659); the read chains' range arms and the `offset_of == 0` terms (S11); S16's list, first of all: the lint refuses a legal read of a structure's member beside a result that may be an argument's cell (no test has one; the narrower rule is saved and is yours to allow, question 795).
- **What the CI side session leaves:** `m8.md`, "From the CI side session" (1716, `L'ab'`, the over-refusals); an older gap of the workflow guard (`internal/pending/ci/s1/auditor-report-1.md`, B8: `${{ }}` in a comment line of a `run:` block); `ci.yml`'s comment says 06:00 UTC, its cron line 07:00; the macOS pull-request tier keeps 4 parts.
- **What S12 to S14, S15's sessions 1 to 5, S16, S18, M4.5e3, half B and the C++ library row leave, and eight older false alarms, limits and exits 3** (all fail closed): `m8.md`, "Carried in the handoff until ..", word for word.
- **Unsound where a contract without a body contradicts itself** (`owns(*u)`, `reads(*v)`, `ensures(u == v)`): what follows its call verifies, over `const int *` now as over `int *` before.
- **What the lint does not see of a `const` local's freeze** (`s9.md`, the sections "Added by S15 session 1" to "session 6"): a late freeze with only stores into members that are not `const` in front of it, and a tool that itself freezes late (S15 session 6); each takes a fault of the encoder or the lowering, and fails open.
- **The lint refuses two texts that the verifier takes** (`s9.md`): a ghost local whose value reads a cell; a function that holds a string literal and hands back a list node's block. No test has either; one that had would turn `check.sh` red.
- **What M4.5e1f leaves** (fail closed; record 0081 "Not built"; `m8.md`, "From M4.5e1f session 1" and "session 2"; on the Memory page): after a callee kept a share, the false `permission` stays where a function reads several arrays or objects of one element type (1917, 1919), in loops besides by the time rule (1923, 1924), in dispatchers and kept walks, over a whole heap block; 394 is mended in part (0086); a wrong call over structures, rows or matrices hides later errors of its path (1918). *Slow:* two shapes of calls (1922).

- **What S15's sessions 6 and 7 leave** (all fail closed; `m8.md`, "From S15 session 6"; `s9.md`): a block from `malloc` of several structures stays refused (1560), a function without a body that asks to own such elements too (1552); under `cerastes_owns(*c)` in a loop a pointer that walks an array, or that the body takes from a call, ends in exit 3; many arrays of structures in one function pass the time limit; the lint refuses four kinds of right texts over global arrays of structures (no test has one).
- **What S19, S20, S21 and M4.8 leave** (all fail closed but this section's bullet "Open and not fail-closed"): `m8.md`, "The deferred list at M4's close"; records 0085 to 0088, "Not built".
## 6. Process notes

`internal/notes/process.md` holds them all; the newest block is this session's: [lint the joined tree's whole output before the check: two rows' rules met there, not in the code]; [tests added after the frozen build are in no proof: regenerate and lint them too]; [give a runner of 12 jobs 36 GB: under 16 GB seven runs were killed and looked like failures]; [run every new self-test case through the harness once before the check: three of 1,312 expected the wrong row, and the check was red after two and a half hours]; [read the pages twice: the second reader found ten false sentences where the first had stopped].

## 7. Acceptance

M4.8 against its plan's §6 and §8: `internal/status.md`, first entry, with M4's acceptance item by item. Its status entry is written when the check has ended.

## 8. Questions for the owner

**None is open.** Taken without you in this session, for your review: 2350 to 2353 (§2 step 7). Your answers of 2026-12-30 that later rows build: 2235 (b) and 2354 (a) S23, 2242 (b) S24, 2348 (a) S22, 2040 the C++ library row's session 5; 2233 (a) is M8's.

