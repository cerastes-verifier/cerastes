# 0066 — The EDG fork moves to the organization

- **Status:** accepted (owner, 2026-12-04). Amends decision 0009 items 1, 3 and 4 (the fork's URL, the clone's
  push target, the guard's URL), the clone that 0003 item 1 and 0005 name, and 0001's pin row; changes invariant 5.
  Everything else in 0003, 0005 and 0009 stands.
- **Milestone:** between M4.5e2's sessions 3 and 4 (2026-12-04), documents and scripts only

## Context

Since decision 0009 (2026-10-14), `third_party/edg` has pinned the `cerastes` branch of the owner's personal fork,
`mborland/compiler`. The rest of cerastes is in the `cerastes-verifier` organization: the repository itself, vlibc
(0046), vlibm and the website. The exception is Silicon, which is `viperproject`'s. The organization also has
`cerastes-verifier/edg-compiler`, a GitHub fork of `edgcpp/compiler` made on 2026-10-14. Until this record it held
only a `main` at upstream `034385ba0a`.

On 2026-12-04 the owner decided: "I want all the cerastes related EDG developments moved into the copy of EDG in
the cerastes org, and all future developments to remain there so that cerastes is completely self contained within
the organization." The same day the owner answered three questions, each with the recommended option:
- a session pushes the branches to the organization's fork now;
- this change gets targeted checks now, and the full check runs in the next session, after Part C's commit;
- the personal fork's `cerastes` branch stays, frozen.

## Decision

1. **Where the fork lives.** cerastes's EDG fork is `cerastes-verifier/edg-compiler`
   (https://github.com/cerastes-verifier/edg-compiler), branch `cerastes`. `third_party/edg` has the URL
   `https://github.com/cerastes-verifier/edg-compiler.git` and pins a commit of that branch. The rest of 0009 is
   unchanged:
   - the branch carries upstream `main` plus the cerastes series, and never the `cir` work;
   - the pin moves to fork commits once they are committed and reviewed;
   - at a session's start the branch merges upstream `main`, never by a rebase or a force-push.
2. **What moved.** Seven new branches were pushed on 2026-12-04, none of them forced:
   - `cerastes` at `f0ed5525af`, the series. It contains each of the 16 distinct commits that cerastes has ever
     pinned. This was checked over the `third_party/edg` gitlink of every commit reachable from any ref of this
     repository, `refs/tmp/*` included.
   - The fixed-bug branches `0003`, `0004`, `0007` and `0016` (`internal/edg_bugs/`). Before this they were only in
     the local clone.
   - Copies of `0006` and `0020`, the upstreamed fixes whose commits are not on upstream `main` as they stand.
     Upstream PR #321 (`0006`) stays open from the personal fork. Upstream PR #339 (`0020`) is closed.

   The pushes ran no workflow (see item 4).
3. **What stays on the personal fork.** `mborland/compiler`'s `cerastes` branch stays at `f0ed5525af`, frozen. No
   session pushes to it again.
   - Every cerastes commit before this record names the personal fork in `.gitmodules`. A fresh clone of such a
     commit fetches its pin from there, so the branch keeps those commits buildable. A clone that has run
     `git submodule sync` fetches from the organization, which holds the same commits (item 2).
   - `0006` stays there while upstream PR #321 is open.
   - The personal fork's other branches are not cerastes work and do not move: `cir` (0003 item 4), the `fix/*`
     branches, `219`, `boost` and the rest.
4. **The organization fork's `main` is not synced.** It stays at upstream `034385ba0a`. EDG's workflows run on pushes
   to `main`: `build-and-test-ci`, `strict-build-check`, and the documentation and `acknowledg` deploys. Moving that
   `main` to upstream's would start them in the organization. A push to `cerastes` or to a fixed-bug branch starts
   none of them. The session-start merge (0009 item 5) fetches upstream `main` from `edgcpp/compiler` itself, as it
   always has.
5. **The local clone.** Sessions still commit EDG changes in `~/Documents/compiler` (0003 item 6, 0009 item 3).
   - The clone's remote `cerastes-verifier` is the organization's fork. Its `origin` stays the personal fork, which
     holds the owner's other EDG work.
   - The branches `cerastes`, `0003`, `0004`, `0007` and `0016` track `cerastes-verifier`. Each also pushes there
     through `branch.<name>.pushRemote`.
   - The owner pushes: `git -C ~/Documents/compiler push cerastes-verifier cerastes`, and likewise for a new
     fixed-bug branch.
   - In `third_party/edg`, the remote `fork-local` still names this clone. A pin that is not yet pushed is fetched
     through it and reported `NOT YET PUSHED`, as before.
6. **Future work stays in the organization.** New EDG commits for cerastes and new fixed-bug branches
   (`internal/edg_bugs/README.md`) go to the organization's fork only. The owner may open an upstream pull request
   from it. Sessions still never open issues, pull requests or Discussions against `edgcpp/compiler` (0003 item 6).
7. **The guard.** `scripts/edg_tree.py check` (0009 item 4) now requires the organization's URL in `.gitmodules`
   and as `third_party/edg`'s `origin`. The pin must still be contained in `origin/cerastes`, which is now the
   organization's branch, or in `fork-local/cerastes`.
   - A clone made before this record runs `git submodule sync third_party/edg`, then
     `git -C third_party/edg fetch --prune origin`, once.
   - So does every git worktree, since each keeps its own copy of the submodule. So do the box's lanes and their
     seed (`scripts/box_lane.sh`): `ship` sends only the superproject, and each lane keeps its own
     `third_party/edg`.
   - Without the sync, the guard fails on the URL. Without the fetch, `origin/cerastes` is left at the personal
     fork's last state, and the guard would report "pushed" without asking the organization.

## Checks (2026-12-04)

- After the push, each of the seven branches was fetched back from the organization. Each was at the same commit
  as the local clone's branch.
- `gh run list` on the organization's fork showed no run.
- `scripts/edg_tree.py check` passed on a tree whose submodule had been synced to the new URL and fetched from it.
  The pin was reported as pushed, contained in the organization's `cerastes`.
- The harness self-test (`python3 scripts/test_run_tests.py`) and the docs build (`scripts/build_docs.sh`) ran
  after the edit. Their results are in the status entry.
- The full `scripts/check.sh` was not run, by the owner's choice. It runs in M4.5e2's session 4, after Part C's
  commit, on a tree that contains this change.

## Consequences

- Invariant 5 (CLAUDE.md, plan.md §1) names the organization's fork.
- The live text names the organization's fork: `doc/modules/ROOT/pages/dev/edg.adoc`, `tests/README.md`,
  `internal/edg_bugs/README.md`, `.claude/agents/edg-backend.md` and the guard's own messages and comments.
- 0001's pin row, and 0003, 0005 and 0009, carry a line that points here. Their bodies are kept as the history they
  record.
- A clean clone of cerastes `main` needs nothing outside the organization except Silicon (`viperproject`). Old
  commits of cerastes still need the personal fork, which stays public (item 3).
- The personal fork's `cerastes` and the organization's `cerastes` agree at `f0ed5525af` today. From the next EDG
  commit on, only the organization's moves.
