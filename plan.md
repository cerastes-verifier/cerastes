# plan.md — C/C++ verifier: EDG front end → Viper (Silicon) → Z3

Working name: **`cerastes`**.

One Claude Code session per milestone, or per sub-milestone when a milestone does not fit in one session: a session is
sized to what fits in one context, under about 12 h unless a reason is given (owner, 2026-10-30, handoff question 77;
it was ≤ 4 h from 2026-10-20): M4.1, M4.5a, M5a, …. Each session starts from `CLAUDE.md`, this file (its own milestone only),
`internal/status.md`, `internal/handoff.md` and the decision records, and ends by leaving the repo green and
`internal/status.md` updated so the next session can start cold.

This file was trimmed to what is live at the end of M4.4c (owner, 2026-10-26), and is reconciled with the handoff at
each session's start. The last was the planning of M4.5e1e2's continuation (2026-11-25, after its first session), and the close of that continuation's first session updated M4.5's paragraph and row (2026-11-26), as did the close of its second session the same day, of its third (2026-11-27) and of its fourth (2026-12-01), and the planning of what is left of M4.5e1e2 (2026-12-01) rewrote them, added S9's row and moved what that plan defers into the rows of M4.5e1f, M4.5e2, M4.8 and M8; M4.5d2b2b's (2026-11-09) cut the Done table to
one line per row, and the rows as they were are `git show 2430529:plan.md`. The plans of the finished milestones,
the superseded text and the appendices are in `git show 1fcc43b:plan.md`. The milestones were renumbered on 2026-10-20
(the rest of C became M4; generic templates M5, concepts M6, C++ memory M7, inventory M8, evaluation M9); history
entries keep the numbers they were written with.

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
    edg/                    # submodule: the owner's fork mborland/compiler, branch cerastes (decision 0009)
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
5. **`third_party/edg` pins the owner's fork** (`mborland/compiler`, branch `cerastes`: upstream `main` plus the cerastes series; decision 0009, owner 2026-10-14, superseding "upstream only"). EDG changes are developed as small commits, each with a test, kept upstreamable, and offered upstream by the owner. Keep the CIR work on its own branch.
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

The finished milestones' plans (goals, tasks, acceptance) are in the commit named above. `internal/status.md` has a
row per session with its outcome, each record has the detail, and the approved session plans from M4.5b1a on are in
`.claude/plans/`.

## M4 — The rest of C

**Goal:** every C23 construct that VeriFast verifies in C is verified by cerastes, or deliberately deferred with a
decision record; non-template code, one translation unit. `.c` tests run in both `c23` and `c++20` where the code is
valid in both. Strictly C (owner, 2026-10-20): C++ references, `new`/`delete` and classes are M7.

**Sessions.** Each is sized to one context (question 77) and lands its decision record (invariant 6), must-verify/must-fail pairs
(invariant 2) and its docs (invariant 9), with one audit round per diff (the soundness-auditor: Opus at `xhigh` again from
2026-12-01, owner; Fable at `xhigh` from 2026-11-25; Opus before) plus a re-audit of blocking fixes and
`check.sh` once, at the end, after the last code change, on the x86-64 box rather than the Mac (owner, 2026-11-09: it
now takes hours; the box is much faster and leaves the Mac free). From M4.5e1e1 (owner, 2026-11-25) every test run is on
the box, a session's plan carries a test budget (each run listed with its reason; a run that is not listed is not
made), and a question goes to the Fable advisor first and to the owner only if it is still open
(`internal/handoff.md` §4 and §8). `internal/handoff.md` holds each session's tasks, agents, acceptance and stop rules.
Finished sessions are in "Done" above; the remaining ones are below (the splits are recorded in the
history of `internal/status.md`).

| Session | Scope | Needs |
|---|---|---|
| **M4.5 Pointers** (sessions b1–f3, below) | the memory model for C (records 0028–0030) | M4.5a, S5 (done) |
| **M4.6 Chars and strings** | string literals as read-only arrays, `char` buffers, vlibc's `<string.h>` (contracts on `strlen`/`memcpy`/`memcmp`/`strcmp`, and their verified implementations `vlibc_strlen`, `vlibc_memcpy`, `vlibc_memcmp`, `vlibc_strcmp`, record 0048; the rule that verifies vlibc's own `src/`, 0048 item 5), `main(argc, argv)`; what a library declaration with `restrict` parameters (`memcpy`) needs, since M4.5e1e2 rejects every `restrict` parameter (question 332); `const` objects as cells held below `write` after their initializer, lifting record 0040 item 2's contract rules across `const` (owner, 2026-10-30, handoff question 78) | M4.5e2, M4.5f3 |
| **M4.7 Function pointers** | contracts on function types, calls through pointers ("the pointer satisfies the type") | M4.5b1b |
| **M4.8 C parity close-out** | the VeriFast C differential set, the M4 mutation run, the Memory and ownership page complete, M4's acceptance, the deferred list for M8; the cost of aliasing `reads`/`live` parameters (handoff question 66: fixed here), with the false alarm of written atoms on moved pointers (question 79) and the cost of two written `owns_block` sites through loads (question 189); what M4.5d2b2c's long-running tier could not carry (question 196), the `static` cache's cover (with question 194), automatic closure sites for borrowed structures in loops (question 201); M4.5d2b2c's pinned loop false alarms (questions 212, 215, 216) and question 196's two programs, past 1800 s; M4.5d2b2d's older exit 3 (a permission atom read through a block site's cell before the block's own rows, question 222) and its pinned loop false alarms (record 0058 item 4, "Limits"); `forall` outside a positive position, which M4.5e1c leaves rejected and M4.8 must handle (owner, 2026-11-23, question 249): a nested `forall`, `!forall` and `exists`, and a `forall` as an operand of `==` or arithmetic, in a `?:` condition, in an atom's guard, in a measure, under `old` or in a `do … while (0)` invariant, on the left of `||` (question 255), and in a loop invariant or a `check` under `||` or in a `?:` arm (question 262) (record 0061 item 1); a by-value structure above a stated number of cells rejected with a diagnostic at its C line (question 393: about 4,095 scalar members crash `cerastes verify` today, fail closed without a diagnostic) | all |

**A vlibc session** (owner, 2026-11-09, handoff question 170; any time, it blocks nothing): vlibc's `<stdlib.h>` shim
meets glibc's declarations with an incompatible linkage under libc++ 20 and 18 (record 0053). The session finds the
cause and fixes the shim; the clang-20 CI profiles then drop their exclusion.

**M4.5 Pointers** (one 4.x for pointers, owner, 2026-10-20; the C parts of the former memory-model milestone). M4.5a
designed it (records 0028 memory model, 0029 ownership annotations and C spec functions, 0030 vlibc);
`internal/handoff.md` §4.2 has each remaining session's plan and the VeriFast ports it takes. The owner split it
session by session, as each planning's survey measured the work (b1c, c, c2, d2, d2b, d2b2, d2b2c:
`internal/status.md`'s history, and `git show 2430529:plan.md` for the wording). M4.5e1 (planned 2026-11-11; plan
`.claude/plans/m4-5e1-arrays.md`) is seven sub-sessions, each a session of its own; e1a, e1b, e1c, e1d and e1e1 are
done (the Done table; the account of their plannings that stood here is `git show 9ab9a1e:plan.md`). What their
plannings decided that still steers the sessions below: atoms on one element, range atoms written in loop
invariants and `cerastes_old` in loop invariants are M4.5e2's (questions 236, 237, 260); question 238 is a false
alarm, not unsoundness, and is fixed in e1f with question 242's row order (S45 (r): Silicon takes the form).
**M4.5e1e was cut in two** (owner, 2026-11-25, question 290): e1e1 is done (the Done table), and **e1e2 is planned
in full** (`.claude/plans/m4-5e1e2-arrays-of-structures.md`, 2026-11-25; record 0064). Its planning sized it at
4,700–8,450 `src/` lines in six parts (e1e1 landed 4,944), so it runs under **the 12-hour rule** (owner, question
310): at each commit the next part starts unless the remaining work would pass twelve hours, and the parts not
begun run in a further session. Nothing is cut to hold a session short. **Its first session (2026-11-25) closed
at split point 1 with Parts A and B**, and its audits found C's `restrict` accepted unsoundly. **The continuation
has a plan of its own** (`.claude/plans/m4-5e1e2b-arrays-of-structures.md`, written the same day at the owner's
request, in place of "no second planning"): the owner had `restrict` rejected altogether (question 326; a model of
it is an M8 entry), and the plan runs that first, then Parts C1 and C2 (the first plan's Part C in two), D, E and
F from record 0064 as revised, under the same 12-hour rule, in two or three more sessions. **The continuation's
first session (2026-11-26) landed Parts R, C1 and C2** (every `restrict` parameter rejected; ranges over
structures in contracts; arrays of structures as globals, `static` locals and members) **and closed at the plan's
split point after Part C2**. **Its second session (2026-11-26) landed Part D** (a structure with an array member
of scalars on the heap, with owners and markers, behind a heap read, in loops and under written `owns` atoms;
`calloc` limited to 24 values for such a structure, question 354; a structure whose array member holds
structures stays rejected at those positions, question 348) **and closed at the split point after it**: Part
D's `src/` came to more than the plan's upper size, and Part E would have ended past fourteen hours. **Its
third session (2026-11-26/27) landed Part E through two dimensions** (arrays of arrays as locals, row
parameters, globals, `static` locals and members; an element structure with an array member of scalars,
`v[i].a[j]`, in every storage; the element copy; structure values that hold a matrix, up to 7 cells; record
0064 item 13 and item 12's depth-2 values) in three commits (the third fixes an internal error found after the second), with six audit
readings, **and closed inside Part
E on the owner's context condition**: three dimensions (`int c[2][3][4]`) were not built. **Its fourth
session (2026-12-01) ran two steps only, by the owner's word: the lint step** (question 369: the Viper lint's
table keyed by structure type, its older rules tightened, a hole of its own making found by an audit round
and closed; record 0064 item 17, "The lint step as built") **and three dimensions for automatic locals and for
a parameter that takes matrices** (`int c[2][3][4]`, `v[i].m[j][l]` over a local array of structures with a
matrix member, `int a[][2][3]` with ranges over matrices, contract reads, loops and two places in one
contract; record 0064 item 13, "Three dimensions"), **and closed inside three dimensions under the twelve-hour
rule** (question 402): a range over structures with a matrix member, three dimensions in static storage and
as members are not begun and are rejected with pins. **The owner asked for a planning session next**
(2026-11-30) for what is left: those three pieces, a matrix of structures (`struct P m[2][2]`, question 363:
the owner wants it built) and Part F with its site lists read afresh. **That planning ran on 2026-12-01 and
its plan is approved** (`.claude/plans/m4-5e1e2f-arrays-of-structures.md`; it replaces the continuation's
plan for everything not yet built): Part W first (the type witness of question 405: a head-line comment in
the emitted Viper that names each structure-pointer formal's, result's and global's type, so that the lint
reads each row group under its own type's table; the owner approved the change of existing Viper text, which
leaves every position map as it is), then Part G (the three unbuilt pieces of three dimensions), Part M (a
matrix of structures in every storage, after an IL probe and a Silicon spike; the owner, question 411) and
Part F (record 0064 item 14 as written; the owner, question 412; its fresh survey sizes it at more than twice
the old estimate). **Five sessions are expected** under the twelve-hour rule. The ensemble changed that day
(the owner): the orchestrator and the soundness-auditor are Opus at `xhigh`, and a fourth Sonnet agent holds
the lint (question 407). Whole structure values at three dimensions stay rejected until M4.5e2 (question
410); the lint's older weaknesses and the amount of question 357 are a lint session of their own, after
M4.5e1e2 (questions 408 and 409; the row below).
vlibc's and vlibm's implementations are named `vlibc_<name>` and `vlibm_<name>`, declared beside the standard names with
the same contracts; neither library replaces a standard name (owner, 2026-11-04, question 128, record 0048).

| Session | Scope | Needs |
|---|---|---|
| **M4.5e1e2 Arrays of structures and arrays of arrays: the rest of three dimensions, a matrix of structures, then Part F** (planned in full for what it covered, `.claude/plans/m4-5e1e2b-arrays-of-structures.md`; **landed so far:** Parts A and B in its first session, 2026-11-25 (leaf paths and the traps closed, automatic local arrays of structures in code, question 304's rejection as the compilers measure it), and **Parts R, C1 and C2 in the continuation's first session, 2026-11-26** (every `restrict` parameter rejected, question 326, with the address tests of question 322 and the lone zero of question 325 where the IL tells it; `owns_range` and `reads_range` over structures with element reads `p[e].x` in contracts; arrays of structures as globals, `static` locals and members of structures, with the contract reads `g[e].x` and `p->v[e].x`; the tutorial section "Arrays in aggregates"), **and Part D in the continuation's second session, 2026-11-26** (what e1e1 left for a structure with an array member of scalars: heap storage with `calloc` up to 24 values, an `owning` or marked member beside one, markers, heap-read contract places, partnerless atoms, loops and written `owns` atoms: questions 292–294, 306, 348, 354); **and Part E through two dimensions in the continuation's third session, 2026-11-26/27** (matrices in every storage, array-of-rows parameters in the three spellings and through a typedef, ranges over rows, `v[i].a[j]` in every storage, the element copy, computed types of arrays of arrays and of structures, structure values that hold a matrix up to 7 cells, the tutorial's matrix example; questions 358–394); **and the lint step with three dimensions for automatic locals and for a parameter that takes matrices in the continuation's fourth session, 2026-12-01** (`int c[2][3][4]`; a local `struct W v[N]` with a matrix member; `int a[][2][3]` with `owns_range`/`reads_range` over matrices, contract reads, loops, two places in one contract; questions 395–404); **what is left was planned on 2026-12-01** (`.claude/plans/m4-5e1e2f-arrays-of-structures.md`, approved; five sessions expected, started with `claude --agent orchestrator --model opus --effort xhigh`)) | from the plan of 2026-12-01, in this order: **Part W**, the type witness in the emitted Viper and the lint's mutation battery as a committed tool (question 405); **Part G**, the rest of three dimensions: G1 a range over structures with a matrix member, G2 globals and `static` locals, G3 members (record 0064 item 13); **Part M**, a matrix of structures (`struct P m[2][2]`, question 363) as an automatic local, a row parameter with ranges over rows, in static storage and as a member, after probe P85 and spike S49; **Part F**, `forall` and `pure` applications over members of the indexed element (F1a in contracts, F1b in loop invariants and checks), an array member of scalars as the pointer argument (F2) and a named global array in a contract (F3), after spike S50 (record 0064 item 14 as written) | M4.5e1e1 |
| **M4.5e1f Range call rows** | the minimum read amount over a range at a call (question 238: a false alarm today, fail closed; the fix is the encoder's first tagged `inhale`, which e1c's spike S45 (r) showed the pinned Silicon takes) and `owns_range`'s row order D (question 242); one set of Viper flips over e1b's range calls; a short session, any time after e1c; the false alarm at a call whose callee keeps `owns(*a)` and returns `owns(*r)` (question 394: the amount a call lends on a block's liveness cell) | M4.5e1c (its spike) |
| **S9 The Viper lint: tightening, and question 357's amount** (owner, 2026-12-01, questions 408 and 409) | lint only, no `src/`: the three older weaknesses at guard and amount sites (a guard that holds no permission before a loop conjunct, a heap-free amount on a marked `assert` row, a pair of permission rows that gives one field twice: audit L3 of M4.5e1e2's fourth continuation session, finding 7); the regrouping weakness still open at `alloc_struct_*` and `copy_arr_*`; the partner-sum amount of question 357 admitted with refusing twins and an audit read, and the two tests under `internal/pending/m4.5e1e2c/` restored; each rule proved with the mutation battery M4.5e1e2 promotes (`scripts/lint_mutate.py`) | M4.5e1e2 |
| **M4.5e2 Pointer arithmetic** | `p + i`, `p - q`, comparisons within one object, `malloc(n * sizeof(T))` and `calloc(n, sizeof(T))` (for a structure `T`: after M4.5e1e2), `realloc` (from M4.5d2a, question 120); from M4.5e1e2's Part E (record 0064 items 2, 7, 10 and 13; questions 377 and 381 to 384, each for the owner's review): an element structure that holds a structure with an array member; a marker over a range of structures with an array member; an atom under a guard on a structure with a matrix member or on a global matrix; a loop invariant that reads `p[e].a[e2]` under a range; `cerastes_old` of a cell of an element's array member in a global array; from M4.5e1e2's plan of 2026-12-01 (questions 410, 412, 417 and 419): whole structure values at three dimensions (`t = v[i];` for an element with a matrix member); a range atom under a guard at three dimensions, unless that plan's measurement admits it; an element of a matrix of structures with an array member (`m[i][j].a[k]`), three dimensions of structures, a matrix of structures inside an element of an array, a structure value that holds a matrix of structures; under a binder a second index, a row or a member array of structures as the pointer argument, and a global or a member named inside the quantifier's function; from M4.5e1e2's Part D (record 0064 item 15): heap storage, owners, markers, heap-read places, partnerless and written atoms for a structure whose array member holds structures or arrays (question 348), the quantified zero line of `calloc`'s contract that lifts the limit of 24 values (question 354), written `reads` atoms and memory-reading guards on written atoms in loop invariants; relational comparisons and `p - q` under `pointer-comparison`; `owning(n)` beyond parameters; atoms on one element (`owns(p[i])`), range atoms written in loop invariants (questions 236, 237) and ranges on part of a global array or of an array member; the explicit `permission` row for a structure pointer formed by indexing outside what the function's atoms cover (`&p[n]`, `&p[1]` under `owns(*p)`), which ends in an internal error today when it is passed on or returned (question 343, the owner, 2026-11-26: fail closed, left to this session with the bounds rows of pointers into arrays); from M4.5e1d: the `must_init` filler whose invariant applies a function over the range still being filled (question 287: exit 3 today, fail closed); from M4.5e1c (record 0061): `cerastes_old` in loop invariants (cut 1, question 260, its Part D), the `forall` index and base forms, memory-reading arguments, the multi-class false alarm (question 253), question 255's multi-class guard that reads memory and arithmetic over two classes, question 259's narrowings and question 261's arithmetic over a non-first class's read in loops and checks | M4.5e1a, M4.5e1b, M4.5d2a |
| **M4.5f1 Predicates** | predicate bodies encoded (0011 item 4 lifted), `fold`/`unfold`, non-recursive predicates, pure functions over predicates | M4.5c2b, M4.5d2b2b, M4.5e1d |
| **M4.5f2 Recursive predicates** | recursive predicates; a linked list (push, pop, length); recursive owning fields | M4.5f1 |
| **M4.5f3 Lemmas and ghost sequences** | lemma functions and ghost sequences for content specifications (M4.6's string contracts); its record decides whether all of it is in M4; array values as ghost sequences (a structure holding more than 7 array elements passed by value: questions 295 and 309) | M4.5f2 |

**Reference: VerCors** (owner, 2026-10-20). VerCors (University of Twente) verifies C through Viper, and its pointer
encoding is the reference for M4.5 (summary in `internal/handoff.md`). Ideas only: VerCors is MPL-2.0 and its
pointer prelude rests on axioms; cerastes copies no files, and any axiom it adopts gets its own decision record and
lint tag (invariant 4).

**Deferred beyond M4** (entries of M8's inventory, each with its reason): unions (effective types), floating point
(with vlibm's `<math.h>`: `vlibm_<name>` implementations, record 0048), `volatile`/`_Atomic`/`_BitInt`/vector types,
variadic functions and `printf`, several translation units (the contract manifest, M6), concurrency.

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

**Execution sessions** (owner, 2026-11-25): a session that executes an approved plan starts with
`claude --agent orchestrator --model opus --effort xhigh` and the milestone's name (owner, 2026-12-01: the orchestrator
is Opus at `xhigh`; it was Fable at `high` from 2026-11-25). `.claude/agents/orchestrator.md` holds what the pasted opening prompts repeated, so a planning writes no opening prompt: the plan itself names
the decision records its orchestrator reads and the section execution starts from. The flags are needed: checked on
2026-11-25, a main session started from the file alone ran at the saved effort level, not the file's; whether a saved
default model also wins over the file's was not checked (the owner's saved default is Fable since 2026-12-01).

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
