# plan.md — C/C++ verifier: EDG front end → Viper (Silicon) → Z3

Working name: **`cerastes`**.

One Claude Code session per milestone, or per sub-milestone when a milestone does not fit in one session: a session is
sized to what fits in one context, under about 12 h unless a reason is given (owner, 2026-10-30, handoff question 77;
it was ≤ 4 h from 2026-10-20): M4.1, M4.5a, M5a, …. Each session starts from `CLAUDE.md`, this file (its own milestone only),
`internal/status.md`, `internal/handoff.md` and the decision records, and ends by leaving the repo green and
`internal/status.md` updated so the next session can start cold.

This file holds what is live. It was trimmed at the end of M4.4c (owner, 2026-10-26) and is reconciled with the
handoff at each session's start; the last changes are the re-plan of M4 (2026-12-01,
`.claude/plans/m4-replan-order-and-homes.md`: the order of what is left, a home for every form deferred to M4.5e2,
the rule against depth), the close of M4.5e1e2's Part W (2026-12-02), the planning of M4.5e2 (2026-12-02:
its row, its estimate, and what its plan sends to M4.6, M4.8 and M8) and the closes of its first two sessions
(2026-12-03). Earlier states of this file: the history of
its reconciliations up to Part W is `git show 9b785a0a:plan.md`; M4.5's paragraph before the re-plan is
`git show 840576e6:plan.md`; the Done table's rows before they were cut to one line are `git show 2430529:plan.md`;
the plans of the finished milestones, the superseded text and the appendices are `git show 1fcc43b:plan.md`. The
milestones were renumbered on 2026-10-20 (the rest of C became M4; generic templates M5, concepts M6, C++ memory
M7, inventory M8, evaluation M9); history entries keep the numbers they were written with.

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

| Milestone | Dates | Records | Result |
|---|---|---|---|
| Before M0 | 2026-10 | — | license Apache-2.0 WITH LLVM-exception; VeriFast outcomes recorded or run in Docker (M5c) |
| M0 Bootstrap and toolchain | 2026-10-13 | 0001 | pinned toolchain, `bootstrap.sh`, `run_tests.py`, `check.sh` |
| M1 EDG IL inventory · **Gate G1** | 2026-10-13 | 0002, 0003 | **G1 PASS**: prototype IL has generic bodies, instance links, constraints, attributes; in-process back end |
| M1.5 User documentation (Antora) | 2026-10-14 | 0004 | https://cerastes.dev/cerastes/doc/, every example a test |
| M2 Annotation layer | 2026-10-14/15 | 0005–0009 | `[[cerastes::…]]` registered through the EDG fork (`mborland/compiler` `cerastes`), `<cerastes.h>` |
| M3 Scalar encoder and driver | 2026-10-16/20 | 0010–0013 | `cerastes verify` over integers and `bool`, both modes; termination; mutation and lint |
| S1 EDG upstream merge · S2 CI · S3 mutation triage | 2026-10-21 | 0016 | the fork merged with upstream; CI on GitHub's `xcode-27` runner; the mutation bucket reviewed |
| M4.1 Control flow | 2026-10-20 | 0014 | `break`, `continue`, `do`, `switch` |
| M4.2a Jumps and ends | 2026-10-21 | 0015 | outward-and-forward `goto`, `noreturn`, `abort`/`exit`/`_Exit`, `assert` |
| M4.2b1 Named constants · M4.2b2 Enumerations | 2026-10-21/22 | 0017, 0018 | constants and case values checked in a prologue; enumeration value ranges |
| M4.2c Locals without an initializer | 2026-10-22 | 0019 | category `uninitialized` (P4222R1) by a ghost flag |
| M4.3a Side effects · M4.3b Calls in expressions | 2026-10-22/23 | 0020, 0021 | sequencing rules, the dependency-chain rule for calls |
| M4.4a No wrapping | 2026-10-23 | 0022 | unsigned arithmetic checked like signed; internal errors exit 3 |
| M4.4b1 Bitwise operators · M4.4b2 Values the front end computes | 2026-10-23/26 | 0023, 0024 | exact `& \| ^ ~`; static assertions checked as written; wrapped character literals; types from constants rejected until M4.5e |
| M4.4c Writes outside the chain, `void` `?:`, `-Wall` shapes | 2026-10-26 | 0025 | writes leave the chain; `void` `?:` statements; warnings in tests; 13 `-Wall` shape rules |
| S4 CI tiers | 2026-10-27 | 0016 (item 14) | a PR tier on pull requests and pushes (changed tests, doc examples, a 1-in-8 sample); the full check nightly and on dispatch |
| M4.4d Exact sets, constant masks | 2026-10-27 | 0026 | exact sets for preconditions and comma values; constant masks as remainders; the `bit_mask.c` hang fixed |
| M4.5a Memory-model design · `\|`/`^` masks | 2026-10-27 | 0027–0030 | the C memory model designed and audited (a `Block` domain, four axioms, liveness); `owning`, P4222's markers, C's spec functions, vlibc |
| S5 Linux CI | 2026-10-28 | 0031 | `check-linux` on `ubuntu-26.04` x86-64 in both tiers; `bootstrap.sh` for Linux; both front ends accept the same language |
| M4.5b1a The model, address-taken locals | 2026-10-28 | 0032–0036 | the `Block` domain and its axioms; address-taken locals, `&`, `*`, NULL, `==`; `null-dereference`, `permission`, `lifetime` |
| M4.5b1b Pointer parameters and contracts | 2026-10-28/29 | 0037 | pointer parameters and results; `owns`/`reads`/`live`/`old(*p)` with ghost amounts; framing per path; `pointer-comparison`; `restrict` |
| M4.5b1c1 Loops and jumps | 2026-10-29 | 0038 | cells and pointers in loops with automatic permission invariants; memory in invariants and measures; scope exits at jumps |
| M4.5b1c3 Pointers to pointers, owning parameters, `*result` | 2026-10-30 | 0040 | `T**` at any depth; `owning` on parameters; `*result` as a value; written atoms in loop invariants; `const` conversions rejected |
| M4.5b1c2 Sequencing and placement | 2026-10-29 | 0039 | writes to cells inside expressions; `unsequenced`; calls beside accesses; `return &local;` rejected; atoms by path; `decreases(*p)` |
| M4.5b2a Globals and `static` locals | 2026-10-30 | 0041 | mutable globals and `static` locals as `unique` blocks; `program_start` for `main`; `owns(g)`/`reads(g)` and frames through contracts |
| M4.5b2b Initialization through pointers | 2026-11-02 | 0042 | P4222's markers (`uninit`, `ref_to_uninit`, `must_init`); call flag rows `uninitialized`; `--strict-init` and `// verify-options:` |
| M4.5c1 Struct objects | 2026-11-02 | 0043 | C structures with member blocks; struct locals, `.`/`->`, initializers, copies; `struct S *` with `WF_S`; atoms on struct places |
| M4.5c2a Struct values and struct storage | 2026-11-02/03 | 0044 | by-value struct parameters and results as tuples of leaves; compound literals; struct globals and `static` struct locals |
| M4.5c2b Places through a heap read | 2026-11-03 | 0045 | contract and invariant places through loads at any depth (`owns(**pp)`, `p->q->x`); amounts follow objects; heap-reading guards |
| M4.5d1 vlibc in cerastes | 2026-11-03 | 0046 | `third_party/vlibc` pinned and guarded; vlibc's shim first in verify mode; trust from vlibc's tags; reserved names; three redirection routes closed |
| M4.5d2a The heap | 2026-11-03/04 | 0047 | vlibc's trusted `malloc`, `calloc`, `free`; typed views; heap blocks with a token; `invalid-free`; leaks by `forperm`; `owns_block` |
| S6 Tutorial and developer guide | 2026-11-04 | 0049 | a seven-chapter tutorial and a developer guide as sections of the one site; a chapter per concept from now on |
| M4.5d2v vlibc's allocator | 2026-11-04/05 | 0050 (0047 amended) | vlibc's allocator under its own names (`vlibc_malloc` and six more), tested under sanitizers; blocks know their allocator; two exit-3 holes fixed |
| S7 Code style | 2026-11-05 | 0051 | tool code in the owner's Boost style (a pinned clang-format, `format.sh`), proved behaviour-neutral by `object_identity.py` and byte-identical Viper |
| M4.5d2b1 Partnerless results, owning locals, marked locals | 2026-11-05 | 0052 | `ensures` atoms with no partner (covered or given); owning automatic locals (`leak`); `ref_to_uninit` on locals; `cerastes_owns_vlibc_block` |
| S8 CI toolchain profiles | 2026-11-06 | 0053 (0001, 0016, 0031 amended) | CI asserts the majors a profile declares (`scripts/ci_toolchains.toml`); cadences `every`, `nightly`, `dispatch`; GCC builds on Linux |
| M4.5d2b2a Owners in memory | 2026-11-09 | 0054 | block sites through loads and on globals; owning globals, `static` locals and address-taken locals; written `owns_block` invariants; carriers by current state |
| M4.5d2b2b Owning fields | 2026-11-09/10 | 0055 | `owning` on members: the closure of every atom over owning fields (acyclic, any depth), the value rule at stores, named leaves as owners in memory, copies, loops; P4417R0's `[[owner]]` mapped |
| M4.5d2b2c Loop limits, long-running tests | 2026-11-10 | 0056, 0057 | six of d2b2b's loop false alarms lifted (flags a loop cannot fill, the value set, a leaf's ghost through an alias, `main`'s global leaf, a site's cells as places, chains at any depth), the escape scan, two exit 3s fixed; five pins under the written-invariant rule; `tests/long/` opt-in by `CERASTES_LONG=1` |
| M4.5d2b2d `not_invalidating`, `--strict-owner`, marked fields | 2026-11-10 | 0058 (0029, 0042, 0052, 0054, 0055 amended) | `cerastes::not_invalidating` checked at the definition (taken implies returned; `p->q == old(p->q)` spliced, a bodiless borrow's tie implied); `--strict-owner` (P4417R0's p4 and p6, two tags); `ref_to_uninit` on fields (marked closures keep flags only where tied) and on pointers to structures with owning fields (closing nothing); N1; two older exit 3s fixed, a third to M4.8 |
| M4.5e1a Arrays inside one function | 2026-11-11 | 0059 (0011, 0012, 0024, 0028, 0032, 0038, 0039, 0042, 0043, 0054 amended) | automatic local arrays as blocks (`alloc_arr`/`zero_arr`), `a[i]`, `&a[i]`, `p[i]` on any pointer, the decay, braced initializers with C's zero fill, `out-of-bounds`, marked range rows in the driver, loops carrying arrays, sequencing between elements, `sizeof(a)`, `uninit` on arrays; EDG's #175, #1162 and #138 as errors; array designators rejected (question 234); the `offset_of == 0` backstops (question 235) |
| M4.5e1b Ranges in contracts | 2026-11-11/12 | 0060 (0011, 0028, 0029, 0037, 0038, 0039, 0040, 0042, 0059 amended) | `owns_range` and `reads_range` (C and C++ spellings) as quantified atoms on pointer parameters, element reads in contracts with `f__wf` framing and partners by path, calls and returns over ranges (the shape row first, sum-form marked rows, the caller's own read amounts), loops over parameters' ranges, markers over ranges, `owning(n)` on a parameter, `restrict` with a range, array parameters (`sizeof_array_argument`, `array_parameter_mismatch`), VLA declarations rejected (241); the carrays port; questions 238–246 |
| M4.5e1c Quantifiers | 2026-11-23/24 | 0061 (0006, 0011, 0028, 0029, 0037, 0038, 0041, 0059, 0060 amended) | `cerastes_forall(f, free...)` with a `pure` function's one `return` inlined, in contracts, loop invariants and checks (cut 3: `cerastes::forall` rejected in verify mode); read classes with T2 binders; `f__wf` variant M (ghost functions of the slot, four assumed facts); loop invariants split per conjunct with framing, bound and flag rows; check rows; the fill loop, max, search, copy, the `must_init` filler; the `carrays.c` port in full; the tutorial chapter "Arrays and quantifiers"; S45 (r) for e1f; Part D (`cerastes_old` in loop invariants) cut to M4.5e2; questions 253–263 |
| M4.5e1d Pure functions and the exact sum | 2026-11-24/25 | 0062 (0006, 0010, 0011, 0012, 0013, 0024, 0025, 0037, 0041, 0042, 0044, 0061 amended) | a `pure` function that is called or carries a contract as a Viper function (`pf_<name>__<id>`) with its definition check (`__wf`: body, `ensures`, termination); self-recursion with `decreases`; applications in checks, `requires`/`ensures`, calls and returns, and loop invariants (framing at entry and back edge, rows in source terms, the guarded value); the exact sum verifies; the tutorial's "The exact sum"; testing moved to the x86-64 box (owner); Silicon's prover cap (question 286); two long tests (question 285); no cut; questions 273–286 |
| M4.5e1e1 Arrays of scalars in structures and static storage | 2026-11-25 | 0063 (0012, 0024, 0028, 0041, 0043, 0044, 0059, 0060, 0061, 0062 amended) | global and `static` arrays of scalars (initial values by linkage, `owns(g)` as a whole-array range atom, loops, `program_start` row groups), array members in every storage of a structure (`owns(*p)` with array leaves, `owns(p->a)`, overlap by slots), array typedefs and `sizeof` of array types checked as written, C array compound literals, whole-structure copies through a trusted `copy_arr_<t>` and by-value passing up to 7 array elements (question 309); a compound-literal sequencing hole open since M4.5c2a closed (question 308); no cut; questions 301–309 settled with the advisor, 304 open |
| M4.5e1e2 Arrays of structures and arrays of arrays | 2026-11-25/12-02 | 0064 (0012, 0024, 0028, 0037, 0040, 0043, 0044, 0045, 0047, 0052, 0054, 0055, 0058, 0059, 0060, 0061, 0062, 0063 amended) | arrays of structures and arrays of arrays through two dimensions in every storage (automatic locals, parameters with ranges over structures and rows, globals and `static` locals, members, the heap behind a structure), three dimensions for automatic locals and for a parameter that takes matrices; every `restrict` parameter rejected (question 326); the Viper lint's step, its table keyed by structure type, and in Part W the type witness (`// cerastes:struct-types` on each head line, question 405) with `lint_mutate.py` and `lintcmp.py`; six execution sessions and three plannings; the rest of three dimensions and a matrix of structures went to M4.5e4, Part F to M4.5e3, the forms deferred to M4.5e2 that are not pointer arithmetic to M8 (the re-plan of 2026-12-01); questions 310 to 419 and 429 to 443 |

The finished milestones' plans (goals, tasks, acceptance) are in the commit named above. `internal/status.md` has a
row per session with its outcome, each record has the detail, and the approved session plans from M4.5b1a on are in
`.claude/plans/`.

## M4 — The rest of C

**Goal:** every C23 construct that VeriFast verifies in C is verified by cerastes, or deliberately deferred with a
decision record; non-template code, one translation unit. `.c` tests run in both `c23` and `c++20` where the code is
valid in both. Strictly C (owner, 2026-10-20): C++ references, `new`/`delete` and classes are M7.

**Sessions.** Each is sized to one context (question 77) and lands its decision record (invariant 6), must-verify/must-fail pairs
(invariant 2) and its docs (invariant 9), with one audit round per diff (the soundness-auditor: Fable at `xhigh` again from
2026-12-03, owner; Opus at `xhigh` from 2026-12-01; Fable at `xhigh` from 2026-11-25; Opus before) plus a re-audit of blocking fixes and
`check.sh` once, at the end, after the last code change, on the x86-64 box rather than the Mac (owner, 2026-11-09: it
now takes hours; the box is much faster and leaves the Mac free). From M4.5e1e1 (owner, 2026-11-25) every test run is on
the box, a session's plan carries a test budget (each run listed with its reason; a run that is not listed is not
made), and a question goes to the Fable advisor first and to the owner only if it is still open
(`internal/handoff.md` §4 and §8). `internal/handoff.md` holds each session's tasks, agents, acceptance and stop rules.
Finished sessions are in "Done" above; the remaining ones are below (the splits are recorded in the
history of `internal/status.md`).

**The order of what is left** (the re-plan of 2026-12-01, `.claude/plans/m4-replan-order-and-homes.md`; the owner's
answers of that day are handoff §8, question 420). M4.5e1 was planned as five sub-sessions and took ten execution
sessions and eight plannings; no acceptance item, no owed VeriFast port and no later session needs what the five
further sessions of M4.5e1e2's plan would have built. So the critical path runs first (rows 2 to 7) and the breadth
after it (rows 8 and 9, which the owner asked for and M4.8 needs). Estimates are execution sessions of up to twelve
hours, with the likely figure in brackets: this plan family has run 1.5 to 3 times over its estimates. Each of rows
2 to 9 also needs a planning session first.

| # | Session | Needs | Estimate (likely) |
|---|---|---|---|
| 1 | **M4.5e1e2, Part W** (the last session under that name): **done, 2026-12-01/02** ("Done" above) | nothing | about 8 hours (it took 10 h 52 min, the close-out included) |
| 2 | **M4.5e2 Pointer arithmetic and heap arrays** (planned 2026-12-02: `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`; one plan, every session under this name) | nothing (record 0065, filed by its first session) | **5 (6 to 7)**, surveyed at its planning (it was "2 (3 to 4); not surveyed"; the owner, question 446: "One row, consecutive"). Sessions used are reported against 5; at the close of a tenth the owner is asked. **Session 1 done** (2026-12-02/03: Step 0, Parts A and B, Flips P). **Session 2 done** (2026-12-03: Step 0 with spike S52, Part X and Flips X; Part C, which the plan expected in it, moved whole to session 3 by the split rule). **Session 3 done, Part C NOT COMMITTED** (2026-12-03/04: all of Part C built, proved against the base and audited in three rounds and three re-reads; its commit and the full check wait on the three lint patch pairs of question 532 (the Viper lint's reserved rules and a range at an offset: the owner answered "Admit" at the close; not yet applied or audited) and on one open finding of the last re-read, record 0065 item 10; the tree is the local ref `refs/tmp/e2-wt09`): **3 of 5 used**, about one session behind |
| 3 | **M4.5f1 Predicates** | done sessions only | 1 (2) |
| 4 | **M4.5f2 Recursive predicates** | M4.5f1 | 1 (2) |
| 5 | **M4.5f3 Lemmas and ghost sequences** | M4.5f2 | 1 (2) |
| 6 | **M4.6 Chars and strings** | M4.5e2, M4.5f3 | 1 (2) |
| 7 | **M4.7 Function pointers** | done sessions only | 1 |
| 8 | **M4.5e3 Quantifiers over structure members** (was Part F) | M4.5e1e2 | 2 (3) |
| 9 | **M4.5e4 Array shapes** (was Parts G and M) | M4.5e1e2 | 3 (4 to 6) |
| 10 | **S10 Security evaluation** | rows 1 to 9 | 1 |
| 11 | **M4.8 C parity close-out** | rows 1 to 10, M4.5e1f, S9 | 1 (2) |

Any time, blocking nothing: M4.5e1f (before M4.6 if a port meets question 238), S9 (after Part W), the vlibc session
below, the EDG box session and the claims audit (`internal/handoff.md` §4).

| Session | Scope | Needs |
|---|---|---|
| **M4.5 Pointers** (sessions b1–f3, below) | the memory model for C (records 0028–0030) | M4.5a, S5 (done) |
| **M4.6 Chars and strings** | string literals as read-only arrays, `char` buffers, vlibc's `<string.h>` (contracts on `strlen`/`memcpy`/`memcmp`/`strcmp`, and their verified implementations `vlibc_strlen`, `vlibc_memcpy`, `vlibc_memcmp`, `vlibc_strcmp`, record 0048; the rule that verifies vlibc's own `src/`, 0048 item 5), `main(argc, argv)`; what a library declaration with `restrict` parameters (`memcpy`) needs, since M4.5e1e2 rejects every `restrict` parameter (question 332); `const` objects as cells held below `write` after their initializer, lifting record 0040 item 2's contract rules across `const` (owner, 2026-10-30, handoff question 78); a `char` buffer on the heap (`malloc(n)` and `calloc(n, 1)` for a character type, which M4.5e2 leaves rejected: its plan, record 0065 item 1) | M4.5e2, M4.5f3 |
| **M4.7 Function pointers** | contracts on function types, calls through pointers ("the pointer satisfies the type") | M4.5b1b |
| **S10 Security evaluation** (owner, 2026-11-27, M4's acceptance below; a session of its own by the re-plan of 2026-12-01, handoff question 426) | a Claude Mythos 5.2 agent evaluates the whole application, the analysis of pointers and memory management first; its findings are fixed in M4.8, or in a session of their own if they do not fit there | every session of M4 before M4.8 |
| **M4.8 C parity close-out** | the VeriFast C differential set, the M4 mutation run, the Memory and ownership page complete, M4's acceptance, the deferred list for M8; the cost of aliasing `reads`/`live` parameters (handoff question 66: fixed here), with the false alarm of written atoms on moved pointers (question 79) and the cost of two written `owns_block` sites through loads (question 189); what M4.5d2b2c's long-running tier could not carry (question 196), the `static` cache's cover (with question 194), automatic closure sites for borrowed structures in loops (question 201); M4.5d2b2c's pinned loop false alarms (questions 212, 215, 216) and question 196's two programs, past 1800 s; M4.5d2b2d's older exit 3 (a permission atom read through a block site's cell before the block's own rows, question 222) and its pinned loop false alarms (record 0058 item 4, "Limits"); `forall` outside a positive position, which M4.5e1c leaves rejected and M4.8 must handle (owner, 2026-11-23, question 249): a nested `forall`, `!forall` and `exists`, and a `forall` as an operand of `==` or arithmetic, in a `?:` condition, in an atom's guard, in a measure, under `old` or in a `do … while (0)` invariant, on the left of `||` (question 255), and in a loop invariant or a `check` under `||` or in a `?:` arm (question 262) (record 0061 item 1); a by-value structure above a stated number of cells rejected with a diagnostic at its C line (question 393: about 4,095 scalar members crash `cerastes verify` today, fail closed without a diagnostic); the internal error of a `must_init` filler whose invariant applies a function over the range still being filled (question 287: exit 3 today, fail closed; moved here from M4.5e2 by the re-plan of 2026-12-01); from M4.5e2's plan (record 0065 item 1; the owner, 2026-12-02, question 466): two range atoms, or a range atom and a cell atom, on one parameter (so `owns(a[i]) && owns(a[j])` and a range split in two; record 0060 item 1), heap arrays of structures with an array, `owning` or marked member, arrays of owning pointers with `owns_block` of an element's value, and a range atom written in a loop invariant if that plan's spike S52 (c) leaves it rejected; from M4.5e2's first session (record 0065 items 6 and 18, record 0042 item 8; audit rounds A and B; questions 482, 483): under `--strict-init`, refusing `&q` of a marked local (a marked local stepped or reassigned through an alias is not refused today; strict mode only adds rejections), value rows at an alias store into an owning member or global if the loop probe of question 483 leaves them listed, the internal error after the right error at `return &(p + 3)->x;` and the older `return &p[3].x;` (an `internal` row on the returned pointer's well-formedness: exit 3), and the message `(<pointer>)->k` a macro-written copy source prints (invariant 7, older than M4.5e2); from M4.5e2's second session (record 0065 item 11; audit round X; questions 499 and 500), each an internal error that fails closed: a pointer formed outside the structures a function holds as a LEAF of a structure passed or returned by value (`takes((struct H){&p[n], 0})`: the explicit row of question 343 covers arguments and results of structure-pointer type only; the owner's question 499 may have it built earlier as a flip of its own), the older `gw(&v[c ? 1 : 0])` over a structure with a matrix member (a conditional inside the argument reaches a quantifier's trigger: "'if' cannot be used in patterns"; its cure passes the row's bound local as the call's argument and needs a lint rule for the binding first), and `sinki(&p[n].x)` after its right `out-of-bounds` error (with `return &p[3].x;` above); from M4.5e2's third session (record 0065 item 10; audit rounds C-c to C-f), each OLDER than that session and fail closed: the internal error of a `pure` function whose quantified clause has a read the bound variable does not index, applied to a bare argument in a `check`; the internal error at a CALL of a function whose `requires` applies a `pure` function with a quantified clause to a pointer parameter that no quantifier written in that `requires` subscripts, when the call's argument is not a variable ("the pointer a quantified read subscripts is not a variable"); a loop invariant with two `pure` applications over one local array, and a failing `check` over a `pure` function with a quantified clause, which do not finish within Silicon's 300 s; and whether an ordering statement's "one object" should be the outermost object, not the block (question 529: `check(!(&s.x < &s.y))` verifies today); the fixes of S10's findings | M4.5e2, M4.5f1 to M4.5f3, M4.6, M4.7, M4.5e3, M4.5e4, M4.5e1f, S9, S10 |

**A vlibc session** (owner, 2026-11-09, handoff question 170; any time, it blocks nothing): vlibc's `<stdlib.h>` shim
meets glibc's declarations with an incompatible linkage under libc++ 20 and 18 (record 0053). The session finds the
cause and fixes the shim; the clang-20 CI profiles then drop their exclusion.

**M4.5 Pointers** (one 4.x for pointers, owner, 2026-10-20; the C parts of the former memory-model milestone). M4.5a
designed it (records 0028 memory model, 0029 ownership annotations and C spec functions, 0030 vlibc);
`internal/handoff.md` §4.2 has each remaining session's plan and the VeriFast ports it takes. The owner split it
session by session, as each planning's survey measured the work. How M4.5e1 went from five planned sub-sessions to
ten sessions is this paragraph as it stood before the re-plan (`git show 840576e6:plan.md`) and the history of
`internal/status.md`. **What is live:** M4.5e1e2 (record 0064) has built arrays of structures and arrays of arrays
through two dimensions in every storage, three dimensions for automatic locals and for a parameter that takes
matrices, and the lint step; every `restrict` parameter is rejected (question 326; a model of it is an M8 entry).
**Its last session, Part W, is done** (2026-12-01/02: the type witness of question 405 and the lint's mutation
tools; `.claude/plans/m4-5e1e2f-arrays-of-structures.md` as amended on 2026-12-01; record 0064 item 17), so M4.5e1e2
is in "Done". **M4.5e2 is planned** (2026-12-02: `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`, one plan
for five sessions expected, the owner's answer to question 446; its first session filed record 0065 from the
plan's section 7, question 444, and built Parts A and B: pointer arithmetic in code and pointer updates, 2026-12-02/03; its second session ran spike S52 and built Part X, the explicit `permission` row for a structure-pointer argument and result, 2026-12-03; its third session built Part C, pointer arithmetic in annotations, 2026-12-03/04, and left it uncommitted: `internal/handoff.md` §1 says what its commit waits on; Part D is next after it). What M4.5e1e2's plan also held moved by the
re-plan of 2026-12-01 (the owner's three answers, handoff question 420): Part F (record 0064 item 14) is M4.5e3,
and Parts G and M (item 13's unbuilt parts and question 363) are M4.5e4, both after the critical path and before
M4.8; the forms deferred to M4.5e2 that are not pointer arithmetic are M8 entries unless a port, vlibc or M4's
acceptance needs one (the table below the rows). No shape is added and the lowering is not refactored before the
critical path is done: M4.5e4's planning decides, with a measurement, between one more leaf type per shape and
building the new shapes on `vir::LeafPath` (question 421; `internal/pending/m4-replan/b-per-shape-code.md`).
Question 238 is a false alarm, not unsoundness, and is fixed in e1f with question 242's row order (S45 (r):
Silicon takes the form). The ensemble (the owner, 2026-12-01): a fourth Sonnet agent holds the lint (question 407); the orchestrator is
Opus at `xhigh` (the owner, 2026-12-04: Fable's weekly use ran ahead of all models', 48% against 35%; it was Fable
at `high` from 2026-12-03) and the soundness-auditor Fable at `xhigh` (the owner, 2026-12-03; both were Opus at `xhigh`
from 2026-12-01).
vlibc's and vlibm's implementations are named `vlibc_<name>` and `vlibm_<name>`, declared beside the standard names with
the same contracts; neither library replaces a standard name (owner, 2026-11-04, question 128, record 0048).

| Session | Scope | Needs |
|---|---|---|
| **M4.5e2 Pointer arithmetic and heap arrays** (planned 2026-12-02: `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`, one plan for every session; record 0065, filed by its first session from the plan's section 7, the owner's answer to question 444; **A and B built in session 1** (2026-12-02/03), **X in session 2** (2026-12-03: the uniform row, Flips X), **C built in session 3 and not yet committed** (2026-12-03/04); the core semantics are record 0028 items 2, 3 and 6) | in this order, pointer arithmetic first (the owner, question 446): **A** `p + i`, `p - i`, `*(p ± i)`, `p - q` and the ordering comparisons within one object under `pointer-comparison` (a plain `*p` one past the end stays `permission`, question 447); **B** `p++`, `p += i` and their kin on pointer locals, parameters and cells; **X** question 343's explicit `permission` row (uniform, a narrow form as the fallback: question 448); **C** pointer arithmetic, differences and ordering in annotations (an ordering there is a statement, "one object and ordered"), a range atom based at `p + k`, an atom on one element as the range of one (question 236), the `forall` and pure-application bases `&a[1]` and `p + 1`; **D** a loop in a function that assigns its range parameter (question 237; question 467), walking pointers, `cerastes_old` in loop invariants (question 260), a range atom written in an invariant, the tutorial's sections and the array insertion sort; **E** an address with an offset as a global initializer; **H1** `malloc(n * sizeof(T))`, `calloc(n, sizeof(T))` with the quantified zero line (question 354), `free` of an array block, loops over one, the `offset_of == 0` backstops re-argued (an owner never holds an interior pointer), the C test of `free(p + 1)`; **H2** heap arrays of structures with scalar and pointer members; **H3** `owns_block(p, n)` and `owning(n)` on functions, locals, globals and members; **H4** `realloc` (question 120), `free_sized`, `aligned_alloc` and `free_aligned_sized` with a ghost alignment fact (the owner, question 449: "All four now"), in vlibc and in cerastes. **Left rejected, each with its home** (the plan's section 7 item 1; the owner, question 466): two atoms on one parameter (M4.8); element atoms and ranges on a global, member, loaded or result base, an atom on a member of an element, an `owning(n)` count that is not a constant or a parameter (M8); pointer arithmetic in a `pure` body (M4.5f1: the owner, 2026-12-02, question 451); a `char` buffer on the heap (M4.6); heap arrays of structures with array, owning or marked members (M4.8). **No seam** (the owner, 2026-12-01, question 427, and 2026-12-02, question 446): one row, every session "session `<k>` of the same plan" under this name; there is no "M4.5e2b" and no "M4.5e5" | M4.5e1a, M4.5e1b, M4.5d2a |
| **M4.5f1 Predicates** | predicate bodies encoded (0011 item 4 lifted), `fold`/`unfold`, non-recursive predicates, pure functions over predicates; whether pointer arithmetic, a pointer difference or an ordering comparison may appear inside a `pure` function's body, which M4.5e2 leaves rejected (one Viper function serves code and annotations, and an ordering comparison means "one object and ordered" only in an annotation: record 0065 items 1 and 7; the owner, 2026-12-02, question 451: "Decide in M4.5f1"); the same forms in a `pure` function's own `requires` and `ensures`, which M4.5e2's Part C leaves rejected with them (they are the precondition and postcondition of that one Viper function: record 0065 item 1, question 493); when it lifts `pure` functions over structures, the type witness on Viper `function` heads and the lint's reading of a `function`'s clauses against the structure types' tables (record 0064 item 17, question 430: no C program reaches such a function today, and the lint reads no table inside one) | M4.5c2b, M4.5d2b2b, M4.5e1d |
| **M4.5f2 Recursive predicates** | recursive predicates; a linked list (push, pop, length); recursive owning fields | M4.5f1 |
| **M4.5f3 Lemmas and ghost sequences** | lemma functions and ghost sequences for content specifications (M4.6's string contracts); its record decides whether all of it is in M4; array values as ghost sequences (a structure holding more than 7 array elements passed by value: questions 295 and 309) | M4.5f2 |
| **M4.5e3 Quantifiers over structure members** (was Part F of M4.5e1e2; the owner, 2026-12-01: after the critical path, first of the breadth sessions; M4.8 needs it) | record 0064 item 14 as written (the owner, question 412): `forall` and `pure` applications over members of the indexed element, in contracts (F1a) and in loop invariants and checks (F1b), an array member of scalars as the pointer argument (F2) and a named global array in a contract (F3), after spike S50. Its site list, its eight traps and its tables are sections 5.4 and 8 of `.claude/plans/m4-5e1e2f-arrays-of-structures.md`, read at the tree of 2026-12-01 and re-surveyed at its own planning | M4.5e1e2 |
| **M4.5e4 Array shapes** (was Parts G and M of M4.5e1e2; the owner, 2026-12-01: after the critical path; M4.8 needs it) | the rest of three dimensions (a range over structures with a matrix member, globals and `static` locals, members: record 0064 item 13) with question 397's measurement of a guarded range atom at three dimensions; a matrix of structures (`struct P m[2][2]`, question 363) as an automatic local, a row parameter with ranges over rows, in static storage and as a member, after probe P85 and spike S49 (sections 5.2, 5.3 and 8 of `.claude/plans/m4-5e1e2f-arrays-of-structures.md`, re-surveyed at its own planning). That planning decides, with a measurement, between one more leaf type and building the new shapes on `vir::LeafPath` beside the existing code (question 421) | M4.5e1e2 |
| **M4.5e1f Range call rows** | the minimum read amount over a range at a call (question 238: a false alarm today, fail closed; the fix is the encoder's first tagged `inhale`, which e1c's spike S45 (r) showed the pinned Silicon takes) and `owns_range`'s row order D (question 242); one set of Viper flips over e1b's range calls; a short session, any time after e1c; the false alarm at a call whose callee keeps `owns(*a)` and returns `owns(*r)` (question 394: the amount a call lends on a block's liveness cell) | M4.5e1c (its spike) |
| **S9 The Viper lint: tightening, and question 357's amount** (owner, 2026-12-01, questions 408 and 409) | lint only, no `src/`: the three older weaknesses at guard and amount sites (a guard that holds no permission before a loop conjunct, a heap-free amount on a marked `assert` row, a pair of permission rows that gives one field twice: audit L3 of M4.5e1e2's fourth continuation session, finding 7); the regrouping weakness still open at `alloc_struct_*` and `copy_arr_*`; the partner-sum amount of question 357 admitted with refusing twins and an audit read, and the two tests under `internal/pending/m4.5e1e2c/` restored; each rule proved with the mutation battery Part W of M4.5e1e2 promotes (`scripts/lint_mutate.py`); **from Part W** (record 0064 item 17, "What it does not do"; by default until the owner answers handoff questions 438 to 442, each a lint admission equal to the lint before Part W and pinned as a test): first, a structure global's group in `program_start` restated consistently, compared with its type's table (439); rows over a bound local in the pointer form and marked rows, tied to a count (438); a dropped entry beside a row or matrix allocation of scalars at the same member key (440); question 441's residue (the member path in question 380's key, renames between tables that do not collide, a bound local through a copy of a copy, a ghost row in a `__wf` method, an entry on a ghost formal); the verified shapes whose Viper the lint refuses (442); the text and the twin audit round LW3 asked for (handoff §4); **from M4.5e2's first session** (record 0065 items 2 and 25, questions 480 and 483; audit rounds A2 and B): a correct structure copy through a pointer local whose value was formed by subtraction (`struct Q *r = p - 1; struct Q t = *r;`, and the older `r = &p[-1]`), or through a comma (`*((void)0, p - 1)`, C23), when the structure has an array member, whose Viper the lint refuses (the slot-root reader admits no `- k` offset and no nested `loc` base; with 442), and the same copy through `?:` (`*(c ? p - 1 : &v[0])`), which verifies and lints clean only because the copy's base local is opaque to the lint (question 484; pinned by `tests/memory/ptr_arith_copy_cond.c`); a file that declares an `int` array global and a structure global with an array member, refused whatever its code (no type witness entry names the array global's rows; with 439); and the lint not noticing a dropped check row of pointer arithmetic (the lint-owner's offered body rule for `p - q` and the steps; pinned as `test_listed_admission_*`); **from M4.5e2's second session** (record 0065 item 11; `PartXRowTests`; the lint-owner's report 5 of that session, `internal/pending/m4.5e2/s2/`): no rule reads the explicit row of question 343 where it has no quantifier, nor the binding (`b__<n>`) a quantified one is written over (a dropped, weakened or moved row, a row over another local and a dropped or re-assigned binding lint clean; harmless while Silicon's own check of the callee's precondition asserts the same formula and nothing but the row reads the local; pinned as `test_listed_admission_*`), and, measured by mutating real emitted text of range and quantifier programs, the lint does not refuse a dropped shape or bound line, a trusted `ensures` whose count grants more than its `requires` took, the tie between a quantifier's two read classes set to `true`, changed bounds of a marked row or a loop conjunct, or a changed offset of a call's bound base (none is emitted by the lowering; each is a backstop the lint does not give); **from M4.5e2's third session** (the lint-owner's reports 2 to 9 of that session, `internal/pending/m4.5e2/s3/`; each pinned as `test_listed_admission_*` or listed there): what the new rules for a range at an offset leave unread (the guards of a partner pair; a partnerless `ensures` group; a dropped marked row of a call, the count of a separation's ends, a second assignment of the bound base or count; a dropped row of a loop body and the `0 <= K` conjunct of a body's shape row; the tie's own constant of a quantifier's second read class, which only Silicon catches; where a ghost tie's slot is read); OLDER than that session: the zero-form amount rule accepts the liveness term of another variable; the application-guard rule refuses the Viper of a `pure` function with a quantified clause applied in a loop invariant over a LOCAL array, which verifies (no test can have the form today); the lint's "rows not read" count. With these it has taken in more than ten forms, so it is planned again before it runs ("Against depth", rule 2) | M4.5e1e2's Part W (its tools; the re-plan of 2026-12-01) |

**Where each form deferred to M4.5e2 lives now** (the re-plan of 2026-12-01; the owner: "M8 unless needed"). "Rows"
are `expect:` rows in pins that name M4.5e2 (306 in 88 files; counted by a survey, `internal/pending/m4-replan/
c-m4-5e2-inventory.md` has the files and the `src/` lines). Every form is fail closed today except the three
marked. "M8" is an M8 entry now; a planning pulls a form back into M4 only when a port, vlibc or M4's acceptance
needs it. A diagnostic or a pin comment that still says "M4.5e2" for a form this table sends elsewhere is stale
by this table, and the session that next touches it re-points it (question 423).

| Theme | Forms | Rows | Home | Reason |
|---|---|---|---|---|
| **(a) Pointer arithmetic proper**: `p + i`, `p - i`, `p - q`, `<` on pointers, `p++` and `p += i` (rejected today with texts that name no session), an address with an offset as a global initializer, a bounds row for `*p` one past the end (question 229), the C test for `free(p + 1)` | 7 | 9 | **M4.5e2** | the row's subject; M4.6 needs it |
| **(b) Heap arrays**: `malloc(n * sizeof(T))`, `calloc(n, sizeof(T))` with the quantified zero line (question 354), `realloc` (question 120), contracts for vlibc's sized and aligned forms, `owning(n)` beyond parameters, `owns_block` of an element | 7 | 12 | **M4.5e2** | basic C that VeriFast verifies; vlibc's `realloc` and the four functions it declares without a contract (record 0050 item 6; `calloc` already has its contract) |
| **(c) Atoms, pointer-shaped**: an atom on one element (`owns(p[i])`, question 236), an element's address in a contract (`&p[e]`, `p + i`), a range atom written in a loop invariant with the loop that assigns its range parameter (question 237, **a false alarm today**), the explicit permission row for `&p[n]` passed on or returned (question 343, **an internal error today**) | 4 | about 9 | **M4.5e2** | a pointer that moves cannot be specified without an atom at an offset. As planned (2026-12-02, question 466): on a pointer parameter's base, one range or element atom per parameter; other bases follow "(c) the rest", and two atoms on one parameter are M4.8's |
| **(c) Atoms, the rest**: a range whose base is `result`, a global, a member or a loaded pointer; a count or a guard that reads memory; a partnerless or re-counted `ensures` range; written `reads` atoms and memory-reading guards on written atoms (question 355); a place through a pointer read from an element | 10 | about 14 | **M8** | no port uses one. The one candidate need, a range based at `result` for a vlibc function that returns an allocated array, was searched for at M4.5e2's planning (2026-12-02): vlibc declares no such function beside its allocators, whose results are typed views, so the form stays here; an allocated array is returned through `owning(n)` on the function (M4.5e2's Part H3) |
| **(d) Quantifiers, pointer-shaped**: `cerastes_old` in loop invariants (question 260: designed in record 0061 item 12, with fixtures); the base forms `&a[1]` and `p + 1` | 2 | about 9 | **M4.5e2** | the insertion sort port and the tutorial's in-place loop need the first; the second is pointer arithmetic |
| **(d) Quantifiers, of Part F's family**: under a binder a second index, a row, a member array of structures as the argument; a global or a member named inside the quantifier's function | 2 | few | **M8** | the owner declined them for Part F (question 412); no port uses a quantifier |
| **(d) Quantifiers, the rest**: index forms other than `i ± c`; memory-reading arguments; the multi-class forms (questions 253, 255, 261); question 259's narrowings; a `forall` naming a function with a contract, calls under a binder (questions 265, 266); `old` of an application; applications in guards, counts and indexes | 15 | about 38 | **M8** | no port uses a quantifier; the acceptance list's sum and max are built |
| **(d) Question 287**: a `must_init` filler whose invariant applies a function over the unfilled part (**an internal error today**) | 1 | 0 | **M4.8** | M4.8 takes the internal errors |
| **(e) Array shapes**: question 348's positions for a structure whose array member holds structures or arrays (143 rows); an element structure holding a structure with an array member (382; 31 rows); an atom under a guard on a structure with a matrix member (384; 34 rows); 383, 377, 381 with 346, 396 with 410, 419 | 9 | 215 | **M8** | no port declares an array of structures or a multi-dimensional array |
| **(e) Question 397**: a guarded range atom at three dimensions | 1 | 2 | **M4.5e4** | its measurement is already in Part G1's approved table |
| **(f) Obligations**: the `offset_of == 0` backstops re-argued (with heap arrays); the insertion sort port; the tutorial's pointer-arithmetic section | 3 | none | **M4.5e2** | they are the row's own |

**Reference: VerCors** (owner, 2026-10-20). VerCors (University of Twente) verifies C through Viper, and its pointer
encoding is the reference for M4.5 (summary in `internal/handoff.md`). Ideas only: VerCors is MPL-2.0 and its
pointer prelude rests on axioms; cerastes copies no files, and any axiom it adopts gets its own decision record and
lint tag (invariant 4).

**Reference: BRiCk** https://github.com/SkylabsAI/BRiCk. This can be used more directly since it has a compatible liscense.
It contains formalizations of parts of C++ in ROCq which we can then translate into cerastes for our useage.

**Deferred beyond M4** (entries of M8's inventory, each with its reason): unions (effective types), floating point
(with vlibm's `<math.h>`: `vlibm_<name>` implementations, record 0048), `volatile`/`_Atomic`/`_BitInt`/vector types,
variadic functions and `printf`, several translation units (the contract manifest, M6), concurrency; and, by the re-plan of 2026-12-01, the forms deferred to M4.5e2 that are not pointer arithmetic (the table above; M8's entry "The tail of M4.5e2").

**Docs:** each session extends "Verifying a program", "Annotations" and "Error messages" (one section per new error
category); from M4.5, a "Memory and ownership" page: `owns`/`reads`/`old` in C, structs, `malloc`/`free`, arrays and
`owns_range`, `forall`, predicates and pure functions, `fold`/`unfold`, and the rejected constructs. The tutorial gains a
chapter in the session that completes its concept (record 0049 item 4): arrays and quantifiers in M4.5e1c, extended by
the exact sum in M4.5e1d and by pointer arithmetic in M4.5e2, predicates and a linked list in M4.5f2, strings in M4.6,
function pointers in M4.7.

**Acceptance (checked in M4.8):** 

pass/fail pairs for every construct, including swap, a struct field update, a
linked list (push/pop/length with a recursive predicate), array sum/max with a quantifier (the exact sum, by a
recursive `pure` function: question 227), and an aliasing trap that must fail; the ported VeriFast C examples and
their outcomes in `internal/differential.md`; the mutation run over the M4 tests with zero unexplained survivors;
lint clean; every error category documented with a must-fail example; self-framing diagnostics in source terms (for
example "reads `c->val` without owning it"). We will also perform security evaluations using a Claude Mythos 5.2 agent since this is a security critical application. We must ensure that any analysis of pointers must be correct so that we do not introduce any vulnerabilities with memory management. Once we have completed the security evaluation of the entire application, and any bugfixes as required, we will be able to accept this work.

The security evaluation is session S10 in the order above (the re-plan of 2026-12-01, handoff question 426); M4.8 takes its fixes.

---

## Before M5: M5.0 Type traits (owner, 2026-10-26)

**Goal:** what cerastes cannot read in C++ constant expressions before generic templates and concepts depend on it.
M4.4b2 skips a static assertion whose condition calls a function (a `constexpr` one included), uses a type trait
(`std::is_integral_v<T>`, `__is_integral(T)`, `std::is_same_v`), names `std::numeric_limits<T>` or another entity of
a system header (old handoff §11 question 39: "Skip it for now, but we need to address type traits before we get into
concepts. Add before M5."). This session decides how such conditions are encoded or checked, so that M5's integral
`T` and M6's requirement contracts rest on a known reading of type traits. One session, after M4.8 and before
M5a; its scope is planned at its own planning (handoff §4.4).

Also before M5 (owner, 2026-10-27, handoff §8 question 11): `mutate.py`'s classifier learns to read local declarations
(typed locals), with its own audit, in M5.0 or a session of its own (handoff §4.4).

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

**Sessions** (owner, 2026-10-20; designed in the M4.1 session, details in `internal/handoff.md`). The critical path
is M5a → M5c → M5d → M5e → M5f → M5g; M5b needs the box and can run any time before M5g, best just before it.

| Session | Scope |
|---|---|
| **M5a Eligibility** | the fail-closed checker on prototype IL; a verdict per template (eligible; each parameter opaque or integral; the first offending construct); a `cerastes-fe` listing (`--cerastes_generic`) with golden tests (`// golden-options:`); verification results unchanged |
| **M5b EDG (box)** | fork commits: the first-declaration rule for `predicate`/`pure`; EDG diagnosing the error node series L leaves for a `decltype(p)` lambda parameter; the full box suites before the pin moves |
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
- **Known entries** (recorded as they are decided, so none is lost):
  - **Language modes** (owner, 2026-10-16, M2 handoff question 4). GNU emulation is refused today and will need to be added: it needs EDG work, since `extern "C"` redeclarations in two namespaces escape must-match there. C before C23 is refused by design (C23 is the supported C).
  - **Constructs M3 rejects** (decision 0012 lists them) and **what M4 defers** (M4's "Deferred beyond M4"): each one is an entry, with the milestone expected to lift it.
  - **C23 `constexpr` objects** (owner, 2026-10-22, M4.2b1 handoff question 15): they do not parse in this EDG configuration (P23: warning #77, errors #65/#20), so `case N:` with a C `constexpr` cannot be written; check upstream EDG's C23 status at the next upstream merge.
  - **Modular arithmetic on request** (owner, 2026-10-23, M4.4 planning, old handoff §11 question 13): cerastes has no
    wrapping (M4.4a, record 0022) and no opt-in; a modular result is written as a reduction in a wider type (`%`, or a
    mask from M4.4b1). A VeriFast-style truncating marker is an entry, to revisit with the ports.
  - **`void` `?:` outside statement position** (owner, 2026-10-23, old handoff §11 question 30): M4.4c accepts `c ? v() : w();` as a
    statement; a `void` `?:` as the left operand of a comma whose value is used, and C++'s `return c ? v() : w();` in a
    `void` function, stay rejected (`unsupported_type`).
  - **Enumerations M4.2b2 leaves rejected** (decision 0018): enumerations from system headers, enumerations in blocks, classes and templates, a `bool` underlying type, enumerators outside `int`, ordering comparisons of unscoped enumeration values, compound assignment and `++`/`--` on enumerations, and in C an enumerator list that names an earlier enumerator whose initializer is not of type `int`.
  - **From M4.4c** (record 0025): `(x = f(a), x) + (y = g(b), y)` with locals declared without an initializer
    stays `unsequenced_calls` (owner: the snapshots' `uninitialized` checks stay in the chain); `RED == RED` is
    accepted although clang warns (the front end folds it without an expression); `else ;` and `do ; while (c);`
    are accepted (GCC `-Wextra` only).
  - **Platforms beyond macOS and x86-64 Linux** (owner, 2026-10-27, during M4.5a: "If MSVC is easy add it, if not
    defer"). MSVC is not easy: it needs a second EDG configuration besides 0002's Clang emulation, a Windows bootstrap
    without bash, a driver without `posix_spawn`, Windows builds of the JDK 17 and Z3 pins, and an MSVC `native-ok`
    matrix. arm64 Linux (`ubuntu-26.04-arm`) adds a second set of target facts (plain `char` and `wchar_t` are unsigned
    there). S5 covered `ubuntu-26.04` x86-64 only (record 0031; the owner moved it from 24.04).
  - **The warning sweep (was M4.4e;** owner, 2026-10-27, M4.5a planning: "warnings will impact much more than just
    what we have now"). Every default and `-Wall` warning of clang 21 and GCC 16 that can fire on the language
    cerastes accepts, measured in both modes and rejected like the compilers (one rule per family) or listed; record
    0025 item 6's "still accepted" shapes and handoff §3's M4.4c notes first, and EDG's #550 on a global that only
    contracts read (M4.5b2a; the compilers are silent); its old plan is
    `git show 9017105:internal/handoff.md` §4.2. Its record takes the next free number when it runs.
  - **From M4.5e1a** (record 0059): `int a[static N]` parameters (question 230: C makes a shorter argument undefined,
    and no contract states it); array designators (`{[2] = 5}`, question 234: EDG keeps only the folded index outside
    templates, so lifting them needs an EDG change that keeps the designator's expression); `_Alignof`/`alignof` of an
    expression, accepted for scalars since before e1a although clang warns by default (`-Wgnu-alignof-expression`),
    and rejected for arrays; VLAs, zero-length arrays, flexible array members, pointers to arrays.
  - **From M4.5e1b** (record 0060 items 1 and 15): VLA parameters on every declaration (`int a[n]`, `int a[*]`; question
    241, beside `[static N]`'s question 230); `int a[0]` and `int a[const 3]` parameters are accepted (the compilers are
    silent); a local array shorter than `int a[4]`'s bound passed to it warns at no front-end tier (GCC's C only at
    `-O2`, `-Wstringop-overflow=`) and is accepted; `int a[][3]` is M4.5e1e2's.
  - **A model of `restrict`** (owner, 2026-11-25, question 326). cerastes rejects every `restrict` parameter since
    M4.5e1e2's continuation (record 0064 item 19): the earlier acceptance, "the contract owns the object", enumerated
    the routes by which a function reaches the object under another name, and three audit reads each found a route
    it missed. A model checks C23 6.7.3.1 itself (every access based on the parameter inside its atom, every other
    access outside it), with a soundness argument in `internal/soundness/`. With it: `-Wrestrict` (GCC flags
    `f(a, a)`); `restrict` in the type of a cast or of a compound literal, the one form still accepted (it promises
    nothing by C23 6.7.3.1).
  - **From M4.5e1e2's continuation** (record 0064 items 5 and 16): the lone zero that the IL cannot tell from a
    literal (probe P84 (a): `{(0)}`, `{__extension__ 0}`, designated and nested zeros are accepted although clang
    reports them; question 339); question 322's rule rejects a truth test of an element address that a macro
    writes (`assert(&a[1] != NULL)`) and, in C, `&a[1] == (int *)0`, which no compiler flags (question 342); the
    address tests without an index (`&s.x == NULL`, `if (&x)`) are accepted although the compilers warn.
  - **From M4.5e1e2's plan of 2026-12-01** (question 414): an array compound literal of arrays at any depth
    (`(int[2][3]){…}`, `(int[2][2][2]){…}`): no model exists at two dimensions, and a three-dimensional array works as
    a local, a parameter, in static storage and as a member without one.
  - **`ubuntu-24.04-clang18`** (owner, 2026-11-09, handoff question 169): EDG emulating clang 18 differs on eight
    tests (record 0053 item 11). The CI profile stays at `dispatch` as the record of what that emulation changes, and is
    revisited here.
  - **The tail of M4.5e2** (owner, 2026-12-01, the re-plan of M4, handoff question 420: "M8 unless needed"). The forms that were deferred to M4.5e2 and are not pointer arithmetic: the array-shape positions (questions 348, 382, 383, 384, 377, 381 with 346, 396 with 410, and 419); the quantifier forms beyond record 0061's and M4.5e3's (the index forms other than `i ± c`, memory-reading arguments, the multi-class forms of questions 253, 255 and 261, question 259's narrowings, questions 265 and 266, `old` of an application, applications in guards, counts and indexes, and under a binder a second index, a row or a member array of structures, and a global or a member named inside the quantifier's function); and the atom and range forms that are not pointer-shaped (a range based at `result`, a global, a member or a loaded pointer; a count or a guard that reads memory; a partnerless or re-counted `ensures` range; written `reads` atoms and memory-reading guards on written atoms, question 355; a place through a pointer read from an element). Each is fail closed, rejected with a pin. M4's table "Where each form deferred to M4.5e2 lives now" has their counts and reasons; a planning pulls one back into M4 only when a port, vlibc or M4's acceptance needs it. Their diagnostics name M4.5e2 until a session touches them.
  - **From M4.5e2's plan** (2026-12-02; `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`, section 7 item 1, which becomes record 0065 item 1; the owner, question 466). Rejected by M4.5e2, each fail closed with a pin: an element atom or a range whose base is the result, a global, a member or a loaded pointer, an atom on a member of an element (`owns(p[i].x)`), and a base offset that reads memory; arithmetic or ordering on `void *`, on a function pointer and on a pointer to an array, and `p + i` on a row pointer (all row-pointer arithmetic, question 479); an `owning(n)` count that reads memory or names a local or an assigned parameter, and a count on a member or a global that is not a constant; a non-constant alignment argument of `aligned_alloc`; an annotation that states a block's alignment (so `free_sized` of a block received through a user's `owns_block` is reported); `vlibc_realloc(p, 0)`, which vlibc defines and the shared contract rejects. Listed, not rejected: C++'s `null + 0` if the plan's spike S51 (b) sends it to its fallback (it did, question 481: C++'s `null + 0` and `null - null` are reported until a re-timing on a quiet box admits 0028's conditional value; the owner's 458). **Added by M4.5e2's first session** (record 0065 items 1 to 3 and 6; questions 472, 474, 477 to 480), each rejected at its C line with a pin: a comparison or difference of addresses the front end folds to an integer constant (`&ga[1] < &ga[2]`, `&gs.x < &gs.y`, `&ga[3] - ga`, C's `&a[3] - &a[1]` over a local array, C++'s whole `&g + 1 == &h`); C++'s `&*(p + i)` and `&*p` (the address of anything but a local or a member); all pointer arithmetic on a row pointer (`m + i`, `m - i`, `m++`, `m1 - m2`, an ordering) and `*(m ± i)`; C++'s `bool += p`; a structure copy from a pointer formed by arithmetic (`*(q ± k)`, also when a macro writes it) whose structure has an array leaf. **Added by M4.5e2's second session, before Part C's code** (record 0065 items 1 and 7 to 9; questions 491, 492, 494 and 496), each rejected at its C line with a pin: in a contract, `p ± i` or `&p[e]` as a value over a base that is not a pointer parameter (a global or `static` array, an array member, a row, the result); a range or an element atom based below its pointer (`owns_range(p - k, n)`, `owns(*(p - i))`); `live` of an element or of an offset pointer (`live(p + i)`, `live(&p[i])`, `live(p[i])`); a row-pointer parameter at an offset as an atom's base or a contract value. **Added by M4.5e2's third session, with Part C as built (not yet committed)** (record 0065 items 7 to 10 and their "As built" paragraphs; questions 508 to 512, 515, 530, 531, 536, 541 and 543; audit rounds C-a to C-f), each rejected at its C line with a pin: the offset written first in an atom's base (`owns_range(k + p, n)`); the pair of one range in two spellings (`owns(p[0])` against `owns_range(p, 1)`, whatever the count's type); in a contract's count, offset, index and trailing quantifier argument, and in an index of a `check` or a loop invariant, the new value forms (`p + i`, `&p[e]`, a difference); an ordering or a difference of two addresses of one object at constant offsets in an annotation, in either mode (the front end may fold it to an integer constant), and `check(g + 1 != NULL)`; a pointer difference across qualifiers in a contract (`const int *` minus `int *`); a member read through a pointer at an offset in a contract (`(p + i)->x`: write `p[i].x`); as a quantifier's or a `pure` application's pointer argument: `p - c`, an offset that is not an integer constant (`p + k`: the same fact is stated over a second pointer parameter placed with `q == p + k`), a global or `static` array plus a constant in a contract (it is accepted in a `check` and a loop invariant), and C++'s `&*(p + c)` (C23's front end folds it and accepts it); the application of a `pure` function whose contract holds a `cerastes_forall` to a pointer at an offset, for a parameter its atoms or quantified clauses name (question 543: state it over a second pointer placed with `q == p + 1`); an atom's offset written only with constants whose value the checker does not compute (a shift, a 128-bit operand, an overflowing expression) and, in C++20, any spelling of an enumerator in an atom's offset (question 541; C23 accepts the enumerator); `owning(n)` on a parameter beside a range atom at an offset on it. Listed, not rejected: an offset that is always negative but not a constant (`p + (k - k - 1)`) makes the `requires` unsatisfiable, like `requires(1 <= 0)`; a constant negative offset, operator expressions included, is rejected.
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

**Opening prompt** (paste at the start of each milestone session):

```
Read CLAUDE.md, the "M<k>" section of plan.md, internal/status.md, and all of
internal/decisions/. Use plan mode: propose a task breakdown for M<k>, list the
exact acceptance commands you will run, and name any decision records you
expect to write. Do not modify files until I approve the plan.
```

**The approved plan** (owner, 2026-10-28): its first execution step saves it in the repository as
`.claude/plans/<milestone>-<topic>.md`, the branch name with `.` written as `-` (`m4-5b1b-pointer-params.md`), committed
with the planning commit and named in the status entry and the handoff.

**Against depth** (owner, 2026-12-01, the re-plan of M4: M4.5e1 was planned as five sub-sessions, took ten, and had five more planned before the owner asked whether to re-evaluate):
1. **New names stop at three levels** (`M4.5e2`). A row that needs more sessions runs "session 2 of the same plan" under the same name; it does not get a new letter. Work that is cut from a row gets a flat sibling row or an M8 entry at once, with its reason. Existing names keep their form (M4.5e1f).
2. **A form is deferred only to a row whose scope sentence covers it, or to M8 with a reason.** The deferring session adds it to that row's list in this file. A row that has taken in more than ten forms since it was last planned is planned again before it runs, and that planning may cut it only into flat sibling rows.
3. **An overrun is reported, not discovered.** Each status entry states the sessions used against the sessions planned for its row. At twice the plan, the next step is a question to the owner whether to continue, re-order or cut.
4. **Each part of a plan names what needs it:** an acceptance item, a port, a later session or the owner's word. A part that names none is scheduled after the critical path unless the owner says otherwise.

**Execution sessions** (owner, 2026-11-25): a session that executes an approved plan starts with
`claude --agent orchestrator --model opus --effort xhigh` and the milestone's name (owner, 2026-12-04: the orchestrator
is Opus at `xhigh`, because Fable's weekly use ran ahead of all models'; it was Fable at `high` from 2026-12-03, Opus at
`xhigh` from 2026-12-01 and Fable at `high` from 2026-11-25). `.claude/agents/orchestrator.md` holds what the pasted opening prompts repeated, so a planning writes no opening prompt: the plan itself names
the decision records its orchestrator reads and the section execution starts from. The flags are needed: checked on
2026-11-25, a main session started from the file alone ran at the saved effort level, not the file's; whether a saved
default model also wins over the file's was not checked (the owner's saved default is Opus at `xhigh` since 2026-12-04; it was Fable from 2026-12-01).

**During the session**
- Delegate must-fail twins and mutants to the `test-mutator` subagent.
- Before any commit that touches `src/viper/` or `src/backend/`, run the `soundness-auditor` subagent on the diff.
- If a milestone runs long, split it with a handoff entry rather than carrying a huge context forward.

**Closing prompt:**

```
Run scripts/check.sh. Then update internal/status.md with: what is done, what is
not, surprises, any decision records added, and the exact first step for the
next session. Commit with a message referencing M<k>.
```

---
