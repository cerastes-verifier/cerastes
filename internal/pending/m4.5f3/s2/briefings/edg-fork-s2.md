# edg-fork (a fresh instance), M4.5f3 session 2: finish the ghost series, its suites, its merge

Read first: `build/m4.5f3/s2/briefings/common.md` (rules for every agent; **machine share: 1 verifier run locally;
EDG builds at `-j 6` at most locally**: other agents build cerastes beside you); session 1's lane briefings
`internal/pending/m4.5f3/s1/briefings/edg-fork-1.md` and `edg-fork-2.md` (the lane's files, worktrees and rules:
never push, never rebase or force-push, no upstream merge of your own (question 579), no Claude trailer on any
commit, never under `third_party/`, the clone `~/Documents/compiler`'s own checkout stays on the owner's branch `219`
untouched); your predecessor's state `internal/pending/m4.5f3/s1/state/edg-fork-state.md` and report
`internal/pending/m4.5f3/s1/reports/edg-fork-report-2.md` (all of it: the six commits S1 to S6, the evidence, §7 "Left
for session 2", §8's questions); **record 0074** (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items
12 to 14 and 18 and its FP row; `internal/upstream/attribute-registration.md` §5.15 (you own this file);
`internal/notes/side-sessions.md` lines 59 to 125 (the box recipe for the suites, the known differences at the pin
and at the fork's `cerastes`, `cmp_run.py`); the plan's §3, "The fork lane".

**Facts since session 1.** The series `cerastes-ghost` is at `142bd33bd4` (six commits on the pin `f0ed5525af`) in the
fork worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork`; the prototype branch
`cerastes-ghost-fp` is kept for reference. The per-commit binaries `build/m4.5f3/s1/edg-fork/bins/c0..c6` were
deleted (rebuild what you need; `build/m4.5f3/s1/edg-fork/stock/` is the stock `cpfe` and `cpfe-cp` built from the
tip; your runners are in `build/m4.5f3/s1/edg-fork/` and `internal/pending/m4.5f3/s1/tools/fork/`). The cerastes
worktree `.claude/worktrees/m4.5f3-edg` is detached at `fff1fa2f` with two uncommitted probe edits
(`include/cerastes.h`, `src/backend/register_attributes.cpp`), never to be committed. cerastes's branch `m4.5f3` is
now `7deedf9e` (= `main`; the owner rebased session 1 onto a GitHub Actions bump: session 1's `aa48ba11` is
`1a9b4eee`). Settled answers to your predecessor's §8: (a) cerastes registers `{"ghost", "(D)", "r|v|s",
RAF_NO_FLAGS}` (Part E, session 3, not yours); (c) `[GH #?]` stays the tag until the owner files the issues; (b) is
your step 1 below.

## The work, in this order (each step reported before the next where it says so)

1. **Measure the class-type refusal (report before any fix).** Record 0074 item 12 adds, in C++20, the class
   template `cerastes::seq<T>` (members declared, never defined, by value: `seq()`, an `explicit` constructor from
   one or more elements constrained to take no sequence and no pointer, `size()`, `empty()`, `operator[]`,
   `front()`, `back()`, `first(n)`, `last(n)`, `subseq(i, j)`, `operator+`, `operator==`, an implicit converting
   constructor from `cerastes_seq(T)` and a member `c_seq()`); items 12 and 15 to 17 say a ghost local and a lemma
   parameter may be of that type. Write that class from item 12's text in a scratch header (not cerastes's
   `include/`), and measure with the series' front end, in C++20: a ghost local of `cerastes::seq<int>` (default
   constructed, constructed from elements, copied from another ghost local, converted from `cerastes_seq(int)`), a
   ghost assignment to it, and a lemma (a spec-only function definition at file scope) with a parameter of that type
   called from a ghost statement with a ghost local and with a temporary. Does the series' refusal of a class type
   that is not trivial (`ec_spec_only_class_type`) fire, and where? Report as `edg-fork-report-1.md` with the outputs,
   and, if it fires, **the shape of the fix you propose** (exactly which class types become acceptable and why that
   keeps item 14 (iv) and (vi): no constructor, destructor or temporary of a spec-only entity reaches generated code),
   then **wait for the orchestrator's answer before building it** (it is outside FP's table: a new commit in the
   series, more attacks for Audit F). If it does not fire, say so and go on.
2. **The `.rto` recordings** at the series' tip: `edgy -W` in the container for the series' 21 test files, and the
   expectations files' lines if the `cp`/`rp` configurations need them; run the `rp` tests by the real harness. A
   recording is a commit on `cerastes-ghost` (or folded into the commit that adds the test, with no rebase: a new
   commit is the safe form).
3. **The two 64-bit suites on the box** (`edg_x86_64` and `edg_x86_64_cp`, `changes,regressions,imported,edg,cwg,
   stdlib`, the side-session recipe, about 11 minutes at 48 jobs) on `cerastes-ghost`'s tip: no difference beyond
   the pin's own (at `f0ed5525af`: `cwg1835` and `cwg2881` in both, and the eight `GH-postfunc*`/`GH-reg`/
   `GH-result-name*` `.rto` mismatches in `edg_x86_64`). **The box has no job cap until 05:00 UTC** (24 jobs after);
   run within it if you can. Never beside a box full check (none is planned before the session's end). Containers
   with `docker run --init` (`edg-exec` passes it), named for what they are; stop and remove them after.
4. **cerastes against the series (F4: no difference):** save the two probe edits of `m4.5f3-edg` as a patch under
   `build/m4.5f3/s2/edg-fork/`, discard them, move `m4.5f3-edg` (detached) to `7deedf9e`, and build `cerastes-fe` and
   `cerastes` there against the series (`CERASTES_EDG_SRC=<the fork worktree> scripts/bootstrap.sh` in `m4.5f3-edg`,
   which rewrites only that worktree's `build/env.sh`; never in this worktree). Then the regeneration, the rejection
   corpus and the walker listings against the series, compared with the same at the pin (the main worktree's base
   `build/m4.5f3/s2/base/` when the edg-backend has taken it, or a pin build in `m4.5f3-edg`; differences that are
   only the include path compiled into each binary are reported as such). A `run_tests.py` run (the walker goldens)
   needs the orchestrator's go: one runner at a time in the session.
5. **The merge of `cerastes-ghost` into the fork's `cerastes`** (`92cf5497f3`, which holds the box session's
   unpushed upstream merge): in a temporary worktree of the clone (never the clone's own checkout), a merge commit
   (never a rebase), conflicts resolved toward upstream's rewrite of the same files, the series' tests passing;
   then the two 64-bit suites at the merge: no difference beyond that tip's known nine (`cwg1835`, `cwg2881`,
   `edg/gnats/21769`, the three coroutine tests, `GH-postfunc-subst-error` cases 10, 11, 14 in `edg_x86_64`). Time
   box: 3 hours from its start; not done in it, or a new difference: stop and report. The pin guard
   (`scripts/edg_tree.py`) needs `cerastes-ghost`'s tip to be an ancestor of the fork's `cerastes`.
6. **Audit F** is the soundness-auditor's (the orchestrator spawns it on your tip): keep your attack list (§7 item 3
   of your predecessor's report) current with anything step 1 adds, in your report.

**Reports:** `build/m4.5f3/s2/edg-fork-report-<k>.md` (k = 1 for step 1; then one per step or two), the state file
`build/m4.5f3/s2/edg-fork-state.md` (start it now from your predecessor's), scratch under `build/m4.5f3/s2/edg-fork/`
(session 1's `build/m4.5f3/s1/edg-fork/` may be read and reused in place). On the box: your own directories only
(`~/cerastes-edg-suites/` is the lane's existing setup); never touch others' trees or containers
(`cerastes-vlibc-shim*`, `fedora`: not ours). Stop every process and container you start; count zombies before and
after on the box (`ps -eo stat,ppid,user,args | awk '$1 ~ /^Z/'`) and report both numbers. If your context nears 330k
tokens, stop at a step boundary, write the state file and hand back.
