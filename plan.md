# plan.md — C/C++ verifier: EDG front end → Viper (Silicon) → Z3

Working name: **`cerastes`**.

Sessions are planned and run by the "Session protocol" at the end of this file. An execution session starts from its
plan (`.claude/plans/`), `internal/handoff.md` and the record items its plan names; a planning session also reads its
row's notes (`internal/notes/<session>.md`).

This file holds what is live, at most about 45 KB; `CLAUDE.md` names it without importing it (owner, 2026-12-04), so
planning sessions and the orchestrator read it and agents do not. The last change is the merge of S16's `main` into the
branch `m4.7` (2026-12-23, session 5: S16's row done, its scope row moved to `internal/notes/done.md`); before it, M4.7's session 4
(2026-12-23: its row; Merge M took M4.6's and S11's rows as `main` has them); before it, the merge of M4.6's sessions 10 and 11 into
`main` (2026-12-22: the row closed after eleven sessions), M4.7's session 3 (2026-12-22: its row, three sessions used, the
parts of four done), the planning of S16 and S11's close (both 2026-12-22: S11's row done, its scope row moved to
`internal/notes/done.md`), M4.7's planning and its session 1 (2026-12-21: its row at nine sessions, likely eleven;
questions 700 to 722; the "Questions" line of "Running a session"); before them, the planning of M4.6 (2026-12-15: its row
at eight sessions, likely nine, the new row S15, questions 580 to 594; the finished sessions' scope rows moved to
`internal/notes/done.md`); the changes before it are in `git log -- plan.md`, and the long rows and lists that left this
file are in `internal/notes/`. Earlier states: `git show ba090a85:plan.md` (before the planning of M4.6), `git show
2bd31a32:plan.md` (before the re-plan of 2026-12-04), `git show 840576e6:plan.md` (before the re-plan of 2026-12-01),
`git show 1fcc43b:plan.md` (the finished milestones' plans and appendices). The milestones were renumbered on 2026-10-20
(the rest of C became M4; generic templates M5, concepts M6, C++ memory M7, inventory M8, evaluation M9).

## 0. Architecture

```
  C/C++ source + [[cerastes::...]] attributes + <cerastes.h>
        │
        ▼
  EDG front end
    --parse_templates, prototype IL kept, unrecognized/cerastes attributes kept
        │  in-process back end (IL walk)
        ▼
  VIR  — small internal verification IR (front-end agnostic)
        │
        ▼
  Viper text (.vpr) + position map (.vpr pos → C++ file:line)
        │
        ▼
  Silicon (symbolic execution) → Z3
        │
        ▼
  Errors mapped back to C++ source
```

VIR exists so the encoder does not depend on EDG's IL directly. If Gate G1 fails, a Clang dependent-AST front end can feed the same VIR.

### Repository layout

```
Cerastes/
  CLAUDE.md                 # always-loaded rules
  plan.md                   # this file
  doc/                      # user documentation: Antora component, published at https://cerastes.dev/cerastes/doc/ (M1.5+)
    antora.yml  local-playbook.yml  package.json  ui/
    modules/ROOT/           # nav.adoc, pages/ (tutorial/, the reference, dev/: record 0049), examples/ (every example is a test), images/
  internal/                     # developer documentation (not published)
    status.md               # session handoff log (updated every session)
    decisions/NNNN-*.md     # one record per non-obvious decision
    il-inventory.md         # M1 output
    encoding.md             # C/C++ → Viper encoding spec (grows each milestone)
    differential.md         # agreement table vs VeriFast (M5+)
    soundness/              # arguments the encoder relies on (from M5; until then: the records and encoding.md §3)
  third_party/
    edg/                    # submodule: the organization's fork cerastes-verifier/edg-compiler, branch cerastes (decisions 0009, 0066)
    silicon/                # submodule: viperproject/silicon (recursive), pinned
    vlibc/                  # submodule: the C library with contracts (decisions 0030, 0046), pinned and guarded
  include/cerastes.h        # spec functions + CERASTES_* macros
  src/
    backend/                # EDG back end: IL walk → VIR
    vir/                    # VIR definitions + checks
    viper/                  # VIR → Viper text + position map
    driver/                 # CLI: run EDG, emit .vpr, call Silicon, map errors
  tests/
    viper-smoke/            # hand-written .vpr fixtures (M0)
    annotations/  scalar/  templates/  concepts/  memory/
    differential/verifast/  # original //@ versions from the VeriFast PRs
  scripts/
    bootstrap.sh  check.sh  run_tests.py  mutate.py  lint_viper.py  build_docs.sh
  .claude/agents/           # orchestrator (an execution session's main session); subagents (soundness-auditor, test-mutator, edg-backend, il-analyst)
```

### Test format (used from M0 on)

Every test file starts with expectation lines that `scripts/run_tests.py` checks:

```cpp
// expect: verified
// expect: error postcondition @ L14
// expect: rejected unsupported-union
// mode: c++20            (or c23)
```

**Must-fail twin rule:** every must-verify test that exercises an encoding rule has at least one twin that must fail for the right reason, at the right line.

---

## 1. Global invariants (copied into CLAUDE.md)

1. **Never edit an `expect:` line to make a test pass.** If a test looks wrong, stop and ask.
2. **Every encoding rule lands with at least one must-verify and one must-fail test.**
3. **Unsupported constructs are rejected with a diagnostic, never approximated.**
4. **No `inhale`/`assume` in emitted Viper outside tagged contexts.** Every one carries `// cerastes:inhale-ok <reason>`, and `scripts/lint_viper.py` fails the build otherwise. These are the points where an encoder becomes unsound.
5. **`third_party/edg` pins the organization's EDG fork** (`cerastes-verifier/edg-compiler`, branch `cerastes`: upstream `main` plus the cerastes series; decision 0009, owner 2026-10-14, superseding "upstream only"; moved from the owner's fork `mborland/compiler` into the organization by decision 0066, owner 2026-12-04, so that cerastes is self-contained there). EDG changes are developed as small commits, each with a test, kept upstreamable, and offered upstream by the owner. Keep the CIR work on its own branch.
6. **Every non-obvious semantic choice gets a decision record** (integer conversions, parameter meaning in postconditions, memory model, …).
7. **User-facing errors point at C++ source,** never at `.vpr` lines.
8. **`scripts/check.sh` must be green at the end of every session.**
9. **User-visible behavior is documented in `doc/` in the milestone that adds it** (annotations, CLI options, diagnostics, supported and rejected constructs), and every code example in `doc/` is a test with `expect:` lines that `check.sh` runs.

---

## Done

The finished milestones in short; the full table with each result is `internal/notes/done.md`, each session's result
`internal/status.md`, each plan `.claude/plans/`.

| Milestone | Dates | Records |
|---|---|---|
| Before M0 | 2026-10 | — |
| M0 Bootstrap and toolchain | 2026-10-13 | 0001 |
| M1 EDG IL inventory · **Gate G1** | 2026-10-13 | 0002, 0003 |
| M1.5 User documentation (Antora) | 2026-10-14 | 0004 |
| M2 Annotation layer | 2026-10-14/15 | 0005–0009 |
| M3 Scalar encoder and driver | 2026-10-16/20 | 0010–0013 |
| S1 EDG upstream merge · S2 CI · S3 mutation triage | 2026-10-21 | 0016 |
| M4.1 Control flow | 2026-10-20 | 0014 |
| M4.2a Jumps and ends | 2026-10-21 | 0015 |
| M4.2b1 Named constants · M4.2b2 Enumerations | 2026-10-21/22 | 0017, 0018 |
| M4.2c Locals without an initializer | 2026-10-22 | 0019 |
| M4.3a Side effects · M4.3b Calls in expressions | 2026-10-22/23 | 0020, 0021 |
| M4.4a No wrapping | 2026-10-23 | 0022 |
| M4.4b1 Bitwise operators · M4.4b2 Values the front end computes | 2026-10-23/26 | 0023, 0024 |
| M4.4c Writes outside the chain, `void` `?:`, `-Wall` shapes | 2026-10-26 | 0025 |
| S4 CI tiers | 2026-10-27 | 0016 (item 14) |
| M4.4d Exact sets, constant masks | 2026-10-27 | 0026 |
| M4.5a Memory-model design · `\ | `/`^` masks | 2026-10-27 |
| S5 Linux CI | 2026-10-28 | 0031 |
| M4.5b1a The model, address-taken locals | 2026-10-28 | 0032–0036 |
| M4.5b1b Pointer parameters and contracts | 2026-10-28/29 | 0037 |
| M4.5b1c1 Loops and jumps | 2026-10-29 | 0038 |
| M4.5b1c3 Pointers to pointers, owning parameters, `*result` | 2026-10-30 | 0040 |
| M4.5b1c2 Sequencing and placement | 2026-10-29 | 0039 |
| M4.5b2a Globals and `static` locals | 2026-10-30 | 0041 |
| M4.5b2b Initialization through pointers | 2026-11-02 | 0042 |
| M4.5c1 Struct objects | 2026-11-02 | 0043 |
| M4.5c2a Struct values and struct storage | 2026-11-02/03 | 0044 |
| M4.5c2b Places through a heap read | 2026-11-03 | 0045 |
| M4.5d1 vlibc in cerastes | 2026-11-03 | 0046 |
| M4.5d2a The heap | 2026-11-03/04 | 0047 |
| S6 Tutorial and developer guide | 2026-11-04 | 0049 |
| M4.5d2v vlibc's allocator | 2026-11-04/05 | 0050 (0047 amended) |
| S7 Code style | 2026-11-05 | 0051 |
| M4.5d2b1 Partnerless results, owning locals, marked locals | 2026-11-05 | 0052 |
| S8 CI toolchain profiles | 2026-11-06 | 0053 (0001, 0016, 0031 amended) |
| M4.5d2b2a Owners in memory | 2026-11-09 | 0054 |
| M4.5d2b2b Owning fields | 2026-11-09/10 | 0055 |
| M4.5d2b2c Loop limits, long-running tests | 2026-11-10 | 0056, 0057 |
| M4.5d2b2d `not_invalidating`, `--strict-owner`, marked fields | 2026-11-10 | 0058 (0029, 0042, 0052, 0054, 0055 amended) |
| M4.5e1a Arrays inside one function | 2026-11-11 | 0059 (0011, 0012, 0024, 0028, 0032, 0038, 0039, 0042, 0043, 0054 amended) |
| M4.5e1b Ranges in contracts | 2026-11-11/12 | 0060 (0011, 0028, 0029, 0037, 0038, 0039, 0040, 0042, 0059 amended) |
| M4.5e1c Quantifiers | 2026-11-23/24 | 0061 (0006, 0011, 0028, 0029, 0037, 0038, 0041, 0059, 0060 amended) |
| M4.5e1d Pure functions and the exact sum | 2026-11-24/25 | 0062 (0006, 0010, 0011, 0012, 0013, 0024, 0025, 0037, 0041, 0042, 0044, 0061 amended) |
| M4.5e1e1 Arrays of scalars in structures and static storage | 2026-11-25 | 0063 (0012, 0024, 0028, 0041, 0043, 0044, 0059, 0060, 0061, 0062 amended) |
| M4.5e1e2 Arrays of structures and arrays of arrays | 2026-11-25/12-02 | 0064 (0012, 0024, 0028, 0037, 0040, 0043, 0044, 0045, 0047, 0052, 0054, 0055, 0058, 0059, 0060, 0061, 0062, 0063 amended) |
| M4.5e2 Pointer arithmetic and heap arrays (five sessions) | 2026-12-02/05 | 0065, 0067 (0028, 0039, 0047, 0059, 0060 amended) |
| M4.5f1 Predicates (two sessions) | 2026-12-05/06 | 0069, 0067 item 17 (0006, 0011, 0028, 0047, 0062, 0067 amended) |
| M4.5f2 Recursive predicates (two sessions) | 2026-12-06/07 | 0070 |
| M4.5f4 Recursive owning fields (three sessions) | 2026-12-07/08 | 0071 |
| M4.5f5 Owning trees and mutual cycles (four sessions) | 2026-12-08/10 | 0073 |
| M4.5f3 Lemmas and ghost sequences (six sessions) | 2026-12-10/15 | 0074 |
| M4.6 Chars and strings (eleven sessions) | 2026-12-15/22 | 0075 (0011, 0016, 0028, 0037, 0038, 0041, 0046, 0047, 0048, 0059, 0060, 0061, 0063, 0064, 0065, 0067, 0074 amended) |
| S11 The loop place of a pointer into a heap structure's member, the loop place's guard residuals (one session) | 2026-12-21/22 | 0065 item 19 amended (0047 item 10 pointed) |
| S16 Three older holes: a leak beside an `owning` parameter, a loop beside a null structure pointer, the category of a lend (two sessions) | 2026-12-22/23 | 0054 item 7, 0055 item 3, 0065 item 19, 0075 item 9 amended |

## M4 — The rest of C

**Goal:** every C23 construct that a consumer needs is verified by cerastes; every other form is rejected at its C
line with a diagnostic and listed in M8's inventory. Non-template code, one translation unit. `.c` tests run in both
`c23` and `c++20` where the code is valid in both. Strictly C (owner, 2026-10-20): C++ references, `new`/`delete`
and classes are M7.

**The consumer rule** (owner, 2026-12-04, decision 1 of the re-plan `.claude/plans/m4-replan-2-efficiency.md`; it
replaces "every construct VeriFast verifies" for M4). A form is built only when one of these needs it: an owed
VeriFast port, an item of M4's acceptance (below), a later session's stated input, a tutorial example, or an example
the owner named (question 462's sorts). Each plan lists every form it builds with its consumer; a form with none is
rejected and pinned at its planning (fail closed, invariant 3), with M8 as its home.

**Sessions.** Each is planned by the "Session protocol" below: commits per item, split points, one audit round per
item of new semantics, `check.sh` once at the end, a test budget, questions to the advisor first and to the owner
the moment they block. Notes for each later session are in `internal/notes/<session>.md`; the rows' scope lists as
they stood before 2026-12-04 are there too.

**The order of what is left** (the re-plan of 2026-12-04; before it, the re-plan of 2026-12-01,
`.claude/plans/m4-replan-order-and-homes.md`). Estimates are execution sessions, the likely figure in brackets; each
row also needs a planning session first. M4.5f2, M4.5f4, M4.5f5 and M4.5f3 are done (the Done table; their
rows and scope sentences as they stood: `internal/notes/done.md`).

| # | Session | Needs | Estimate (likely) |
|---|---|---|---|
| 1 | **M4.6 Chars and strings** | done sessions only | **done** (2026-12-20; the full check of `1e4a48da` green): 8 sessions of the planned 8 (likely 9; ten accepted, question 627), against the 1 (2) of its row; record 0075 accepted; Commits R and 1 to 10 (`.claude/plans/m4-6-chars-and-strings.md`; each session's result in `internal/status.md`); session 9 (2026-12-20/21): question 663's rule P (`d73ea998`, decision 0037 item 12) and question 668's lend (`3ed5d389`); session 10 (2026-12-21/22): question 667, no configuration macro read in a verified file (`0d353fb0`, decision 0011 item 4; the source scan's reader, question 676); **session 11, the final** (2026-12-22): questions 679 and 683, text that the front end, gcc and clang read or evaluate differently is refused (`3a69b4aa`, `2e0ad030`; decisions 0074 item 18, 0011 item 4); the row is closed |
| 2 | **M4.7 Function pointers** | done sessions only | **9 (11)**, planned 2026-12-21 (`.claude/plans/m4-7-function-pointers.md`): the row's 1 became 5 (6) for the core, 2 for the owner's answer 700 (every position), 1 (2) for 701 (the by-reference form), 1 for 715 and 716; **4 used** (session 1, 2026-12-21: record 0076, Step 0, the fork series; session 2, 2026-12-22: Commit 1, Part A `bd865404`, and Commit 2, Part X `c17d04a6`, which closes question 717; session 3, 2026-12-22: Commit 3, the EDG pin `8d1a8f55`, Commit 3b `b939e061`, which closes question 736, and Commit 4, Part B, contract types, `3bf88bf8`, the plan's session 4; session 4, 2026-12-22/23: Merge M `b0b4fb58`, `eeaa315d`, which closes question 747, Commit 5, Part C `2459f4e0`, the plan's session 5, Commit 5b, 722 (b) `0288ba20`, Commit 5c `1c86bf41`, and Commit 5d, strings of question 740, `d20508a3`) |
| 3 | **S10 Security evaluation** | rows 1 and 2 | 1 |
| 4 | **S11 The loop place of a pointer into a heap structure's member** | done sessions only | **done** (2026-12-22; the full check of `b9c66632` red only on seven Silicon timeouts under load, which passed when run alone): 1 session of the planned 2, against the 1 (short) of its row; record 0065 item 19 amended (19a to 19c); Commits R, R2, 1, 2 and 2m (`.claude/plans/s11-loop-places.md`); question 763: row 10 |
| 5 | **S12 A `return` inside a loop** | done sessions only (any time before row 9) | 1, planned 2026-12-23 (a second session only if the lint's audit runs over) |
| 6 | **S13 Deeper automatic folds** | done sessions only (any time before row 9) | sized at its planning |
| 7 | **S14 Walks that keep their structure (magic wands)** | done sessions only (any time before row 9; strings do not use wands: the owner, 2026-12-14) | 2 (3), sized at its planning |
| 8 | **S15 `const` objects** | M4.6 (before row 9) | sized at its planning |
| 9 | **M4.8 C parity close-out** | rows 1 to 8 and 10, M4.5e1f | 1 (2) |
| 10 | **S16 Three older holes** (questions 727, 763 and 671) | done sessions only | **done** (2026-12-23; its full check red on two Silicon timeouts under load, each passed alone, every other stage green): 2 sessions, the likely figure of its row (`.claude/plans/s16-leak-receiver-lend.md`); records 0054 item 7, 0055 item 3, 0065 item 19d and 0075 item 9 amended; Commits R, 1, 2, 3, 1m, 2m; an older unsound form found and fixed on the way (792); left: `internal/notes/m8.md` and `m4.8.md`, "From S16" |

**Row 11, M5b's pin move** (the owner, 2026-12-22, question 1001; a table row once `m4.7` and `s16`, which edit the
rows beside it, are merged): the EDG pin to the merged fork, with the cerastes side of M5b's fork rules. Needs row 2
merged and M5b's fork sessions; rows 3 and 9 need it; 1 (2), planned when M4.7 is in `main`.

Any time, blocking nothing: **M4.5e1f** (M4.6's planning found no port that meets question 238), the vlibc
`<stdlib.h>` shim session, the vlibc `<string.h>` side session of M4.6 (`.claude/plans/m4-6-vlibc-string.md`: done, on
vlibc's `main` `c0b172f`, 2026-12-16), the EDG box session and the claims audit (`internal/notes/side-sessions.md`).
**Moved to M8** by decision 2 of the re-plan of 2026-12-04 (fail closed: their forms are rejected today): **M4.5e3**
(quantifiers over structure members) and **M4.5e4** (array shapes), with the question whether new shapes are built on
`vir::LeafPath` (question 421; H1 as narrowed adds no array shape). **S9** is re-scoped by record 0067 (its list:
`internal/notes/s9.md`); its first step, the token-level check on Silicon's parser, was built by M4.5f1 (record 0067
item 17); the row freeze stays parked (`internal/notes/s9.md`).

| Session | Scope (the full lists: `internal/notes/<session>.md`) |
|---|---|
| **M4.6 Chars and strings** (record 0075, filed by its first session; plan `.claude/plans/m4-6-chars-and-strings.md`) | **done (2026-12-20, eight sessions of the planned eight, likely nine; record 0075 accepted)**: character storage pinned; the string atoms `cerastes_string` and `cerastes_owns_string` over a range whose length the encoder supplies (the owner, 2026-12-14: no wand); string literals and `const` arrays as read-only static storage; vlibc's `<string.h>` (six contracts and their verified `vlibc_` bodies, the byte-range shape for `void *`, `restrict` on trusted library declarations, the rule for vlibc's own sources); heap `char` buffers; `main(argc, argv)` as the entry with its pointer array; the ports `strlen.c`, `memcpy.c`, `memcmp.c`; the tutorial chapter "Strings". Not built, with homes (M8, S15): its plan's §1 |
| **M4.7 Function pointers** (record 0076, filed by its first session; plan `.claude/plans/m4-7-function-pointers.md`) | a contract on a function type, written on its typedef (a fork series, a pin move); function pointers in every position (parameters, locals, results, structure members, globals, arrays, `const` tables); calls through pointers checked against the type's contract; the conversion of a function as the proof that it satisfies the type (a verified dispatcher; one trusted method per function type for what the unit did not convert); declared-only functions that take or return function pointers; a predicate instance over a place (`nodes(*n)`, with `&v->m` and `&x` as its argument); the ports `byref.c` (whole) and `functions.c` (without its predicate families); the tutorial chapter "Function pointers". Not built, with homes (M8, M6, S15): its record's list |
| **M4.5e1f Range call rows** | the minimum read amount over a range at a call (question 238, a false alarm, fail closed) and `owns_range`'s row order D (question 242) |
| **S12 A `return` inside a loop** (plan `.claude/plans/s12-return-in-loop.md`, 2026-12-23) | the owner's row (Q-4 of M4.5f4 session 3, 2026-12-08: "A new flat row before M4.8"): a `return` inside a loop reports `permission` when the loop does not carry what the function's `ensures` hands back (a `requires` block site, a list, the place of a parameter the function assigns; a false alarm, fail closed). **As planned** (answers 1101 to 1103): the `return` keeps its value in place and jumps to a landing after every loop, where its scope exits and end rows stand unchanged; no loop carries more than today; record 0038 amended; 113 of 13,086 programs change their Viper by a move a script undoes; a lint rule for the landing; three pinned false alarms become `verified` |
| **S13 Deeper automatic folds** | the owner's row of 2026-12-08 ("a row of its own"): the fold on demand made recursive after Klose and Müller's fold rule, so that fewer written `CERASTES_FOLD`s are needed; an annotation-burden change, sized and costed at its planning (`internal/notes/s13.md`) |
| **S14 Walks that keep their structure (magic wands)** | the owner's row of 2026-12-10 (question 571): a loop that walks a list or tree and keeps it, encoded with Viper's magic wands by an encoder rule (spiked at M4.5f3's planning: lists, trees, a leak row per wand); the port `push_all.c`, whose count must ride on the wand; the pinned `leak` of a kept walk (`internal/notes/s14.md`) |
| **S15 `const` objects** | the owner's row of 2026-12-15 (question 580): what question 78 named and M4.6 does not build, on M4.6's read-only storage: `const` structure objects and members, `const` array members and compound literals, `&K` of a `const` global, `static const` scalars, `owns`/`owning` of a `const` place, pointer conversions that change qualifiers and a result that points into an argument (`strchr`); sized at its planning (`internal/notes/s15.md`) |
| **S10 Security evaluation** | a Claude Mythos 5.2 agent evaluates the whole application, the analysis of pointers and memory management first; its findings are fixed in M4.8 or a session of their own. Candidate outside reference: Krebbers' C semantics (CH2O), whose example programs could be ported as tests (`internal/notes/references.md`) |
| **M4.8 C parity close-out** | the VeriFast C differential set, the M4 mutation run (record 0067's check over the whole corpus), the Memory and ownership page complete, M4's acceptance, the deferred list for M8; the internal errors and false alarms of `internal/notes/m4.8.md`, to which its planning applies the consumer rule (the owner, question 499: "we are deferring too much to M4.8"); question 529 against CH2O's semantics of `<`; S10's fixes |

**Reference: VerCors** (owner, 2026-10-20). VerCors (University of Twente) verifies C through Viper, and its pointer
encoding is the reference for M4.5. Ideas only: VerCors is MPL-2.0 and its pointer prelude rests on axioms; cerastes
copies no files, and any axiom it adopts gets its own decision record and lint tag (invariant 4).

**Reference: BRiCk** https://github.com/SkylabsAI/BRiCk. This can be used more directly since it has a compatible liscense.
It contains formalizations of parts of C++ in ROCq which we can then translate into cerastes for our useage.
*Assessed 2026-12-04 (`internal/notes/references.md`): its license is NOT compatible (the "BedRock Open-Source
License", LGPL-2.1 with an AGPL-style network clause; two files AGPL-3.0-or-later), and its C++ semantics is mostly
axioms; ideas only, for M7's records, like VerCors. The owner, 2026-12-04: ideas only.*

**Reference: C formalized in Coq**: https://robbertkrebbers.nl/research/thesis.pdf . This formalization of C should help.
*Assessed 2026-12-04: CH2O (Coq code BSD-3-Clause, four CompCert files GPL-2.0) is the reference semantics for
cerastes's C memory model; it bears on question 529 (M4.8), unions and effective types (M8), and S10.*

**References: Rocq and C++** (owner, 2026-12-17): Crane, https://bloomberg.github.io/crane/papers/crane-rocqpl26.pdf
(Bloomberg's extractor from Rocq to C++, RocqPL '26); https://github.com/oxcaml/oxcaml/pull/8765 ("OxCaml backend for
Lean"); T. Ramananandro, "Mechanized Formal Semantics and Verified Compilation for C++ Objects" (thesis, 2012),
http://gallium.inria.fr/~tramanan/cpp. "Pursuing the Rocq add in may be worthwhile since we already have existing Rocq
references."
*Assessed 2026-12-17 (`internal/notes/references.md` section 9): Ramananandro's Coq semantics of construction and
destruction is a reference for M7 beside BRiCk (ideas only: Coq 8.2pl1, no stated licence). Crane (LGPL-2.1) is an
unverified extractor that names static analysis for memory safety as its check, so its C++ is a candidate client and
corpus from M7 on, with M9's evaluation as the first slot. The OxCaml pull request is Lean's counterpart and has no
direct use. Of the three readings of a Rocq add-in, the owner (question 632): Rocq semantics as the reference for records now;
Rocq in place of Lean for the facts Z3 cannot prove, worth pursuing when floating point is planned (M8).*

**Deferred beyond M4** (entries of M8's inventory, each with its reason): unions (effective types), floating point
(with vlibm's `<math.h>`: `vlibm_<name>` implementations, record 0048), `volatile`/`_Atomic`/`_BitInt`/vector types,
variadic functions and `printf`, several translation units (the contract manifest, M6), concurrency; the forms
deferred to M4.5e2 that are not pointer arithmetic (the re-plan of 2026-12-01); M4.5e3 and M4.5e4 and every form the
consumer rule leaves without a consumer (the re-plan of 2026-12-04). The lists: `internal/notes/m8.md`.

**Reference for Floating Point: Vermillion** https://proofsandintuitions.net/2026/10/18/vermilion-experiment-lean-backend-verus/. https://github.com/ilyasergey/vermilion/tree/main.
We should look into multi-modal verification when it comes to floating point becuase Z3 cannot perform real analysis.
https://github.com/lean-dojo/FloatLib exists and if we can use its lean proofs directly instead of Verifast style lemmas for implementation of floating point arithmetic and math functions
we may be able to have a far more efficient and reliable product.
*Assessed 2026-12-04 (`internal/notes/references.md`): FloatLib (MIT) fits M8 and vlibm as "Viper first, Lean for
the facts Z3 cannot prove", each such fact a tagged trusted axiom with a Lean twin; Vermilion (Apache-2.0) is a
design template; nothing in M4 changes to keep a Lean back end possible.*

**Docs:** each session extends "Verifying a program", "Annotations" and "Error messages" (one section per new error
category) and the "Memory and ownership" page. The tutorial gains a chapter in the session that completes its concept
(record 0049 item 4): pointer arithmetic in M4.5e2, predicates and a linked list in M4.5f2 (a section on owning
fields in M4.5f4, a chapter on trees in M4.5f5), ghost sequences and ghost code in M4.5f3, strings in M4.6, function
pointers in M4.7.

**Acceptance (checked in M4.8):** 

pass/fail pairs for every construct, including swap, a struct field update, a
linked list (push/pop/length with a recursive predicate), array sum/max with a quantifier (the exact sum, by a
recursive `pure` function: question 227), and an aliasing trap that must fail; the ported VeriFast C examples and
their outcomes in `internal/differential.md`; the mutation run over the M4 tests with zero unexplained survivors;
lint clean; every error category documented with a must-fail example; self-framing diagnostics in source terms (for
example "reads `c->val` without owning it"). We will also perform security evaluations using a Claude Mythos 5.2 agent since this is a security critical application. We must ensure that any analysis of pointers must be correct so that we do not introduce any vulnerabilities with memory management. Once we have completed the security evaluation of the entire application, and any bugfixes as required, we will be able to accept this work.

"Every construct" means every construct M4 builds under the consumer rule (the re-plan of 2026-12-04); "lint clean"
means record 0067's gate. The security evaluation is session S10; M4.8 takes its fixes.

---


## Before M5: M5.0 Type traits (owner, 2026-10-26)

**Goal:** what cerastes cannot read in C++ constant expressions before generic templates and concepts depend on it.
M4.4b2 skips a static assertion whose condition calls a function (a `constexpr` one included), uses a type trait
(`std::is_integral_v<T>`, `__is_integral(T)`, `std::is_same_v`), names `std::numeric_limits<T>` or another entity of
a system header (old handoff §11 question 39: "Skip it for now, but we need to address type traits before we get into
concepts. Add before M5."). This session decides how such conditions are encoded or checked, so that M5's integral
`T` and M6's requirement contracts rest on a known reading of type traits. One session, after M4.8 and before
M5a; its scope is planned at its own planning (`internal/notes/m5.md`).

Also before M5 (owner, 2026-10-27, handoff §8 question 11): `mutate.py`'s classifier learns to read local declarations
(typed locals), with its own audit, in M5.0 or a session of its own (`internal/notes/m5.md`).

---

## M5 — Generic templates I: reproduce #1034/#1041 · **Gate G2** (was M4)

**Goal:** parity with the VeriFast PRs. A template is verified once, and the result is used at every eligible call site.

**Tasks**
- **Eligibility checker on prototype IL**, mirroring `GenericFunctionChecker`'s rules. It fails closed: `tk_unknown` operations, dependent calls, member access, dependent casts other than to `T`, non-type/template-template/variadic parameters, and member templates all fall back.
- **Contracts are checked too.** They're now visible as dependent IL, so the eligibility decision is made up front, not by try-then-fallback.
- **Opaque `T`:** a Viper domain type; values of `T` are domain values.
- **Integral `T`:**
  - `T_MIN`/`T_MAX` with `127 <= T_MAX <= 2^128-1` and `-T_MAX-1 <= T_MIN <= 0`.
  - `promoted(T)`, with `T_MAX <= promoted_T_MAX`, `INT_MAX <= promoted_T_MAX` and `promoted_T_MIN <= T_MIN`.
  - Literals: `0..127` as `T`, `0..32767` as `promoted(T)`.
  - Bitwise operators rejected; `bool` excluded. Keep the axioms linear.
- **Call sites:** instance routine → `assoc_template`. Use the generic proof when every integral argument is a builtin integer type other than `bool`; otherwise verify the instance with the M3 encoder.
- **Fallback:** if the generic proof fails, verify per instantiation for the types actually instantiated, and report which templates fell back.
- Write `internal/soundness/prototype-correspondence.md`: for every construct the checker accepts, the prototype parse and every real instantiation's parse agree. This is the lemma Clang gave for free.
- **The `predicate`/`pure` marker on the first declaration** (owner, 2026-10-20, M3 handoff question 2): a small fork series commit giving EDG's attribute registration a way to refuse an accumulating attribute on a later declaration; cerastes registers it for `predicate` and `pure`.
- User docs: a "Generic templates" page covering:
  - when a template is verified once;
  - the eligibility rules in user terms;
  - what falls back to per-instantiation verification, and how that is reported;
  - the model of an integral `T`.
- A tutorial chapter on generic templates (record 0049 item 4): a template verified once, and one that falls back.

**Sessions** (owner, 2026-10-20; designed in the M4.1 session, details in `internal/notes/m5.md`). The critical path
is M5a → M5c → M5d → M5e → M5f → M5g. M5b's fork half needs the box and runs beside M4; its pin move is M4's row 11
(the owner, 2026-12-22, question 1001); upstream is merged once more before M5g only if G2 needs something from it.

| Session | Scope |
|---|---|
| **M5a Eligibility** | the fail-closed checker on prototype IL; a verdict per template (eligible; each parameter opaque or integral; the first offending construct); a `cerastes-fe` listing (`--cerastes_generic`) with golden tests (`// golden-options:`); verification results unchanged |
| **M5b EDG (box)** | planned 2026-12-22 (`.claude/plans/m5b-edg-fork.md`; `internal/notes/m5b.md`): three fork sessions (a fourth close to certain), no cerastes code; **session 1 done 2026-12-23**, and on the owner's answers of that day fork changes 744 and 745 and `main`'s pin with question 1010's fix (`76cfd06573`): the upstream merge; fork commits Q (the first-declaration rule for `predicate`/`pure`) and R (EDG diagnosing the error a `decltype(p)` lambda parameter leaves); what later sessions owed to it (question 1000: preprocessing events, attribute-declarations, the `#if` diagnostic, spec-only routines in overload resolution); the box suites; a rehearsal that lists what the pin move changes |
| **M5c Generic infrastructure and opaque `T`** | a generic Viper method per eligible template, verified even when never instantiated; an opaque `T` as an empty Viper domain (a tagged lint rule); VeriFast in Docker and the recorded outcomes of the six originals |
| **M5d Integral `T`** | the limits as ghost formal arguments with VeriFast's linear constraints as `requires` (no axiom, no assume); every symbolic operation checked as signed with symbolic bounds |
| **M5e Instances, call sites, fallback** | callers call each instance's method; one Silicon run holds the generic method and the instances; the driver decides per template and reports fallbacks as notes |
| **M5f Specializations, recursion, headers** | explicit specializations, the call graph keyed by instance, templates in user headers, `internal/soundness/prototype-correspondence.md` |
| **M5g Gate G2** | the ports with line maps, VeriFast on originals and mutants, `internal/differential.md` |

**Gate G2:** the six tests, ported to `[[cerastes::]]` syntax, plus their mutants reproduce VeriFast's outcomes, recorded in `internal/differential.md`. That includes `integral_fallback`, where the proof holds for `int` but not `signed char` and only `int` is instantiated. Any disagreement is either explained in a decision record or blocks M6. **Deferred to M7** (owner, 2026-10-20): `generic_body`'s `assign` and `same_ref` (references) and all of `function_template_general_contract` (constructors and destructors); they are ported and compared there. Pointers (`pick(1, p)`) and bitwise operators (`low_bit`) come from M4 and are in G2.

---

## M6 — Concept-requirement contracts and per-instantiation obligations (thesis core) (was M5)

**Goal:** contracts attach to concept requirements; a generic body is verified once against those contracts only; each instantiation discharges an obligation that the overload actually selected satisfies the requirement's contract.

**Step 1 — syntax decision** (`NNNN-requirement-contracts.md`, the next free decision number when M6 starts; 0005–0008 were taken by M2). Spike each option against EDG before choosing:
- **(a)** Attributes on compound requirements inside the requires-expression, if EDG's grammar accepts and records them.
- **(b)** Requirement-spec declarations: `[[cerastes::requirement_of(Addable)]] T add_spec(T a, T b) [[cerastes::ensures(r, r == a + b)]];`
- **(c)** One attribute on the concept declaration listing requirement contracts.

Criteria, in order: readable to C++ programmers; unambiguous matching from requirement to body expression; no grammar extensions to EDG beyond attribute registration.

**Encoding**
- Each requirement becomes a bodyless Viper method carrying its contract.
- Body expressions that correspond to a requirement become calls to that method. Matching a dependent body expression to its requirement is a core research problem. Write the matching rule into `encoding.md` and test it adversarially.
- **Obligation per instantiation:**
  - Read the selected overload from the instance IL: a builtin operation, a free function, an ADL-found function, or a hidden friend.
  - Emit a Viper method checking `req.pre ⇒ ovl.pre` and `ovl.post ⇒ req.post`.
  - Builtin operations use M3 semantics.

**Contract manifest** (owner, 2026-10-20, M3 handoff question 3): the manifest of the contracts a unit relies on (M2 handoff §6), which cross-unit termination needs (0013 item 5). Schedule it here; if it does not fit M6, move it to M7 and say why in the handoff.

**Tests (`tests/concepts/`)**
- A user type whose overload satisfies the requirement contract (must verify).
- An overload with a weaker postcondition (must fail at the instantiation site, reporting both locations).
- An overload whose selection depends on scope or ADL, where the obligation must be checked against the overload actually chosen.
- A hidden friend, overloads differing only in constraints, and a requirement satisfied by a builtin operator.

**Docs:** a "Concept requirement contracts" page with the syntax chosen in that record and how obligation failures are reported; a tutorial chapter on requirement contracts (record 0049 item 4).

**Acceptance:** all pairs pass; the mutation run is clean; the error messages name the requirement, the selected overload and the instantiation site.

---

## M7 — C++ memory and classes (was M6, "Memory model"; its C parts moved to M4.5)

**Goal:** C++'s own memory constructs on top of M4.5's memory model: references, `new`/`delete` and classes.

**Scope**
- References encoded as pointers.
- `new`/`delete` (and `new[]`/`delete[]`).
- Classes: data members as M4.5c's struct cells, member functions, `this`, constructors and destructors with contracts (owner, 2026-10-20: C++ memory stays after the templates and concepts milestones).
- Predicates and pure functions written as C++ member functions; `forall` lowered from lambdas.
- P4222R1's markers for what M4.5 leaves (member initialization; owner, 2026-10-22, old handoff §11 question 21).
- This can take inspiration from VerCors, which implements these features for Viper.

**Rejected with diagnostics (for now):** `reinterpret_cast`, character-type aliasing, virtual dispatch, exceptions, concurrency.

**Gate G2's deferred parts** (owner, 2026-10-20): `generic_body`'s `assign` and `same_ref`, and `function_template_general_contract`, ported and compared with VeriFast, recorded in `internal/differential.md`.

**Docs:** the "Memory and ownership" page gains references, `new`/`delete`, classes and the C++ forms of the spec functions; the list of rejected constructs with their diagnostics; tutorial chapters on references and on classes (record 0049 item 4).

**Acceptance:** pass/fail pairs for references, `new`/`delete`, a class with constructor and destructor contracts, and a member predicate; the deferred G2 tests agree with VeriFast or the disagreement is explained in a decision record.

---

## M8 — C and C++ Inventory (was M7)

**Goal:** create a comprehensive inventory by C and C++ language standards of features that need to be added in future work.

- **Comparison:** We must be at least at feature parity with Verifast on both C and C++
- **Metrics:**
  - Using the ISO standard drafts and CppReference inventory the language features and then annotate which we support and which we do not. Store this in an MD file for future milestones
  - Assess the relative difficulty of unimplemented features. E.g. which require compiler changes, which require viper changes, or which we can handle locally in future sessions
- **Known entries:** `internal/notes/m8.md` (moved there by the re-plan of 2026-12-04, with the forms deferred from
  M4.5e2, M4.5e3 and M4.5e4 and the known gaps carried); a session that rejects a form for M8 appends it there.
- **User docs:** publish a "Language support" page in `doc/` from the inventory. It shows what is supported and unsupported, by standard. The difficulty assessment stays in the planning file.

**Acceptance:** complete records of features that are and are not implemented with annotated difficulty sorted by language standard.

## M9 — Evaluation and dissertation artifacts (was M8)

**Goal:** numbers and reproducible artifacts for the prelim.

- **Corpus:** generic integer code from real libraries. Candidates are your own Boost libraries' templates; pick functions, don't claim coverage.
- **Metrics:**
  - templates verified once vs per instantiation,
  - instantiations covered per generic proof,
  - verification time,
  - annotation overhead (spec lines / code lines),
  - mutation score,
  - agreement with VeriFast.
- **Artifacts:** `scripts/eval.sh` regenerates every table from a clean clone; results go in `internal/eval/`.
- **Out of scope for Claude Code:** usability-study design and IRB materials.

---

## Gates and fallbacks

| Gate | Where | Pass | Fail |
|---|---|---|---|
| G1 | end of M1 | prototype IL has generic bodies, instance links, constraints, attributes | Clang dependent-AST front end into the same VIR (decision 0003) |
| G2 | end of M5 (M5g) | parity with #1034/#1041 on the six tests + mutants (parts needing C++ memory deferred to M7) | fix or explain before M6; never weaken expectations |

**Non-goals for this plan:** CIR (stays on its own branch; possible later use for instantiation-side checks), further VeriFast upstream work (the PRs stand as the pilot result), and concurrency.

---

## Session protocol

**Planning sessions.** A planning session writes its plan as `.claude/plans/<milestone>-<topic>.md` (the branch name
with `.` written as `-`), saved and committed with the planning commit and named in the status entry and the
handoff (owner, 2026-10-28). It changes nothing in `src/`, `tests/` or `scripts/`. **The plan stands alone:** the
orchestrator reads all of it, so it holds the session's own facts (worktree, branch, the record items to read, the
starting step, the forms it builds with their consumers, the ensemble with each agent's task in a few lines, split
points, the test budget, the audit rounds with their time boxes, the questions settled up front) and cites every
other document by section instead of restating it. About 40 KB at most; the orchestrator writes each briefing when
it spawns the agent.

**Every planning session ends by cleaning up** (owner, 2026-12-04: "make sure that the plan and handoff are always
being cleaned up at the end of planning sessions for the orchestrator so that we don't pollute its context from the
start"):
- `internal/handoff.md` is rewritten, not appended to: at most 250 lines (the state, the next session's first
  steps, the owner's steps, the open owner questions);
- notes for later sessions go to `internal/notes/<session>.md`, settled questions to `internal/questions.md`;
- `plan.md` keeps only what is live, at most about 45 KB (planning sessions and the orchestrator read it);
- the status entry states the orchestrator's start-up reading (the plan, the handoff and the record items the plan
  names), at most about 120 KB (M4.5e2 session 3 read about 225K tokens before its first agent).
Execution sessions close under the same budgets (`.claude/agents/orchestrator.md`, "Closing the session").

**Execution sessions** (owner, 2026-11-25; models 2026-12-03/04): started with
`claude --agent orchestrator --model opus --effort xhigh` in the session's worktree and the milestone's name;
`.claude/agents/orchestrator.md` holds the standing rules (it supersedes the original opening and closing prompts).
The flags are needed: a saved effort level wins over the file's. The ensemble: the orchestrator (Opus at `xhigh`),
the soundness-auditor (Fable at `xhigh`), and Sonnet agents with disjoint files (edg-backend, il-analyst,
test-mutator; a lint-owner only until record 0067's spike). Only the orchestrator calls the advisor (owner,
2026-12-04).

**Running a session** (the re-plan of 2026-12-04, decisions 1 and 4 and the changes the owner approved):
- **Build only what a consumer needs** (M4's consumer rule); a form without one is pinned at once, not built.
- **Commit each item** when its audit round and its targeted checks are done; each commit is a split point.
- **Stop** at the first split point after about 10 hours, or after a compaction of the orchestrator's context;
  never start a part after a compaction.
- **Audits:** one full round per item of new semantics; a fix gets a re-read scoped to its diff, time-boxed;
  regressions against the base are found by the differential (byte-identical regeneration, the rejection corpus).
  A wrong program that verifies always blocks. **A finding that fails closed and is still open after three rounds
  is pinned with a home and committed** (decision 4).
- **Questions** go to the advisor first; one that blocks a commit or a part goes to the owner the moment it blocks,
  by the handoff's §4 (a push notification, the question in text in the session, a 15-minute timer, then the
  recommended fail-closed answer, built and logged; never the question dialog, which blocks the whole session).
- **Mutation tables** run at a part's end in a background lane, not on the lowering lane; each lane has its own build
  directory.
- **Tests** run on this workstation or the box, whichever is faster (owner, 2026-12-04); `check.sh` once, after the
  last code change; a plan lists every run (owner, 2026-11-25).
- During the session: must-fail twins and mutants are the test-mutator's; the soundness-auditor reads every diff to
  `src/` before its commit.
- **Cleanup at the close, on every machine** (owner, 2026-12-04): every process and container the session started is
  stopped and removed unless the handoff names it for the next session; zombies are counted before and after and
  none of the session's is left; every container is started with `docker run --init`; lane outputs, scratch,
  `refs/tmp/` snapshots, bundles, worktrees and `/tmp` files nothing needs are deleted; the status entry reports it
  per machine (`.claude/agents/orchestrator.md`, "Closing the session"). A planning session that ssh'd anywhere does
  the same.

**Against depth** (owner, 2026-12-01, the re-plan of M4: M4.5e1 was planned as five sub-sessions, took ten, and had five more planned before the owner asked whether to re-evaluate):
1. **New names stop at three levels** (`M4.5e2`). A row that needs more sessions runs "session 2 of the same plan" under the same name; it does not get a new letter. Work that is cut from a row gets a flat sibling row or an M8 entry at once, with its reason. Existing names keep their form (M4.5e1f).
2. **A form is deferred only to a row whose scope sentence covers it, or to M8 with a reason.** The deferring session adds it to that row's notes (`internal/notes/<session>.md`). A row that has taken in more than ten forms since it was last planned is planned again before it runs, and that planning may cut it only into flat sibling rows.
3. **An overrun is reported, not discovered.** Each status entry states the sessions used against the sessions planned for its row. At twice the plan, the next step is a question to the owner whether to continue, re-order or cut.
4. **Each part of a plan names what needs it,** and each form it builds names its consumer (the consumer rule, 2026-12-04): an acceptance item, a port, a later session's stated input, a tutorial example or an example the owner named. A part or a form that names none is not built in M4.
