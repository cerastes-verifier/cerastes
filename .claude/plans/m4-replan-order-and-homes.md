# Re-plan of M4 (2026-12-01): the order of what is left, a home for everything deferred to M4.5e2, and a rule against depth

This is a planning session. It changes no `src/`, no test and no script, and runs nothing on the box. After
approval it is saved as `.claude/plans/m4-replan-order-and-homes.md` and the documents in section 7 are
edited to match.

## Context

The owner asked on 2026-12-01 whether to re-evaluate before more of M4.5e1e2 is built ("we are too many
substeps deep right now"). Three read-only surveys measured the position (appendices A to C):

- **M4.5e1 was planned as 5 sub-sessions and has taken 10 execution sessions and 8 plannings**, about 97
  hours, 196 questions and 43 audit reads. M4.5e1e2 alone took 5 sessions and about 14,000 `src/` lines
  against an estimate of 4,700 to 8,450, and its approved plan expects 5 more.
- **Nothing that remains in M4 needs what those 5 sessions would build.** No acceptance item and no stated
  input of M4.5f1, f2, f3, M4.6 or M4.7 needs three dimensions in static storage, a matrix of structures or
  a quantifier over a structure member. I searched all 14 candidate sources of the owed VeriFast ports in
  `~/Documents/verifast` (appendix D): none declares a multi-dimensional array or an array of structures,
  none uses `forall`, none calls `malloc` with a product. I read `strlen.c`, `memcpy.c` and `memcmp.c` in
  full (index loops over `char`) and the first 60 lines of `sum.c`, `popn.c` and `sum_full.c` (linked lists
  under recursive predicates).
- **M4.5e2 had become the place everything is deferred to.** About 60 forms are deferred to it, held by 306
  pin rows. Only 9 of those rows test pointer arithmetic; 215 test array-shape positions.
- **Sessions that are unblocked today:** M4.5e2, M4.5f1, M4.7 and M4.5e1f.

The outcome wanted: pointer arithmetic and predicates start now rather than five sessions from now, every
deferred form has a named home, and the plan has a rule that stops a row from growing this deep again.

## 1. Decisions

**The owner's, in this session's question dialog (each was the recommended option):**

1. **Parts G and M** (the rest of three dimensions; a matrix of structures) stay in M4 and are built after
   the critical path, before M4.8, which names them as a need.
2. **Part F** (`forall` and `pure` applications over members of an array element) is built after the
   critical path, first of the breadth sessions, ahead of Parts G and M.
3. **The tail** (the forms deferred to M4.5e2 that are not pointer arithmetic) becomes M8 entries unless
   needed. A session's planning pulls one back only when a port, vlibc or M4's acceptance needs it.

**The planner's defaults, for review at approval** (each is logged as a question in handoff §8):

4. **Order on the critical path:** pointer arithmetic before predicates. M4.6 needs both; M4.5e2 is what
   the current rejections are worded against, and its evidence is in the tree.
5. **No refactor of the lowering now** (section 4).
6. **Record 0065 is written at M4.5e2's own planning, not here** (section 5).
7. **No mass re-pointing of diagnostics.** 107 message strings in `src/` and 88 pin files name M4.5e2. The
   table in section 3 goes into `plan.md` as the authority; a session re-points the texts it touches, under
   the standing pre-approval for messages and `Pins:` comments. Re-pointing all of them at once would edit
   `encode.cpp` and `check.cpp` for no change in behaviour and would need an audit read.
8. **Flat names** for the moved work: M4.5e3 and M4.5e4 (both unused today), M4.5e5 held for section 2's
   seam, and S10 for the security evaluation. Existing names (M4.5e2, f1 to f3, e1f, S9, M4.6 to M4.8)
   stay, because pins and records name them.
9. **The security evaluation** the owner added to M4's acceptance on 11-27 has no owning session today. It
   becomes S10, a session of its own before M4.8 closes; M4.8 takes its fixes.

## 2. The order of what is left in M4

Estimates are in execution sessions of up to twelve hours. This plan family has run 1.5 to 3 times over its
estimates, so the figure in brackets is the likely one. **Each of rows 2 to 9 also needs a planning session
first** (so far 8 plannings for 10 executions, one to four hours each); they are not counted in the column.

| # | Session | Scope | Needs | Estimate (likely) |
|---|---|---|---|---|
| 1 | **M4.5e1e2, Part W** (the last session under that name) | the type witness of question 405 and the lint's mutation tools, from the approved plan as amended (section 8). M4.5e1e2 then closes with a Done row; of M4.5e1 only e1f remains | nothing | about 8 hours |
| 2 | **M4.5e2 Pointer arithmetic and heap arrays** | section 3, themes (a) and (b) and the pointer-shaped rows of (c) and (d); the array insertion sort port; the tutorial's in-place loop | its planning (record 0065) | 2 (3 to 4); **not surveyed, a guess** |
| 3 | **M4.5f1 Predicates** | as `plan.md` has it; port `cell.c` | done sessions only | 1 (2) |
| 4 | **M4.5f2 Recursive predicates** | the linked list (an acceptance item); ports `stack.c`, `sum.c`, `popn.c` | f1 | 1 (2) |
| 5 | **M4.5f3 Lemmas and ghost sequences** | ports `reverse.c`, `sum_full.c`, `push_all.c` | f2 | 1 (2) |
| 6 | **M4.6 Chars and strings** | ports `strlen.c`, `memcpy.c`, `memcmp.c` | e2, f3 | 1 (2) |
| 7 | **M4.7 Function pointers** | ports `byref.c`, `functions.c` | done sessions only | 1 |
| 8 | **M4.5e3 Quantifiers over structure members** | Part F: record 0064 item 14 as written (F1a, F1b, F2, F3). Re-surveyed at its planning | M4.5e1e2 | 2 (3) |
| 9 | **M4.5e4 Array shapes** | Part G (three dimensions under a range over structures, in static storage, as members) and Part M (a matrix of structures in every storage). Its planning decides section 4's question | M4.5e1e2 | 3 (4 to 6) |
| 10 | **S10 Security evaluation** | a Claude Mythos 5.2 agent over the whole application, the pointer analysis first | rows 1 to 9 | 1 |
| 11 | **M4.8 C parity close-out** | as `plan.md` has it, with S10's fixes | rows 1 to 10, e1f, S9 | 1 (2) |

**Any time, blocking nothing:** M4.5e1f (range call rows; before M4.6 if a port meets question 238), S9
(the lint session; it needs Part W's tools, not the rest of M4.5e1e2), the vlibc shim session, the EDG box
session, the claims audit.

**M4.5e2's seam, named now.** Row 2 holds 23 forms and has never been surveyed. If its planning sizes it
above two sessions, it is cut along one line and nowhere else: theme (b), heap arrays, with the
`offset_of == 0` backstops that heap blocks of n slots break, becomes the flat sibling row **M4.5e5 Heap
arrays**, directly after M4.5e2. M4.6's ports do not need it (no owed port calls `malloc` with a product).
There is no "M4.5e2b".

**What the re-order does and does not do.** It does not shrink the work that stays in M4: rows 8 and 9 are
the same five sessions, later. What leaves M4 is the tail (decision 3), which I estimated at 5 to 8 sessions
if built. What changes now is that the critical path (rows 2 to 7) starts after one short session and one
planning, instead of after five long sessions, and that rows 8 and 9 are planned with pointer arithmetic and
predicates already in the tree.

**Protection.** Rows 8 and 9 are the owner's (asked for on 11-27, and Part F has moved through five
sessions). M4.8's "Needs" names them, so M4 cannot close without them unless the owner says so.

## 3. A home for every form deferred to M4.5e2

This table goes into `plan.md`. "Rows" are `expect:` rows in pins that name M4.5e2 (306 in all, in 88
files; appendix C has the files and the `src/` lines). Counts were made by a survey and not re-counted by
me. All are fail closed today except the three marked. **"M8" means an M8 entry now; a later planning pulls
a form back only by the owner's test: a port, vlibc or M4's acceptance needs it.**

| Theme | Forms | Rows | Home | Reason |
|---|---|---|---|---|
| **(a) Pointer arithmetic proper**: `p + i`, `p - i`, `p - q`, `<` on pointers, `p++` and `p += i` (rejected today with texts that name no session, one of them misleading), an address with an offset as a global initializer, a bounds row for `*p` one past the end (question 229), the C test for `free(p + 1)` | 7 | 9 | **M4.5e2** | the row's subject; M4.6 needs it |
| **(b) Heap arrays**: `malloc(n * sizeof(T))`, `calloc(n, sizeof(T))` with the quantified zero line that lifts the cap of 24 values (question 354), `realloc` (question 120), contracts for vlibc's sized and aligned forms, `owning(n)` beyond parameters, `owns_block` of an element | 7 | 12 | **M4.5e2** (M4.5e5 across the seam) | basic C that VeriFast verifies; vlibc's `calloc` and `realloc` contracts (record 0050 item 6) |
| **(c) Atoms, pointer-shaped**: an atom on one element (`owns(p[i])`, question 236), an element's address in a contract (`&p[e]`, `p + i`), a range atom written in a loop invariant with the loop that assigns its range parameter (question 237, **a false alarm today**), the explicit permission row for `&p[n]` passed on or returned (question 343, **an internal error today**) | 4 | about 9 | **M4.5e2** | a pointer that moves cannot be specified without an atom at an offset |
| **(c) Atoms, the rest**: a range whose base is `result`, a global, a member or a loaded pointer; a count or a guard that reads memory; a partnerless or re-counted `ensures` range; written `reads` atoms and memory-reading guards on written atoms (question 355); a place through a pointer read from an element | 10 | about 14 | **M8** | no port uses one. One candidate need, named now: a range based at `result`, for a vlibc function that returns an allocated array. M4.5e2's planning searches vlibc's sources and pulls that form only if it finds one |
| **(d) Quantifiers, pointer-shaped**: `cerastes_old` in loop invariants (question 260: designed in record 0061 item 12, with fixtures); the base forms `&a[1]` and `p + 1` | 2 | about 9 | **M4.5e2** | the insertion sort port and the tutorial's in-place loop need the first; the second is pointer arithmetic |
| **(d) Quantifiers, of Part F's family**: under a binder a second index, a row, a member array of structures as the argument; a global or a member named inside the quantifier's function | 2 | few | **M8** | the owner declined them for Part F (question 412); no port uses a quantifier |
| **(d) Quantifiers, the rest**: index forms other than `i ± c`; memory-reading arguments; the multi-class forms (questions 253, 255, 261); question 259's narrowings; a `forall` naming a function with a contract, calls under a binder (questions 265, 266); `old` of an application; applications in guards, counts and indexes | 15 | about 38 | **M8** | no port uses a quantifier; the acceptance list's sum and max are built |
| **(d) Question 287**: a `must_init` filler whose invariant applies a function over the unfilled part (**an internal error today**) | 1 | 0 | **M4.8** | M4.8 takes the internal errors |
| **(e) Array shapes**: question 348's positions for a structure whose array member holds structures or arrays (143 rows); an element structure holding a structure with an array member (382; 31 rows); an atom under a guard on a structure with a matrix member (384; 34 rows); 383, 377, 381 with 346, 396 with 410, 419 | 9 | 215 | **M8** | no port declares an array of structures or a multi-dimensional array |
| **(e) Question 397**: a guarded range atom at three dimensions | 1 | 2 | **M4.5e4** | its measurement is already in Part G1's approved table |
| **(f) Obligations**: the `offset_of == 0` backstops re-argued (with heap arrays, across the seam); the insertion sort port; the tutorial's pointer-arithmetic section | 3 | none | **M4.5e2** | they are the row's own |

A diagnostic or a pin comment that still says "M4.5e2" for a form this table sends elsewhere is stale by
this table, and the session that next touches it re-points it.

## 4. The generalization question: not now

The hypothesis I gave the owner was that one path-driven walker in the lowering could replace the leaf type
per shape, so that new shapes become instances rather than sessions. The survey (appendix B) says it is not
a one-session step:

- **The per-shape code is wider than the lowering.** `lower.cpp` has about 49 per-shape sites in about 65
  functions, not 20. Over the five M4.5e1e2 sessions `lower.cpp` took about 39% of the growth in lowering,
  encoder and lint together. The encoder's gates per position, `check.cpp`'s predicates per shape and the
  lint's readers per shape and storage are the rest, and a lowering refactor leaves them as they are.
- **The general types exist but the lowering does not use them.** `vir.h` has `LeafPath` and `value_cells`;
  `lower.cpp` carries depth as the fields `cells` and `cells2`, which cannot express a matrix of structures
  at all (the survey inferred this from `deep_slot`; it matches the approved plan's "new leaf type" for
  Part M).
- **A byte-identical refactor is hard to prove.** Binder names, clause packing and temporary names depend on
  the site and on traversal order, and the lint pins those texts. The separate leaf types are also
  deliberate: a site that was never taught a shape fails closed.

**Decision:** no shapes are added and nothing is refactored before the critical path is done. M4.5e4's
planning decides, with a measurement, between one more leaf type and building the new shapes on `LeafPath`
beside the existing code.

## 5. M4.5e2: what "design it now" becomes

I had recommended writing M4.5e2's decision record in this session. The survey changes that:

- **The core semantics are already decided**, in record 0028 items 2 and 3 (M4.5a): `p ± i` is
  `loc(block_of(p), offset_of(p) ± i)` after null, liveness and bounds checks; `p - q` and the relational
  operators need one block, else `pointer-comparison`. Hand-written fixtures already pass for them
  (appendix C). In code, `p + i` has the shape `&p[i]` already has.
- **What is undecided needs a survey of the lowering and spike tables**, which a docs-only session cannot
  produce responsibly: heap blocks of n slots (`len(b) == 1` is written into `owns_block`, the free rows,
  the typed views and a lint rule); an owner that holds an interior pointer (the `offset_of == 0`
  backstops); what `realloc` says about contents; the bounds row for `*p`; question 343's row, which changes
  the Viper of existing programs and so needs the owner.

So **record 0065 is written by M4.5e2's planning session**, which is the session after Part W. This session
writes its starting brief into handoff §4.2 from appendix C: the scope of section 3, the nine facts of the
current model that pointer arithmetic invalidates or must re-argue, the fixtures and probes already in the
tree, the undecided points above, and where the port sources are. What the deferred forms lacked was a
home, and section 3 gives them one.

## 6. A rule against depth (added to `plan.md`, "Session protocol")

1. **New names stop at three levels** (`M4.5e2`). A row that needs more sessions runs "session 2 of the same
   plan" under the same name; it does not get a new letter. Work that is cut from a row gets a flat sibling
   row or an M8 entry at once, with its reason. Existing names keep their form (M4.5e1f).
2. **A form is deferred only to a row whose scope sentence covers it, or to M8 with a reason.** The
   deferring session adds it to that row's list in `plan.md`. A row that has taken in more than ten forms
   since it was last planned is planned again before it runs, and that planning may cut it only into flat
   sibling rows. (M4.5e2 took in about 60; this session is that planning, and section 2 names its seam.)
3. **An overrun is reported, not discovered.** Each status entry states the sessions used against the
   sessions planned for its row. At twice the plan, the next step is a question to the owner whether to
   continue, re-order or cut.
4. **Each part of a plan names what needs it**: an acceptance item, a port, a later session or the owner's
   word. A part that names none is scheduled after the critical path unless the owner says otherwise.

## 7. What this session changes after approval (documents only)

1. **This plan**, saved as `.claude/plans/m4-replan-order-and-homes.md`, with its appendices.
2. **`plan.md`**: the M4.5 paragraph cut to what is live (its history is `git show 840576e6:plan.md`); the
   session tables in section 2's order with the new rows M4.5e3, M4.5e4 and S10 and the seam; M4.5e2's row
   rewritten to section 3's scope; S9's "Needs" restated as Part W; M4.8's "Needs" restated by name;
   section 3's table; an M8 entry for the tail that points at that table; the security evaluation's row
   named in M4's acceptance; section 6's rule in "Session protocol".
3. **`.claude/plans/m4-5e1e2f-arrays-of-structures.md`** (the approved plan; the orchestrator ranks it above
   the handoff, so it must say this itself): a dated amendment at its head, and an edit of every passage
   that names Part G, M or F as work of this plan, found by search and read in place (the ensemble, the
   budget, Step 0, the record amendments, the parts, the order and split table, the list of what is not
   cut, the Flips, the docs, the acceptance, the briefings, the inputs). Only Step 0 and Part W run from
   it. Its material on Parts G, M and F stays as survey material for M4.5e4 and M4.5e3, marked "re-survey
   before use".
4. **`internal/handoff.md`**: §1 and §2 for the Part W session; §3's M4.5e2 blocks re-homed by section 3's
   table (moved, not rewritten; nothing else in §3 is touched); §4.2 in the new order with M4.5e2's
   starting brief; §8 with the owner's three answers and the defaults of section 1 as numbered questions
   from 420, each saying first whether it is fail closed or unsound.
5. **`internal/status.md`**: this session's entry, and the first step of the next session.
6. **`internal/pending/m4-replan/`**: the appendices of this plan as files, so that the next plannings find
   them without this plan (the port inventory of M4.5a was lost for want of this).
7. **Record 0064**: three lines in its status header saying that item 13's unbuilt parts and question 363
   are M4.5e4's and item 14 is M4.5e3's. No item is changed.
8. **Memory**: one new feedback note (critical path first; the overrun tripwire of section 6).
9. **One local commit**, no push, no Claude trailer.

Not changed: `src/`, `tests/`, `scripts/`, `doc/` (the user pages name no session; checked by search).

## 8. The next session: Part W

- **Start:** `claude --agent orchestrator --model opus --effort xhigh`, first message `M4.5e1e2, Part W
  (.claude/plans/m4-5e1e2f-arrays-of-structures.md)`. The branch and worktree `m4.5e1e2f` exist already.
- **Scope:** the approved plan's Step 0 and Part W, with audit round LW, its Commit 1 and the close-out.
  Step 0's item 3 keeps the rejection baseline (`rejections.py`) and drops the pin rows of the G, M and F
  flips and the `owning(n)` measurement for Part G1's table; item 6 writes the record's amendment for
  Part W only. After sub-step W3 the il-analyst stands by for the audit's fixes instead of starting G1.
- **At its close:** `plan.md`'s Done row for M4.5e1e2; record 0064 accepted for the items built; the
  handoff says a planning session for M4.5e2 is next.
- **Expected length:** Step 0 one hour, Part W three and a half, the close-out three.

## 9. Verification

This session's changes are documents, so the check is consistency:

- `git diff --stat` shows only `plan.md`, `internal/` and `.claude/`.
- A search of `plan.md`, the handoff's §1, §2 and §4, and the amended plan finds no remaining statement
  that five sessions of M4.5e1e2 are next, that Part G follows Part W, or that S9 waits for all of
  M4.5e1e2.
- Every row of section 3's table appears in `plan.md` with the same home, and every moved handoff note is
  present under its new heading (line counts of the moved blocks before and after).
- Reading the amended approved plan from its head as the orchestrator would: it must reach Step 0, Part W
  and the close-out, and nothing else.
- No full check is run: the tree's `src/`, `tests/` and `scripts/` are those of `8bcf06d7`, the commit the
  last full check passed on.

## What the session did after approval (2026-12-01; documents only, nothing built or run)

The owner approved this plan as written. Section 7's nine items were done in one local commit, with these
differences from the text above:

- **Item 4, the handoff's notes: marked in place, not moved** (handoff §8, question 428). Several bullets of
  §3 hold forms with different homes in one sentence, so moving them would have meant rewording them. Each
  note that names M4.5e2 carries a marker "[Re-plan of 2026-12-01: …]" with the home of each of its forms.
- **Item 3, the approved plan:** a block at its head, which holds where the text below it differs, and 30
  passages marked "the amendment of 2026-12-01". The questions its session logs are numbered from 429, since
  420 to 428 are this re-plan's.
- **The branch and worktree `m4.5e1e2f`** were fast-forwarded to the commit, so that the worktree holds the
  amended plan.

Section 9's checks, as run: the changed files are `plan.md`, `internal/` and `.claude/` only; a search of
`plan.md`, the handoff's head, §1, §2 and §4 and the amended plan's head found no statement that five
sessions are next, that the session's first message is "what is left", or that S9 waits for all of
M4.5e1e2; the table of homes has the same eleven rows in `plan.md` and in section 3; the amended plan read
from its head reaches Step 0, Part W and the close-out. Not checked: the surveys' counts, which appendices A
to C give as the surveys reported them.

---

# Appendices: the survey facts (tree at `840576e6`, whose `src/` is `8bcf06d7`'s)

**What I checked myself:** record 0028 items 2 and 3; that the approved plan's Part F rows, its section 5.4
and its Flips name no Part G or Part M machinery; the port sources (appendix D); that M4.5e3, M4.5e4 and
M4.5e5 are unused as names; that the security evaluation paragraph is the owner's commit `90d45d6b`; that
`doc/modules` names no session. **Everything else below is a survey's reading, not re-checked,** and
"inferred" marks what a survey itself did not read directly.

## A. The session ledger

| Session | Date | Hours | `src/` lines | Audit reads | Questions | Closed |
|---|---|---|---|---|---|---|
| e1a | 11-11 | about 6.2 (inferred) | +1,943 −93 | 4 | 234–235 | full plan |
| e1b | 11-11/12 | about 7 before the box run | +2,754 −155 | 4 | 236–246 | full plan |
| e1c | 11-23/24 | 8 h 40 | +3,514 −294 | 4 | 247–263 | one cut (question 260) |
| e1d | 11-24/25 | 10 to 11.5 | +3,654 −195 | 5 | 264–289 | no cut |
| e1e1 | 11-25 | 7 h 40 | +4,944 −439 | 4 | 301–309 | no cut |
| e1e2, first | 11-25 | 9 h 50 | +2,387 −306 | 3 | 320–330 | split (Parts A, B of six) |
| continuation 1 | 11-26 | 8 h 50 | +3,142 −1,539 | 4 | 338–347 | split after C2 |
| continuation 2 | 11-26 | 7 h 10 | +2,051 −184 | 3 | 348–357 | split after D (2,051 lines against 800–1,500) |
| continuation 3 | 11-26/27 | about 21 | +5,141 −692 | 6 | 358–394 | closed inside Part E (more than 3 times its upper size) |
| continuation 4 | 12-01 | 10 h 02 | +1,271 −211; lint +687 | 6 | 395–406 | closed inside three dimensions |

Plannings: M4.5e1 (11-11), e1b, e1c, e1d, e1e, e1e2 (11-25), the continuation (11-26), what is left (12-01).
Totals for M4.5e1: about 97 hours of execution, `src/` about +30,800 −4,100, questions 224 to 419, 43 audit
reads, about 1,938 test files; the suite went from 13,428 to 18,557 passed. Over that period `lower.cpp`
grew from 18,728 to 30,601 lines, `encode.cpp` from 19,913 to 30,196, `lint_viper.py` from 3,443 to 11,756.
The full check on the box: 73 minutes at M4.5d2b2d, 74 minutes now (about 100 under the 24-job cap).

**Growth per session, net lines:**

| Session | `lower.cpp` | `encode.cpp` | `lint_viper.py` | `check.cpp` | `test_lint_viper.py` |
|---|---|---|---|---|---|
| e1a | +565 | +811 | +424 | +186 | +621 |
| e1b | +1,186 | +1,069 | +283 | +188 | +481 |
| e1c | +1,196 | +1,193 | +905 | +625 | +721 |
| e1d | +1,594 | +1,024 | +994 | +430 | +1,316 |
| e1e1 | +1,624 | +2,145 | +670 | +481 | +1,173 |
| e1e2 first (A, B) | +560 | +622 | +193 | +197 | +419 |
| continuation 1 (R, C1, C2) | +1,219 | +929 | +825 | +240 | +1,110 |
| continuation 2 (D) | +1,532 | +176 | +955 | +159 | +1,106 |
| continuation 3 (E, two dimensions) | +1,597 | +2,183 | +2,418 | +330 | +3,598 |
| continuation 4 (three dimensions) | +800 | +131 | +646 | +129 | +1,493 |

**Acceptance items today:** swap, the struct field update, array max, the exact sum and the aliasing traps
have tests (`tests/memory/verifast/swap.c`, `doc/…/tutorial/structures_point.c`, `arrays_max.c`,
`arrays_sum.c`, `tests/memory/negative/swap_vf_alias.c`). Missing: the linked list (M4.5f2);
`internal/differential.md` (it does not exist; M4.8); the mutation run (M4.8); an owner for the security
evaluation (S10 by this plan). No test asserts a message's text, so "self-framing diagnostics in source
terms" is checked by reading in M4.8. Fourteen C ports exist in `tests/memory/verifast/`.

## B. The per-shape code (for M4.5e4's planning)

**Vocabulary.** General, in `vir.h`: `ValueStep` (221–232; `elem_array` is the member-0 hop into a row's
block), `StructLeaf` (241–271), `LeafStep` and `LeafPath` (289–317; **no row-block flag**), `ValueCell` and
`value_cells` (326–338), `RowBase` (1392–1408). `lower.cpp` never calls `object_leaf_paths`, `value_cells`
or `type_index_depth`; its only general consumers are `leaf_place` (3696), `value_suffix` (98–111) and
`param_vars`/`result_vars` (27905, 27924). Its own types: `ArrLeaf` (1066), `ArrayAlloc` (1076), `ElemLeaf`
(2878), `MatLeaf` (3005; "a type of its own, never an ElemLeaf", the poison rule at 3002–3004), `ElemMat`
and `ElemEntry` (3073–3084), `RLeaf` (3180), `RangeLeaf` (10227), `ArrayPlace` (19944–19974), `RangePlace`
(20072–20097), `Acc::Atom` with `leaf_cells` and `leaf_cells2` (12265–12281). `cells2` occurs 53 times.
`check.cpp` has one predicate per shape and position (569–719) and calls `object_leaf_paths` once (1650).
`encode.cpp`: `DepthSite` (649), `kMaxIndexDepth = 3` (10502), the switches `kOpenDepth3*` and
`kOpenValueDepth2` (10515–10521), parallel functions per shape for initializers (2820, 3075, 3250, 3376),
global initial values (11158–11635) and decays (2203–2327).

**Slots are nested blocks**, not flattened offsets: a row cell is `loc(member(loc(block_of(b),k),0),j)`
(2970–2974), a matrix cell `loc(member(loc(member(loc(B,k),0),j),0),l)` (3022–3032). `deep_slot` (3029)
fixes the step order Index, Member*, Index, Member 0, Index; a matrix of structures needs Index, Member 0,
Index, Member*, which `(leaf, cells, cells2)` cannot say (inferred).

**Sites in `lower.cpp` by role** (about 49, in about 65 functions; about 40 branch on the shape):

| Role | Sites | Functions and lines |
|---|---|---|
| Allocation, initialization | 7 | `array_alloc_method` 1536–1681, `agg_array_alloc_method` 1152–1313, `row_array_alloc_method` 1320–1412, `mat_array_alloc_method` 1419–1529, `alloc_struct_method` 1686–1844, `alloc_struct_site` 3520, `array_alloc_site` 3569; the suffixes at 3250, 2991, 3056 |
| Scope exit | 2 | `array_scope_exit` 5807–5917 (four branches), `scope_exit` 5918–6037 |
| `program_start`, globals | 8 | `program_start_method` 1849–1998, `array_global_start_rows` 2004, `array_leaf_start_rows` 2024, `agg_array_start_rows` 2055–2185, `matrix_start_rows` 2192–2277, `array_start_rows` 2279–2341, `global_facts` 10901, `prologue` 27547 |
| Loops, invariants | 9 | `loop()`'s array-place block 22776–23007 (nine branches), `range_places` 20269–20409, the `ap_*` accessors 19978–20049, the `rp_*` accessors 20101–20250, `array_place_hit` 6510, `inv_row_elem` 6239–6397, `inv_member_elem` 6403, `split_candidates` 17974, `loop_places` 21232 |
| Contract atoms | 10 | `range_atom_value` 10203–10360, `site_fields` 9465, `memory_fields` 12466, `overlap_pairs` 9549, `part_leaves` 9600/9618, `arr_disjoint` 9626, `arr_quant` 9436, `contract_read` 11817, the row-key family 7624–7907, `elem_addr` 13924 |
| Calls, returns, sequencing | 5 | `call_atoms` 14451–15417, `call` 15418, `atom_returns` 18406, `range_returns` 19096, the pairwise family 12768–12977. The length facts by shape are written three times (10269–10302, 15130–15160, 19240–19262) |
| Copies, values | 5 | `leaf_place` 3696, `value_suffix`, `param_vars`/`result_vars`, `struct_lens` 3880, `array_copy_stmt` 7282 |
| `f__wf` | 3 | `wf_keep_facts` 29485, `apply_frame` 28580, `wf_method` 30304 |

**Rejection sites a new shape lifts.** `encode.cpp`: 588–594 and 712–739 (a matrix of structures, question
363; text at 10625–10628), 595–603 and 742–782 (depth; text at 10548–10562), 1098, 17937, 29396 (static,
literal, member positions), 1801–1832 (a range over structures), 512–516, 18227, 22941 (value depth),
17640, 22946 (question 396), 15661–15690 (question 397). `check.cpp`: 660, 664, 728, 1719, 2051,
3183–3184, 3705–3712, 4847, 5044–5046.

**The lint** reads only the Viper text and the map; its tables are keyed by member-index path
(`struct_array_counts` 1407, `scalar_array_members` 1435–1464, `element_array_members` 7195,
`matrix_member_shapes` 5970), and two types are separated by re-running per allocation table (11053–11193).
About 76 functions and 2,900 lines (25%) are shape-named; `parse_index_receiver` (5750–5790) is already
path-general but capped at three binders.

**Obstacles to a behaviour-neutral refactor:** (1) no usable path type (above); (2) emission depends on the
shape of built terms (`elem_slot` 7851, `off_of` 5710, `arr_quant` 9436); (3) binder names and clause
packing differ by site (1199–1225 against 1744–1801 and `length_binder` 3863) and the lint pins them (5630,
5070); (4) the poison types and about 28 shape-worded internal errors are deliberate; (5) names depend on
traversal order (`kl_…_e<i>` from `arrays.size()`, 22809, 22906). **Largely repetition, so absorbable:**
the clause lambda copied four times (1163, 1334, 1434, 1555), the four scope-exit branches, the three loops
of `range_places`, the nine `ArrayPlace` constructors, the `cells`/`cells2` ladders in about 12 helpers.
**Tools:** `regen_vpr.py` with `vprdiff.py` prove byte identity for verified and error tests; rejection
tests, the VIR self-tests and the other platform's tests are outside that pair.

## C. The M4.5e2 inventory and what it builds on (for M4.5e2's planning)

**Where pointer arithmetic is rejected today.** `encode.cpp`: `describe_operation` 177–182 (`p ± i`, `p -
q`), 12608–12611 (ordering), 24053–24056 (`p++`, no session named), 24083–24086 (`p += i` reaches "a
compound assignment to a bool", inferred), 10002–10044 (global initializers), 18782 (contracts).
`check.cpp`: 4704–4711, and the integer-only rules 5646–5700. IL nodes: `eok_padd`, `eok_psubtract`,
`eok_pdiff`, `eok_padd_assign`, `eok_psubtract_assign`, the relational kinds on pointers, the four
increment kinds, folded `ck_address` constants with `ptr_offset`. **No probe has measured the compound
assignments or a pointer `++`.**

**Pins and `src/` lines per theme** (rows are section 3's):

- **(a)** `array_reject_pointer_arith.c`, `reject_struct_member_arith.c`, `global_address_arith_cpp.cpp`,
  `global_array_reject_expressions.c` L37; global initializers at `encode.cpp` 10009, 10032, 10043;
  `array_one_past_read.c` (question 229); fixture `e2_double_free_fail.vpr` for `free(p + 1)`.
- **(b)** `reject_malloc_size_{array,variable,zero,wrong_constant}.c`, `reject_calloc_size_count.c`,
  `reject_realloc.c`, `tests/vlibc/negative/reject_vlibc_realloc.c`,
  `struct_array_heap_calloc_over_cap.c`; `encode.cpp` 20821, 20848, 20871 (sizes), 5758, 17005, 29269
  (`owning(n)`), 21116, 21204 (`owns_block`).
- **(c), pointer-shaped** `encode.cpp` 13535, 13605, 13950 (an atom on one element), 18782, 12936 and
  `check.cpp` 4710 (an element's address), 13738 and `check.cpp` 4285 (a range in a loop invariant);
  `range_loop_pin_assigned_param.c` (the false alarm); question 343 has no pin (the harness cannot pin an
  exit 3; record 0064 lines 639–660).
- **(c), the rest** `encode.cpp` 13792, 13807, 2211, 2266, 2303 and `check.cpp` 2026, 2039 (range bases),
  13864 (count), 15906 (guard), 15809, 15814 and `check.cpp` 1847 (`ensures` ranges), 13982, 13996, 14115
  and `check.cpp` 2511, 4392, 4425 (written atoms), 12899 (a place through an element's pointer);
  `struct_array_reject_written_atoms.c`, `range_reject_guard_reads_memory.c`.
- **(d)** `old_loop_invariant_reject_{cell,elem,scalar}.c` (question 260; handoff 550–603 has the design
  notes and the tutorial example); `encode.cpp` 1740, 2155, 14551, 14552, 15292, 12920, 15359, 15425,
  15436, 15448, 15017, 14567, 14845, 8065, 8074, 8107, 8136, 8217, 8232, 8234, 7274, 1547, 2030, 2311;
  `check.cpp` 2845–2889, 3046, 3107, 3118, 5900, 5905, 5959; `forall_one_term_*` (question 253),
  `forall_reject_e_call.c`, `forall_reject_e_global.c`.
- **(e)** question 348: `struct_array_reject_aggregate_{members,owners}.c`,
  `matrix_member{,_nested}_reject_{positions,route7}.c`,
  `array_rows_struct_elem_member_reject_{positions,route7}.c` (143 rows; `encode.cpp` 20857, 21009, 21092,
  21186, 29302, 29351, 29526, 4977, 5781, 12868, 13970, 14004, 15848, 16963; the 14 lowering sites to
  re-derive are at handoff 113–117); 382 at `encode.cpp` 1812, 1835, 10427; 384 at 15691; 383 at 5567;
  381 at 1687; 396 in `matrix_depth3_member_whole_values_reject.c`; 397 in
  `array_rows_param_depth3_reject_forms.c` (15690).

**Nine facts of the current model that M4.5e2 invalidates or must re-argue:**

1. Every heap block has one slot: `len(b) == 1` is in `owns_block` and the free rows (record 0047 items 4
   and 6), in the typed views' tag and soundness note, and in the lint's `alloc_contract` rule.
2. No owner holds an interior pointer: the `offset_of == 0` backstops in `flag_follows`' user row, the leak
   rows and the lint's loop-carry exemption (handoff 531–535; record 0059 item 10).
3. Sizes are folded constants equal to `sizeof(T)`, and a view has no parameters; an n-element view needs
   one, and `calloc`'s zero clauses become a quantified line of new trusted text.
4. A loop place exists only for a pointer the function never assigns (record 0060 item 11; record 0059
   item 10). A `p++` loop needs one for a pointer it does assign.
5. `*p` one past the end is reported as `permission` (question 229); the bounds row is M4.5e2's to decide.
6. The one-past row after `==` and `!=` was first argued from one-slot blocks at offset 0 (il-inventory
   5289; loosened by record 0037 item 12).
7. Question 343's explicit row changes the Viper of existing programs: the owner's approval.
8. No `+` in a trigger; a derived base is bound to a local first (spike S24; S44 (b) fact F-b1).
9. `owns_block`, owners and the token rows assume offset 0; `owns_block(&p[1])` needs a meaning
   (`encode.cpp` 21116 already sends it to M4.5e2).

**What already holds.** A pointer parameter is not assumed to be at offset 0: `owns_range(p, n)` is written
relative to `offset_of(p)` (record 0060 items 4, 5, 11), and callers already pass `&a[1]`. In code `a[i]`,
`&a[i]` and `p[i]` are `ElemAddr` nodes lowered to `loc(block_of(base), offset_of(base) + i)` (record 0059
item 4); VIR has no pointer add or difference node.

**Evidence in the tree.** Fixtures in `tests/viper-smoke/memory/`: `e2_array_sum.vpr` (one past the end, a
zero-length block), `e2_ptr_diff{,_fail}.vpr`, `e2_ptr_compare{,_fail}.vpr`, `e2_swap.vpr` (`swap(a, a+1)`),
`e2_malloc_free.vpr` (a heap block of n slots), `e2_double_free_fail.vpr`,
`s26_member_malloc_struct_array.vpr`, `s43_d_heap_array*.vpr`, `s43_f_*` (an owner holding an interior
pointer), `s44_b_caller*`. In `internal/il-inventory.md`: P51 (4626: the IL of `padd`, `psubtract`, `pdiff`,
pointer `lt`, `malloc(n*sizeof(T))`), S24 (4819), S26 (5044), P63 hazards H1 and H5 (6285–6303: `&g + 1` is
a bare `padd`, `&h + 1` folds to a constant), P65, P72 (b), S43 (f) (8317), P79 (d) (8446: C's `&p[i]` is
never folded into a `padd`), P82 (8868), S47 (x), S48.

**Other notes for it** (handoff 526–548): `void*` variants cannot be written; `&s.x < &s.y` is reported
because members are different blocks (an accepted gap); vlibc's `realloc`, `aligned_alloc`, `free_sized`
and `free_aligned_sized` need contracts, and `free_sized` a deallocation shape with a size.

## D. The owed ports' sources (`~/Documents/verifast`, branch `generic2`)

| Session | Sources |
|---|---|
| M4.5e2 | `examples/insertion_sort.c` (276 lines; a linked list, replaced by an array insertion sort) |
| M4.5f1 | `examples/cell.c` (86) |
| M4.5f2 | `tutorial_solutions/stack.c` (81; the handoff does not say which of three `stack.c` files it means; this one sits beside the other two ports, inferred), `tutorial_solutions/sum.c` (127), `popn.c` (140) |
| M4.5f3 | `tutorial_solutions/reverse.c` (169), `sum_full.c` (140; an inductive type and fixpoints), `push_all.c` (206) |
| M4.6 | `tutorial_solutions/strlen.c` (25), `memcpy.c` (42), `memcmp.c` (22): index loops over `char`; `s + i` appears only in their specifications |
| M4.7 | `tutorial_solutions/byref.c` (142), `examples/functions/functions.c` (201) |

Searched in all of these and in `examples/stack.c`: no `][`, no `forall`, no array of structures, no
`malloc` with a product. Only the three string sources use a subscript at all.
