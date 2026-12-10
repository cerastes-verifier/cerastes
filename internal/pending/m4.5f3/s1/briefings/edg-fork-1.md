# edg-fork, M4.5f3 session 1: the probe FP (5 hours): how the fork parses a ghost attribute's argument

You are an edg-backend instance that owns the **EDG fork lane** of this row. Read first:
`build/m4.5f3/s1/briefings/common.md` (rules for every agent; your machine share is **1 verifier run**, and keep
your EDG builds at `-j 6` or below while the session's main bootstrap runs: the workstation has 16 cores and 29 GB
and was OOM-killed once). Then the plan `.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md`: Context, §0 ("The
fork"), §2 items 13, 14 and 18 and the **FP table**, §3 ("The fork lane"), §9. Then
`internal/pending/m4.5f3/planning/edg.md` (the survey of the fork: §§1, 3, 4, 5 and 6; its line numbers are for the
pin `f0ed5525af`), `internal/pending/m4.5f3/planning/cold-read-2.md` (BLOCKING 1 and **should-fix 3 (a) to (j): binding
on the implementation**; should-fix 4 is the cerastes side, later), `internal/pending/m4.5f3/planning/syntax.md` §1
and §3 (what gcc and clang do with the attribute; the macro forms), `internal/upstream/attribute-registration.md` (the
upstream draft D of attribute registration, which this series extends), records 0007 and 0066
(`internal/decisions/`: fork commit rules; the fork in the organization), `CLAUDE.md`'s toolchain section on EDG.

**Files and places you own:** the fork worktree, the cerastes worktree `.claude/worktrees/m4.5f3-edg`, the fork's
tests, `internal/upstream/attribute-registration.md` and `internal/edg_bugs/` (nothing to write there in FP unless a
real upstream bug blocks you), scratch under `build/m4.5f3/s1/edg-fork/`. **No file of this worktree's `src/`,
`tests/`, `scripts/` or `doc/`.** Role name for report and state files: `edg-fork`.

## Setup

- The clone `~/Documents/compiler` stays on the owner's branch `219`, untouched (its checkout is the owner's). Make a
  worktree of the clone at `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork` (outside every
  `build/`). Create the branch `cerastes-ghost` at the pin `f0ed5525af` (it stays there until session 2 builds the
  clean series on it) and do FP's prototype on a branch `cerastes-ghost-fp` from the same commit, checked out in that
  worktree; commit the prototype there in small WIP commits as you go (no Claude attribution trailer; nothing is
  pushed: the owner pushes; never rebase or force-push anything that exists in the clone; **no upstream merge**:
  question 579).
- Build cerastes against the fork only in a second cerastes worktree,
  `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-edg` (`git -C
  /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3 worktree add --detach
  ../m4.5f3-edg fff1fa2f`), its submodules with `--reference` to the main checkout's module stores, then
  `CERASTES_EDG_SRC=<fork worktree> scripts/bootstrap.sh` there (builds in its `build/override/`; decision 0005).
  `CERASTES_EDG_SRC` rewrites that worktree's `build/env.sh`, which is why it is a separate worktree: never run it in
  the main worktree. EDG builds out of tree; never build inside an EDG source tree. Edits to `m4.5f3-edg`'s `src/` (to
  register a probe attribute, say) are probes only, never committed, and reported.

## FP: what to establish (the plan's FP table; time box 5 hours from your start; report by then whatever the state)

Item 14's front-end behaviour, prototyped far enough to choose the approach: a registered attribute may declare that
its argument is a declaration or a statement; the front end then (i) accepts as the argument only a simple
declaration of variables, an expression, or a function definition (anything else is an error); (ii) parses it once,
in the scope where the attribute stands (an attribute-declaration at file or namespace scope, C23's and C++'s, and a
null statement in a block; nowhere else); (iii) records what it declares as the ordinary function, variable or
statement it is, marked **spec-only** with the attribute's namespace and name, at the tokens' own positions; (iv)
makes any use of a spec-only entity's name outside spec-only code and registered attributes' arguments an error, in
every context (unevaluated and constant ones included); (v) rejects it inside a template and at member scope; (vi)
leaves spec-only entities out of EDG's own code generators.

Try the two parsing approaches of the table, cheapest first:
1. the argument's tokens kept (the token cache, `a_token_cache`, not strings: should-fix 3 (a)) and scanned once as
   an ordinary declaration or statement when the attribute is applied (should-fix 3 (b), (c): parse once, never in
   lookahead; inject the terminator as `scan_top_level_generated_code` does);
2. parsed in place from the attribute's argument hook (the condition-declaration entry point; the statement parser).

And the IL question (should-fix 3 (j)): **spec-only as the registered attribute kept on the entity or statement (no IL
layout change)** if that suffices for (iii) and (iv); else a new IL bit, printed by `il_display` only when set.

**The three results each approach must show, in C23 and in C++20** (programs and outputs under
`build/m4.5f3/s1/edg-fork/fp/`): (1) a **lemma** definition with its own contract attributes
(`[[cerastes::requires(...)]]`-style, as `include/cerastes.h`'s macros expand) inside the attribute at file scope
parses, and so does a ghost **local** declaration with an initializer inside the attribute on a null statement in a
block (`syntax.md` §3's `ghost_final.c` shapes, the macros `CERASTES_LEMMA(G)` and `CERASTES_GHOST(G);` written out
or drafted); (2) `--il_display` shows the entity or statement with **its tokens' own positions** and the spec-only
mark; (3) **a `sizeof` of a ghost name in code is an error.** Also note what (i), (iv) (`_Generic`, an array bound, a
`case`, a default argument, overload resolution, a macro), (v) and (vi) would take, without building them all.

Outcomes: approach 1 or 2 shows the three results → report which, with its cost (files, functions, rough lines) and
the risks you saw (error recovery, should-fix 3 (d); the C23 file-scope `[[…]];` warning, (h)); neither in the time
box → report that (the plan's stop: the orchestrator asks the owner). Report as `edg-fork-report-1.md`: the outcome
row first, then the evidence (commands, outputs, the WIP commits' hashes on `cerastes-ghost-fp`), the IL choice, and a
draft of session 2's commit series (item 14's commits, each failing on its parent and passing on itself, with tests
in C23 and C++20 under an `edg::` test attribute: should-fix 3 (g), (i)).

Not in session 1: the clean series on `cerastes-ghost`, the box suites, the merge into the fork's `cerastes`, Audit F.
