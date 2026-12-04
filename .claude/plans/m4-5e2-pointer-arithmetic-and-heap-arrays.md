# Plan: M4.5e2 — pointer arithmetic and heap arrays (record 0065)

**Written on 2026-12-02 at a session that only planned,** after M4.5e1e2's Part W, **and approved by the owner
that day** (this file: `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`). It is one plan for several
execution sessions under the twelve-hour rule (question 310): **five are expected, six to seven likely** (the
owner, 2026-12-02, question 446: "One row, consecutive"). Every session runs under the name M4.5e2 ("session
`<k>` of the same plan"; `plan.md`, "Against depth", rule 1): there is no M4.5e2b and no M4.5e5.

**Record 0065 does not exist yet** (the owner, question 444: "Plan carries it"). Section 7 holds its rule
text; the first session's orchestrator files it as `internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md`
before any code (invariant 6), revised by the probe and the spikes of Step 0. **Once record 0065 is filed it is
the rule text: where it and section 7 differ, the record wins,** and a later session reads the record, not
section 7.

**Written for this ensemble** (the owner, 2026-12-02, question 445: "Keep the lint-owner"; the models of the
orchestrator and the auditor changed by the owner on 2026-12-03, from session 2 on, and the orchestrator's again on
2026-12-04, from session 4 on, because Fable's weekly use ran ahead of all models'): an **Opus orchestrator at
`xhigh`** (Fable at `high` in sessions 2 and 3), the main session, started with
`claude --agent orchestrator --model opus --effort xhigh` (the flags
are needed: a saved effort level wins over the agent file's, and a saved default model may too); **four Sonnet
agents** (`edg-backend`, `il-analyst`, `test-mutator`, and a **lint-owner**: a second `test-mutator` instance
that holds the lint); the **Fable `soundness-auditor` at `xhigh`**; the advisor. (Session 1 ran with the
orchestrator and the auditor on Opus at `xhigh`, as this plan was first written.)
Section 2 assigns every task and section 14 holds each agent's briefing, ready to send.

**What the orchestrator reads before acting:** this plan, all of it; the entry of the last finished session in
`internal/status.md`; `internal/handoff.md` §1, §2 and the rules of §4, §6 and §8; **records 0028 (items 1 to
3, 6, 11 to 13 and 16), 0059 (items 4, 5, 8 and 10), 0060 (items 1, 3, 4, 8 and 11), 0037 (items 7 and 12) and
0039 (items 3 to 5)** in the first three sessions, **and from the first heap session on 0047 (items 2, 4, 6, 7
and 10), 0050 (items 3 to 6), 0052 (item 3), 0054 (items 3 to 6) and 0064 (item 15)**; record 0061 item 12
before Part D; **record 0065 once it exists.** **Execution starts at section 6** (Step 0). The first message of
a session names this file and the part it starts at: `M4.5e2 (.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md)`
for the first, `M4.5e2, session <k>, from Part <X> (…)` for a later one.

**Names.** Session `<k>` works on the branch `m4.5e2-s<k>` in the worktree `.claude/worktrees/m4.5e2-s<k>`
(the planning commit creates the first from local `main`; each closing session names the next in handoff §2),
with `build/m4.5e2/` inside it; the box lanes `~/cerastes-e1e2/{base,il,edg,work,lint,audit}` (the earlier
sessions' six, reused); snapshot refs `refs/tmp/e2-<role><nn>`; probe **P86**; spikes **S51** to **S54**;
self-test cases in `src/viper/selftest_cases40.inc` (a later session: `41`, `42`, …) with the prefixes
`e2a_`, `e2b_`, `e2c_`, `e2x_`, `e2d_`, `e2e_`, `e2h1_` to `e2h4_`; a session's reports are committed under
`internal/pending/m4.5e2/s<k>/`. Questions the advisor settles are numbered from **468** (444 to 449, 466
and 467 are the owner's answers at this planning, 450 to 465 the planner's defaults: section 15).

## 1. Context

**Why this session exists.** cerastes rejects every `p + i`, `p - q`, ordering comparison of pointers, `p++`
and `p += i`, and allocates only one object per `malloc`. M4.6 (strings) cannot start without pointer
arithmetic in code and in contracts; "every C23 construct that VeriFast verifies in C" (M4's goal) includes
`malloc(n * sizeof(T))`. The core semantics were decided in M4.5a (record 0028 items 2, 3 and 6) and pinned by
hand-written fixtures; this session builds them, and decides what 0028 left open: heap blocks of n slots,
`free` of one, `calloc`'s zeros, `realloc`, the sized and aligned frees, counted ownership, and how a pointer
that moves is specified.

**Where things stand** (the tree at `d3438ec6`, local `main`; the full check passed on Part W's tree, 18,577
tests). Arrays in every storage, ranges in contracts, quantifiers and pure functions are built (records 0059
to 0064). `a[i]`, `&a[i]` and `p[i]` are VIR `ElemAddr` nodes; VIR has no pointer add or difference; a heap
block has exactly one slot. **Nothing unsound is known.** Every form this plan builds is rejected today with a
diagnostic, except three: question 343's internal error (exit 3), question 237's false alarm, and `p++` /
`p += i`, whose rejections name no session and have no pin.

**Owner decisions.**
- **At this planning, in the question dialogs (2026-12-02; logged in handoff §8 as 444 to 449):**
  - **444** record 0065: **"Plan carries it"**: section 7 is its rule text, filed by the orchestrator before
    code. (Question 422 had said the planning writes it.)
  - **445** the team: **"Keep the lint-owner"**: four Sonnet agents may be alive at once.
  - **446** size and order, asked because the surveys size the row at five to six sessions against `plan.md`'s
    "2 (3 to 4)" ("Against depth", rule 3): **"One row, consecutive"**: pointer arithmetic first (code,
    annotations, loops), then heap arrays, all under the name M4.5e2; predicates start after it. `plan.md`'s
    figure becomes 5 (likely 6 to 7), and each status entry reports sessions used against it.
  - **447** question 229, the bounds row of `*p`: **"Keep `permission`"**: `*(p + i)` and `p[i]` are one
    construct and get the `out-of-bounds` row; a plain `*p` keeps its rows, and its message says the pointer
    may be one past the end (Flips P: position maps only).
  - **448** question 343's row: **"Uniform, narrow fallback"**: an explicit `permission` row at every call for
    each structure-pointer argument and at every return of a structure pointer; the narrow form (only in
    functions that form a structure pointer by indexing or arithmetic) if the trial shows an existing test
    changing outcome or passing 120 s. Its own commit (Flips X).
  - **449** the sized and aligned forms: **"All four now"**: `realloc`, `free_sized`, `aligned_alloc` and
    `free_aligned_sized` get contracts, with a ghost alignment fact per block in programs that use them.
  - **466** the four deferrals at the row's edge (two atoms on one parameter: M4.8; element atoms and ranges
    on a global or member base: M8; heap arrays of structures with an array, owning or marked member: M4.8;
    an `owning(n)` count on a member or global that is not a constant: M8): **"All four as planned"**.
  - **467** question 237's fix changes the Viper of existing programs whose function assigns a range
    parameter: **"Pre-approve, narrow fallback"**: every such function gets the range place; the narrow form
    (only where a loop reads or writes through the assigned parameter) if the trial changes an existing
    test's outcome or takes one past 120 s. Its own commit (Flips D1).
- **Standing:** 427 (no seam: pointer arithmetic and heap arrays are one row); 420 (c) ("M8 unless needed" for
  the forms that are not pointer-shaped: `plan.md`'s table); 443 (b) (a `cerastes_old` *argument* of a
  quantifier stays M8; `cerastes_old` inside the quantifier's function, in a loop invariant, is question 260's
  and is built here); 310 (the twelve-hour rule; nothing is cut to hold a session short); 69 (no EDG work);
  160 (a new test's expect line may be corrected after its first run, each listed in status); 176 (the owner
  handles CI); 193 (session tools are committed); 285 (slow tests: `tests/long/` with a short twin); 357's
  boundary (no amount, guard or kept-flag rule of the lint is loosened); 404 (a pin file whose rows are all
  lifted is deleted); `check.sh` once per session, at its end, on the box; every test run on the box; no test
  runs while a fix is queued; no Claude trailer; commits stay local.

**Scope, in this order.** Each part names what needs it ("Against depth", rule 4). Record items in brackets
are section 7's.

| Part | What it builds | What needs it |
|---|---|---|
| **A** values in code [2 to 5] | `p + i`, `i + p`, `p - i`, `*(p ± i)`; `p - q`; `<`, `<=`, `>`, `>=` on pointers; the message of a one-past `*p` | M4.6 (`s + i`); the tutorial; theme (a) |
| **B** updates [6] | `p++`, `++p`, `p--`, `--p`, `p += i`, `p -= i` on pointer locals, parameters and pointer cells; `*p++ = v` | M4.6 (`while (*s) s++`); vlibc's string implementations |
| **X** question 343's row [11] | the explicit `permission` row for a structure-pointer argument and result | the owner (448); it is an internal error today |
| **C** annotations [7 to 10] | pointer arithmetic, differences and ordering in `requires`, `ensures`, invariants, checks and measures; a range atom based at `p + k`; an atom on one element; the `forall` and pure-application bases `&a[1]` and `p + 1` | M4.6 (its ports use `s + i` only in specifications); theme (c), (d) |
| **D** loops [12 to 14] | a loop in a function that assigns its range parameter (question 237); the fact a walking pointer needs; `cerastes_old` in loop invariants (question 260); a range atom written in an invariant; the tutorial's sections; the array insertion sort | M4.6; the tutorial (record 0049 item 4); theme (c), (d), (f) |
| **E** global initializers [15] | an address with an offset as a global or `static` initializer | theme (a); the owner's table |
| **H1** heap arrays of scalars and pointers [16 to 19] | `malloc(n * sizeof(T))`, `calloc(n, sizeof(T))` with the quantified zero line (question 354), `free` of an n-slot block, loops over one, the `offset_of == 0` backstops re-argued, `free(p + 1)`'s C test | M4's goal; M4.6 (`char` buffers on the heap) |
| **H2** heap arrays of structures [20] | `malloc(n * sizeof(struct S))`, `calloc(n, sizeof(struct S))` for structures of scalar and pointer leaves | M4's goal (VeriFast's `array_of_struct.c`); the owner (427) |
| **H3** counted ownership [21, 22] | `owns_block(p, n)`; `owning(n)` on functions, locals, globals and members | theme (b); a function that returns an allocated array |
| **H4** `realloc`, the sized and aligned forms [23, 24] | the four contracts in vlibc and their typed views; the alignment fact | the owner (449); vlibc (record 0050 item 6's four functions) |

**The pages** come with each part (section 12): the Memory and ownership page, Annotations, Error messages,
Verifying a program; the tutorial's arrays chapter gains "Pointer arithmetic" and "An in-place loop" with Part
D, and its heap chapter "An array on the heap" with H1.

**Not here, each rejected and pinned, its message naming its home** (`plan.md`'s table is the authority;
section 7 item 1 has the full table): two range atoms, or a range atom and a cell atom, on one parameter
(M4.8, record 0060 item 1: so `owns(a[i]) && owns(a[j])` waits); an element atom or a range whose base is the
result, a global, a member or a loaded pointer, and an atom on a member of an element (`owns(p[i].x)`) (M8,
theme (c), the rest); pointer arithmetic and ordering inside a `pure` function's body (M8); the quantifier
forms of theme (d), the rest, and the array shapes of theme (e) (M8); arithmetic on `void *`, on function
pointers and on pointers to arrays (M8); `malloc(n)` for a `char` buffer (M4.6); heap arrays of structures
with an array member, an `owning` member or a marked member, and arrays of owning pointers (M4.8, with the
automatic closure work); an `owning(n)` count that reads memory or names a local (M8); question 287 (M4.8).

**Size** (`src/` and `include/` insertions without the VIR self-test cases; the lint beside it). Calibrated on
what landed: M4.5e1b +2,754, e1c +3,514, e1e1 +4,944 per session; the fourth continuation session 1,271 of
`src/` and 687 of lint in ten hours; parts of M4.5e1e2 landed at 1.3 to 1.9 times their upper estimates.

| Part | `src/` | lint (without its self-test) |
|---|---|---|
| A | 600–1,000 | 100–250 |
| B | 400–800 | 50–150 |
| X | 60–150 | 100–200 |
| C | 1,100–1,900 | 300–500 |
| D | 700–1,350 | 200–400 |
| E | 300–500 | 100–200 |
| H1 | 1,100–1,900 | 500–900 |
| H2 | 500–900 | 300–600 |
| H3 | 600–1,100 | 300–500 |
| H4 | 600–1,100 | 300–600 |

**5,960 to 10,700 `src/` lines and 2,250 to 4,300 of lint.** Expected sessions: **(1)** Step 0, A, B;
**(2)** X, C; **(3)** D, E; **(4)** H1; **(5)** H2, H3; **(6)** H4 and the close of the row, which joins
session 5 if the slices land low. Section 9 has the rule that decides at each commit.

## 2. The ensemble

| Role (model) | Owns | Never touches |
|---|---|---|
| **Orchestrator** (Fable, `high`, from session 2; the main session) | Step 0's first item; **record 0065**, filed before code from section 7 and amended before each part's code; the verdict on each joined proof; the user pages in `doc/` and the tutorial sections; status, handoff, `plan.md`; every commit (the joined tree exactly, `git commit-tree`), **in vlibc's clone too**; briefing (section 14), resuming and replacing the agents; `build/m4.5e2/orchestrator-state.md` (kept current, every time from `date -u`) | `src/`, `tests/`, `scripts/`, `include/` (their owners make every change there, the small ones too) |
| **edg-backend** (Sonnet) | `src/backend/**`, `src/driver/**`, `include/cerastes.h`; the build system, `scripts/box_lane.sh`, `scripts/check.sh`; the box lanes, their job counts and the baseline; **every composed snapshot, end-to-end probe, joined proof and flip proof**, with `scripts/regen_vpr.py` and `scripts/vprdiff.py`; `internal/encoding.md`, the developer guide's paragraphs; **in Part H4, vlibc's header** (`include/vlibc/stdlib.h` in the clone `~/Documents/cerastes/vlibc`, read through `CERASTES_VLIBC_SRC` until the pin moves) | `tests/`, `scripts/lint_*`, `src/vir`, `src/viper` |
| **il-analyst** (Sonnet; a chain of instances, section 3) | `src/vir/**`, `src/viper/**` (with `emit.cpp`, `lowered.*`, `selftest.cpp`, the session's `selftest_cases<nn>.inc`); **P86 and S51 to S54** under `build/m4.5e2/{p86,s51,…}/` and their paragraphs in a chapter `## M4.5e2` of `internal/il-inventory.md` | `src/backend`, `tests/`, `scripts/` |
| **test-mutator** (Sonnet) | `tests/**` (tests, twins, pins, exactly the Flips of section 11), `tests/mutants-equivalent.txt`, compiler measurements, `scripts/run_tests.py`, `scripts/rejections.py`, `scripts/vlibc_contracts.py` and their self-tests, `tests/vlibc/trusted_contracts.txt`, the example files under `doc/modules/ROOT/examples/` | `src/`, `scripts/lint_*`, `scripts/testdata/` |
| **lint-owner** (Sonnet; spawned as `test-mutator`, named `lint-owner`) | `scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `scripts/testdata/**`, `scripts/lint_mutate.py`, `scripts/lintcmp.py` with their self-tests; every lint measurement and mutation battery | `src/`, `tests/`, the other scripts |
| **soundness-auditor** (Fable, `xhigh`, from session 2; read-only) | the rounds of section 8, each on a composed snapshot in `.claude/worktrees/m4.5e2-audit` and the box's `audit` lane, each before its part's commit; **a fresh instance per round**, briefed with the earlier reports | everything (never edits) |
| **Advisor** | every question first (section 13), and the checkpoints below | — |

- **At most four Sonnet agents alive at once:** edg-backend, the current il-analyst, the test-mutator, the
  lint-owner. Adding a role or a fifth agent is the owner's.
- **Every role is a chain of instances.** Each agent keeps `build/m4.5e2/<role>-state.md` current (what is
  done, what is in progress, the files it holds, the exact next step). A fresh instance starts from that file,
  this plan, record 0065 and the last snapshot. **Replacement is by numbers, not by judgement:** an il-analyst
  at the first sub-step boundary after 400,000 tokens (the notification's count) and at every part's end; the
  other roles at 450,000 tokens or at a part's end, whichever comes first; never in the middle of a sub-step
  or of a run it started.
- **The advisor** is the `advisor` tool, **called by the orchestrator only** (the owner, 2026-12-04: the agents have
  the tool through the session's setting and called it 52 times in sessions 2 and 3; their agent files, the common
  block 14.0 and the auditor's briefing 14.5 forbid it). **Each call forwards the whole transcript, so calls are
  batched.** If the main session has no `advisor` tool, the advisor is a fresh `Agent` call with `model: fable`, briefed
  with the question, its facts and the paths to read (`.claude/agents/orchestrator.md`, "Starting"); Step 0's
  first question says which form answered, and the status entry says so.
  Checkpoints: (1) record 0065 as filed, with P86's and the session's spike outcomes mapped to their tables,
  and again whenever a row lands outside its first branch; (2) questions (section 13); (3) each split point;
  (4) any cut; (5) before the box check. The status entry says how many calls were made.
- **File holders.** `lower.cpp`, `check.cpp`, `vir.*`, `lowered.*`, `emit.cpp` and the self-test files have one
  holder: the current il-analyst. `scripts/lint_viper.py` has one holder: the lint-owner. An agent that needs
  a change in another's file asks the orchestrator, who passes it on. The il-analyst that starts from an audit
  round's snapshot applies that round's fixes to its files.
- **Work ahead.** While the il-analyst builds a slice, edg-backend builds the next slice's encoder half on a
  snapshot ref of its own (`check.cpp` still refuses the construct, so nothing is accepted early: section 3,
  item 3 says how that is checked), and the test-mutator writes the next slice's tests from the record,
  registering every `expect:` row before any run.
- **Every agent:** reads `CLAUDE.md`, the plan sections its briefing names, the record items named and the
  files it is assigned; edits only its own files; sends any question to the orchestrator and goes on with what
  the question does not block; writes each report to `build/m4.5e2/<role>-report-<n>.md` as well as returning
  it (the auditor cannot write: the orchestrator saves each audit report to
  `build/m4.5e2/auditor-report-<round>.md` and copies the auditor's probe files into
  `build/m4.5e2/audit-<round>/` the moment the report arrives); runs no test that section 4 does not list;
  follows the box rule; writes tool code in the owner's style (`scripts/format.sh` over its own files only);
  adds no Claude attribution to anything.
- **At each session's close** `build/m4.5e2/` (reports, briefings as sent, state files, the state log, the
  audit probes' sources) is committed under `internal/pending/m4.5e2/s<k>/`.

## 3. The method (what worked in M4.5e1e2's last three sessions; follow it, do not improvise another)

1. **The lowering is built in proved sub-steps of 15 to 45 minutes.** Each ends in a snapshot ref
   `refs/tmp/e2-il<nn>` and a row in the state file's snapshot table with **five conditions run**: (a) the Mac
   compile through the lock and the format check on the il-analyst's own files; (b) the VIR self-test with 0
   problems and its two counts; (c) the sub-step's new cases through `scripts/run_tests.py --expect-passed
   <n>` in lane `il`, over a directory that holds exactly those cases; (d) every older self-test output
   byte-identical to the previous snapshot's (or the differences listed by name with the reason); (e) one
   mutation of the new code that makes a named new case fail. A sub-step that cannot show all five is not a
   snapshot, and a snapshot name is never re-pointed.
2. **Silent sites first.** The first sub-step of every part makes each site of that part's "traps" list
   (section 5) either built or loud (an internal error with a case that reaches it, or a `check.cpp` refusal
   with a case), **before any gate or refusal upstream is lifted**.
3. **The encoder's half** is re-read against the record position by position and proved neutral with its
   gate closed (`rejections.py --base`), on a snapshot ref `refs/tmp/e2-edg<nn>`. **The premise "`check.cpp`
   refuses the construct until the lowering is joined" is checked, not assumed:** edg-backend lists, for each
   gate it adds, the refusal behind it, and a gate with none stays closed by a flag until the composed
   snapshot (in Part D of M4.5e1e2 five positions verified on the encoder half alone).
4. **An end-to-end probe before the tests are final.** As soon as a part's lowering snapshot and the
   encoder's half exist, edg-backend composes them (a tree built from the two refs, `git commit-tree`) in lane
   `edg`, opens the gate there and runs six to ten single-file C programs of the part through the real
   encoder (`build/cerastes verify <file> --keep-vpr`), both modes where valid. Their outcomes go to the
   test-mutator and their emitted `.vpr` to the lint-owner. **The self-test's text does not predict the
   C-level text**: both are real text for the lint.
5. **The lint is measured as each lowering snapshot lands**, not at the end: the lint-owner runs the lint over
   that snapshot's self-test output and over the end-to-end probes' Viper, and writes each rule from real
   emitted text. Every rule's proof is: a refusing twin on real text in `scripts/test_lint_viper.py`; **the
   set difference of the lint's problem lines** against the previous lint over the whole regeneration and the
   self-test output (`scripts/lintcmp.py`: no real file newly refused, nothing newly clean but the rule's own
   shapes); and **the mutation battery over the trusted methods and the row groups the rule reads**
   (`scripts/lint_mutate.py`: no mutant clean that the previous lint refused, and the rule's own mutants
   refused). A rule proved only "clean on everything we have" is not proved. **New trusted text (a view with a
   count, the quantified zero line, `realloc`'s view, the alignment fact) is pinned exactly**, as the views
   are today, and its mutation classes are run before its part's audit round.
6. **Tests.** A test's `expect:` rows are registered before any run. Every must-fail twin is shown to verify
   with the right value before it is counted (question 388). One function per expected error (Silicon stops a
   path at its first failing row). Programs stay small: arrays of three or four elements, one loop per
   function, two-leaf structures, at most two heap blocks per function.
7. **A joined proof per part** (edg-backend, lane `work`, on a composed snapshot `refs/tmp/e2-j<n>`, a fresh
   name each time, `git status --short` empty in the lane first): the build; `regen_vpr.py` and `vprdiff.py`
   against the baseline (**no existing program's `.vpr` or `.map` differs or is missing**, but for the part's
   Flips); the VIR self-test's output against the baseline's; `rejections.py --base` (only section 11's rows
   differ); the lint over both outputs with its self-test (the lint-owner). Then, builds held, the
   test-mutator runs the part's new tests once, timed.
8. **A flip is its own slice** (Flips P, X and D1, the three that change existing Viper or maps): its own
   snapshot and its own commit, never folded into a part's; its proof classifies **every changed line by an exact inverse rule** (each changed
   line rewritten back equals its baseline line; never "the diff looks like the row"); the tests whose Viper
   changed are re-run once, in lane `work`, inside the window when they number more than a few hundred; the
   baseline is retaken at the flip's commit. A changed outcome stops the flip and goes to the owner.
9. **An audit round per part, and lint rounds** (section 8), each on a composed snapshot. One auditor reads
   about 500 lines of lowering diff with the encoder's and the checker's diff in full; a part whose lowering
   diff passes 700 lines gets two rounds, cut at a proved sub-step. Blocking fixes are re-read by the next
   round or by a short read of the fix's diff. **No lint change ends a session unread:** a lint round that
   covers every change to `scripts/lint_viper.py` since the previous lint round comes before each session's
   LAST commit. A commit earlier in a session whose lint rules no round has read yet says so in its message
   and in the status entry.
10. **The commit is the joined tree exactly:** the tree of the final snapshot ref, whatever the worktree
    holds by then.
11. **A later session re-surveys before it relies on a line.** Line numbers in section 5 were read at
    `d3438ec6`. A session that starts a part planned more than one session ago (every heap part, by then)
    runs the re-survey item of its Step 0 and reports what moved; a part whose re-survey finds a site list
    more than half again as long as section 5's goes to the advisor before it is begun.

## 4. The box rule and the test budget

**The box rule** (the owner, 2026-12-01: "for any testing the rest of the week on the ssh clang4 machine you
need to keep it to -j24 or you may also use all resources between the hours of 1600-2400 US eastern time").
- **The window** is 21:00 to 05:00 UTC (16:00 to 24:00 US Eastern; 22:00 to 06:00 on the box's own clock).
  **Outside it the sum of the job counts of everything this session runs on the box is at most 24** (question
  415: a total). Inside it there is no cap (32 a lane, the check at 32).
- **It holds through Sunday 2026-12-06.** A session that runs later keeps the cap until the owner says
  otherwise, and asks in its first report.
- **The table outside the window:** `il` 4, `edg` 4, `work` 6, `lint` 6, `audit` 4; `base` runs only at Step 0.
  The orchestrator may move counts between lanes while the sum stays at or under 24, and logs each move. The
  full check (`~/cerastes-s8/p-ubuntu-26.04`) runs at 24 with every lane idle, or at 32 inside the window.
- **How it is enforced:** `scripts/box_lane.sh` takes each lane's count from `build/m4.5e2/box.env`
  (`CERASTES_BOX_JOBS_<LANE>` and the window's set; `quota capped|window` switches the tables) and refuses a
  larger `-j`. No CPU quota is set.
- **A time that decides a branch is measured alone** (a spike's 30 s and 60 s, a slow test's 60 and 120 s,
  the driver's 300 s): the file alone in its lane, the other lanes idle or inside the window, `uptime` beside
  each figure.
- Before each run the orchestrator's log has `date -u` and the table in force. The heavy runs are placed
  inside the window when the session reaches them there: the mutation batteries, a flip's re-run, an audit
  round's probe sweep, a part's new tests, the preflight, the full check. **A session started near 17:00 UTC
  has its last eight hours inside the window.**

**The test budget** (the owner, 2026-11-25). Every run a session makes is in the table below with its reason;
a run that is not there is not made.
1. **Byte identity replaces re-running.** After each part the regeneration is compared with the baseline
   (method item 7). While it holds, no existing test is run before the box check. **A flip is the listed
   exception** (method item 8).
2. **A new test runs once,** when its part is joined, and again only if `vprdiff` shows its Viper or map
   changed, or its expectation was corrected.
3. **Every new test is timed at its first run, on the box.** Over 60 s: reported. Over 120 s: a smaller
   program, or `tests/long/` with a short default-tier twin (question 285), settled with the advisor.
4. **Counts are capped** (section 10). An audit's requested pins and twins come on top.
5. **The VIR self-test:** a part's new or changed cases go through `run_tests.py --expect-passed <n>` over a
   directory that holds exactly those cases (the harness counts errors: question 330).
6. **Never cut:** invariant 2's pairs, the audit of each `src` commit before it lands, the neutrality gate,
   the mutation battery of a lint rule, the one full `check.sh` per session.

| Run | Who, where | When | Why |
|---|---|---|---|
| baseline: `regen_vpr.py` and the VIR self-test output at the session's base | edg-backend, lane `base` | Step 0; again at each flip's commit | the reference for rule 1 |
| R1 (today's rows of every pin section 11 names for the session's parts) and R3 (`rejections.py`) on frozen binaries | test-mutator, lane `work` | Step 0 | the Flips' starting point |
| the lint's reference: the current lint's problem lines over the regeneration and the self-test output | lint-owner, lane `lint` | Step 0 | the reference for the set differences |
| P86 (front end only) and the session's spikes (single `.vpr` files through Silicon, each alone) | il-analyst, lane `il` | Step 0: P86 and S51 in the first session; S52 in the session that starts Part C; S53 before H1; S54 before H4 | their decision tables (section 7) |
| the compiler cells: clang and GCC, both modes, three tiers, for the forms section 8 names | test-mutator, lane `work` | before the part's tests are final | the rejections follow the compilers |
| each sub-step's five conditions | il-analyst, lane `il` (the compile on the Mac) | each sub-step | method item 1 |
| the encoder half's build and `rejections.py --base` | edg-backend, lane `edg` | each part | method item 3 |
| the end-to-end probe: six to ten single files | edg-backend, lane `edg` | each part, before its tests are final | method item 4 |
| the lint over each lowering snapshot's self-test output and the probes' Viper; `lintcmp.py`; `lint_mutate.py` for each rule; `test_lint_viper.py` | lint-owner, lane `lint` | as each snapshot lands; each rule | method item 5 |
| the joined proof | edg-backend (the lint runs: lint-owner), lane `work` | each part, once; once more after the last fix, for what the fix changed | method item 7 |
| the part's new tests, once, timed | test-mutator, lane `work`, builds held | after the joined proof | invariant 2; rule 3 |
| a flip's re-run: every existing test whose `.vpr` or `.map` the flip changed | test-mutator, lane `work`, builds held, inside the window if more than a few hundred | Flips P (maps only: a sample of 200 files, the rest by the inverse rule), Flips X (all), Flips D1 (all) | method item 8 |
| the auditor's probes (one that runs past ten minutes is stopped and reported as a timeout) | soundness-auditor, lane `audit` | each round | its judgement |
| **preflight**, once per session: `format.sh --check`; `py_compile`; `run_tests.py --check-headers`; `mutate.py --validate`; the self-tests of `run_tests.py`, `lint_viper.py`, `lint_mutate.py`, `lintcmp.py`, `vlibc_contracts.py`; the regeneration and the lint over it; the VIR self-test, its lint, the session's cases through the harness, `VIR_CASES_MIN`; the steps of `check.sh` that follow the self-test; `rejections.py --base`; `build_docs.sh`; `check_doc_examples.py` (source and `--html`) | test-mutator, lint-owner and edg-backend, lanes `work` and `lint` (the docs on the Mac) | after the last audit's fixes | so the one check cannot fail late on its own steps |
| the session's new test files, once, on the Mac | orchestrator | at the session's last `src` commit | a platform outcome the box cannot show; minutes |
| `CERASTES_LONG=1 CERASTES_JOBS=<24 or 32> scripts/check.sh` | orchestrator, `~/cerastes-s8/p-ubuntu-26.04` | once per session, after the last code change | the full check (invariant 8 of `plan.md`) |
| **in the H4 session:** vlibc's own `scripts/check.sh` in its clone, once, after the header change | edg-backend, on the Mac | before the pin moves | vlibc's pairing and contract checks |

**Not run:** a full `run_tests.py` outside `check.sh`; any existing test whose Viper and map are unchanged;
`mutate.py`'s mutation run (M4.8's); anything on the Mac but compiles, the docs build and the rows above.

## 5. Survey facts (tree at `d3438ec6`; read, not run, by three read-only surveys on 2026-12-02; the claims marked ✔ were checked against the tree by the planner)

`E` is `src/backend/encode.cpp` (30,196 lines), `L` is `src/vir/lower.cpp` (30,660), `C` is
`src/vir/check.cpp` (7,165), `V` is `src/vir/vir.cpp`, `H` is `src/vir/vir.h`, `P` is `scripts/lint_viper.py`
(12,137). Find each function by name before an edit. `internal/pending/m4-replan/c-m4-5e2-inventory.md` is
superseded by this section; 5.7 lists what it had wrong.

### 5.1 Pointer arithmetic in code (Parts A and B)

- **The IL** (P51, `internal/il-inventory.md` 4716 to 4719): `p + i` is `eok_padd(p, i)`, `i + p` is
  `eok_padd(i, p)` (operands as written), `p - i` is `eok_psubtract`, `p - q` is `eok_pdiff` of type `long`,
  `p < q` is `eok_lt` over pointers; the integer operand keeps its own type ("the integral promotions are not
  done", `il_def.h` 14080 to 14089). `eok_padd_assign` and `eok_psubtract_assign` are named by `il_def.h`
  14145 to 14147 and **no probe has measured them, nor a pointer `++`** (P86).
- **Rejections today.** ✔ `operation()` has no case for the three kinds: the default at `E` 19147 rejects with
  `describe_operation`'s texts (`E` 177 to 182). ✔ `comparison()` rejects an ordering of pointers at `E` 12607
  to 12610 after encoding both operands. ✔ `assignment_parts` rejects a pointer `++`/`--` at `E` 24053 to
  24056 (the text names no session). `p += i` reaches the same default with the text "the operation
  eok_padd_assign" (inferred; neither kind is in `is_encoded_assignment_kind`, `E` 23796 to 23819). `C` has
  no rule for pointer arithmetic: its backstops are type rules (arithmetic and relational need one integer
  type, 5648 to 5700; equality takes two pointers of one type, 5701 to 5711).
- **`ElemAddr` as built.** `subscript_address` (`E` 1876 to 2199) classifies the base in this order: a global
  array, a named local array (`AddrOf(a)`), an array member, a row, any other pointer value through
  `expr(base)`; then the index rules (a plain `char` index is `char_subscripts`, 2119 to 2127; under a
  quantifier only `i` and `i ± c`, 2147 to 2162; in a loop clause a pointer base's index reads no memory, 2163
  to 2170); it sets the spelling `&name[i]` (2172 to 2197). In a contract the base must be a parameter
  (`contract_element_address`, 1568 to 1578, 1886 to 1889). The node is `H` 545 to 554 (the index is an `Int`
  of any integer type, possibly negative); `Builder::elem_addr` is `V` 1294 to 1316. ✔ `elem_addr` (`L` 13920
  to 14060) runs in code and in invariant mode only (a contract mode is an internal error, 13946 to 13950); a
  named base draws no null or liveness row; any other base draws `null-dereference`, then `ptr_use`
  (`lifetime`), then the atomic bound row with `len <= off` for a place and `len < off` for a value (one past
  the end is formed, never accessed).
- **`*p`.** `deref` (`L` 6875 to 6926) writes a null row, the permission row and the flag row, and no bound:
  `array_one_past_read.c` expects `error permission @ L13`.
- **Comparisons as built.** ✔ `binary()` (`L` 14170 to 14180) calls `ptr_use` on both operands of `==`/`!=`
  and, in code only, `one_past_end` (`L` 6994 to 7014: both non-null, different blocks, one of them at `len`:
  `pointer-comparison`). ✔ `ptr_use` returns at once in every contract and invariant mode (`L` 6954 to 6957).
  Relational operators pass their operands straight to Viper (`L` 14212 to 14219).
- **Assignments.** A pointer local that is not address-taken is a Viper `Ref` local; `Assign` and `AssignE`
  run `ptr_use` on the value (`L` 17503 to 17514, 16219 to 16222). A parameter is an immutable formal
  `p_<name>__<k>` with a body copy `v_<name>` (`L` 28223 to 28226). Integer `++` and compound assignment are
  `assign_target` (`E` 23887 to 23997), `assignment_parts` (23999 to 24143), `assignment_value` (24148 to
  24204) and the Builders at `V` 1576 to 1700; the Sequencer keys `*p` by the variable (`C` 6705 to 6708) and
  treats the operands of a store as unsequenced (6952 to 6971).

**Traps of Parts A and B** (built or made loud in the part's first sub-step):
1. ✔ `binary()`'s `Add`/`Sub`/`Mul` arm dereferences `*e.type.int_type` (`L` 14228): a pointer-typed `Add`
   that slipped past `C` would crash. `C` 5648 to 5700 is the only guard.
2. The Builders' fallbacks for a non-integer target (`V` 1591 to 1594, 1623 to 1626, 1632 to 1637, 1656 to
   1661, 1582 to 1587, 1679 to 1684) return the right-hand side: a pointer `++` built through them is
   `p := 1`. `C` catches it by type (3310 to 3314, 5359 to 5364), with wording that sounds internal.
3. **`p - i` must not be `ElemAddr(p, Neg i)`:** `Neg` draws an overflow row (`L` 14082 to 14090) and is
   wrong for an unsigned `i`.
4. `subscript_address` brings `char_subscripts`, the loop-clause and quantifier index rules and `&p[i]`
   texts: the shared helper takes the base classification and the integer checks only.
5. "Named" is decided on the node (`L` 13991 to 13992, 6938 to 6944; `named_local_elem` 6850 to 6866; the
   Sequencer's `elem_key`, `C` 6552 to 6556): `a + i` is built over `AddrOf(a)`, never over the decay
   `ElemAddr(AddrOf a, 0)`, or it draws rows a named array does not need.
6. ✔ **`assigned_params` sees only `Assign` and `AssignE`** (`V` 451 to 481, 546 to 564). A pointer update
   encoded as another kind would leave `settle_strict_init` (`E` 16684 to 16706) accepting a moved
   `ref_to_uninit` or `must_init` parameter as "passed unchanged": **unsound**. Every pointer update is an
   `Assign`, an `AssignE`, a `Store` or a `StoreE`.
7. `returned_local_address` has no `padd` case (`E` 24821 to 24959): `return a + 1;` would not be
   `return_local_address`. `detect_array_address_test` (`E` 2505 to 2620) and `comparison()`'s `decays` helper
   (12512 to 12517) do not know `a + 1`.
8. The quantifier's pointer-argument guard rejects only `address_of` (`E` 15287 to 15294): once `padd` is
   encoded, `p + 1` there must still be refused until Part C, by the encoder and not by `C` 2870 to 2875.
9. The heap-only automatic invariant "a pointer the loop assigns stays well-formed" (`L` 23284 to 23314)
   rests on "every assignment of a pointer is well-formed by construction": a new pointer value is formed
   after its bound row, never before.
10. ✔ An owner's value rows (`owning_rows`, `L` 5489 to 5533; `global_owner_rows` 5235 to 5242;
    `leaf_value_rule` 5338 to 5344) are what keeps an interior pointer out of an owner. Every new write path
    (`++`, a compound assignment, through a cell, inside an expression) reaches them, with a case each.

### 5.2 Annotations (Parts C and X)

- **Rejections today.** `&p[e]` in a contract: `E` 18778 to 18784 (`unsupported_expression`). `p + i` in any
  annotation: `operation()`'s default. A range atom whose base is not a parameter: `E` 13787 to 13793 and
  13802 to 13808 (`unsupported_annotation`; the two literals have two homes, pointer-shaped and M8), backstop
  `C` 2035 to 2040. An atom on one element: `E` 13599 to 13606 (`spec_atom`), 13530 to 13536 (a member of an
  element), 13945 to 13951 (`invariant_atom`), 13052 to 13060 (`no_place()`), backstop `C` 4705 to 4711. A
  quantifier's pointer argument that is not a bare parameter: `E` 15287 to 15293, `forall_base_ok` 14525 to
  14555, `forall_deref_ok` 14557 to 14571, `C` 2836 to 2876; a pure application's: `E` 8129 to 8137, 8220 to
  8236, `C` 5988 to 5998.
- **Keys.** ✔ A site's key is its root (`site_key`, `L` 9240 to 9251); a place through loads has a derived
  key (`derived_of_atom_`). ✔ `range_sites` (`C` 1689 to 1747) refuses two range atoms on one parameter in
  one clause list, and a range atom beside a cell atom of the same parameter (record 0060 item 1: M4.8).
  `place_root` (`V` 1937 to 1975) has no step for `ElemAddr`.
- **What exists to build on.** The range atom's quantifier is over the absolute slot with the trigger
  `loc(block_of(p), k)` and the bounds `offset_of(p)` and `offset_of(p) + n` (record 0060 item 4), so a base
  offset is a change of bounds and not of trigger; a derived base at a call is bound to a `Ref` local first
  (S44 F-b1; `L` 14492); callers already pass `&a[1]` to range parameters (`s44_b_caller*.vpr`). A quantifier
  reads `i = q0 − offset_of(base) − c` (record 0061 item 6), so any base offset works there too. A contract
  conversion already has its obligation as a row of `f__wf` (`internal/encoding.md` 59).
- **Question 343** (record 0064, 648 to 669): a structure pointer formed outside the slots the function's
  atoms cover cannot be shown `WF_S`; passed to a callee with no atom on that parameter, or returned, it ends
  in Silicon's own check (exit 3). `wf_expr(p, ptr_type)` builds `WF_S` (`L` 9181 to 9184); `ptr_use(…,
  with_wf)` (`L` 6949 to 6951) is the precedent for a `WF` that becomes a user row. No pin exists (the
  harness cannot pin an exit 3), and the seven probes of `build/m4.5e1e2b/q343/` are gone with their worktree.

**Traps of Part C:** (1) a value-position `ElemAddr` in a contract mode is an internal error today (`L`
13946 to 13950): built before the encoder's gate opens; (2) ✔ no row is written outside code (`ptr_use`,
`one_past_end`): the annotation meaning of an ordering comparison is decided by the record (item 7), not
inherited; (3) the two "two homes" literals (`E` 13792, 13807) and `C` 2039, 2874, 2875, 5998 keep refusing
the M8 bases with their own texts once the pointer-shaped bases are lifted; (4) a `pure` function's body is
one Viper function used from code and from annotations: pointer arithmetic and ordering there stay refused
(`pure_function`), with a case; (5) partners are matched by key and by the base's offset expression: an
`ensures` atom whose offset differs from its `requires` partner's is refused, never matched.

### 5.3 Loops (Part D)

- ✔ `range_places` gives no range place to a parameter the function assigns (`L` 20322), and `loop_places`
  skips such a parameter's cell and liveness places (`L` 20950); `fn_.assigned_params` is set once (`L`
  28300). Range places are based at the formal ("the entry values: the loop never moves them", `L` 20070 to
  20072), so they stay correct whatever the body assigns.
- `range_loop_pin_assigned_param.c` expects `error lifetime @ L17`: after `p = &p[1];` the loop's read of
  `p[i]` runs `ptr_use`, and the liveness of an assigned parameter is not carried by the loop. Record 0060
  item 11 also lists a false `permission` at a call through a copy of the original pointer (handoff's probe
  text; no pin).
- A range atom written in an invariant is rejected at `E` 13731 to 13739, backstop `C` 4281 to 4287. Written
  atoms are `WAtom` (`L` 2661 to 2692), and the array part of a written `owns` is `WArr` (`L` 2693 to 2704:
  "a range place's conjuncts under the atom's guard", its amount the first slot's permission, S48 (k)). Viper
  refuses `perm` under a quantifier.
- `cerastes_old` in an invariant: on the plain path `indirect_read` (`E` 18883) skips `old_c` outside a
  contract and the pins get `unsupported_type` (3768 to 3786) and `unsupported_expression` (16301); under a
  quantifier's binder the path is `E` 18893 to 18903 and 16413 to 16420 (`old_outside_ensures`), `old_c`
  refuses at 14179 to 14182, backstop `C` 3969 to 3973. P80 (f): the IL shapes are an `ensures`'s, but
  parameters are `enk_variable`. S45 (g): Viper's unlabeled `old(…)` in an invariant is the method's entry;
  an `OLDFRAME` obligation line; fixtures `s45_g_*`.
- The automatic invariant gives a pointer local that the loop assigns no fact outside heap programs (the
  integer range conjunct is for integers, `L` 23231 to 23254; the `WF` conjunct is heap-only, 23284 to 23314).

**Traps of Part D:** (1) "copy equals formal" with no test that the parameter is unassigned: `L` 22603 to
22611 (a written site through a load takes over the formal's derived place), `struct_range_carried` (`E`
1845 to 1874) and `C` 4198 to 4205; each tests `assigned_params` before the exclusion at `L` 20322 is lifted;
(2) the heap-holder skip for a parameter copy (`L` 21366 to 21373); (3) a place keyed by a parameter must
never frame a read through the moved copy by key: only the interval test frames it; a case in which the copy
has left the range must fail; (4) an address-taken parameter is excluded from `cerastes_old` (audit N17).

### 5.4 Global initializers (Part E)

`address_target` (`E` 9951 to 10069) rejects an array target that is not exactly its decay (10002 to 10011),
a subobject path into an array member (10015 to 10033) and a non-zero offset on a scalar target (10040 to
10044); the offset is `variant.address.offset`, in bytes. `address_constant` (10071 to 10129) re-encodes a
recorded original expression, so C++'s folded `&g + 1 == &h` reaches the `padd` rejection. VIR's `Global` has
a `target` and no offset (`H` 852, 869); `program_start` states `cell == loc(GB_t(), 0)` (`L` 1983 to 1986,
and the same pattern at 1939, 2115, 2225, 2318); `C` checks `Addr` at 1126 to 1135 and 1181 to 1184. P63 H1
and H5, P82 R1: `&g[k]` and `g + k` are told from `gp = g` by a non-null `subobject_path`.

### 5.5 The heap (Parts H1 to H4; re-surveyed by the first heap session's Step 0)

- **Shapes.** `recognize_heap_shape` (`E` 20004 to 20215) reads each `void *` routine trusted from vlibc once,
  **called or not** (`E` 29745 to 29755): (A) integer parameters and `ensures(r == NULL || owns_block(r, S)
  [&& zeroed(r)])`, `S` a parameter or a product of two (`heap_size`, 19982 to 20001); (D) one `void *`
  parameter marked `ref_to_uninit` and `requires(p == NULL || owns_block(p))`; **anything else is an internal
  error, exit 3** ✔. So a contract of a third shape in vlibc's header makes every unit that includes
  `<stdlib.h>` exit 3 until the reader knows the shape: **the reader lands in both repositories before the
  header changes** (`scripts/vlibc_contracts.py`'s `ALLOC_SHAPE_RE` and `DEALLOC_SHAPE_RE`, 510 to 546).
- **Views.** `allocation_view` (`E` 20801 to 20896) encodes each size argument through `expr()` (so record
  0022's no-wrap check stays), requires each to be a folded constant (20816 to 20822), requires the product
  to equal `sizeof(T)` (20842 to 20850), **discards the values** (the view call passes no argument, 20890)
  and applies the `calloc` cap (`kCallocClauseCap`, 24: 10431 to 10451, 20860 to 20876). `heap_view` (20657 to
  20736) builds a bodiless function, ✔ cached by (routine, pointee) only (20664 to 20669), reason text "typed
  view: one `T` (`N` bytes)". `calloc`'s zeros are one clause per cell and per array element. The lowering
  has no view-specific code: the `OwnsBlock` atom is `block_atom` and `block_conj` (`L` 8687 to 8767, 8573 to
  8657). VIR's `OwnsBlock` has no count; `C` 2191 requires a `vlibc_` view to have no parameter.
- **One slot.** ✔ `block_lens` states `len(block_of(p)) == 1` (`L` 8507 to 8516), used by `block_pure`
  (8524), `block_conj` (8582), `block_rows` (8872, an `internal` row), `wblock_invariants` (26279 to 26284)
  and `owner_invariants` (26953 to 26957). ✔ **`block_cells` (`L` 8454 to 8470) returns exactly one cell for
  a scalar block**: its callers (`flags_kept_entry` 4778, `block_conj` 8583, `block_atom`'s return rows 8710,
  `block_rows` 8873, `contract_read` 12112, `call` 15924, `loop_places` 21080 and 21473, `loop` 24015, the
  `wblock_*` functions, `owner_invariants` 26929, `owner_rows` 27108, `owner_flag_rows` 27249) all inherit
  the assumption. The token (`tok_slot`, ✔ `L` 8499 to 8502, which ignores the offset) and the leak rows
  (`forperm t: Ref [t.tok]`, 19464, 24497 to 24501) are per block and assume nothing about slots.
- **Offset 0.** `holds_token` (`L` 4181 to 4187), `held_updates` (4235 to 4241), the owner value rows ✔
  (5235 to 5242, 5338 to 5344, 5520 to 5525: the primary guard), `block_pure` and `block_conj` (8522, 8577),
  ✔ `block_rows` (8866 to 8867: `invalid-free` "may not be the start of an allocation", written after the
  token row), `leak_exemption` (19378 to 19380, 19410 to 19413, 19436 to 19439), the loop auto-invariants
  (26281, 26954), `flag_follows` (27041 to 27050). ✔ `loop_token_exemption` (`L` 25754 to 25803) has **no**
  offset conjunct in any of its three terms: it is sound only through the owner value rows. The lint:
  `owner_assignment_ok` (`P` 3543 to 3559), `has_offset_zero` (4577 to 4581), `forperm_exemption_problem`
  (4623 to 4650), `carried_term_family` (4595 to 4620).
- **`owning(n)`** is accepted on parameters only, as a borrowed `owns_range(p, n)` (`E` 6307 to 6318); it is
  rejected on a function (`E` 5753 to 5759), a variable (16892, 17001 to 17007) and a member (29265 to
  29270). VIR's `owning` is a `bool` in five places (`H` 195, 247, 309, 766, 885).
- **`owns_block`'s operand** (`spec_block_atom`, `E` 21020 to 21134): one argument ("the two-argument form is
  vlibc's own", 21054 to 21060); the root a formal, a global or the result (21109 to 21118: "a local or an
  element: M4.5e2"); in an invariant `invariant_block_atom` (21142 to 21223). `&p[1]` as the operand never
  reaches 21116: `expr()` rejects it first at 18778.
- **The lint.** ✔ `view_problem` (`P` 4235 to 4501) requires a parameterless header, exactly four lines and
  the prefix ending in `len(block_of(res)) == 1` (4251, 4259, 4273 to 4279); a `calloc` view's tail must be
  per-element zero clauses (4446 to 4480). `lint_quantified_rows` skips a view's lines only if `lint_views`
  accepted them (9702).
- **vlibc** (`third_party/vlibc/include/vlibc/stdlib.h`, pinned at `6e41fbe`; the working clone is
  `~/Documents/cerastes/vlibc`): `malloc`, `calloc`, `free` and their `vlibc_` twins have contracts;
  `vlibc_realloc`, `vlibc_aligned_alloc`, `vlibc_free_sized` and `vlibc_free_aligned_sized` are declared
  without one (lines 83 to 86), and the four standard names are **not declared at all**. `vlibc_realloc(p,
  0)` returns NULL and frees nothing; `vlibc_free_sized` and `vlibc_free_aligned_sized` abort on a size or
  alignment that is not the block's. **No function of vlibc returns an allocated array** other than the
  allocators (searched: `strdup`, `strndup`, `getline`, `getdelim`, `realpath`, `asprintf`, `reallocarray`,
  `wcsdup`: none), so a range atom based at `result` stays in M8.
- **Evidence.** The n-slot fixtures are M4.5a's hand-written spikes and differ from the emitted text (record
  0047 item 6, "Fixture differences"): `e2_malloc_free.vpr` (`malloc_int(n)`, `BLK(p)` quantified over `len`,
  flags stated `!d`), `e2_double_free_fail.vpr` (`free(p + 1)`, the offset row before the token row),
  `s26_member_malloc_struct_array.vpr`, `s43_f_*` (an owner holding `&p[1]`: the missed leak and its fix).
  `s43_d_heap_array*.vpr` is a one-slot block beside an automatic array. The nearest emitted text is
  `agg_array_alloc_method` (`L` 1152 to 1318: `alloc_arr_<struct>(n)`, per-leaf quantifiers, no token, flags
  `!d`, `1 <= n`) and `zero_arr_<t>` (`L` 1663 to 1680), both pinned exactly by the lint.

**Traps of the heap parts** (each fail closed today behind `allocation_view`'s size check; the first heap
sub-step makes each loud before that check is touched):
1. **T1, unsound if missed.** With `len == n` stated and `block_cells` left alone, `free` would check and
   consume slot 0 only: `p[1] = 0` after `free(p)` would verify.
2. **T2, unsound if missed.** Sequencing registers a block site's cells through `block_cells` (`L` 15924 to
   15938): `p[1] + (free(p), 0)` would lose its `unsequenced` row.
3. **T3.** The view cache is keyed by (routine, pointee): a one-object call and an array call of one `T`
   would share whichever view was built first, with its reason text.
4. **T4.** `allocation_view` discards the size values: a view with a count that is not threaded from the
   call is a trusted contract whose length is unconstrained.
5. **T5, unsound if missed.** `loop_token_exemption`'s terms have no offset conjunct: every update of an
   owning pointer goes through the owner value rows.
6. **T6.** `tok_slot` ignores the offset: `free(&p[1])` passes the token row today and fails at the offset
   row. Every new row that reads a token through a pointer has an offset row beside it.
7. **T7.** `flag_follows` matches cells by member path only (`L` 27039): with n slots it must match the slot.
8. **`internal` rows a wrong program can then reach:** `block_rows`' "the lengths of a block" (an array
   block passed to an uncounted `owns_block` callee, or freed through a one-object view), the owner carriers'
   `len == 1` (an array block stored into a plain owning local), the heap-only `WF` conjunct. Each becomes a
   user row or a rejection at the C line (item 17), or the part leaves exit 3s behind.
9. The count's arithmetic: `len == n` is read from `n * sizeof(T)`, which is safe only because the product
   is encoded through `expr()` under record 0022; `calloc`'s exact product (record 0047 item 1) needs the
   same at run time; a size that is not a multiple of `sizeof(T)` is excluded today only by the equality
   check at `E` 20843.

### 5.6 Pins, literals, fixtures, pages

- **88 test files name M4.5e2** (none in `doc/`); 33 of them hold rows of this plan's themes (section 11).
  The other 55 name it for forms that are M8's or M4.5e4's now (Part W re-pointed the `src/` literals, not
  the tests' `Pins:` comments): a session re-points the ones it touches (question 443 (a)).
- **`src/` literals that still say M4.5e2:** 25 in scope (`E` 178, 180, 182, 12610, 10009, 10032, 10043;
  5758, 17005, 29269, 20821, 20848, 20871, 21116, 21204; 12936, 13535, 13605, 13738, 13950, 18782; `C` 4285,
  4710; `E` 15292, 8136); 11 with two homes (`E` 2303, 8232, 8234, 13792, 13807, 14551, 14552; `C` 2039,
  2874, 2875, 5998); 8 with no row in `plan.md`'s table (`E` 1569, 1728, 2433, 4987, 14023, 14567; `C` 2845,
  2868), which Part W proposed for M8 and which are re-pointed to M8 by the part that touches their function.
  `internal/pending/m4.5e1e2f/reports/repoint-table.md` has the classification.
- **No pin exists** for `p++`, `p += i`, `p + i` in a contract, `owns_range(p + 1, …)`, `owns_block` of a
  local or an element, or question 343.
- **Pages** (`doc/modules/ROOT/pages/`): `memory.adoc` 66 to 68, 688 to 708, 1068 to 1072, 1142 to 1156,
  1229 to 1255, 1392 to 1396, 1629 to 1660, 1688 to 1698, 1741 to 1764 and "What is not supported yet" (2388
  on: 2400 to 2403, 2419 to 2421, 2452, 2476, 2484 to 2490, 2500 to 2501); `annotations.adoc` 306 to 307,
  513 to 514, 535, 680 to 683, 960 to 985, 1044 to 1049, 1405 to 1412; `error-messages.adoc` 751 to 758
  (`out-of-bounds`), 802 (`pointer-comparison`), 877 to 880 (`invalid-free`), 930 (`leak`); `verifying.adoc`
  150 to 170, 1308 to 1316; `tutorial/arrays.adoc` (sections at 9, 39, 61, 105, 138, 189; "What is next" at
  253), `tutorial/heap.adoc` 258 to 260, `tutorial/index.adoc` 89 to 93 (which says pointer arithmetic "gets
  its chapter": corrected to "a section of the arrays chapter", question 461), `overview.adoc` 101.
- **The port.** No array insertion sort exists in `~/Documents/verifast` (branch `generic2`, `0fb63506`):
  the benchmark is written for cerastes and has no line map. Candidates for M4.8's differential set, listed
  and not owed: `examples/mergesort_and_binarysearch.c` (pointer arithmetic and `malloc(n * sizeof(int))`),
  `examples/quicksort.c` (`*(a + j)`), `examples/array_of_struct.c`. `internal/differential.md` does not
  exist (M4.8).

### 5.7 Corrections to the older inventory

Its fact 1: the lint's `alloc_contract` pins `alloc_<t>` (an address-taken local), not the heap; the heap's
`len == 1` pin is `view_problem`'s prefix. Its fact 9: `owns_block(&p[1])` is rejected at `E` 18778 and never
reaches 21116. `ptr_offset` is not a field in `src/`: the offset is `variant.address.offset`, in bytes.
`plan.md`'s "vlibc's `calloc` and `realloc` contracts (record 0050 item 6)" is wrong: `calloc` has its
contract, and item 6 is about the four functions declared without one. There are no `s24*` fixtures (S24's
battery is the `e2_*` files; `e2` there means the encoding E2, not this session).

## 6. Step 0 (execution starts here; every session runs it on its own base)

1. **Orchestrator.**
   - **The base.** `git fetch`. The session's branch and worktree exist (the planning commit made the first;
     the closing session of `<k>` makes `<k+1>`'s). **The base is the branch's tip; it must contain this plan
     and the commit the last full check passed on** (handoff §1 names it); if not, stop and say so. If
     `origin/main` or local `main` holds commits the branch lacks, merge them into the branch (a merge, never
     a rebase; a conflict goes to the owner). **If the main checkout holds uncommitted inline answers of the
     owner in `internal/handoff.md`, commit them on local `main` as written first** (precedent `8a323319`).
     Say in status which commit the base is, and which model and effort this session runs at.
   - **The worktree.** Submodules with `--reference` to the main checkout's module stores (edg, silicon, then
     silver; vlibc); `scripts/bootstrap.sh`. Older worktrees and refs are left alone. `npm ls
     @antora/logger` in `doc/` shows one hoisted copy. CI is recorded only.
   - **The date and the box rule.** `date -u`; which table is in force; whether the date is past 2026-12-06.
   - One batched question to the advisor, to check that it answers.
   - **Record 0065** (the first session: filed from section 7, as a draft, while the probe and the spikes
     run; revised by their tables before the first `src` change is briefed; advisor checkpoint 1; it goes
     into Commit 1 with P86's and the spikes' paragraphs and fixtures. A later session amends it before each
     part's code).
2. **edg-backend.** `build/m4.5e2/box.env` (`CERASTES_BOX_DIR=cerastes-e1e2`, `CERASTES_BOX_PREFIX=cerastes-e1e2-`,
   the capped table and the window's, `CERASTES_BOX_ENV` naming itself). The lanes: `df -h` first; earlier
   sessions' `build/e1e2*-*` directories are left alone unless the disk is too short (then say what would be
   removed and wait). Ship the base to each lane, `git status --short` empty there, rebuild; one
   ship–build–run round trip is timed. The baseline before any change to `src/`: `scripts/regen_vpr.py` and
   the VIR self-test's output into the `base` lane's `build/e2-base/`; frozen binaries kept in `work`
   (`build/e2-frozen/`).
3. **test-mutator, on the frozen build** (lane `work`, both modes): **R1**, today's rows of every pin file
   section 11 names for the session's parts (each must be what section 11 says; a difference goes to the
   orchestrator before anything is flipped), **and, in the session that runs a flip, the list of existing
   test files the flip is expected to change** (Flips X: a structure pointer passed or returned; Flips D1:
   a function that assigns a range parameter and has a loop), read from the baseline's kept Viper; **R2**, the forms with no pin (section 5.6): one probe file
   each, their outcomes recorded (they become the staging pins of Commit 1); **R3**, `scripts/rejections.py
   build/m4.5e2/s0/rejected-base.txt`. These are the only `run_tests.py` runs before the first joined proof.
4. **lint-owner.** The reference: the current lint's problem lines over the regeneration and the self-test
   output. Then, from the spikes' fixtures as they land, a first reading of which new shapes the lint refuses.
5. **il-analyst-1: P86 (the first session), then the session's spike** (section 7's tables; section 4's
   table says which session runs which), each row's outcome written into
   `internal/il-inventory.md`'s chapter `## M4.5e2` with the file and an excerpt it produced; kept fixtures
   under `tests/viper-smoke/memory/s5<n>_*.vpr` (cap 40 per spike). **Spikes start from the kept Viper of an
   existing test** (`build/cerastes verify --keep-vpr`), edited by hand to the row under test: the M4.5a
   `e2_*` fixtures predate the emitted prelude and are read, not extended.
6. **A session that starts a part planned more than one session ago** (method item 11): the il-analyst and
   edg-backend re-locate every site of that part's list in section 5 by function name and report what moved,
   what is new and what is gone, **before** its first sub-step; for the first heap session that report is a
   table with a row per bullet of 5.5 and per trap.

## 7. Record 0065: the rule text the orchestrator files (and amends before each part's code)

**Header of the record:** status "draft" until Commit 1, then "accepted for the items built" at each
session's close; the owner's answers 444 to 449 and 229, 236, 237, 260, 343, 354, 427 with their words; the
planner's defaults 450 to 465; the facts P86 and S51 to S54 as they arrive; **amends** 0028 (items 2, 3, 6,
11), 0032 (item 7), 0037 (item 12), 0038 (item 3), 0039 (items 3, 5), 0047 (items 1, 2, 4, 6, 7, 10, 11),
0050 (items 3, 6), 0052 (item 3), 0054, 0059 (items 1, 4, 10), 0060 (items 1, 3, 11, 13), 0061 (items 3, 12),
0063 (items 1, 9), 0064 (items 7, 15), each with a dated amendment line when its part lands.

**1. Scope.** In: the parts of section 1's table. Rejected, each with a diagnostic naming its home and a pin:

| Construct | Home |
|---|---|
| two range atoms, or a range atom and a cell atom, on one parameter (so `owns(a[i]) && owns(a[j])`, `owns_range(p, k) && owns_range(p + k, n - k)`) | M4.8 (record 0060 item 1) |
| an element atom or a range whose base is the result, a global, a member or a loaded pointer; an atom on a member of an element (`owns(p[i].x)`); a base offset that reads memory | M8, theme (c), the rest |
| pointer arithmetic, a pointer difference or an ordering comparison inside a `pure` function's body, or in a function a quantifier names other than as the read's index | M8 |
| arithmetic or ordering on `void *`, on a function pointer, on a pointer to an array; a comparison of a pointer with an integer other than a null constant | M8 |
| `p + i` on a row pointer, unless P86 (d) shows it shares the row branch of `&a[i]` | M8 (theme (e)) |
| `malloc(n)` and `calloc(n, 1)` for a `char` type | M4.6 |
| a heap array of structures with an array member, an `owning` member or a marked member; a heap array of owning pointers; `owns_block` of an element's value (`owns_block(pp[i])`) | M4.8 |
| an `owning(n)` count that reads memory or names a local or an assigned parameter; `owning(n)` on a member or a global with a count that is not a constant | M8 |
| a non-constant alignment argument | M8 |
| the theme (d) and (e) forms of `plan.md`'s table | M8 (M4.5e4 for question 397) |

**2. `p + i`, `i + p`, `p - i` in code** (0028 item 2). VIR's `ElemAddr` gains a form (`Subscript`, `Add`,
`Sub`) that says how the offset is computed and how the place is spelled; no other node is added for them.
The value is `loc(block_of(p), offset_of(p) + i)` (`- i` for `Sub`: exact subtraction, never a negation).
It is accepted exactly where `&p[i]` is accepted as a value, with the same rows in the same order: for a
base that is not a named array, `null-dereference` ("adds to `p`, which may be null"), `lifetime`, then
`out-of-bounds` with one past the end allowed ("forms `p + i` beyond one past the end of the object `p`
points into"). `a + i` on a named array is built over the array's address and draws the bound row only. The
integer operand is any integer type, its value the offset (no conversion; a plain `char` operand is not
`char_subscripts`: no compiler warns); an enumeration or `bool` operand follows the subscript's rule. **C++'s
`null + 0`** (0028 item 2) is S51 (b)'s row: built as 0028 says if the conditional value costs nothing
measurable; otherwise both modes require a non-null pointer and the limit is listed. The text and rows of an
existing `&p[i]` do not change in either mode.

**3. `*(p ± i)`** is `p[±i]`: one node, the place rows of record 0059 item 4 (`out-of-bounds` with `len <=
off`), spelled as written. **A plain `*p` keeps its rows** (the owner, 447): one past the end it is
`permission`, and the message of that row gains "…, or `p` may be one past the end of its object" (Flips P).

**4. `p - q`** (0028 items 2 and 3). A new VIR node, `PtrDiff`, of the IL's result type. Both operands have
one pointer type. Rows: `lifetime` for each operand; `pointer-comparison`, "subtracts `q` from `p`, which
may not point into one object" (`p != null && q != null && block_of(p) == block_of(q)`); `overflow` for the
result type. Value `offset_of(p) - offset_of(q)`. C++'s `null - null` follows item 2's branch.

**5. Ordering** (`<`, `<=`, `>`, `>=`; 0028 item 3). In code: `lifetime` for each operand; `pointer-comparison`,
"compares `p` and `q` for order, which may not point into one object" (both non-null, one block); value the
comparison of the offsets. An ordering against a null constant is rejected. `&s.x < &s.y` is reported
(members are different blocks: 0028 item 16's listed gap). `==` and `!=` are unchanged.

**6. Updates** (0039 items 3 and 5). `p++`, `++p`, `p--`, `--p`, `p += i`, `p -= i` on a pointer that is a
Viper local, a parameter's copy or a cell (an address-taken pointer, `*pp`, `s->p`, a global pointer, an
element of an array of pointers) are the assignment of item 2's value, built as `Assign`, `AssignE`, `Store`
or `StoreE` and nothing else; the postfix value is the old pointer. Sequencing is the integer forms': `*p++
= v` is accepted (the address is the old value), `*p++ = *p` is rejected or reported as the compilers and
record 0039 item 3 say for the integer analogue (the compiler cells decide the rejected set). **An owning
pointer cannot be stepped:** the update reaches the owner's value row and is `permission` ("owning `v`
receives a pointer that is not the start of a block the function holds"). A `ref_to_uninit` or `must_init`
parameter that is stepped and then passed on is `uninit_ref_initialized` under `--strict-init`.

**7. Annotations: values.** In a `requires`, an `ensures`, a loop invariant, a `check` and a measure:
- `p ± i` and `&p[e]` as values are item 2's term, with **the null and bound rows as obligations of the
  position**: rows of `f__wf` under the clauses before them for a contract (as a conversion's row is), an
  obligation line for an invariant ("this loop invariant forms `p + i` beyond …"), check rows for a `check`.
  No liveness row (a contract has no heap: 0037 item 7).
- **An ordering comparison in an annotation is a statement, not a check:** `p < q` means "both non-null, in
  one object, and `p` before `q`", and draws no row. So `p <= q && q <= p + n` says that `q` points into
  `p`'s range, **and `!(p < q)` does not give `q <= p`** (a must-fail test and a sentence on the page say so).
  `==` stays identity (0037 item 12).
- `p - q` in an annotation is the offsets' difference with the one-object row as an obligation of the
  position (`pointer-comparison`), so `q - p == k` is written after `p <= q`.
- Rejected in a `pure` function's body and in the function a quantifier names (item 1).

**8. Annotations: a range based at an offset.** `owns_range(p + k, n)`, `owns_range(&p[k], n)` and the
`reads_range` forms, `p` a pointer parameter and `k` an expression that reads no memory, in the positions of
record 0060 item 3. Meaning: record 0060 item 4 with the bounds `offset_of(p) + k` and `offset_of(p) + k +
n` and the trigger unchanged (`loc(block_of(p), slot)`); the shape line gains `0 <= k`. One range atom per
parameter stays (item 1): the key is the parameter. Partners need the same `k` and `n`. Call rows, return
rows, `f__wf` framing, the loop's range place (bounds at their entry values) and markers follow the bounds.

**9. Annotations: an atom on one element.** `owns(p[i])`, `reads(p[i])`, `owns(*(p + i))` are
`owns_range(&p[i], 1)` and `reads_range(&p[i], 1)`: the range of one element, under item 8's rules, with the
place spelled as written in every message. For a pointer to structures it is a range over one structure
(record 0064 item 7). It is accepted exactly where item 8's atom is.

**10. Quantifier and pure-application bases.** The pointer argument of `cerastes_forall` and of a `pure`
application may be `&a[c]`, `&p[c]`, `a + c`, `p + c` over a base the position already accepts, `c` reading
no memory; the read class's base is the root and the offset joins `i = q0 − offset_of(base) − c`.

**11. Question 343: the explicit row** (the owner, 448; 0028 item 11). Before a call, for each argument of
structure-pointer type, and before a `return` of a structure pointer: `permission`, "passes `&p[n]`, which
may point outside the structures this function holds" ("returns …"), asserting the `WF_S` that the callee's
`requires` (the function's `ensures`) states. **Uniform form first.** The narrow form (the row only in a
function whose body forms a structure pointer by an `ElemAddr` in value position) is built instead if the
uniform trial changes an existing test's outcome or takes one past 120 s (Flips X's table).

**12. A function that assigns its range parameter** (question 237; the owner, 467). Every `requires` range
atom of a pointer parameter is a range place, assigned or not: its base is the formal, which never moves. A
read or write through the moved copy is framed by the interval test and by nothing else. **This changes the
Viper of existing programs** whose function assigns a range parameter and has a loop (they verify today
when the loop does not use the parameter): Flips D1, its own commit. The narrow form (a range place for an
assigned parameter only in a function with a loop that reads or writes through that parameter's copy) is
built instead if the uniform trial changes an existing test's outcome or takes one past 120 s.

**13. A walking pointer.** A pointer local or parameter copy that a loop steps is related to its range by
the user's invariant (`a <= q && q <= a + n`; `cerastes_old(p) <= p && …` for a stepped parameter). What a
dereference `*q` then needs beyond that invariant (that `q` is the cell at its block and offset) comes from
the place S51 (c) names, **without changing the Viper of any existing loop**: by default a `WF` conjunct in
the automatic invariant for a pointer the loop assigns through item 2's or item 6's forms (the heap-only
conjunct of record 0047 item 10 already covers heap programs).

**14. `cerastes_old` in a loop invariant, and a range atom written in one.**
- `cerastes_old` (question 260): record 0061 item 12's design as written: a place `old` accepts in an
  `ensures`, rooted in a pointer parameter the function never assigns and never takes the address of, or a
  by-value parameter (its entry value, the pointer parameter's own entry value included: `cerastes_old(p)`);
  lowered as Viper's unlabeled `old(…)`; its framing an obligation line (`permission`: "this loop invariant
  reads the entry value of `p[i]`, which the function's `requires` does not own"); under a quantifier's
  binder inside the function the quantifier names; not in a measure, not in a `check`; each refused shape
  with a message of its own. As a quantifier's *argument* it stays rejected (M8, question 443 (b)).
- A written range atom (`owns_range(q, m)`, `reads_range(q, m)`, an element atom) in a `CERASTES_INVARIANT`,
  `q` a pointer local, a parameter copy or item 8's base: S52 (c)'s row. Expected branch: the conjuncts of a
  range place under the atom's guard (the `WArr` shape), the amount taken from the first slot at loop entry,
  an empty range holding the liveness fraction only. **Fallback, by the table:** it stays rejected, its text
  re-pointed to M4.8 with question 79's written atoms on moved pointers.

**15. Global initializers with an offset.** A pointer global, `static` local, array element or structure
leaf may be initialized with `&g[k]`, `g + k`, `&s.a[k]` or the decay of a member array, `k` a constant with
`0 <= k <= N`; `program_start` states the cell's value as `loc(B, k)` of the target's block (the member's
block for a member array). The byte offset is converted by the element size the front end reports, and an
offset that is not a multiple of it is rejected.

**16. Heap arrays: the size and the view** (amends 0047 items 2 and 11).
- **Accepted sizes** for a `T *` target (`T` not a character type): a product of exactly two factors, one of
  them the element size (`sizeof(T)`, `sizeof *p`, or a constant equal to it) and the other the count, in
  either order, each encoded through its original expression with every existing check kept; `calloc(n,
  sizeof(T))` and `calloc(sizeof(T), n)`; and today's one-object forms. The count is any integer expression
  whose value is non-negative; its conversion to `size_t` and the product keep record 0022's checks (P86 (g)
  names the row a negative count draws). Still rejected: a bare constant that is not `sizeof(T)`, a bare
  variable, a count of more than one factor, a size that is not syntactically a multiple of the element
  size.
- **The view** of a counted call takes the count: `(n: Int) returns (res: Ref)`, `requires 0 <= n`, and its
  block part states `len(block_of(res)) == n`, the token, the liveness cell and, **quantified over `0 <= k <
  n`**, each cell's permissions and `flag ==> range`; `malloc`'s flags stay unknown; `calloc`'s add **the
  quantified zero line** (flag set and value zero over the same range), which lifts the limit of 24 values
  (question 354) for a counted view and for an array member above the cap. A structure accepted today with
  at most 24 values keeps its per-element clauses (no existing Viper changes: question 453). The view's
  reason text says "an array of `T`", and the cache key tells a counted view from a one-object view. A count
  of zero gives a block of length zero (C23 7.24.3: null, or a pointer that is not used to access an object).
- **Sound because** the model of 0028 item 2 interprets a fresh block of `len` n; the count is the
  mathematical value of the count expression, and a wrapped product was an error before the view was called.

**17. `free` of an array block, and the rows that become reachable** (amends 0047 items 4 and 6).
- **A pointee type is array-allocated in a unit** when the unit holds a counted view call, a `realloc` or
  an aligned form for it, or a counted block site of it, called or not; the test is on the VIR type that
  names the value fields (record 0032: `long` and `long long` share one). For such a type, in that unit, the
  deallocation view and the free rows are **length-generic**: the token and offset rows as today, then one
  marked range row per field over `[0, len(block_of(p)))` ("frees `p` without owning all of it",
  `invalid-free`) in place of `len == 1` and the per-cell rows. **Every other program keeps its Viper byte
  for byte.**
- An uncounted `owns_block(p)` keeps meaning one object. In a unit where the type is array-allocated, the
  rows that state `len == 1` for it are user rows: at a call or a return through an uncounted block site,
  `permission`, "passes `p`, which may be an array of objects, where one object is owned"; at a store into
  an uncounted owner, `permission`, "owning `v` receives the start of an array; write `owning(n)`".
- **Sequencing** beside a call that holds an array block uses the range form of 0028 item 13. **Leaks** are
  unchanged (one token per block). **`free(p + 1)`** is `invalid-free` at the offset row, with its C test.

**18. An owner never holds an interior pointer** (re-argues 0059 item 10). The three owner value rows are the
rule: a value stored into an owning local, global or member is null or the start of a block whose token the
function holds. The record lists every write path to an owner (an assignment, an initializer, a compound
assignment and `++`/`--` of item 6, a store through a cell, an assignment inside an expression, a call
result, `p = realloc(p, …)`, a structure copy) and names the function in which each reaches a value row;
the audit round checks the list against the code. On that rule the loop exemption terms without an offset
conjunct, `flag_follows`' premise and the ending leak rows stay as they are, each with a C test that an
interior value is refused at the store. **`owns_block(&p[i])` and `owns_block(p + i)` are rejected at the
annotation** ("an element is never the start of an allocation").

**19. Loops over an array block.** A loop that touches memory takes a block the function holds through a
pointer local or an owner as a range place over `[0, len)` of the block at the holder's loop-entry value,
with record 0059 item 8's rows (the marked entry rows, the conjuncts, the back-edge rows) beside the token
and liveness carriers of 0047 item 10. **Whether a holder holds one object or an array is not known
statically, so in a unit where the type is array-allocated every holder of that type takes the
length-generic place** (item 17's test); elsewhere the one-cell place stays as it is. S53 (e) is its row.

**20. Heap arrays of structures.** `malloc(n * sizeof(struct S))` and `calloc(n, sizeof(struct S))` for a
structure whose leaves are scalars and pointers: the block part quantifies each leaf over the slots, with
the member-length facts per slot (the shape of `alloc_arr_<struct>`, with the token, `0 <= n` and the flags
of the routine). A structure with an array member, an `owning` member or a marked member is rejected (M4.8).

**21. `owns_block(p, n)`** (a counted block site). In user code the two-argument form names a whole
allocation of `n` objects of `p`'s pointee type (in vlibc's own contracts, on `void *`, the second argument
stays a size in bytes). Positions and rules are 0047 item 4's; its block part is item 16's with `len ==
n`; `n` reads no memory. An uncounted and a counted site never partner.

**22. `owning(n)` beyond parameters** (amends 0060 item 13, 0052 item 3). On a function: `ensures(result ==
NULL || owns_block(result, n))`, `n` over the parameters' entry values. On a local, a `static` local, a
global and a member: the owner holds `owns_block(v, n)`; `n` is a constant, or for a local a parameter the
function never assigns. The owner's value row gains `len(block_of(nv)) == n` (`permission`). P86 (i) names
where the front end keeps the argument for each target; a target for which it keeps none stays rejected.

**23. `realloc`** (amends 0047 items 1 and 2; question 120). A third shape, **(R)**: a `void *` result, a
`void *` parameter and an integer parameter, `requires(S != 0 && (P == NULL || owns_block(P)))`, and one
`ensures` that is either the old block untouched with a null result, or `owns_block(B, S) && resized(B,
P)`. `cerastes_resized` is a spec function for library contracts only, as `cerastes_zeroed` is. The typed
view takes the pointer and the count; a null result leaves the old block as it was; otherwise the old block
is consumed (any later use of the old pointer is `lifetime`), the new block has `len == n`, the cells below
the lesser of the two lengths keep their values and flags, and the rest are as `malloc` leaves them. The
result's type is its argument's (0028 item 1). `realloc(p, 0)` is `precondition` (C23 makes it undefined);
`vlibc_realloc` carries the contract token for token, so it is `precondition` there too although vlibc
defines it (listed). S54 (a) is its row.

**24. The sized and aligned forms** (the owner, 449; amends 0050 item 6).
- **The alignment fact.** In a unit that uses `aligned_alloc`, `free_sized` or `free_aligned_sized` (or
  their `vlibc_` twins), called or not, every block part carries a ghost cell beside the token holding the
  alignment the block was requested with: 0 from `malloc`, `calloc` and `realloc`, the argument from
  `aligned_alloc`. No other program's Viper changes.
- **`aligned_alloc(a, S)`**: shape (A) with `aligned(B, A)` (a library-only spec function). The alignment
  argument is a constant power of two not below `_Alignof(T)`, or the call is rejected.
- **`free_sized(p, S)`**: a deallocation with a size: `requires(P == NULL || owns_block(P, S))`; its rows
  add `invalid-free`, "frees `p` with a size that may not be the size it was allocated with" (the size
  against `len * sizeof(T)`), and "… which may have been allocated by `aligned_alloc`" (the alignment fact
  is 0). **`free_aligned_sized(p, a, S)`** the same with the alignment equal to the block's.
- The `vlibc_` twins carry the contracts token for token (0048 item 2). S54 (b) is their row.
- **Listed limit, fail closed:** a block that reaches a function through a user's `owns_block` has no known
  alignment fact (no annotation states one), so `free_sized` and `free_aligned_sized` of it are reported
  (`invalid-free`); plain `free` takes it. An annotation for the fact is an M8 entry.
- **The push order** (for the owner; handoff §2 of the session that lands H4): vlibc's header then uses
  `cerastes_resized` and `cerastes_aligned`, which exist only in the cerastes commit that declares them in
  `<cerastes.h>`. cerastes is pushed first; then vlibc's CI moves its `CERASTES_COMMIT` to that commit and
  vlibc is pushed; until then the pin is reported `NOT YET PUSHED` through the `local` remote.

**25. The lint.** New admitted shapes, each pinned exactly with twins and its mutation classes: the rows of
items 4, 5 and 11; an offset in a range atom's bounds; `program_start`'s pointer facts with a slot; the
counted view and its quantified lines; the length-generic free rows; the counted block site; `realloc`'s
view; the alignment cell. The offset-zero rules and the loop-carry exemption are not loosened.

**26. Categories:** none new. `pointer-comparison` gains the ordering and difference messages,
`out-of-bounds` the arithmetic messages, `invalid-free` the array, size and alignment messages,
`permission` the rows of items 11, 17 and 22. **Tags:** none new unless a compiler cell needs one.
**Facts:** P86, S51 to S54.

**The probe and the spikes** (il-analyst; every claim cites the file and an excerpt it produced; anything
outside a table goes to the orchestrator and is not built on).

| P86 (front end only, both modes) | Expected | Otherwise |
|---|---|---|
| (a) `p += i`, `p -= i`, `p++`, `++p`, `p--`, `--p` on a local, a parameter, `*pp`, `s->p`, a global pointer, an element of a pointer array: node kinds, operand order, result type | `eok_padd_assign`/`eok_psubtract_assign` and the four increment kinds, the target first | the form whose IL differs is rejected with a pin and its own text; the advisor |
| (b) `i + p`, `p - i` with `unsigned`, `long`, `char` and enumeration `i`: conversions on `i` | none inserted | the encoder strips exactly the conversions the probe shows, each named in the record |
| (c) `*(p + i)`, `*(i + p)`, `(p + i)[j]`, `&*(p + i)`, `&p[i] + j`, `a + i` on a named array, a member array, a row | no folding; a decay under the `padd` | a folded form is encoded from its original expression, or rejected |
| (d) `p + i` on a row pointer and on a pointer to structures | the base reaches `subscript_address`'s row and pointer branches unchanged | row pointers are rejected (item 1) |
| (e) `p < q` with a decay, `&a[n]`, a cast, a null constant | `eok_lt` and its kin over two pointer operands | the operand shape is rejected |
| (f) `p - q`: result type, its conversion to `int` | `eok_pdiff` of type `long` | the record names the type the probe shows |
| (g) `malloc(n * sizeof(T))`, `sizeof(T) * n`, `(size_t)n * sizeof *p`, `2 * sizeof(int)`, `calloc(n, sizeof(T))` and transposed, `realloc`, `aligned_alloc`, `free_sized`, `free_aligned_sized`: the argument trees; a negative `int` count | `multiply(cast(n), const)` keeping `constant.expr`; the cast draws record 0022's row | item 16's table lists exactly the spellings the probe shows a tree for; a count with no existing row gets an explicit `0 <= n` row (`overflow`) |
| (h) global initializers `&g[k]`, `g + k`, `&s.a[k]`, `&g[N]`, in C and C++ | a `ck_address` with a byte offset and a non-null subobject path | a form with no recoverable target stays rejected |
| (i) `owning(n)` on a function, a local, a global, a member: where the argument is kept, which names resolve | on the entity's attribute list, as for a parameter (P52) | a target with no argument kept stays rejected (M8) |
| (j) `p + 1` and `p < q` in each annotation position | the code's kinds, parameters as `enk_param_ref` in contracts and `enk_variable` in loop clauses | the position is rejected with a pin |

| S51 (Silicon; on the kept Viper of `array_sum_two.c`, `range_loop_search.c` and their kin) | Expected | Otherwise |
|---|---|---|
| (a) item 4's and item 5's rows: positives verify, each twin fails at its one row | as written | the row order that gives one error per twin is taken; the advisor if none does |
| (b) C++'s conditional value for `null + 0` | verifies, no time difference above 10% on three programs | non-null in both modes, listed (question 458) |
| (c) a walking-pointer loop over a parameter's range with `a <= q && q <= a + n` in item 7's meaning: what `*q` needs | the `WF(q)` conjunct of item 13; under 30 s alone | if the comparison's own meaning must carry it, item 7's meaning gains `q == loc(block_of(q), offset_of(q))` for both operands; if neither verifies: the advisor, and Part D's walking loops are specified by an index (`q == a + i`) |
| (d) the same loop over a stepped parameter with its range place present and `old(p)` in the invariant | verifies; a twin whose pointer leaves the range fails at the access | item 12 is built with the exclusion kept for cell places; the advisor |

| S52 (Silicon; on the kept Viper of `range_call_*.c` and `forall_*.c` tests) | Expected | Otherwise |
|---|---|---|
| (a) a range atom with the bounds `offset_of(p) + k`: callee, caller, return, `f__wf`, a loop place | verify; each twin one error | the advisor; the default is to bind the offset base to a ghost formal |
| (b) an element atom as a range of one: call rows, a read `p[i]` in the same clause, time against a cell atom | within twice the cell atom's time | if slower, the element atom is still the range of one and the time is listed |
| (c) a written range atom in an invariant (the `WArr` shape): entry, back edge, an empty range, a stepped base | verifies; twins fail at marked rows, never at Silicon's own invariant check | it stays rejected (item 14's fallback); the advisor |
| (d) `old(…)` under a quantifier in an invariant, on as-built text (the tutorial's `inc_all`) | verifies; the off-by-one twin fails at `invariant-entry` | the advisor |
| (e) a quantifier whose base has an offset | verifies with the trigger over the root | the base is bound to a ghost formal; the advisor |

| S53 (before H1; on the kept Viper of `heap_*.c` tests) | Expected | Otherwise |
|---|---|---|
| (a) a counted view and the length-generic free rows; a one-object block of the same type freed in the same unit | verify; double free, `free(p + 1)`, a partly owned block and use after free each fail at one row | the advisor; nothing of H1's gate opens |
| (b) vacuity: `assert false` after each trusted call and at each method's start and end | each is reported | the trusted text is wrong: stop, the owner |
| (c) `calloc`'s quantified zero line at a symbolic `n`, and for an array member above 24 values; the `__wf` stack overflow that set the cap | verifies; no overflow at `n` symbolic and at 1,000 | the line is restated until it does; if none does, the cap stays for array members and the owner is asked |
| (d) sequencing beside `free` in the range form | the `unsequenced` twin fails at its row | the advisor |
| (e) a loop over an array block held through a local and through an owner | verifies under 30 s; the leak twin and the kept-element twin fail at marked rows | the loop place is listed as a false alarm with a pin (M4.8) only by the advisor's word |
| (f) heap arrays of two-leaf structures (for H2) | verify under 60 s | H2 is specified by the cost-shaped subset the spike shows; the advisor |

| S54 (before H4) | Expected | Otherwise |
|---|---|---|
| (a) `realloc`'s view: grow, shrink, a null result, `p = realloc(p, …)` into a local and into an owner, a use of the old pointer | verify; the use of the old pointer is `lifetime`; vacuity runs reported | the advisor; a contract the auditor does not accept is the owner's |
| (b) the alignment cell: `aligned_alloc` then `free`, `free_aligned_sized`, `free_sized` (must fail), a `malloc` block to `free_aligned_sized` (must fail) | as written, one row each | the advisor |

## 8. Parts, owners, proofs

`E`, `L`, `C`, `V`, `H`, `P` and the line numbers are section 5's. Each cell names the functions; record
0065's items say what each must do. Every part follows section 3 without being told again.

### Part A — values in code (items 2 to 5)

| edg-backend | il-analyst | lint-owner | test-mutator |
|---|---|---|---|
| `operation()`: cases for `eok_padd`, `eok_psubtract`, `eok_pdiff`; a helper split out of `subscript_address` (the base classification and the integer checks only: trap 4); `a + i` over `AddrOf(a)` (trap 5); `indirect_read` of a `padd` as the subscript place; `comparison()` 12603 to 12621; `describe_operation`; `returned_local_address` and the null-test detectors (trap 7); the quantifier guard keeps refusing `p + 1` (trap 8); **in annotations every new form stays refused until Part C**, by a flag whose refusal is the old text | **A0 traps:** 1 and 2 loud, each with a case. **A1** `H`, `V`: the form on `ElemAddr`, `PtrDiff`, their Builders and printer. **A2** `C`: the type rules for `PtrDiff` and for an ordering of two pointers of one type, in code; the Sequencer reads both operands. **A3** `L`: `elem_addr` with the form (the `Sub` offset, the texts, S51 (b)'s branch), no change to a `Subscript` node's text. **A4** `L`: `binary()`'s ordering branch and `PtrDiff` (rows of items 4 and 5). **A5** the message of `deref`'s, `store`'s and `cell_write`'s permission row (Flips P). Cases `e2a_*` | the rows of items 4 and 5 as admitted shapes; that Flips P changes no `.vpr` line | `tests/memory/ptr_arith_*` (cap 30): add, subtract, difference, each ordering; twins: past one past the end, before the start, a null pointer, a pointer whose object ended, two objects, a one-past `*(p + n)` (`out-of-bounds`) and a one-past `*q` (`permission`); a named array, a parameter under a range, a structure pointer, a member's address; the compiler cells for `a + 1` in a truth test, `p < NULL`, `*p++ = *p`; Flips A |

**Sub-step A5 is Flips P and is snapshotted, proved and committed apart from the rest of Part A** (method
item 8): Part A's joined proof, on the snapshot before A5, shows no `.vpr` and no `.map` difference in any
existing program; Flips P's proof, on the snapshot with A5, shows `.map` differences only in that message
(the inverse rule: the added clause removed, every line equals its baseline) and no `.vpr` difference.
The orchestrator greps `doc/` for the old message text: the Error messages page and the tutorial's
`console` blocks that quote it are updated in the same commit (handoff §6, "Tutorial upkeep"). **Audit
round A:** the rows
against 0028 items 2 and 3 position by position; the `Sub` offset for an unsigned and a negative operand;
`a + i` over a named array, a member array and a row; that nothing new is accepted in an annotation or a
`pure` body; trap 1; the texts in source terms; the C++ branch; that `==`'s rows are untouched; that `p + i`
on a structure pointer reaches no internal error but question 343's (a listed limit until Part X: the page
keeps its sentence for one more session).
**Commit 1** (record 0065, the inventory chapter, the spike fixtures, the staging pins) lands when the
record passes checkpoint 1; **Commit 2** is Part A without A5; **Commit 3** is Flips P.

### Part B — updates (item 6)

| edg-backend | il-analyst | lint-owner | test-mutator |
|---|---|---|---|
| `is_encoded_assignment_kind` and `operation()` for the two compound kinds; `assignment_parts` (both branches), `assignment_value`, `expression_statement`, on every target P86 (a) measured; the texts of the rejected targets | **B0 traps:** 6 (a case in which a stepped marked parameter is passed on), 9, 10 (a case per owner write path). **B1** `V`: the pointer arm of `compound_value` and of the `inc_dec` and `compound_*` Builders, built as item 2's value. **B2** `C`: `assign_value`'s typing, the Sequencer. **B3** `L`: nothing new is expected; whatever a case shows. Cases `e2b_*` | nothing expected; the measurement says | `tests/memory/ptr_step_*` (cap 26): each form on each target; `*p++ = v`, `*q++ = *p++` over two arrays; a loop walking a local array with `q == &a[i]` in its invariant; twins: one step too many, a step of an owning pointer (`permission`), a stepped `ref_to_uninit` parameter passed on (`uninit_ref_initialized`, `--strict-init`), an unsequenced pair; the staging pins of `p++` and `p += i` retired |

**Audit round B:** trap 6 first (every update kind against `assigned_params` and `settle_strict_init`); every
owner write path of item 18's list that Part B adds; the old value of a postfix form; a cell target's rows;
`bool += pointer` and the other IL oddities P86 (a) found, rejected. **Commit 4. Split point 1.**

### Part X — question 343's row (item 11; its own commit)

| edg-backend | il-analyst | lint-owner | test-mutator |
|---|---|---|---|
| the flip proof: every changed `.vpr` and `.map` line is the row or its map entry (the inverse rule: the row removed, the file equals its baseline); the count of changed files; the baseline retaken | **X1** `L`: the row at `call` for each structure-pointer argument and at `ret` for a structure-pointer result, through `wf_expr`, before the callee's rows; cases `e2x_*`: `&p[n]` passed and returned (one `permission` each, no internal error), `&p[0]` under a range (verifies) | the row as an admitted shape beside the call's and the return's rows | `tests/memory/negative/range_struct_past_end_*.c` (cap 8): the record's seven shapes of 0064 item 7 as tests (passed directly, through a local, returned, to a `live` callee, to a range callee with count 0), each one error; the page's limit removed. **The re-run of every existing test whose Viper changed** |

| Flips X's table | Outcome | What is built |
|---|---|---|
| the uniform row, over the re-run | every outcome as before, no test newly over 120 s | the uniform row |
| | an outcome changes, or a test passes 120 s | the narrow row (a function whose body forms a structure pointer by a value-position `ElemAddr`), proved and re-run the same way |
| the narrow row | an outcome changes | stop: the owner |

**Audit round X:** that the row asserts exactly what Silicon's own check asserted (no verified program can
fail it); the narrow form's test of "forms a structure pointer", if taken; a result through a `?:`.
**Its own commit.**

### Part C — annotations (items 7 to 10)

| edg-backend | il-analyst | lint-owner | test-mutator |
|---|---|---|---|
| the annotation flag of Part A lifted position by position; `contract_element_address` for `p ± i` and `&p[e]` as values; `spec_range_atom` and its two "two homes" literals (trap 3); `spec_atom`'s element atom as a range of one; `forall_site`, `forall_base_ok`, the pure application's argument rules; the `pure` body's refusal (trap 4); every literal of 5.6's in-scope list re-read | **C0 traps:** 1 to 5. **C1** `L`: `elem_addr` in the contract modes (the term; the `f__wf` rows; Call and Ret substitution with the base bound first); the invariant obligation lines; `binary()`'s annotation meaning of an ordering and `PtrDiff`'s obligation. **C2** `C`: 2035 to 2040, 4705 to 4711, 2836 to 2876, 5988 to 5998. **C3** `L`: the offset in `range_atom_value`, the range leaves, the call rows, the returns, the framing interval, the range place's bounds, the partner test; the place's spelling. **C4** the quantifier's and the application's base offset. Cases `e2c_*` | a range atom's bounds with an offset in `requires`, `ensures`, call rows, loop conjuncts; a quantifier's index with a base offset; mutation classes: an offset dropped from one bound, the two bounds' offsets differing | `tests/memory/ptr_spec_*`, `range_offset_*`, `elem_atom_*`, `forall_base_*` (cap 44): `result == p + i`, `p <= r && r < p + n`, `q - p == k`; a callee taking `owns_range(p + 1, n - 1)`; a recursive fill over `(p + 1, n - 1)`; `owns(p[i])` and `reads(p[i])` with a caller holding an array; twins per row; **`!(p < q)` does not give `q <= p`** (must fail); the offsets of a partner differing (rejected); two atoms on one parameter (still rejected, M4.8); Flips C |

**Audit rounds C-a (the values, the ordering's meaning, `f__wf`) and C-b (the offset range and the element
atom):** an annotation that verifies something false through the "statement" meaning (negation, `?:`, a
guard, an `ensures` of a bodiless function); the bound row's hypotheses in `f__wf`; a caller's rows with a
derived base; overlap: an offset range against another parameter's range and against a cell atom of another
parameter; amounts for `reads_range(p + k, n)`; partners; the loop place's bounds after the parameter is
assigned (with Part D); that every M8 base still rejects. **Part C's commit. Split point 2.**

### Part D — loops (items 12 to 14)

| edg-backend | il-analyst | lint-owner | test-mutator |
|---|---|---|---|
| `old_c` and `indirect_read` for a loop clause (the shapes of 0061 item 12; a message per refused shape); `spec_range_atom` and `invariant_atom` for a written range and element atom (if S52 (c) admits it); `struct_range_carried` (trap 1) | **D0 traps:** 1 to 4. **D1** `L` 20322: range places for assigned parameters; the interval frame for a read through the copy. **D2** item 13's fact, as S51 (c) placed it. **D3** `old` in invariant mode: the unlabeled `old`, the `OLDFRAME` line, under a binder. **D4** the written range atom (`WArr`'s conjuncts under the atom's guard), or its refusal kept. **D5** a measure with a pointer difference. Cases `e2d_*` | `old(…)` in an invariant and under a quantifier there; the written range's conjuncts; the `WF` conjunct of item 13 | `tests/memory/ptr_loop_*`, `old_invariant_*` (cap 36): a fill and a search by a walking local; `while (n-- > 0) *p++ = 0;` over a stepped parameter with `cerastes_old(p)`; a copy `*q++ = *p++`; `decreases(end - p)`; the in-place loop; twins: one step too far, the invariant too weak, an entry value not owned, the pointer leaving its range; **the array insertion sort** (`tests/memory/insertion_sort_array.c` with one wrong twin); the tutorial's examples; Flips D |

**Sub-step D1 is Flips D1 and is snapshotted, proved, re-run and committed apart from the rest of Part D**
(method item 8; the owner, 467), after D0:

| Flips D1's table | Outcome | What is built |
|---|---|---|
| the uniform rule (every range atom of a parameter is a place), over the re-run of every existing test whose Viper changed | every outcome as before, no test newly over 120 s; the pin of question 237 verifies | the uniform rule |
| | an outcome changes, or a test passes 120 s | the narrow rule (a place for an assigned parameter only in a function with a loop that reads or writes through that parameter's copy), proved and re-run the same way |
| the narrow rule | an outcome changes | stop: the owner |

**Audit round D:** trap 3 first (a moved copy framed by a key); item 12 against a function that assigns its
parameter to another object; `old` of a place the `requires` does not own, of an address-taken parameter, of
a marked parameter; the written range's amount with a callee that kept a fraction, an empty range, two
written ranges that meet; that outside Flips D1 no existing loop's Viper changed. **Flips D1's commit, then
Part D's.**

### Part E — global initializers (item 15)

| edg-backend | il-analyst | lint-owner | test-mutator |
|---|---|---|---|
| `address_target`, `address_constant`, `read_global_init` and the array-element and structure-leaf readers: the slot from the byte offset and the subobject path; C++'s folded forms | `H`: a slot on `Global` and `GlobalLeaf` targets; `C` 1126 to 1135, 1181 to 1184; `L`: `program_start`'s five sites (`loc(B, k)`); cases `e2e_*` | `program_start`'s pointer facts with a slot, pinned; mutation: the slot changed | `tests/memory/global_ptr_offset_*` (cap 14): each form, one past the end formed and not read, a `static` local, a structure leaf; twins: a wrong slot, a read one past; Flips E |

**Audit round E** with a **lint round** (every lint change of the session). **Part E's commit. Split point 3.**

### Parts H1 to H4 — the heap (items 16 to 24; each begins with Step 0's re-survey)

| Part | edg-backend | il-analyst | lint-owner | test-mutator |
|---|---|---|---|---|
| **H1** | `allocation_view`: item 16's size table, the count threaded (T4), the cache key (T3); `heap_view` with a count; `heap_call`'s deallocation; the "array-allocated" test per VIR type; `spec_block_atom`'s element refusals | **H1-0 traps:** T1, T2, T6, T7 and trap 8 loud, each with a case, **before `E` 20843 is touched**. **H1-1** VIR: a count on `OwnsBlock` and on a view; `C` 2148 to 2197. **H1-2** `block_lens`, `block_conj`, `block_pure`, `block_cells` with a range part, the return rows. **H1-3** `block_rows` length-generic; the user rows of item 17. **H1-4** `call`'s sequencing in the range form; `contract_read`. **H1-5** the loop place of item 19 (`loop_places`, `loop`, the carriers). **H1-6** item 18's list checked site by site; `free(p + 1)`. Cases `e2h1_*` | `view_problem`'s counted branch (header, `requires 0 <= n`, `len == n`, the quantified lines, the zero line), pinned exactly; the length-generic free rows; mutation classes: a bound dropped, `len` restated, a field's line dropped, the zero line widened | `tests/memory/heap_array_*` (cap 40): allocate, fill, read, free; `calloc` zeros read back at a symbolic index; twins: an index at `n`, a read before a write, a leak, a double free, `free(p + 1)`, a use after `free`, an array block to a one-object callee, a count of zero dereferenced, a product that wraps; Flips H1; the tutorial's heap example |
| **H2** | the structure branch of the view; the rejected element types | the per-leaf quantifiers and per-slot member lengths in `block_conj`, `block_rows`, the loop place; cases `e2h2_*` | the structure view's clause sets against `alloc_arr_<struct>`'s shape | `tests/memory/heap_array_struct_*` (cap 24) |
| **H3** | the two-argument `owns_block` in user code; `owning(n)` on the four targets (P86 (i)); the count's rules | the counted site in `block_atom` and its rows; `owning` with a count in VIR; the owner value row's length; the owner carriers; cases `e2h3_*` | the counted site and owner rows | `tests/memory/owns_block_n_*`, `owning_n_*` (cap 30); Flips H3 |
| **H4** | **first, in both repositories, the shape reader** (`recognize_heap_shape`, with `cerastes_resized` and `cerastes_aligned` in `include/cerastes.h`) while vlibc's header is unchanged; then vlibc's header (the four standard names and the four `vlibc_` twins) in the clone, read through `CERASTES_VLIBC_SRC`; the typed views; the pin move through the `local` remote | `realloc`'s view and its rows; the alignment cell in `block_conj` and the free rows; `C`'s view rules; cases `e2h4_*` | `realloc`'s view and the alignment cell pinned; their mutation classes | `scripts/vlibc_contracts.py` (the new shapes, first) and `tests/vlibc/trusted_contracts.txt` (a golden: the auditor reads it); `tests/memory/realloc_*`, `free_sized_*`, `aligned_alloc_*` and `tests/vlibc/` twins (cap 34); Flips H4 |

**Audit rounds H1-a (the trusted text: unsatisfiable, a pair stated twice, a fact not true of C; the count's
arithmetic; T1 to T7), H1-b (the rows, item 18's list, loops), H2, H3, H4-a (the contracts in vlibc's header
against C23 7.24.3 and the golden), H4-b, and a lint round before each session's last commit.** Commits:
one per part; **split points after each.**

## 9. Order of work, split points, cuts, sessions

**Order:** Step 0; Commit 1; A; B; X; C; D; E; H1; H2; H3; H4. Within a part the il-analyst's sub-steps run
in the order written; edg-backend and the test-mutator work ahead; the lint-owner follows each snapshot.
**The close-out, whatever commit is a session's last:** the doc examples (test-mutator); the pages
(orchestrator, drafted during the waits); `internal/encoding.md` and the developer guide's trusted-method
list (edg-backend); the amendment lines in the records the built items amend; the last audit's fixes in one
batch; the closing short read of what changed after the last round; the preflight; advisor checkpoint 5; the
box check; the session's new tests once on the Mac; record 0065 accepted for the items built;
`internal/pending/m4.5e2/s<k>/`; status, handoff, `plan.md`.

**Split points** (question 310). After each commit the orchestrator writes into its log `git diff --numstat
<base> -- src/ include/` without the self-test cases against section 1's sizes, the hours used, and the next
part's estimate from this table (hours with all four agents working, tests, lint and its audit round
included; add a third outside the window):

| Step 0 | A | B | X | C | D | E | H1 | H2 | H3 | H4 | close-out |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 2 (1 in a later session; 1.5 where a spike runs: before C, H1 and H4) | 3.5 | 2.5 | 1.5 | 5 | 4 | 2 | 6 | 3 | 3.5 | 4.5 | 3 |

**The next part starts unless hours used + its estimate + the close-out would pass twelve;** otherwise the
session closes at this commit. The decision and its numbers go to the advisor (checkpoint 3) and into the
status entry; the owner is not asked. **The owner is asked** only if a part already begun would pass the
cap, or if the orchestrator's own context will not carry what is left of it. Expected by these numbers:
**(1)** Step 0, A, B (11 h); **(2)** X, C (11 h); **(3)** D, E (10 h); **(4)** H1 (10.5 h); **(5)** H2, H3
(10.5 h); **(6)** H4 (9 h). **The next session** runs from this same plan and from record 0065, started with
the same command and `M4.5e2, session <k>, from Part <X> (.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md)`;
the closing session creates its branch and worktree and writes their names into handoff §2.

**Sessions used against planned** ("Against depth", rule 3): `plan.md`'s figure is 5 (likely 6 to 7). Each
status entry states the sessions used against it. **At the close of a tenth session the next step is a
question to the owner** whether to continue, re-order or cut.

**Fail closed between parts.** What a later part lifts is rejected by the encoder at its C line and refused
by `check.cpp`, with its pin. A session that closes at a split point leaves the later parts' pins as they are.

**Cuts.** A cut is taken only by a table of section 7 or 8 or on an audit finding with the advisor; **time is
never a reason** (a part that does not fit moves whole to the next session). The tables' fallback branches
are the pre-agreed cuts. Beyond them, in this order, each to the home named: (1) the written range atom in
an invariant (M4.8); (2) `owning(n)` on a member and a global (M8); (3) C++'s `null + 0` (listed); (4)
`a + i` on a row pointer (M8); (5) a measure with a pointer difference (M8). **Not cut without the owner:**
Parts A, B, C and D's items 12 and 13 and `cerastes_old` in invariants (M4.6 waits on them); question 343's
row; heap arrays of scalars with `calloc` and `free`; heap arrays of structures; `realloc`; the sized and
aligned forms (the owner, 449); `owning(n)` on a function and a local.

## 10. Tests

In `tests/memory/`, negatives in `tests/memory/negative/`, `.c` in `c23, c++20` unless a row is one mode's
(vlibc's allocator tests are C only); each positive has a twin failing for one reason at one line. **Caps**
(audit-requested files on top): A 30, B 26, X 8, C 44, D 36, E 14, H1 40, H2 24, H3 30, H4 34: **286 in
all.** For every part: one positive and one error twin per rule of the record's item, one pin row per
rejected form of item 1's table; section 3's item 6 shapes every program; the first run of each file is
timed (section 4, rule 3).

**The VIR self-test:** the session's cases in its own `selftest_cases<nn>.inc`, one `#include` and one
`define_*` call per group; `VIR_CASES_MIN` (`scripts/check.sh`, edg-backend's) is 3644 at the base and is
set to the final count in each session's preflight. A case that pinned a refusal a part lifts is removed or
re-pointed **by name in the il-analyst's report**.

## 11. Flips (pre-approved with this plan; any other changed outcome goes to the owner)

Step 0's R1 checks each row on the frozen build before anything is touched. In a file with several rows a
lifted row keeps its line with a comment in place of its lost `expect:` line, and the lifted construct gets
a positive of its own with an error twin; **a pin file whose rows are all lifted is deleted** (404). Paths
are in `tests/memory/negative/` unless a directory is named.

- **P (the owner, 447; its own commit, after Part A's).** The `.map` of every existing program with a `*p`
  permission row changes in that row's message; no `.vpr` changes; no outcome changes.
- **A:** `array_reject_pointer_arith.c` L12, L17, L22 (deleted). `reject_struct_member_arith.c` L15 and
  `global_address_arith_cpp.cpp` L12 lose their rejection: **each file is deleted and its program returns
  as a new test that expects `error pointer-comparison`** at the comparison (an address one past a member or
  a global against another object: 0028 item 3). `global_array_reject_expressions.c` L37 (`g + i` in code).
- **B:** the staging pins of `p++` and `p += i` (Commit 1's), retired.
- **X (the owner, 448).** The `.vpr` and `.map` of every existing program that passes or returns a structure
  pointer gain the row; no outcome changes (Flips X's table).
- **C:** `array_reject_element_atom.c` L9 (deleted); `range_reject_address_in_contract.c` L10 (deleted);
  `range_struct_reject_later.c` L26, L33, L45 (L39 `owns(p[1].x)` stays: M8; L58 with Part D; L67 M8; L74
  M4.8); `forall_reject_base_address.c` L15, `forall_reject_base_arithmetic.c` L15,
  `reject_pure_argument_address_in_check.c` L19, `reject_pure_argument_address_in_contract.c` L18 (each
  deleted). `global_array_reject_expressions.c` L47 (`owns(&g[1])`), `array_rows_reject_forms.c` L17 and
  `array_struct_reject_loop_pointer.c` L18 **stay rejected** (a global base, a row base, a structure atom's
  element: M8), their texts re-pointed.
- **D1 (the owner, 467; its own commit).** The `.vpr` and `.map` of every existing program whose function
  assigns a range parameter and has a loop gain that parameter's range place (Step 0's R1 of that session
  counts the files); no outcome changes but the pin's below (Flips D1's table).
- **D:** `range_loop_pin_assigned_param.c` (`error lifetime @ L17`, a pinned false alarm: **deleted with
  Flips D1, and its program returns as a positive** `range_loop_assigned_param.c` with an error twin);
  `old_loop_invariant_reject_cell.c`, `_elem.c`, `_scalar.c` (each two rows at L14; deleted);
  `range_reject_range_in_invariant.c` L14 and `range_struct_reject_later.c` L58 (lifted if S52 (c) admits
  the written range; otherwise they stay, re-pointed to M4.8).
- **E:** `global_array_reject_initializer_address.c` L12, L13 (its two `frontend-warning` rows are re-read at
  R1); `struct_array_reject_expressions.c` L18.
- **H1:** `reject_malloc_size_array.c` L11 and `reject_calloc_size_count.c` L11 (deleted);
  `reject_malloc_size_variable.c`, `reject_malloc_size_wrong_constant.c` and `reject_malloc_size_zero.c`
  **stay rejected** (a bare variable, a bare constant, a bare zero: item 16), their texts rewritten;
  `struct_array_heap_calloc_over_cap.c` L18 (lifted: the quantified zero line). `array_ptr_heap_free.c`
  (`error invalid-free @ L17`) and `array_ptr_heap_store.c` (`error permission @ L17`) stay as they are.
- **H3:** `range_owning_reject_function.c` L9, `reject_owning_count_local.c` L11 (deleted);
  `reject_owning_field_count.c` L9 and `reject_owning_global_count.c` L9 (lifted for a constant count; a
  row each added for the count that stays rejected); `array_rows_reject_owning.c` L8 stays (a row parameter:
  M8).
- **H4:** `reject_realloc.c` L11, `reject_realloc_cast.c` and `tests/vlibc/negative/reject_vlibc_realloc.c`
  L11 (`call_without_contract`; deleted); `tests/vlibc/trusted_contracts.txt` gains its rows (a golden: the
  reason is the four contracts; audit round H4-a reads it).
- **Stay as they are:** `array_one_past_read.c` (`error permission @ L13`: the owner, 447).
- **Re-expected from verified to anything, or from an error to another error:** none. If a part's
  `rejections.py` run or a joined proof shows one, **it goes to the owner before it is touched** (invariant 1).
- **`Pins:` comments and rejection texts** of a file a part touches are re-pointed to the home section 7
  item 1 gives (the standing pre-approval for messages and `Pins:` comments).

## 12. Docs (invariant 8; every example is a test)

- **`memory.adoc`:** "Comparing pointers" gains the ordering comparisons and the difference (and loses its
  not-yet sentence); a new section "Pointer arithmetic" after "Arrays" (forming, one past the end, `*p`
  against `p[i]`, stepping, what an owner may hold); "Ranges in contracts" gains the offset base, the
  element atom and the assigned parameter; "Ranges of structures" loses question 343's limit; "Facts about
  every element" gains the base forms; "Global variables" the initializers; "Loops" the walking pointer,
  `cerastes_old` and the written range; "Allocated memory" gains arrays on the heap, `calloc`'s zeros,
  `owns_block(p, n)`, `owning(n)`, `realloc` and the sized and aligned forms; `#not-yet` updated in every
  session with section 7 item 1's table.
- **`annotations.adoc`** (the specification functions' arguments, `owning(n)`, `cerastes_old`, **the meaning
  of an ordering comparison in an annotation and that its negation is not the opposite ordering**),
  **`error-messages.adoc`** (`pointer-comparison`, `out-of-bounds`, `invalid-free`, `permission`'s new
  messages, each with a must-fail example), **`verifying.adoc`** (vlibc's contracts; the not-supported list),
  **`overview.adoc`** 101.
- **The tutorial** (record 0049 item 4): `tutorial/arrays.adoc` gains "Pointer arithmetic" (a walk over a
  range with a pointer, its invariant, its off-by-one twin) and "An in-place loop" (handoff's `inc_all`,
  kept in section 15) with Part D, and "What is next" is rewritten; `tutorial/heap.adoc` gains "An array on
  the heap" with H1; `tutorial/index.adoc` 89 to 93 is corrected (a section, not a chapter).
- **`internal/encoding.md`** and the developer guide's list of trusted methods and pinned assumptions (the
  counted views, the zero line, `realloc`, the alignment cell; `soundness.adoc` 61 to 67);
  **`internal/il-inventory.md`**: the chapter `## M4.5e2`.
- In `doc/`, C++ in prose is `pass:[C++]`.

## 13. Questions, stops, acceptance

**Every question goes to the advisor first** (the owner, 2026-11-25). An agent's question goes to the
orchestrator; the orchestrator states it to the advisor with the facts and a recommended answer, **saying
first whether the matter is fail closed or unsound**; the agent goes on with what the question does not
block. Questions are batched (section 2).
- **The advisor settles:** a choice inside the record's stated rules; a choice between fail-closed
  alternatives; test mechanics, message wording and a question-160 correction; a table's "the advisor" row;
  a cut on section 9's list; a split-point decision; whether a slow test is restructured or moved.
- **Goes to the owner, and the work it blocks waits:** an `expect:` change outside section 11 and question
  160 (invariant 1); **any existing program's Viper or map changing, other than Flips P, X and D1**; a golden
  changing other than `trusted_contracts.txt` in H4; a cut that section 9 protects or that is not on its
  list; a table's "the owner" branch; a soundness finding with no fail-closed fix (a wrong program verified;
  a trusted method the auditor does not accept); **any edit that would loosen an amount, guard, kept-flag or
  offset-zero rule of the lint**; a fifth agent; a part already begun that would pass the cap; anything that
  reaches GitHub or vlibc's remote.
- **Each answer the advisor settles is logged** in `internal/handoff.md` §8, numbered from 468, the
  soundness statement first, the answer taken, the alternative. The status entry lists them.
- **While the owner is away** a question that is the owner's waits and the session goes on with everything
  it does not block. The overnight rule applies only if the owner gives it for that session.
- **A soundness finding that is not of this plan's parts** is reported at once, gets a fail-closed fix if
  one exists, and is the owner's otherwise; one fix cycle: a second finding in the same rule after its fix
  goes to the advisor with "reject the construct" as the default.

**Other stops:** an exit 3 or a time over 120 s not settled within its part; a second failure of a joined
proof on the same cause; a vacuity run that is not reported (S53 (b), S54); a denied permission (the action
is not retried or worked around; it is reported).

**Acceptance, per session.**
- The preflight, once, after the last audit's fixes. Advisor checkpoint 5.
- `CERASTES_LONG=1 scripts/check.sh` **once**, after the last code change, on the box (the branch as a git
  bundle into `~/cerastes-s8/p-ubuntu-26.04`; 24 jobs with the lanes idle, or 32 inside the window): green.
  If the owner ends the session before it, status says "not run" in its first line.
- Record 0065 accepted for the items built, with the probe's and the spikes' rows in its table.
- The status entry (sizes against section 1, the hours per step, **sessions used against `plan.md`'s
  figure**, the deviations, the corrections under question 160, each cut and split taken, each
  advisor-settled question, each case re-pointed, every run outside section 4's table, the number of
  advisor calls) and the handoff with its "Questions for the owner" section, each question saying first
  whether it is fail closed or unsound and naming the session that fixes it. Commits stay local; the owner
  pushes (vlibc's clone too).
- **When H4 has landed:** `plan.md`'s Done row for M4.5e2; M8's entries for section 7 item 1's table; in the
  handoff the next session: a planning session for M4.5f1 (`plan.md`, "The order of what is left").

## 14. Briefings (the orchestrator sends these; `<n>` is the report's number)

A briefing is all an agent knows. Each is sent as written, the bracketed parts filled in; a later task goes
to the same agent in the short form of 14.7. A fresh instance of a role gets its briefing again with "You
continue from `build/m4.5e2/<role>-state.md`; read it first" and the last snapshot's name in place of the
first task. Every briefing as sent is saved under `build/m4.5e2/briefings/`.

**14.0 The common block** (the first paragraphs of every briefing):

```
You are one agent in an execution session of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon
-> Z3). The session builds part of M4.5e2: pointer arithmetic (p + i, p - q, ordering comparisons, p++) in
code, in annotations and in loops, and arrays on the heap (malloc(n * sizeof(T)), calloc, realloc, free).
This session works on: [the parts]. Nothing of the other parts is built, probed or flipped here.

Work only in the worktree [.claude/worktrees/m4.5e2-s<k>] (branch [m4.5e2-s<k>]); name it in every command,
because a shell `cd` can leave it. The plan is .claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md.
The design is internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md: where the plan and the record
differ on a rule, the record wins and you tell the orchestrator. Read CLAUDE.md, the plan sections and the
record items named below before you change anything. Line numbers in the plan were read at commit d3438ec6;
find each function by name before you edit it.

A wrong program reported as "verified" is the worst outcome this project has. Where the record does not state
a rule, do not choose one: ask. A construct the record does not accept is rejected with a diagnostic at its C
line, never approximated.

Rules for every agent in this session:
- Edit only the files listed as yours. A change you need in another file goes to the orchestrator.
- A question goes to the orchestrator. Give the facts and what you would do, say first whether the matter is
  fail closed or unsound, and go on with whatever the question does not block.
- Never call the `advisor` tool, although you have it: only the orchestrator consults the advisor.
- Tests run on the x86-64 box only (matt@clang4.cpp.al), in your lane, and only the runs the plan's section 4
  lists for you. Time every new test at its first run and report the time. Run nothing on a build that a
  queued fix will replace.
- THE BOX RULE (plan section 4): outside 21:00-05:00 UTC everything this session runs on the box together
  uses at most 24 jobs. Your lane has a job count; scripts/box_lane.sh applies it. Never pass a larger -j or
  CERASTES_JOBS yourself, never start a second run beside your first, and never run in another lane.
- Every shell call that uses scripts/box_lane.sh starts with `. build/m4.5e2/box.env &&`. The lanes are
  ~/cerastes-e1e2/{base,il,edg,work,lint,audit}. Other directories and containers on the box are not yours.
- Build on the Mac through `lockf build/m4.5e2/build.lock cmake --build build/cmake`, and in your lane with
  scripts/box_lane.sh. The Mac compiles; it runs nothing.
- A snapshot shipped to a lane gets a name never used before (refs/tmp/e2-<role><nn>). After a ship,
  `git status --short` in the lane must be empty before the lane's result counts.
- Keep build/m4.5e2/<role>-state.md current: what is done, what is in progress, which files you hold, the
  exact next step. A fresh instance may have to continue from that file alone.
- Write every report to build/m4.5e2/<role>-report-<n>.md and return it too. Report what happened: a check
  that did not run is "not run", and a failure comes with its output. Say "read" for what you read and
  "ran" for what you ran.
- A script that writes tests or fixtures lives in build/m4.5e2/ and is never run again once a file it wrote
  is in the tree.
- Tool code follows CLAUDE.md's style; format only your own files.
- Never edit an `expect:` line of an existing test, except the Flips of the plan's section 11.
- Do not commit; the orchestrator cuts every commit. No Claude attribution on anything.
- If a permission is denied, stop that action, do not work around it, and report it.
```

**14.1 edg-backend:**

```
[14.0]
Your role is edg-backend. Yours: src/backend/**, src/driver/**, include/cerastes.h, the build system,
scripts/box_lane.sh, scripts/check.sh, the six box lanes with their job counts, the baseline, every composed
snapshot, end-to-end probe, joined proof and flip proof (scripts/regen_vpr.py, scripts/vprdiff.py),
internal/encoding.md and the developer guide's paragraphs[; in Part H4 also include/vlibc/stdlib.h in the
clone ~/Documents/cerastes/vlibc]. Never yours: tests/, scripts/lint_*, scripts/testdata/, src/vir,
src/viper. Your lane is ~/cerastes-e1e2/edg; you also build `work` for joined proofs, and nothing builds
there during a run.

Read: the plan's sections 1 to 6, 5.[n] and your column of section 8 for [the parts], sections 9 and 11;
record 0065 items [..].

Task 1, Step 0 (plan section 6, item 2): box.env; the base shipped to every lane; the baseline in `base`;
frozen binaries in `work`. Report 1: the lanes, their job counts, `df -h`, the round-trip time, the
baseline's counts.

Task 2, [the part]'s encoder half (your column of the plan's section 8). Re-read every position the gate
guards against the record before you open it. For each gate you add, name the refusal behind it in check.cpp;
a gate with none stays closed by a flag in every snapshot but the composed ones. Proof: your build;
scripts/rejections.py --base differs only by the plan's section 11. Snapshot refs/tmp/e2-edg<nn>. Report:
what you changed, the proof's output, the gate table, any existing file whose outcome changed that section 11
does not list.

Task 3, the end-to-end probe (plan section 3, item 4), when the orchestrator names the lowering snapshot:
compose it with yours, open the gate there, run six to ten single-file programs of the part (both modes
where the program is valid in both) with `build/cerastes verify <file> --keep-vpr`, and report each outcome
with the path of its kept Viper for the lint-owner.

Task 4, the joined proof (plan section 3, item 7), when the orchestrator says both halves, the tests and the
lint are ready. [For a flip (plan section 3, item 8): classify every changed line by its inverse rule, report
the count of changed files and any line the rule does not explain, then retake the baseline.]
```

**14.2 il-analyst:**

```
[14.0]
Your role is il-analyst[, instance <k>]. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases<nn>.inc), and [P86 or S5<n> under build/m4.5e2/ with its
paragraph in internal/il-inventory.md and its kept fixtures]. Never yours: src/backend, tests/ (but the
spike fixtures under tests/viper-smoke/memory/), scripts/. You are the only holder of your files. Your lane
is ~/cerastes-e1e2/il.

Read: the plan's sections 3, 4, 5.[n] (the facts and the traps) and 7 (the record's items and the tables),
and your column of section 8 for [the part]; record 0065 items [..]; the records the plan's head names for
this part.

[For P86 and the spikes: run the rows of the plan's table. Start each spike file from the kept Viper of an
existing test (build/cerastes verify <test> --keep-vpr), edited to the row under test; the e2_*.vpr fixtures
of M4.5a predate the emitted prelude and are not the starting point. Every claim cites the file and an
excerpt you produced; say which branch of its table each row took; time a deciding run alone; anything
outside a table goes to the orchestrator and you do not build on it.]

You work in proved sub-steps of 15 to 45 minutes, in the order the plan gives. Each ends in a snapshot ref
refs/tmp/e2-il<nn> and a row in your state file's table with five conditions RUN: (a) the Mac compile and
the format check on your files; (b) the VIR self-test with 0 problems and its two counts; (c) the sub-step's
new cases through scripts/run_tests.py --expect-passed <n> in your lane, over a directory that holds exactly
those cases; (d) every older self-test output byte-identical to the previous snapshot's, or each difference
named with its reason; (e) one mutation of your new code that makes a named new case fail. Tell the
orchestrator each snapshot's name as it lands: the lint-owner and edg-backend work from it. Never re-point a
snapshot name.

The first sub-step of the part closes its traps (plan section 5, "Traps"): each site is built or made loud,
with a case that reaches it, BEFORE any refusal upstream is lifted. Text that an older program can reach
does not change unless the plan's Flips say so: gate new text on the new construct. A case that pinned a
refusal you lift is removed or re-pointed by name in your report.

Report after each sub-step group the plan names: the snapshot table's new rows, the cases added, the sites
you changed by function name, the sites you looked at and left with the reason, and your token count if you
know it.
```

**14.3 lint-owner** (spawned with the agent type `test-mutator`, named `lint-owner`):

```
[14.0]
Your role is lint-owner. Yours: scripts/lint_viper.py, scripts/test_lint_viper.py, scripts/testdata/**,
scripts/lint_mutate.py and scripts/lintcmp.py with their self-tests. Never yours: src/, tests/, any other
script. You are the only holder of the lint. Your lane is ~/cerastes-e1e2/lint.

The lint is an allow-list over the Viper the tool emits: it must refuse text the lowering should never
write, in trusted (bodiless) methods above all, since nothing else checks those. A rule that admits more
than the real text it was written from is a hole.

Read: the plan's sections 3 (item 5), 4, 5.5 (for a heap part) and 7 (item 25) and your column of section 8
for [the part]; record 0065 items [..]; record 0064 item 17 ("The lint step as built", "What it does not
do").

The boundary: you do not loosen any rule about an amount, a guard, a kept flag or offset zero. If a real
text can only be admitted by such a rule, stop and report it; the shape is then listed as one the lint
refuses, and no test may hold it.

Task 1, Step 0 (plan section 6, item 4): the reference problem lines of the current lint over the
regeneration and the VIR self-test's output.

Task 2, [the part]: as each lowering snapshot and each end-to-end probe lands (the orchestrator names them),
run the lint over its real text and write the rules of your column. Each rule's proof, all three parts: a
refusing twin on real text in scripts/test_lint_viper.py; scripts/lintcmp.py against the previous lint (no
real file newly refused; every newly clean line explained by the rule); scripts/lint_mutate.py over the
trusted methods and row groups the rule reads (no mutant clean that the previous lint refused; the rule's
own mutant classes refused; counts in the report). Trusted text is pinned exactly. Report: each rule, what it
checks and what it does not, the three proofs' numbers, every admission by name.
```

**14.4 test-mutator:**

```
[14.0]
Your role is test-mutator. Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/. You hold
scripts/run_tests.py's runner in lane ~/cerastes-e1e2/work.

Read: the plan's sections 3 (item 6), 4, 10, 11 and your column of section 8 for [the part]; record 0065
items [..].

Task 1, Step 0 (plan section 6, item 3): R1, R2 and R3 on the frozen build. A row that is not what section
11 says goes to the orchestrator before anything is flipped.

Task 2, [the part]'s tests, written ahead from the record. Register every `expect:` row in your report
BEFORE any run. A must-fail twin fails for one reason at one line, and you show that the same program with
the right value verifies. One function per expected error. Keep programs small: arrays of three or four
elements, one loop per function, two-leaf structures, at most two heap blocks per function. Measure the
compiler cells the plan names (clang and GCC, both modes, no flag, -Wall, -Wall -Wextra) before a rejection
that follows the compilers is final. After the end-to-end probe's outcomes arrive, correct only a new file's
program or, under question 160, its new expectation, and list each correction. When the orchestrator says
the joined build is ready and builds are held, run the part's new files once, timed; report every time over
60 s and stop at any over 120 s. [For a flip: re-run the existing tests the flip proof lists, once, and
report every outcome that is not what it was.]

Never change an existing `expect:` line outside section 11. A file whose rows are all lifted is deleted; a
lifted row in a file that keeps others keeps its line with a comment.
```

**14.5 soundness-auditor** (a fresh instance per round; the orchestrator fills the brackets):

```
You audit one snapshot of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3), read-only.
A wrong program reported as "verified" is the worst outcome; say plainly what you ran and what you only read.
Never call the `advisor` tool, although you have it: only the orchestrator consults the advisor; a doubt you
cannot settle is a finding marked "not determined".

The snapshot is [ref] in the worktree .claude/worktrees/m4.5e2-audit and in the box lane
~/cerastes-e1e2/audit (built; drive it with `. build/m4.5e2/box.env && scripts/box_lane.sh run audit ...`,
at the lane's job count: the box rule of the plan's section 4 binds you too; stop a probe that passes ten
minutes and report it as a timeout). Its diff against [base ref] is the round's subject:
[files and line counts].

Read first: .claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md sections 5.[n] (the traps) and 7,
and the audit list of this round in section 8; record 0065 items [..] and the records it amends for them;
the earlier reports build/m4.5e2/auditor-report-*.md and internal/pending/m4.5e2/s*/auditor-report-*.md.

This round, [name]: [the round's list from section 8, verbatim].

For every item give a verdict (holds / does not hold / not determined) with the probe or the lines behind
it. Then: any wrong program that verifies (with the program); any internal error; any rejected form that is
accepted; any trusted text that is unsatisfiable, states a pair twice or states a fact not true of C; any
`internal` row a wrong program can reach; what you did not read. Mark each finding blocking, should-fix or
note. Put your probe files under build/audit-[round]/ in the lane and name them in the report; you cannot
write into the worktree.
```

**14.6 The advisor's question form** (batched; one call may hold several):

```
Question <n> ([part]). Fail closed or unsound: [one sentence]. Facts: [what was run or read, with paths].
The record says: [item, sentence]. Options: (1) [recommended], (2) [alternative]. What each rejects or
admits: [..]. Is this the advisor's to settle under the plan's section 13, and if so which?
```

**14.7 The short task form** (to an agent that already has its briefing):

```
Task <n> for <role>: [what], from snapshot [ref]. Read: [plan section, record item]. Proof: [which of
the plan's proofs]. Report <n>: [what it must contain].
```

## 15. Inputs, what each session leaves, and this planning's questions

**Inputs digested here** (from `internal/handoff.md` §3, every note that carried an M4.5e2 marker; the
consolidation of 2026-12-02 removed them there and left a pointer to this section):
- **The `offset_of == 0` backstops** (M4.5e1a's audit rounds 3 and 4): item 18 and Part H1's sub-step H1-6;
  the rule kept is "an owner never holds an interior pointer", with a C test per write path.
- **Questions 236 and 237** (M4.5e1b): items 8, 9, 12 and 14. The probe of the false `permission` at a call
  through a copy of the original pointer (audit round 4's `c/d2c.c`), for Part D's tests (C23): `peek` taking and returning
  `reads_range(p, n)`, and `int f(const int *p, int n) requires(cerastes_reads_range(p, n) && n > 2) { const
  int *q = p; p = &p[1]; int i = 0; invariant(0 <= i && i <= 1) decreases(1 - i) while (i < 1) { peek(q, n);
  i = i + 1; } return 0; }`.
- **Question 229** (M4.5e1's plan): the owner's answer 447, item 3.
- **`owning(n)` beyond parameters, the size pins, `free(p + 1)`'s C test** (M4.5e1's plan): items 16, 17, 22.
- **vlibc's four functions** (record 0050 item 6): items 23 and 24.
- **Question 260** (M4.5e1c's cut 1): item 14. Step 0 R2's five further shapes (a reassigned pointer
  parameter, a local array, a global, an assigned by-value parameter, `*p` through a reassigned pointer)
  each get a message of their own; audit N17 excludes an address-taken parameter.
- **Question 354** (the `calloc` cap): item 16. **Question 343:** item 11.
- **The global initializers** (M4.5e1e1): item 15. **`&g[e]` in a contract, `owns(g[1].x)`** (the first
  continuation session's note, which kept them here): by question 452 they follow their base and are M8.
- **A loop invariant that reads an element of an allocated structure or of a moved written atom** (a false
  `permission`; the second continuation session's note): read by Part D's audit round; if items 12 to 14 do
  not remove it, it stays M4.8's.
- **Listed gaps that stand:** signed, unsigned and enumeration variants through `void *` cannot be written;
  `&s.x < &s.y` is reported.
- **The tutorial's in-place loop** (M4.5e1c's Part D; its off-by-one twin passes `i + 1` for `i` to the
  first invariant's `cerastes_forall` and expects `invariant-entry` there):

  ```c
  // expect: verified
  // expect: native-ok
  // mode: c23, c++20
  // An in-place loop: cerastes_old in the invariant names each element's value when the function was entered.
  // tag::source[]
  #include <cerastes.h>

  CERASTES_PURE bool small(int k, const int *a, int n)
  {
    return !(0 <= k && k < n) || (0 <= a[k] && a[k] < 100);
  }
  CERASTES_PURE bool added_one(int k, const int *a, int n)
  {
    return !(0 <= k && k < n) || a[k] == cerastes_old(a[k]) + 1;
  }
  CERASTES_PURE bool unchanged_from(int k, const int *a, int n, int i)
  {
    return !(i <= k && k < n) || a[k] == cerastes_old(a[k]);
  }

  void inc_all(int *a, int n)
      CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && cerastes_forall(small, a, n))
      CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(added_one, a, n))
  {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(added_one, a, i))
    CERASTES_INVARIANT(cerastes_forall(unchanged_from, a, n, i))
    CERASTES_DECREASES(n - i)
    while (i < n) {
      a[i] = a[i] + 1;
      i = i + 1;
    }
  }
  // end::source[]
  ```

**What a session leaves:** the commits of its parts on its branch; record 0065 as amended and accepted for
the items built; `internal/pending/m4.5e2/s<k>/`; the lanes at the last joined snapshot; the next session's
branch and worktree; a status entry and a handoff from which the next session starts cold, naming the part
it starts at and the sessions used against `plan.md`'s figure.

**This planning's questions** (handoff §8). 444 to 449, 466 and 467 the owner answered in the dialogs
(section 1); 466 confirms the deferrals inside 452, 454 and 456 below. The rest are the planner's defaults,
for review; **each is fail closed** (a form stays rejected, or a correct program is reported) unless it
says "no soundness content":
- **450.** In an annotation pointer arithmetic draws its null and bound rows as obligations of the position
  (`f__wf`, an invariant's obligation line, a check row); **an ordering comparison there is a statement
  ("both non-null, one object, ordered") and draws no row, so its negation is not the opposite ordering.**
  *Alternative:* a row for the ordering too, and a new spec function to say "points into the same object".
- **451.** Pointer arithmetic, differences and ordering inside a `pure` function's body stay rejected (M8):
  one Viper function serves code and annotations, and the two meanings of 450 differ. *Alternative:* M4.5f1.
- **452.** An atom on one element is the range of one element; one range atom per parameter stays (two on
  one parameter: M4.8, where record 0060 item 1 already sends them); an element atom or range whose base is
  the result, a global, a member or a loaded pointer, and an atom on a member of an element, are M8 with
  `plan.md`'s "(c) the rest". This moves `&g[e]` in a contract and `owns(g[1].x)`, which a handoff note had
  kept in M4.5e2, to M8. *Alternative:* a key with an offset now (the survey's unsized cost of Part C).
- **453.** A structure that `calloc` accepts today (at most 24 values) keeps its per-element zero clauses;
  the quantified zero line is written for counted views and above the cap. No existing Viper changes.
  *Alternative:* one shape for all, a flip of the existing `calloc` programs.
- **454.** A program with no array allocation of a type keeps its heap Viper byte for byte; the
  length-generic rows are written per array-allocated VIR type. Heap arrays of structures are built for
  scalar and pointer leaves only (the rest: M4.8). *Alternative:* one length-generic form for every heap
  program, a flip of all of them.
- **455.** An owner never holds an interior pointer (the value rows stay the rule); `owns_block(&p[i])` is
  rejected at the annotation; `owns_block(pp[i])` goes with arrays of owning pointers (M4.8).
- **456.** `owning(n)`'s count: parameters on a function; a constant on a member and a global; a constant or
  an unassigned parameter on a local. *Alternative:* a ghost count per owner (M8).
- **457.** The accepted size spellings are item 16's; a bare constant that is not `sizeof(T)`, a bare
  variable and a bare zero stay rejected; `malloc(n)` for a `char` buffer is M4.6's.
- **458.** C++'s `null + 0` is built as record 0028 item 2 has it if S51 (b) passes; otherwise both modes
  require a non-null pointer (a listed false alarm in C++).
- **459.** `realloc(p, 0)` is `precondition`, also for `vlibc_realloc`, which defines it (the pairing rule).
- **460.** What a walking pointer's dereference needs is given without changing any existing loop's Viper.
  *Alternative:* the `WF` conjunct for every loop-assigned pointer in every program (a flip; M4.8).
- **461** (no soundness content). The tutorial gains sections in its arrays and heap chapters, as `plan.md`
  says; `tutorial/index.adoc`'s "its own chapter" is corrected.
- **462** (no soundness content). The array insertion sort is written for cerastes: VeriFast has none, so
  there is no line map; three VeriFast files are listed as candidates for M4.8's differential set.
- **463.** `aligned_alloc`'s alignment argument is a constant power of two not below `_Alignof(T)`; the
  alignment fact exists only in units that use the three forms.
- **464** (no soundness content). The eight `src/` literals that name M4.5e2 and have no row in `plan.md`'s
  table are re-pointed to M8 by the part that touches their function; the 55 test files whose `Pins:`
  comments name M4.5e2 for other homes are re-pointed when touched.
- **465** (no soundness content). Question 343's row is the first part of the second session, not of the
  first (Flips X re-runs every test it changes); Flips P changes position maps of existing programs by one
  message.

## 16. What the planning session did after approval (2026-12-02; documents only: no `src/`, no tests, nothing run on the box)

Two commits on local `main` (no Claude trailer; not pushed), then the branch `m4.5e2-s1` and the worktree
`.claude/worktrees/m4.5e2-s1` (source only):
1. **`9b785a0a`, alone and first:** the owner's inline answers to questions 438 to 443 ("Follow
   recommendation" under each), committed as written. It is also the file every "as it stood before"
   pointer of the consolidated handoff names.
2. **The planning commit:**
   - this plan, saved here;
   - **`internal/handoff.md` consolidated** (3,059 lines to 1,659): the head, §1 and §2 rewritten for the first
     execution session; §3 regrouped by the session that consumes each note, without the notes this plan's
     section 15 digests and without the "for the next session" notes of M4.5e1e2's finished sessions; §4.2's
     table of finished sub-sessions and M4.5e2's brief replaced by pointers, §4.3 given what this plan leaves
     M4.6 and M4.8; §8's answered questions 224 to 443 reduced to a digest with the standing answers kept,
     followed by a list of the reviews still outstanding from earlier sessions (rulings with no line of the
     owner's; no decision is waiting) and by this planning's questions 444 to 467. The section numbers are
     unchanged. The consolidation found two pieces of work left behind, now in §3: question 378's sequencing
     sub-step (M4.8) and question 416's rejection texts that still say "Part F" (M4.5e3). A drafting agent on
     a non-Fable model wrote the regrouped §3 and the §8 digest into the session's scratchpad; the planner
     checked them (a script compared every test file name, `internal/pending/` and `build/` path and question
     number of the old §3 against the new handoff, this plan and `plan.md`), read them and assembled the file;
   - **`plan.md`:** the history paragraph cut to what is live; M4.5e2's estimate 5 (6 to 7) and its row
     rewritten to this plan's parts; what the plan leaves to M4.6 and M4.8 in their rows; M8's entry "From
     M4.5e2's plan"; the citation of record 0050 item 6 corrected. Row 1 of "The order of what is left" was
     kept, because the text cites the rows by number;
   - **`internal/status.md`:** this planning's entry; the two documents-only entries of 2026-12-01 became
     rows of the history table;
   - `internal/pending/m4-replan/c-m4-5e2-inventory.md`: a note that section 5 supersedes it.
   - `internal/pending/m4.5e2/planning/`: the itemised list of what the consolidation left out of §3 (old line
     range and reason for each), the §8 digest's check list, and the assembly and check scripts.

## 17. Verification of this plan's own claims

- Each claim of section 5 marked ✔ was read against the tree at `d3438ec6` in this session; the others are
  the surveys' (their reports mark each claim "read" or "inferred") and are re-located by name before any
  edit; Step 0's re-survey item covers the parts that start more than a session from now.
- Every Flip of section 11 was taken from the surveys' reading of the pin files' `expect:` lines; Step 0's
  R1 runs each on the frozen build before anything is flipped.
- No probe or spike was run by the planning: P86 and S51 to S54 are execution steps, each with a table, and
  record 0065 is revised by them before the code they govern is briefed.
- End to end, each session is verified by its acceptance (section 13): the preflight, the one full check on
  the box, and the session's new tests once on the Mac.


