# Handoff after M4.5e1e2's Part W (2026-12-02) — M4.5e1e2 is done; a PLANNING session for M4.5e2 is next

The next session reads this file after `CLAUDE.md`. **It is a planning session** (`plan.md`, "Session protocol":
the opening prompt with `M4.5e2`, in plan mode). It writes record 0065 and the session's plan, saved as
`.claude/plans/m4-5e2-<topic>.md` with its planning commit. `status.md` has Part W's entry first, then the
re-plan's and the planning's of 2026-12-01. This file adds what a cold start would otherwise have to rediscover,
and holds only what is live (owner, 2026-10-26).

**What the planning needs here:** §1, §2, §4.2's brief for M4.5e2 (with the owner's answer to question 427: no
seam), §3's notes that carry an M4.5e2 marker, `plan.md`'s table "Where each form deferred to M4.5e2 lives now",
`internal/pending/m4-replan/c-m4-5e2-inventory.md`, the rules of §4 and §6, and §8's last two sections (Part W's
settled questions 429 to 437; "Questions for the owner (after Part W, 2026-12-02)").

It was consolidated at M4.5d2b2b's planning (2026-11-09), at M4.5d2b2c's (2026-11-10), at M4.5e1's and at
M4.5e1b's (both 2026-11-11), at M4.5e1c's (2026-11-23), at M4.5e1d's (2026-11-24), at M4.5e1e's and at M4.5e1e2's
(both 2026-11-25), and at the planning of M4.5e1e2's continuation (2026-11-25), each at the owner's request; §1,
§2 and the end of §8 were rewritten at the close of the continuation's first and second sessions (both
2026-11-26), of its third (2026-11-27) and of its fourth (2026-12-01), at the planning of what is left
(2026-12-01), at the re-plan of M4 (2026-12-01: the text it started from is `git show
840576e6:internal/handoff.md`), **and at the close of Part W (2026-12-02): this head, §1, §2, §4.2's briefs of
M4.5e2 (no seam) and M4.5f1 (question 430), §4's S9 brief and §4.3's M4.8 needs, and the end of §8.** Each note
below keeps its origin in brackets. Session plans approved from M4.5b1a on are in `.claude/plans/`; the notes a
session consumes move into its plan's "Inputs". **A planning that consolidates this file should start with §3
and §8: both have grown by a block per session since the last full consolidation (2026-11-25).**

## 1. State

- **Git.** At Part W's start `origin/main` was `c84e5c12` (PR #40 merged as `c9815c10`, then the planning's and the
  re-plan's commits), equal to local `main`. Local `main` is now `8a323319` (the owner's inline answers to
  questions 421 to 428, committed as written; not pushed). The branch `m4.5e1e2f-arrays-of-structures`
  (worktree `.claude/worktrees/m4.5e1e2f`) is `8ae0d0f2` (local `main` merged in) plus Part W's commits:
  {COMMITLINES}
  It contains local `main`, so `main` fast-forwards to it. Pushing and merging are the owner's (§2, step 1).
- **The tree:** {CHECKSTATE}
- **Built:** record 0064's Parts A to E through two dimensions in every storage; three dimensions for automatic
  locals of both shapes and for a parameter that takes matrices; the lint step; **and Part W: the type witness**
  (item 17): the head line of every method built from a C function and of `program_start` names, in a comment,
  the structure type of each structure-pointer formal and result and of each structure global or `static`
  local (`// cerastes:struct-types p_p__0=struct_0_S …`); the lint reads each such group under its own type's
  table; `scripts/lint_mutate.py` and `scripts/lintcmp.py` are committed tools with self-tests. **Not built, each
  rejected with a diagnostic and a pin:** three dimensions under a range over structures, in static storage and
  as members (question 402) and a matrix of structures (question 363), which are **M4.5e4's**; Part F, which is
  **M4.5e3's**. **No wrong program that verifies is known.** The lint has three admissions found by Part W's
  audits, each equal to the lint before Part W and pinned as a test (questions 439, 438 and 440 in §8).
- **The order** (`plan.md`, "The order of what is left"): Part W is done, so (2) M4.5e2 pointer arithmetic and
  heap arrays is next, after its planning; then (3 to 5) M4.5f1, f2, f3; (6) M4.6; (7) M4.7; (8) M4.5e3, which
  is Part F; (9) M4.5e4, which is Parts G and M; (10) S10, the security evaluation; (11) M4.8. M4.5e1f and S9
  run at any time. **M4.5e2 has no seam** (the owner, question 427): pointer arithmetic and heap arrays are one
  row; if its planning sizes it above one session, the further sessions are "session 2 of the same plan" under
  the same name.
- **The Viper lint** (`scripts/lint_viper.py`; record 0064 item 17, "The lint step as built" and "The type
  witness"): **everything listed for it is the lint session S9's** (`plan.md`'s row, which Part W extended with
  questions 438 to 442 by default): the three older weaknesses at guard and amount sites, the regrouping weakness
  at `alloc_struct_*` and `copy_arr_*`, the amount of question 357, and Part W's admissions and residue. S9 has
  taken in more than ten forms, so it is planned again before it runs.
- **The ensemble** (the owner, 2026-12-01): the orchestrator and the soundness-auditor are **Opus at `xhigh`**;
  four Sonnet agents may be alive at once, the fourth a lint-owner (a `test-mutator` instance that holds
  `scripts/lint_viper.py`); the advisor as before, its calls batched.
- **The box rule** (the owner, 2026-12-01; Part W's plan, section 4): outside 21:00 to 05:00 UTC (16:00 to 24:00
  US Eastern) everything a session runs on `clang4.cpp.al` together uses at most 24 jobs; inside that window
  there is no cap. "For the rest of the week": through Sunday 2026-12-06; a later session keeps the cap until
  the owner says otherwise. `scripts/box_lane.sh` (Part W) enforces it per lane (`quota capped|window`); {QUOTASTATE}
- **The box:** six lanes `~/cerastes-e1e2/{base,il,edg,work,lint,audit}`, each a container with its own clean
  checkout of a Part W snapshot (`base` the session's base `8ae0d0f2`; `il` the lowering `f773713b`; `edg` question
  429's `encode.cpp` `5b10ba89`; `work` question 429's trial tree `b8c7c82c`; `lint` the last lint `fea772c1`;
  `audit` the last audit's tree `00c5611b`); their `build/e1e2f-*` directories hold Part W's corpora, probes and
  the audit rounds' reports (`build/audit-LW*/` in `audit`). The check lane
  `~/cerastes-s8/p-ubuntu-26.04` is detached at `09f4922d` (tree `69b92060`: Commit 2's but for record 0064's text). The box's own clock
  reads UTC+1.
- **CI:** at Part W's start three runs were in progress on `origin` (the pushes of `c84e5c12` and of PR #40's
  merge, and PR #40's branch) and the two nightlies before were cancelled (question 176, the owner's); recorded
  only. **vlibc** `6e41fbe`, **vlibm** `1e6982e`, the website and **the EDG pin** `f0ed5525af` are unchanged.

## 2. Owner steps

1. **Push local `main` and the branch, and merge Part W** (`m4.5e1e2f-arrays-of-structures`; it contains local
   `main`, so after the merge `main` fast-forwards; never reset or rebase). **If the git client auto-stashes on a
   merge, commit or discard any edit in the main checkout first:** an earlier merge's auto-stash silently dropped
   a section of this file.
2. **Answer §8's "Questions for the owner (after Part W, 2026-12-02)"**: 439 first (a lint admission over
   assumed text), then 438, 440, 441, 442 and 443; and review the nine questions the advisor settled while you
   were away (429 to 437, the section above it).
3. **Start the planning session for M4.5e2** (`plan.md`, "Session protocol": the opening prompt with `M4.5e2`, in
   plan mode). It writes record 0065 and the plan; §4.2 has its brief.
4. **Say when the box rule ends or changes** (assumed through 2026-12-06 and kept afterwards until told otherwise).
5. **Remove, when convenient** (none of it is needed by the next session):
   - Part W's: the worktree `.claude/worktrees/m4.5e1e2f-audit` (and `m4.5e1e2f` once the branch is merged; its
     `build/` holds a Mac build); the refs `refs/tmp/e1e2f-*` (80); on the box the lanes' `build/e1e2f-*`
     directories and the bundles in `~/cerastes-e1e2/` and `~/cerastes-s8/` (`e1e2f-w-j4q.bundle`).
   - Earlier sessions' (listed since the fourth session; still present on 2026-12-02): the worktrees
     `.claude/worktrees/m4.5e1e2e`, `m4.5e1e2e-audit` and `-audit3`, `m4.5e1e2-audit`, `m4.5e1e2b`,
     `m4.5e1e2c-audit`, `m4.5e1e2c-e`, `m4.5e1e2d-audit`; the refs `refs/tmp/e1e2-*`, `e1e2b-*` to `e1e2e-*`,
     `e1e1-*`, `mut*` (874 of the 954 refs under `refs/tmp`); in the main checkout `build/m4.5e1e2d-recovered/`
     (28 MB); on the box the fourth session's `build/e1e2e-*` directories, `/tmp/e1e2e-*.tgz`,
     `/tmp/e1e2d-probes.*`, and the check container's defunct `z3` entries (a restart clears them).
6. **CI** (question 176): unchanged.
