# plan.md — C/C++ verifier: EDG front end → Viper (Silicon) → Z3

Working name: **`cerastes`**.

Sessions are planned and run by the "Session protocol" at the end of this file. An execution session starts from its
plan (`.claude/plans/`), `internal/handoff.md` and the record items its plan names; a planning session also reads its
row's notes (`internal/notes/<session>.md`).

This file holds what is live, at most about 45 KB; `CLAUDE.md` names it without importing it (owner, 2026-12-04), so
planning sessions and the orchestrator read it and agents do not. The last change is the opening of the lane MF (2026-12-27, documents only), after the close of S15's session 2 and of M5b's pin move (2026-12-26), after the planning of MA and its rows A1 and A2; the changes before it are in `git log -- plan.md`, and the long rows and lists that left this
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
  .claude/agents/           # orchestrator (an execution session's main session); subagents (soundness-auditor, test-mutator, edg-backend, il-analyst, counsel, advisor)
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
| M4.5d2v vlibc's allocator | 2026-11-04/05 | 0050 |
| S7 Code style | 2026-11-05 | 0051 |
| M4.5d2b1 Partnerless results, owning locals, marked locals | 2026-11-05 | 0052 |
| S8 CI toolchain profiles | 2026-11-06 | 0053 |
| M4.5d2b2a Owners in memory | 2026-11-09 | 0054 |
| M4.5d2b2b Owning fields | 2026-11-09/10 | 0055 |
| M4.5d2b2c Loop limits, long-running tests | 2026-11-10 | 0056, 0057 |
| M4.5d2b2d `not_invalidating`, `--strict-owner`, marked fields | 2026-11-10 | 0058 |
| M4.5e1a Arrays inside one function | 2026-11-11 | 0059 |
| M4.5e1b Ranges in contracts | 2026-11-11/12 | 0060 |
| M4.5e1c Quantifiers | 2026-11-23/24 | 0061 |
| M4.5e1d Pure functions and the exact sum | 2026-11-24/25 | 0062 |
| M4.5e1e1 Arrays of scalars in structures and static storage | 2026-11-25 | 0063 |
| M4.5e1e2 Arrays of structures and arrays of arrays | 2026-11-25/12-02 | 0064 |
| M4.5e2 Pointer arithmetic and heap arrays (five sessions) | 2026-12-02/05 | 0065, 0067 |
| M4.5f1 Predicates (two sessions) | 2026-12-05/06 | 0069, 0067 item 17 |
| M4.5f2 Recursive predicates (two sessions) | 2026-12-06/07 | 0070 |
| M4.5f4 Recursive owning fields (three sessions) | 2026-12-07/08 | 0071 |
| M4.5f5 Owning trees and mutual cycles (four sessions) | 2026-12-08/10 | 0073 |
| M4.5f3 Lemmas and ghost sequences (six sessions) | 2026-12-10/15 | 0074 |
| M4.6 Chars and strings (eleven sessions) | 2026-12-15/22 | 0075 |
| S11 The loop place of a pointer into a heap structure's member, the loop place's guard residuals (one session) | 2026-12-21/22 | 0065 item 19 amended |
| S16 Three older holes: a leak beside an `owning` parameter, a loop beside a null structure pointer, the category of a lend (two sessions) | 2026-12-22/23 | 0054 item 7, 0055 item 3, 0065 item 19, 0075 item 9 amended |
| S12 A `return` inside a loop (one session) | 2026-12-23 | 0038 items 3, 7 and 9 amended |
| S17 Contracts that also run: an opt-in turns the contract macros into C++26 contracts that g++ checks while the program runs (one session) | 2026-12-24 | 0008 amended (0006, 0016 pointed) |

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
| 1 | **M4.6 Chars and strings** | done sessions only | **done** (2026-12-22): 11 sessions against the 1 (2) of its row; record 0075 (as it stood: `internal/notes/done.md`, "Moved by the planning of MA") |
| 2 | **M4.7 Function pointers** | done sessions only | **done** (2026-12-24): 8 sessions: 5 of the planned 9 (likely 11) and the 3 that the owner added; record 0076 (as it stood: `done.md`); left: `internal/notes/m8.md` and `m4.8.md`, "From M4.7 session 6" to "8" |
| 3 | **S10 Security evaluation** | row 9: **the last row of M4** (deferred, the owner, 2026-12-24) | 1, and one for its fixes |
| 4 | **S11 The loop place of a pointer into a heap structure's member** | done sessions only | **done** (2026-12-22): 1 session; record 0065 item 19 (`.claude/plans/s11-loop-places.md`) |
| 5 | **S12 A `return` inside a loop** | done sessions only | **done** (2026-12-23): 1 session of the planned 1 |
| 6 | **S13 Deeper automatic folds** | done sessions only | **done** (2026-12-24): 1 session of the planned 1; one Fable read of its diff is owed before row 9 (`m4.8.md`) |
| 7 | **S14 Walks that keep their structure (magic wands)** | done sessions only (any time before row 9) | **built** (2026-12-25): 2 sessions of the planned 2 (likely 3); record 0077 and question 1421 (`.claude/plans/s14-kept-walks.md`); its full check, the joint one with row 8's session 1 and the CI side session (`994d35924b`): **not green**, 12 runs of its seven long tests at their own time limits, every other result green; the seven pass with limits set by record 0057 item 5 (question 1524). Accepted by the owner on 2026-12-26 (question 1525): done |
| 8 | **S15 `const` objects** | M4.6 (before row 9) | **sessions 1 to 5 of 5 (likely 6) are built** (2026-12-25 to 12-28; `.claude/plans/s15-const-objects.md`, record 0078): `const` locals, the pointer conversions, `const` scalars, function pointers, structures and arrays of static storage, `sizeof("abc")`, a string atom on a result (`strchr`'s contract), a `const` object's address as a pointer's initial value, `const` members of structures, the tutorial chapter "Constant objects". **Left: session 6** (question 1546, the owner, 2026-12-28): arrays of structures with `const` members, and `cerastes_owns(*c)` over such a structure in a loop; then the row closes |
| 9 | **M4.8 C parity close-out** | rows 1, 2, 4 to 8, 10 and 11, M4.5e1f | 1 (2) |
| 10 | **S16 Three older holes** (questions 727, 763 and 671) | done sessions only | **done** (2026-12-23): 2 sessions (`.claude/plans/s16-leak-receiver-lend.md`); left: `internal/notes/m8.md` and `m4.8.md`, "From S16" |

**Row 11, M5b's pin move** (the owner, question 1001): **done** (2026-12-26, `.claude/plans/m5b-pin-move.md`): 1 session of the planned 1 (likely 2); EDG `9a224d16f2`, vlibc `3d992b4`; Commits R, 1 to 4 (`9e83b3fe0d`, `5408be799f`, `9ee8ac2ba2`, `53dd9983f8`);
older wrong verifications closed on the way (questions 1607 to 1615), two gaps stated (1616, 1617). **Done when the joint full check with S15's session 2 is green.** Rows 3 and 9 needed it.

**Row 12, S17 Contracts that also run** (the owner, 2026-12-24): **done** (2026-12-24; its full check, joined with M4.7's and S13's: `8680fa92`, green): 1 session of the planned 1; record 0008, "Amended by S17".

**Row 13, S18** (the owner, 2026-12-25, questions 842 (b) and 1210 (b)): **done** (2026-12-27/28, `.claude/plans/s18-header-contracts-and-guarded-links.md`): 2 sessions of the planned 2 (likely 3); nothing of a `.c` file reaches a header's
contract (records 0076 items 25 to 30; `61148e34f8`, `3c79f25573`), a link read under a flag is opened under that flag (record 0073 item 19; `6c152508db`). **Its full check is the joint one of the tree `67c4f6525e`, with S15's session 3, half B of "keep what was written" and M4.5e3's session 3 (its Commit 3 only): green (2026-12-27, 23:28 New York; 44,574 results, none lost).**

**M5b "keep what was written"** (owner, 2026-12-26, questions 1610, 1616 and 2000 to 2010; `.claude/plans/m5b-keep-written.md`, record 0084): 2 (4), 3 used. **Half A, the EDG fork, is done (2026-12-27):** a mark on every constant written as a literal, the expressions that upstream dropped, seven bug branches for the owner to file. **Half B, session b1 (2026-12-27; in `main`):** the pin `27b2162025`, the acceptance rule, the 62 must-fail tests; closed too: 2011, 2013, 2014, 2018, 2020, 2025, 2027, 2033. **Session b2 (2026-12-28; branch `m5b-keep-written`, checked joined with the C++ library row and S15): the row is done:** the pin `9613577df0`, the operand of `sizeof` and its kin (2026), literals (2029), C4, C5; closed too: 2030, 2034 to 2039, 2143.

**The C++ library that the build links** (owner, 2026-12-26, question 1615): 5 (likely 6), 2 used (`.claude/plans/cxx-library.md`, branch `cxx-library`, record 0083). **Session 1 is done (2026-12-28; in `main`; its full check, one with S15's session 4: green):** `--stdlib=`, vlibc's `<cstdlib>`, the `-I` rule (2129). **Session 2 is done (2026-12-28; one full check with S15, M5b and M4.5e3):** Linux reads libstdc++ by default, the success line names the library, a program that reads vlibc's headers is read once more as its build has it (2156). **Next: session 3:** the refusal of 1615 ends (half B is closed) and `--compiler=` (session 4); **its sessions 1 to 3 before M5 verifies a program over a library class,** its session 4 beside M5 (`internal/notes/cxx-library.md`). **Open from session 2: the macros on which GCC and Clang differ** (2040, 2154, unsound, older; built and not approved): question 2157, the owner's (a): session 3 begins with the names, a session 5, beside M5 and before S10, closes the rest.

Any time, blocking nothing: **M4.5e1f** (M4.6's planning found no port that meets question 238), the vlibc
`<stdlib.h>` shim session, the vlibc `<string.h>` side session of M4.6 (`.claude/plans/m4-6-vlibc-string.md`: done, on
vlibc's `main` `c0b172f`, 2026-12-16), the EDG box session and the claims audit (`internal/notes/side-sessions.md`).
**Moved to M8** by decision 2 of the re-plan of 2026-12-04 (fail closed: its forms are rejected today): **M4.5e4**
(array shapes; M4.5e3 came back on the owner's word, 2026-12-26: the table), with the question whether new shapes are built on
`vir::LeafPath` (question 421; H1 as narrowed adds no array shape). **S9** is re-scoped by record 0067 (its list:
`internal/notes/s9.md`); its first step, the token-level check on Silicon's parser, was built by M4.5f1 (record 0067
item 17); the row freeze stays parked (`internal/notes/s9.md`).

| Session | Scope (the full lists: `internal/notes/<session>.md`) |
|---|---|
| **M4.6 Chars and strings** (record 0075) | **done** (2026-12-22); what it built: `internal/notes/done.md`; not built, with homes (M8, S15): its plan's §1 |
| **M4.5e1f Range call rows** (record 0081) | **session 1 done** (2026-12-27; in `main`; its full check, one with M4.5e3's session 1, accepted: 1978; 1 session used of 2, likely 3; `.claude/plans/m4-5e1f-range-call-rows.md`, notes `internal/notes/m4.5e1f.md`): after a callee kept part of one element's share, a read lend at a call and a structure copy take the least share over the whole range, by the encoder's first tagged `inhale` (question 238; time rules 1917, 1919); order D, one error where a forwarder over structures, rows or matrices got two (242, 1918). **Session 2: loops and `const` arrays**, after S15's close is in `main` |
| **S14 Walks that keep their structure (magic wands)** (record 0077) | **built** (2026-12-25); what it built: `internal/notes/done.md`; not built, with homes (M8): `m8.md`, "From S14 session 1" and "session 2" |
| **S15 `const` objects** | question 78's model, everything the row names (the owner, 1501, 1504): every `const` object held below `write` (locals, static storage, members, arrays of every element kind); then record 0040 item 2's rules go (`(int *)cp`, contracts and `owns`/`owning` across `const`); a string atom on a result (`strchr`); not: compound literals, a string table (its plan; `internal/notes/s15.md`) |
| **S10 Security evaluation** | a Claude Mythos 5.2 agent evaluates the whole application, the analysis of pointers and memory management first; after M4.8; its findings are fixed in a session of their own, which closes M4. Candidate outside reference: Krebbers' C semantics (CH2O), whose example programs could be ported as tests (`internal/notes/references.md`) |
| **M4.8 C parity close-out** | the VeriFast C differential set, the M4 mutation run (record 0067's check over the whole corpus), the Memory and ownership page complete, M4's acceptance, the deferred list for M8; the internal errors and false alarms of `internal/notes/m4.8.md`, to which its planning applies the consumer rule (the owner, question 499: "we are deferring too much to M4.8"); question 529 against CH2O's semantics of `<` |
| **M4.5e3 Quantifiers over structure members** (record 0082) | **sessions 1 to 4 of 5 (likely 6) done** (2026-12-28; `.claude/plans/m4-5e3-quantifiers-over-structure-members.md`; branch `m4.5e3`): the key under which a quantifier's reads are kept apart; members of the indexed element (`p[i].x`, several members in one body) in contracts, loop invariants and checks, with `cerastes_old` of a member in a loop; a global array in a contract and an array of scalars in a structure (`p->a`, `s.a`) as the argument of a quantifier and of a `pure` application (Commits 5 `70400a4066` and 6 `be2d9b2269`; their full check, with Commit 4's, is the joint one of S15's session 5). **Left:** a count read from memory (question 248) and the row's close (session 5). A member array of structures as the argument, `pure` bodies over structures and matrices under a binder stay M8 (1952) |

**Reference: VerCors** (owner, 2026-10-20). VerCors (University of Twente) verifies C through Viper, and its pointer
encoding is the reference for M4.5. Ideas only: VerCors is MPL-2.0 and its pointer prelude rests on axioms; cerastes
copies no files, and any axiom it adopts gets its own decision record and lint tag (invariant 4).

**References: Prusti, Gobra, Nagini** (owner, 2026-12-24): Viper front ends to borrow from for M5 to M8 rather than
reinvent. *Assessed the same day: MPL-2.0, so designs, not code; what to read for each feature: `internal/notes/references.md` section 11.*

**Reference: BRiCk** https://github.com/SkylabsAI/BRiCk. This can be used more directly since it has a compatible liscense.
It contains formalizations of parts of C++ in ROCq which we can then translate into cerastes for our useage.
*Assessed 2026-12-04 (`internal/notes/references.md`, sections 1 to 5 and 13): its licence is NOT compatible; ideas
only, for M7's records, like VerCors (the owner, 2026-12-04). 2026-12-27: it now has an operational model, and
two limits to know at M7 (`references.md` section 14).*

**Reference: Safe C** (owner, 2026-12-24): https://github.com/safe-c-project/safe-c, https://safe-c-project.github.io/.
*Assessed the same day: our licence; attack programs for S10 (`internal/notes/references.md` section 10).*

**Reference: C formalized in Coq**: https://robbertkrebbers.nl/research/thesis.pdf . This formalization of C should help.
*Assessed 2026-12-04: CH2O (Coq code BSD-3-Clause, four CompCert files GPL-2.0) is the reference semantics for
cerastes's C memory model; it bears on question 529 (M4.8), unions and effective types (M8), and S10.*

**References: Rocq and C++** (owner, 2026-12-17): Crane, https://bloomberg.github.io/crane/papers/crane-rocqpl26.pdf
(Bloomberg's extractor from Rocq to C++, RocqPL '26); https://github.com/oxcaml/oxcaml/pull/8765 ("OxCaml backend for
Lean"); T. Ramananandro, "Mechanized Formal Semantics and Verified Compilation for C++ Objects" (thesis, 2012),
http://gallium.inria.fr/~tramanan/cpp. "Pursuing the Rocq add in may be worthwhile since we already have existing Rocq
references."
*Assessed 2026-12-17 (`internal/notes/references.md` sections 9 and 13): Ramananandro's semantics is a reference for
M7 beside BRiCk (ideas only); Crane's C++ is a candidate corpus from M7 on. The owner (question 632): Rocq semantics
as the reference for records now; Rocq in place of Lean for the facts Z3 cannot prove could be worth pursuing when
floating point is planned (M8).*

**Deferred beyond M4** (entries of M8's inventory, each with its reason): unions (effective types), floating point
(with vlibm's `<math.h>`: `vlibm_<name>` implementations, record 0048), `volatile`/`_Atomic`/`_BitInt`/vector types,
variadic functions and `printf`, several translation units (the contract manifest, M6), concurrency; assembly and
intrinsics (MA, below); the forms
deferred to M4.5e2 that are not pointer arithmetic (the re-plan of 2026-12-01); M4.5e3 and M4.5e4 and every form the
consumer rule leaves without a consumer (the re-plan of 2026-12-04). The lists: `internal/notes/m8.md`.

**Reference for Floating Point: Vermillion** https://proofsandintuitions.net/2026/10/18/vermilion-experiment-lean-backend-verus/. https://github.com/ilyasergey/vermilion/tree/main.
We should look into multi-modal verification when it comes to floating point becuase Z3 cannot perform real analysis.
https://github.com/lean-dojo/FloatLib exists and if we can use its lean proofs directly instead of Verifast style lemmas for implementation of floating point arithmetic and math functions
we may be able to have a far more efficient and reliable product.
*Assessed 2026-12-04 (`internal/notes/references.md`, sections 1 to 5 and 13): FloatLib fits M8 and vlibm as "Viper
first, Lean for the facts Z3 cannot prove"; Vermilion is a design template; nothing in M4 changes. The owner,
2026-12-27: Lean 4 with FloatLib it is (question 632's open half; the lane MF).*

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
means record 0067's gate. M4.8 checks all but the security evaluation: that is S10, after it, and M4 closes with S10's fixes.

---

## MA — x86-64 assembly and intrinsics: a lane beside M5 to M7 (owner, 2026-12-26)

**Goal:** C that uses intrinsics or assembly is accepted, not refused: its assembly is verified (A3, A4, A7) or
trusted through a contract (A1, A2, A5). The owner's example is OpenSSL (what it holds: `internal/notes/ma.md`,
section 1). GNU extended asm, AT&T syntax, System V; every other form stays refused (invariant 3).

**A lane of its own** (questions 1800 to 1803). No row needs M5 or M6, and they need none of it. Planning from the
pin move on; execution from M4.8's close, one session at a time. A lane session closes on its branch, having shown
every existing test's Viper and every rejection unchanged; its commits reach `main` with the next green full check
of a joined tree (1803, beside invariant 8). Rules, scopes, spikes, what is trusted: `internal/notes/ma.md`.

| Row | Scope | What is trusted | Estimate (likely) |
|---|---|---|---|
| **A1 Scalar intrinsics and builtins** (planned) | `__builtin_expect`, `*_overflow`, `ctz`, `ffs`, `clz`, `popcount`, `parity`, `bswap` and 9 intrinsics (`_addcarry_u64` ...) with `-m` flags | each contract, run against the CPU | 5 (6) |
| **A2 Opaque inline asm** (planned) | an `asm` statement under the user's contract, read as a trusted call, also checked at run time; refused: no contract, `asm goto`, memory without atoms | the whole block (counted) | 4 (5) |
| **A3 Verified inline asm** | the template is read: registers, flags, memory operands as the C places they are, labels and loops with invariants. Acceptance: `x86_64-gcc.c` | the instruction table, the reading of the template, the compiler's operand rules | 8 (12) |
| **A4 Standalone assembly, bignum first** | an assembly routine verified against the contract of its C declaration through the System V ABI; its planning starts with a spike. Acceptance: `bn_mul_mont` | the table, the decoder, the ABI statement, the link | 15 (25) |
| **A5 SIMD intrinsics** | vector types, `_mm_*` contracts per consumer | as A1 | 6 (10) |
| **A6 Constant-time** | secrecy annotations; branches, addresses and variable-time instructions independent of secrets, in C and in assembly | the leakage model; for C, that the compiler keeps it | 6 (10) |
| **A7 SIMD assembly** | AES-NI, GHASH, SHA; sized at A4's close | as A4 | open |
| **A8 Security evaluation of the lane** | as S10, then its fixes | | 1, and 1 |

Order: A1 to A4; A5 to A7 in the order set at A4's close; A8 last. Each row: a planning first, a record, its page;
a tutorial chapter at A3. **To M8** (question 1801): AArch64; Intel syntax, NASM, MASM and Win64. References:
`internal/notes/references.md` section 12.

---

## MF — Formalizations and the executable oracle

[formalizations](https://github.com/cerastes-verifier/formalizations) owns F0 (pinned Silicon assessment), F1
(the executable C/C++ oracle), and the first Lean proofs T1 and T3. Its plan is `.codex/plans/mf-f1-oracle.md`.
The [lane note](internal/notes/formalizations.md) records decisions, component triggers and parked work.
Confirmed defects go to [cerastes bugs](internal/cerastes_bugs/README.md) for a cerastes remediation session.

---

## Before M5: M5.0 Type traits (owner, 2026-10-26)

**Goal:** what cerastes cannot read in C++ constant expressions before generic templates and concepts depend on it.
M4.4b2 skips a static assertion whose condition calls a function (a `constexpr` one included), uses a type trait
(`std::is_integral_v<T>`, `__is_integral(T)`, `std::is_same_v`), names `std::numeric_limits<T>` or another entity of
a system header (old handoff §11 question 39: "Skip it for now, but we need to address type traits before we get into
concepts. Add before M5."). This session decides how such conditions are encoded or checked, so that M5's integral
`T` and M6's requirement contracts rest on a known reading of type traits. One session, after M4.8 and before
M5a; its scope is planned at its own planning (`internal/notes/m5.md`).

Also before M5 (owner, 2026-10-27, question 11): **done** (2026-12-23), `mutate.py`'s classifier reads local declarations
(`.claude/plans/m5-0-mutate-typed-locals.md`).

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
is M5a → M5c → M5d → M5e → M5f → M5g. M5b is built, its pin move (M4's row 11) too; upstream is merged once more before M5g only if G2 needs something from it.

| Session | Scope |
|---|---|
| **M5a Eligibility** | the fail-closed checker on prototype IL; a verdict per template (eligible; each parameter opaque or integral; the first offending construct); a `cerastes-fe` listing (`--cerastes_generic`) with golden tests (`// golden-options:`); verification results unchanged |
| **M5b EDG (box)** | **built**: the fork half (2026-12-24, three sessions of the planned three; `.claude/plans/m5b-edg-fork.md`) and the pin move (M4's row 11, 2026-12-26); what M5 owes from its audits: `internal/notes/m5b.md`, "Owed by M5" |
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

**Beside it, reading C++26's `pre`, `post` and `contract_assert`** (the owner, 2026-12-24): `internal/notes/standard-contracts.md`, Part B; EDG
must parse them first; else M8.

Criteria, in order: readable to C++ programmers; unambiguous matching from requirement to body expression; no grammar extensions to EDG beyond attribute registration.

**Encoding**
- Each requirement becomes a bodyless Viper method carrying its contract.
- Body expressions that correspond to a requirement become calls to that method. Matching a dependent body expression to its requirement is a core research problem. Write the matching rule into `encoding.md` and test it adversarially.
- **Obligation per instantiation:**
  - Read the selected overload from the instance IL: a builtin operation, a free function, an ADL-found function, or a hidden friend.
  - Emit a Viper method checking `req.pre ⇒ ovl.pre` and `ovl.post ⇒ req.post`. *Noted 2026-12-27
    (`internal/notes/m6-m7.md`): with permissions this needs a frame, and the overload is the one selected at the
    use in the body.*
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
- Lambdas in code, and compile-time code (`if consteval`, `consteval`, `constexpr`) by its compiled result (owner, 2026-12-26: `internal/notes/m6-m7.md`, last section).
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
it spawns the agent. **One part per session** (owner, 2026-12-28): a session gets one item of new semantics with its
tests, pages and lint, sized to about four hours, and the plan names the commits it builds on, which must be in `main`
(or on the plan's own branch) before it is opened.

**Every planning session ends by cleaning up** (owner, 2026-12-04: "make sure that the plan and handoff are always
being cleaned up at the end of planning sessions for the orchestrator so that we don't pollute its context from the
start"):
- `internal/handoff.md` is rewritten, not appended to: at most 250 lines and 40 KB (the state, the next session's first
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
the soundness-auditor, and Sonnet agents with disjoint files (edg-backend, il-analyst, test-mutator, a lint-owner).
**Fable is used where a plan names a call** (owner, 2026-12-24, question 1401): the `advisor`'s one read of a record
before it is filed, and one audit of each session's riskiest new semantics; every other audit round and re-read is
Opus, and so is `counsel`, the advisor of the orchestrator's checkpoints and of the Sonnet agents, who call it directly.

**Running a session** (the re-plan of 2026-12-04, decisions 1 and 4 and the changes the owner approved; the rules of
2026-12-28 against waste, with the measurements behind them: `internal/notes/process.md`, "Where a session's time and usage go"):
- **Open a session only when it can start** (2026-12-28): if a commit it builds on is missing, it says which and ends.
- **Build only what a consumer needs** (M4's consumer rule); a form without one is pinned at once, not built.
- **Commit each item** when its audit round and its targeted checks are done; each commit is a split point.
- **The lint is a commit of its own** (2026-12-28): the tool's commit lands on the branch when its own audit, tests and
  proof pass; the lint's follows, and is in before the joint check and before `main`.
- **Stop** when the session's part is committed; a plan with more parts in a session (approved before 2026-12-28) stops
  at the first split point after about 5 hours. After a compaction of the orchestrator's context: the next split point,
  and never a new part.
- **Audits:** one full round per item of new semantics; a fix gets a re-read scoped to its diff, time-boxed;
  regressions against the base are found by the differential (byte-identical regeneration, the rejection corpus).
  A wrong program that verifies blocks when the diff lets it through. **One that the base verifies too gets two rounds**
  (owner, 2026-12-28): what is closed lands, the rest is stated as a known gap and gets a row of its own. **A finding
  that fails closed and is still open after three rounds is pinned with a home and committed** (decision 4).
- **Questions** go to `counsel` first; one that blocks a commit or a part goes to the owner the moment it blocks,
  by the handoff's §4 (a push notification, the question in text in the session, a 15-minute timer, then the
  recommended fail-closed answer, built and logged; never the question dialog, which blocks the whole session).
- **The whole-tree proof** (regeneration and refusals) runs at most twice for a commit: when the code first stands and
  on its final source (2026-12-28).
- **Contexts and waits** (2026-12-28): an agent is replaced at about 300,000 tokens, never waits more than four
  minutes in one call (its cache lives five), and puts independent steps in one call.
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
