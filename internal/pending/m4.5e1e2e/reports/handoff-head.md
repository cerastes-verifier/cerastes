# Handoff after the fourth session of M4.5e1e2's continuation (2026-12-01) — a PLANNING session is next: the rest of three dimensions, a matrix of structures, and Part F refreshed

The next session reads this file after `CLAUDE.md`. **It is a planning session, not an execution session**
(`plan.md`, "Session protocol": the planning prompt, not `claude --agent orchestrator`). `status.md` has the
formal entry of the session that just ended (the continuation's fourth: the lint step, then three
dimensions for automatic locals and for a parameter that takes matrices). This file adds what a cold start
would otherwise have to rediscover, and holds only what is live (owner, 2026-10-26).

**What the planning needs here:** §1, §2, the block of §3 "From the fourth session of M4.5e1e2's
continuation", the rules of §4 and §6, and §8's last section, "Questions for the owner (after the fourth
session …)" (**none blocks the planning; three bear on it:** 402, three dimensions stopped at its second
slice; 363, a matrix of structures, which the owner wants built; 405, what the lint's type-keyed table
cannot tell, whose proper repair is a change of the lowering that a plan should place).

It was consolidated at M4.5d2b2b's planning (2026-11-09), at M4.5d2b2c's (2026-11-10), at M4.5e1's and at
M4.5e1b's (both 2026-11-11), at M4.5e1c's (2026-11-23), at M4.5e1d's (2026-11-24), at M4.5e1e's and at M4.5e1e2's
(both 2026-11-25), and at the planning of M4.5e1e2's continuation (2026-11-25), each at the owner's request; §1,
§2 and the end of §8 were rewritten at the close of the continuation's first and second sessions (both
2026-11-26), of its third (2026-11-27) and of its fourth (2026-12-01). **The text before that planning is `git
show f313023:internal/handoff.md`, the text the continuation's first session started from is `git show
ae622e5:internal/handoff.md`, its second session's `git show 493a923:internal/handoff.md`, its third's `git
show 42880a1:internal/handoff.md`, and the text this session started from is `git show
cd6ffb4:internal/handoff.md`**; the ones before are named there. Each note below keeps its origin in brackets.
Session plans approved from M4.5b1a on are in `.claude/plans/`; the notes a session consumes move into its
plan's "Inputs". **A planning that consolidates this file should start with §3 and §8: both have grown by a
block per session since the last consolidation.**

## 1. State

- **Nothing of this session is pushed.** It is on the branch `m4.5e1e2e-arrays-of-structures` (worktree
  `.claude/worktrees/m4.5e1e2e`), which started at local `main` `cd6ffb4`. **Local `main` is itself two
  commits ahead of `origin/main` (`58a6ca88`)**: `90d45d6` (the owner's edits of 2026-11-27 to `plan.md` and
  to this file, which were uncommitted in the main checkout, committed as written) and `cd6ffb4` (a section
  of this file that a git client's auto-stash merge had dropped, restored; `internal/pending/m4.5e1e2d/`).
  Pushing and merging are the owner's (§2, step 1).
- **The fourth session of M4.5e1e2's continuation** (2026-12-01, 00:30 to @END@ UTC; plan
  `.claude/plans/m4-5e1e2b-arrays-of-structures.md`, two steps of it by the owner's word in the session;
  record 0064, accepted for the items built) landed:
  - **Commit 8 `b4c4966a`**: the lint step's first two items (the Viper lint's table keyed by structure
    type, question 400; an unknown initial value takes its type's own range) and the fix of two Part E
    pins that failed on macOS (question 395). No `src/`. **Commit 8 alone has the lint hole of question
    403** (in a file with two structure types a trusted `program_start` row can be replaced unnoticed);
    only Commit 9 closes it: never take the lint from `b4c4966a`.
  - **Commit 9 `@C9@`**: three dimensions for automatic locals of both shapes (`T c[N][R][C]`; `struct W { …;
    T m[R][C]; … } v[N]` with `v[i].m[j][l]`) and for a parameter that takes matrices (`T a[][R][C]` and its
    spellings: ranges over matrices, contract reads, calls, returns, loops, two places in one contract);
    the encoder's depth-3 gate split by position; the rest of the lint step and the lint's rules for all
    of it; 106 test files; the pages.
  - The closing commit after them changes only `internal/` and `plan.md`.
  **The full check** (`CERASTES_LONG=1`, on the box, once, after the last code change, on Commit 9):
  @CHECK@
- **Three dimensions is NOT complete** (question 402, taken on the owner's overnight rule; fail closed).
  **Not begun, each rejected by the encoder at its C line and, behind it, by `check.cpp`, with a pin:** a
  range over structures with a matrix member (`struct W *p`, `owns_range(p, n)`, `p[e].m[j][l]`); a
  three-dimensional array or an array of structures with a matrix member as a global or a `static` local;
  the same as a member of a structure; a three-dimensional array compound literal. Rejected by decision
  (record 0064 item 13): whole structure values at this depth (question 396), a range atom under a guard
  at this depth (397), four dimensions (M8).
- **The owner asked for a planning session next** (2026-11-30: "I think a short planning session is what is
  needed to move forward correctly"; then, asked which order, "Build two steps, then plan"). It plans what
  is left of M4.5e1e2: (1) the rest of three dimensions (the three unbegun pieces; §3 has what exists for
  each); (2) **a matrix of structures** (`struct P m[2][2]`; question 363; the owner, 2026-11-27, inline: "You
  also need to fix three dimensions such as `int c[2][3][4]` as well as a matrix of structures e.g. `struct P
  m[2][2]` as they were not handled in the previous session"; no spike fixture, trusted method or test list
  exists for it); (3) **Part F** (the continuation plan's Part F row and site lists were read at `f313023`,
  five sessions ago; `lower.cpp` has grown from 25,453 to 30,601 lines since).
- **The Viper lint after the lint step** (`scripts/lint_viper.py`; record 0064 item 17, "The lint step as
  built"): its table is keyed by structure type; **an audit round found a hole in that change after the
  owner had accepted it, and it was closed in the session** (question 403); what the type key still cannot
  tell is question 405. Still listed there: the accepted shapes whose Viper the lint refuses, the regrouping
  weakness at `alloc_struct_*` and `copy_arr_*`, and three older weaknesses at guard and amount sites that
  are the owner's under question 357.
- **The box:** the lanes `~/cerastes-e1e2/{base,il,edg,work,audit}` hold this session's builds: `base` the
  baseline at `cd6ffb4` (`build/e1e2e-base/`), `edg` the final joined build j6 with its proof
  (`build/e1e2e-j6/`), `audit` and `edg` the auditors' probe directories (`build/audit-A1`, `-A2`, `-L3`,
  `-C4`, `-H5` and `build/audit-A3`), `work` the lint corpora (`build/e1e2e-lintcorpus/`, 848 MB). The check
  lane `~/cerastes-s8/p-ubuntu-26.04` sits detached at Commit 9 with this session's log beside the earlier
  ones. The box's local time is UTC+1.
- **The Mac:** rebuilt binaries ran without a consent prompt in this session (two `run_tests.py` runs of
  rejection tests); the rule "compile on the Mac, run in the lanes" was kept for the agents anyway.
- **CI:** the push run of PR #39's merge failed on `macos-27` (question 395: fixed on this branch, so
  `main` stays red on macOS until the branch is merged); the nightlies of 11-28 and 11-29 were cancelled at
  six hours (question 176, the owner's). **vlibc** `6e41fbe`, **vlibm** `1e6982e`, the website and **the EDG
  pin** `f0ed5525af` are unchanged.

## 2. Owner steps

1. **Push `main`, then merge and push this session's branch; recommended now** (it turns macOS CI green
   again). `main` is two commits ahead of `origin/main`; the branch is a fast-forward of local `main`: `git
   merge --ff-only m4.5e1e2e-arrays-of-structures` on `main`, then push (never reset or rebase). **If the git
   client auto-stashes on a merge, commit or discard any edit in the main checkout first:** the last
   merge's auto-stash silently dropped a section of this file.
2. **Review the questions of this session** (§8, last section). The ones with a choice in them: **402**
   (three dimensions stopped at its second slice under the twelve-hour rule), **403** and **405** (the hole
   an audit found in the lint change of question 400, closed; and what that change still cannot tell),
   **396** and **397** (two rejections at three dimensions), **404** (a staging pin deleted when both its
   forms were built). And the third session's questions, never answered because their section had been
   dropped: 374 with 391, 382 to 384, 377, 381, 393, 394 (restored below; in each the recommended default
   is what is built).
3. **Start the planning session**: the planning prompt of `plan.md`'s "Session protocol", with the milestone
   named `M4.5e1e2, what is left: three dimensions in static storage, as members and under a range over
   structures; a matrix of structures; Part F`. It writes `.claude/plans/m4-5e1e2f-<topic>.md` (the name of
   the next execution session's branch, `m4.5e1e2f-…`, with `.` as `-`). §3's first block says what to read.
4. **Remove, when convenient:** the worktrees `.claude/worktrees/m4.5e1e2e-audit` and `-audit3`; the refs
   `refs/tmp/e1e2e-*`; the earlier sessions' leftovers the last handoff listed (the worktrees
   `m4.5e1e2-audit`, `m4.5e1e2b`, `m4.5e1e2c-audit`, `m4.5e1e2c-e`, `m4.5e1e2d-audit`; the refs `refs/tmp/e1e2c-*`,
   `e1e2d-*`, `il*`). **`.claude/worktrees/m4.5e1e2e` may go once the branch is merged:** its
   `build/m4.5e1e2e/` (every report, briefing and log of this session) is also committed under
   `internal/pending/m4.5e1e2e/`, because the last session's was lost with its worktree. In the main
   checkout, `build/m4.5e1e2d-recovered/` (what was read back of the third session's reports; 28 MB) may go
   when it is no longer wanted. On the box: this session's `build/e1e2e-*` directories in the lanes, the
   bundles and `/tmp/e1e2e-*.tgz`, `/tmp/e1e2d-probes.*`; the check container still shows defunct `z3`
   entries from earlier runs (a restart clears them).
5. **One deletion an agent was refused by the permission system** (an `rm -f` of a marker file that did not
   exist; nothing to remove): for the record only.
6. **CI** (question 176): unchanged.
