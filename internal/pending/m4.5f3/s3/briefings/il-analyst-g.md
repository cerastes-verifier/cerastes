# il-analyst (a fresh instance), M4.5f3 session 3: Part G's VIR form and lowering (ghost locals, record 0074 items 15, 17, 18)

Read first: `build/m4.5f3/s3/briefings/common.md` (rules for every agent; **your share: 3 verifier runs**); your
predecessors' state files `internal/pending/m4.5f3/s1/state/il-analyst-state.md` and
`internal/pending/m4.5f3/s2/state/il-analyst-state.md`, and `internal/pending/m4.5f3/s2/reports/il-analyst-report-5.md`
(the last state of the lowering); **record 0074** (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items
1 to 6 and 11 (the sequence surface you lowered), **13 to 18 closely** (ghost code: items 15, 17 and 18 are this part);
the plan's §1 and §5 ("Part G"); `internal/pending/m4.5f3/planning/backend.md` §4 and **§7** (the silent traps: S1
`writes_in` treats unknown kinds as an expression statement, S2 `stmt_touches`, S3 the walkers with defaults in
`lower.cpp`, `check.cpp`, `encode.cpp`; E1 to E4); `internal/pending/m4.5f3/planning/cold-read-2.md` should-fix 4 and 6;
S60 (d)'s fixture `tests/viper-smoke/memory/s60_d_lemmas.vpr` (a ghost local of type `Seq[Int]` assigned in a loop and
named in its invariant: the target Viper).

**Your files:** `src/vir`, `src/viper` (you are the one holder of `lower.cpp`), the self-test cases (a new
`src/viper/selftest_cases_*.inc` for Part G, additions only; tell the orchestrator its name: it needs `git add -N`).
Role name `il-analyst`: reports `build/m4.5f3/s3/il-analyst-report-<k>.md`, state `build/m4.5f3/s3/il-analyst-state.md`
(new; start it now). **Format with `scripts/format.sh`** only over your own files (`--check` must pass at the end;
the edg-backend formats its files by hand).

**What Part G builds** (record 0074 items 13 (b), 15, 17; item 18's encoding). A ghost local: `CERASTES_GHOST(T g =
e);` directly in a block of a function's body (loops included), `T` an integer type or a `cerastes_seq(T)`, with an
initializer; a ghost assignment `CERASTES_GHOST(g = e);` to a ghost local. Its initializer and an assigned value are
**annotation expressions with their rows at the statement's line** (as a `check`'s expression is: getter applications
with their held rows (item 17), `_at`/`_take`/`_drop` rows, `conversion` rows, item 6's length rows). It writes the
ghost local and nothing else; **in a loop a ghost assignment is a write of that loop, like a local's** (its value is
havocked at the loop head and the invariant must state it). A ghost local is named only by ghost code and by
annotations (`check`, a loop invariant, later ghost initializers; never by code: the fork's item 14 (iv)). In Viper: a
local and an assignment. A lemma call stays refused (Part L).

## Task 1 (now, no edits to `src/` yet): the VIR form, as a short design note

The tree must not change while Part E's proof runs on a frozen build; the orchestrator tells you when you may edit
`src/` (after Part E's snapshot is cut, within about an hour). Until then, write
`build/m4.5f3/s3/il-analyst/g-vir-form.md`: how a ghost local and a ghost assignment are represented in VIR (reuse of
an existing local declaration and assignment with a flag, or new statement kinds; how the reader hands over an
annotation expression with its rows' position; what `check.cpp` checks: the right-hand side is an annotation
expression of the local's type, the target is a ghost local, a ghost local is never read by code), what the lowering
writes for each (the rows at the statement's line, the Viper local and assignment, the loop's write set), and **every
site of `backend.md` §7's S1 to S3 and E1 to E4 that a ghost statement can reach, each with the branch it gets
(explicit, or an internal error)**. Positive identification throughout: a walker that meets a ghost statement it was
not taught is an internal error, never a default arm. Hand the note back as `il-analyst-report-1.md` (the edg-backend
builds the reader against it; the orchestrator relays questions both ways) and stop.

## Task 2 (when the orchestrator says): build it

The VIR, the checks, the lowering and the emitter as the note says, each step with self-test cases (a must-verify and
a must-fail case for each row: invariant 2); the proofs before Commit 5 (on a frozen build the orchestrator names):
`vprdiff` against the session's base (`build/m4.5f3/s3/base/vpr`: **no existing program's Viper or map changes**;
Part G has no Flips), the VIR self-test against `base/selftest` (only your new cases added), `scripts/format.sh
--check`. A change in any existing program's Viper is a STOP: report it.
