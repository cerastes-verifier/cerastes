# The Done table in full

From `plan.md` as it stood before the re-plan of 2026-12-04 (`git show 2bd31a32:plan.md`), moved verbatim. `plan.md` keeps a short form; the finished milestones' plans are in `.claude/plans/`, their results in `internal/status.md`.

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
| M4.5f1 Predicates | 2026-12-05/06 | 0069, 0067 item 17 (0006, 0011, 0028, 0047, 0062, 0067 amended) | a read predicate exactly `cerastes_owns_block(p)` over its one pointer parameter: instances in a bodied function's `requires` and `ensures` with their rows at calls and returns, `fold`/`unfold` in a function without a loop, the leak row through an instance; getters (`pure` functions over an instance: `pg_` functions with a definition check), the direct form `cerastes_unfolding(P(a), E)` in contracts and `cerastes_old_value`; `<cerastes.h>`'s two macros; the lint's token-level check on Silicon's parser (record 0067 item 17) and its predicate and getter rules; the port `cell.c`; the pages; the freeze parked; two execution sessions and one planning (a 5.5-hour OOM outage in session 2); questions 545 to 549 |

The finished milestones' plans (goals, tasks, acceptance) are in the commit named above. `internal/status.md` has a
row per session with its outcome, each record has the detail, and the approved session plans from M4.5b1a on are in
`.claude/plans/`.

## Moved from `plan.md` by the planning of S17 (2026-12-24)

The rows of S11 and S16 in "The order of what is left", and M4.6's scope sentence, verbatim (`git show f0b325fa4b:plan.md` has them in place).

| # | Session | Needs | Estimate (likely) |
|---|---|---|---|
| 4 | **S11 The loop place of a pointer into a heap structure's member** | done sessions only | **done** (2026-12-22; the full check of `b9c66632` red only on seven Silicon timeouts under load, which passed when run alone): 1 session of the planned 2, against the 1 (short) of its row; record 0065 item 19 amended (19a to 19c); Commits R, R2, 1, 2 and 2m (`.claude/plans/s11-loop-places.md`); question 763: row 10 |
| 10 | **S16 Three older holes** (questions 727, 763 and 671) | done sessions only | **done** (2026-12-23; its full check red on two Silicon timeouts under load, each passed alone, every other stage green): 2 sessions, the likely figure of its row (`.claude/plans/s16-leak-receiver-lend.md`); records 0054 item 7, 0055 item 3, 0065 item 19d and 0075 item 9 amended; Commits R, 1, 2, 3, 1m, 2m; an older unsound form found and fixed on the way (792); left: `internal/notes/m8.md` and `m4.8.md`, "From S16" |

| Session | Scope |
|---|---|
| **M4.6 Chars and strings** (record 0075, filed by its first session; plan `.claude/plans/m4-6-chars-and-strings.md`) | **done (2026-12-20, eight sessions of the planned eight, likely nine; record 0075 accepted)**: character storage pinned; the string atoms `cerastes_string` and `cerastes_owns_string` over a range whose length the encoder supplies (the owner, 2026-12-14: no wand); string literals and `const` arrays as read-only static storage; vlibc's `<string.h>` (six contracts and their verified `vlibc_` bodies, the byte-range shape for `void *`, `restrict` on trusted library declarations, the rule for vlibc's own sources); heap `char` buffers; `main(argc, argv)` as the entry with its pointer array; the ports `strlen.c`, `memcpy.c`, `memcmp.c`; the tutorial chapter "Strings". Not built, with homes (M8, S15): its plan's §1 |

## Moved from `plan.md` by the planning of M4.6 (2026-12-15)

The rows of "The order of what is left" for the sessions finished since the re-plan of 2026-12-04, and their scope
sentences, verbatim (`git show ba090a85:plan.md` has them in place).

| # | Session | Needs | Estimate (likely) |
|---|---|---|---|
| 1 | **M4.5f2 Recursive predicates** | — | **done** (2026-12-07): 2 sessions of the planned 4 (record 0070 accepted) |
| 2 | **M4.5f4 Recursive owning fields** | M4.5f2 | **done** (2026-12-08): 3 sessions of the planned 3 (record 0071 accepted) |
| 3 | **M4.5f5 Owning trees and mutual cycles** | M4.5f4 | **done** (2026-12-10): 4 sessions of the planned 4 (5), against the 2 (3) of its row (questions 567, 569); record 0073 accepted |
| 4 | **M4.5f3 Lemmas and ghost sequences** | M4.5f2 | **done** (2026-12-15): 6 sessions of the planned 6 (7), against the 1 (2) of its row (questions 571, 573, 574, 577); record 0074 accepted |

| Session | Scope |
|---|---|
| **M4.5e2** (record 0065; record 0067 for the lint) | **done (2026-12-05, five sessions; record 0065 accepted for the items built, M8 for the rest)**: pointer arithmetic in code and in annotations, heap arrays of integers in one function, three sortedness-only sorts (question 462), the Silicon mutation check; the row freeze parked (record 0067 item 14). What went to M8 and the one pinned false alarm: record 0065, `internal/notes/m4.5e2.md`, `internal/notes/m8.md` |
| **M4.5f1 Predicates** (record 0069; plan `.claude/plans/m4-5f1-predicates.md`) | **done (2026-12-06, two sessions; record 0069 accepted)**: a predicate that is `owns_block(p)` over its one pointer parameter, instances in a bodied function's `requires` and `ensures`, `fold`/`unfold` in a function without a loop, the leak check through an instance; getters (`pure` functions over an instance, `cerastes_unfolding`), the direct form in contracts and `cerastes_old_value` (questions 545, 548); the port `cell.c` and the pages; the lint's token-level check (record 0067 item 17; the freeze still parked). To M4.5f2 or M8 with their homes: record 0069's "Not built" list and its As built narrowings (a getter's `ensures`, a getter value that applies a function, a direct form over the result or another parameter); the accepted Silicon warning not widened to getters (traced: it extends; M4.5f2 widens it) |
| **M4.5f2 Recursive predicates** (record 0070; plan `.claude/plans/m4-5f2-recursive-predicates.md`) | **done (2026-12-07, two sessions of the planned four; record 0070 accepted)**: recursive bodies, nullable instances, value clauses and the category `fold`, recursive getters, `fold`/`unfold`, instances, getter applications and `cerastes_old_value` in loops, getter measures, the ports `stack.c`, `sum.c`, `popn.c`, M4's acceptance list test, the tutorial chapter; a predicate loop carries only its instances (beside a cell, a global in `main`, an owner or an atom: M8). To M4.5f3 or M8 with their homes: its plan's §1 |
| **M4.5f4 Recursive owning fields** (record 0071, filed 2026-12-07; plan `.claude/plans/m4-5f4-recursive-owning-fields.md`) | **done (2026-12-08, the three sessions planned; record 0071 accepted)**: Commits T, 1a, 1 (the exhale mode, the list node, its predicate and contracts), 2, 3 (the inserted and written `fold`/`unfold`, loops over the list and their measure), 4 (the consumer stack as a test, the pages, the tutorial section); branch `m4.5f4`. A list node (`struct node { CERASTES_OWNING struct node *next; … }`), the list predicate cerastes writes, `v == NULL \|\| cerastes_owns_block(v)`, the inserted `unfold`, the fold on demand one node deep, the written forms, the list as a loop's measure, a predicate loop beside `requires` block sites, Silicon's `--exhaleMode=2` for Viper files that declare a predicate. To M4.5f5 or M8 with their homes: record 0071's "Not built" and "Listed limits" |
| **M4.5f5 Owning trees and mutual cycles** (record 0073, filed 2026-12-08; plan `.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md`) | **done (2026-12-10, four sessions of the planned four, likely five; record 0073 accepted)**: Commits 1a and 1 (trees as data), 2 (recursion: a function's measure over nodes, the result instance, `f(v->m)` and `v->m = f(...)`), 3 (the loop items D6, D7 and the call row), 4 (mutual cycles, links into another cycle, a link through a holder), 5 (payloads), 6 (the consumers, the pages, the tutorial chapter "A tree that owns its subtrees"), and the owner's items (a void call through a macro; nested loops reading a first node); branch `m4.5f5`. Record 0071's list node generalized to a **node** of any cycle of `owning` members, with an owned payload (one integer or a plain structure). To M4.5f3, M4.6, M4.8 or M8 with their homes: record 0073's "Not built" and "Listed limits", `internal/notes/m4.5f.md` |
| **M4.5f3 Lemmas and ghost sequences** (record 0074, filed 2026-12-10; plan `.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md`) | **done (2026-12-15, six sessions of the planned six, likely seven; record 0074 accepted)**: Commits R, 1a, 1 (sequences), 2 (over predicates), 3 (the ports `reverse.c`, `sum_full.c`), 4 (EDG pinned at the spec-only series' tip `f6ef17b29e`), 5 (ghost locals; the preprocessor channel), 6 (lemmas, `CERASTES_LEMMA`), 7 (the measure's map row), 8 (the pages, the tutorial chapter "What a list holds"), 9 (the C++ class `cerastes::seq<T>`); branch `m4.5f3`. Ghost sequences `cerastes_seq(T)` and `cerastes::seq<T>` through a total `Seq[Int]` prelude; ghost code inside `[[cerastes::ghost(…)]]`. To S14, M4.6, M5b, M8 with their homes: record 0074's "Not built" and listed limits, `internal/notes/m8.md`, `s14.md`, `m4.6.md`, `m5.md` |
| **S11 The loop place of a pointer into a heap structure's member** (record 0065 item 19 amended; plan `.claude/plans/s11-loop-places.md`) | **done (2026-12-22, one session of the planned two)**: the owner's "Fix this before M4.8" (Q1 of M4.5e2 session 5) and answer 751: in a unit that allocates arrays of T, the one-cell place of a pointer local of type `T *` beside its range place (19a: a member of a heap structure or of a parameter's block, an element of an array member, a callee's cell), and a null test on the other root in every block disjointness of a loop's places (19b); the third residual closed by an argument (19c). Left: `internal/notes/m8.md` and `m4.8.md`, "From S11"; question 763 |
| **S16 Three older holes** (records 0054 item 7, 0055 item 3, 0065 item 19d and 0075 item 9 amended; plan `.claude/plans/s16-leak-receiver-lend.md`) | **done (2026-12-23, two sessions of the planned one, likely two)**: the owner's answers of 2026-12-22 to three questions about defects older than the rows that found them. **727** (unsound: a leak was not reported where a function without a body hands back a block beside an `owning` parameter of the same type): the dropped clause is kept in such a contract and proved at the returns of a function with a body, wherever the covering argument does not carry the block itself. **792** (unsound since 2026-11-09, found by the session's audit): a fact of `*r` in the contract of a function without a body, stated about the wrong variable. **763** (a false `permission` in a loop beside a structure pointer that may be null): S11's null test at the receiver disjointness. **671** (a wrong program that ended in the internal check): the user's `permission` in a program with a predicate and under a tested alias. Left: `internal/notes/m8.md` and `m4.8.md`, "From S16"; the merge list for M4.7 in `internal/notes/m4.7.md` |
| **M4.7 Function pointers** (record 0076, filed by its first session; plans `.claude/plans/m4-7-function-pointers.md` and `m4-7-sessions-6-to-8.md`) | **done (2026-12-24, eight sessions: five of the planned nine, likely eleven, and three that the owner added)**: a contract on a function type, written on its typedef (a fork series, a pin move); function pointers in every position (parameters, locals, results, structure members, globals, arrays, `const` tables); calls through pointers checked against the type's contract; the conversion of a function as the proof that it satisfies the type (a verified dispatcher; one trusted method per function type for what the unit did not convert); declared-only functions that take or return function pointers; a predicate instance over a place (`nodes(*n)`, with `&v->m` and `&x` as its argument); the ports `byref.c` (whole) and `functions.c` (without its predicate families); the tutorial chapter "Function pointers". Sessions 6 to 8: arguments beside an instance, a table in a function type, two lists in one contract, a list built in a loop (`push(&head, i)`, also at `*n`), what a predicate says about a callback (`== NULL`, `== f`, a getter that returns it); every stage of the full check in parallel (record 0016 item 16); and the older holes of record 0076 items 8 and 19, each a program that verified and was wrong. Not built, with homes (M8, M6, S15): its record's list |
| **S12 A `return` inside a loop** (record 0038, "Amended by S12"; plan `.claude/plans/s12-return-in-loop.md`) | **done (2026-12-23, the one session planned)**: the owner's row (Q-4 of M4.5f4 session 3; answers 1101 to 1103). A `return` inside a loop keeps its value in place and jumps to a landing after every loop, where its scope exits and end rows stand unchanged, in the state Silicon has joined the frame back into; no loop carries more than before. 113 of 13,122 programs changed their Viper, each by a move a script undoes; three pinned false alarms verify (a list or a `requires` block in the frame of an ordinary and of a predicate loop; the place of a parameter the function assigns). The lint has a rule for landings and refuses the old shape; it reads the scope exits of plain locals there for the first time |
| **S13 Deeper automatic folds** (record 0073, "Amended by S13"; plan `.claude/plans/s13-deeper-folds.md`) | **built (2026-12-24, the one session planned)**: the owner's row of 2026-12-08 (answers 1200 to 1203). Where a list or tree owned through fields is handed over, cerastes closes every node the function opened, the deepest first, as deep as the function can have nodes open; a statement that reads, writes or frees through links opens each node on the way, and a `switch`'s condition opens nodes as an `if`'s does. Folds of a user's predicates stay written (M8). Ten approved flips; its full check is the joint one with M4.7 and S17, owed (question 1213) |
| **S14 Walks that keep their structure** (record 0077; plan `.claude/plans/s14-kept-walks.md`) | **built (2026-12-25, the two sessions planned, likely three)**: the owner's direction of 2026-12-08 (question 571: magic wands by an encoder rule). A loop may walk a list or tree and leave it in place, and the function owns it afterwards: over `owning` members with nothing new to write (Commits 1 and 2: `break`, `return`, writes, tree descents, nested walks, the walking pointer in the condition or the step), over a user's predicate with the clause `CERASTES_KEEPS(when, then)` and `cerastes_whole` (Commits 2b and 3). VeriFast's `push_all.c`, the last port that M4 owed (Commit 4). Beside it question 1208 (Commit Q) and question 1421 (Commit E: a node handed over by its block is opened again before a `return`). One unsound place in the approved rule found before any code (question 1416). Its full check: the joint one with S15's session 1 (`internal/status.md`). To M8: `m8.md`, "From S14 session 1" and "session 2" |
| **M5b's pin move** (records 0006, 0007, 0011, 0017, 0020, 0024, 0074, 0075, 0076 amended; plan `.claude/plans/m5b-pin-move.md`) | **done (2026-12-26, one session of the planned one, likely two; the joint full check with S15's session 2 on `ce3b20c69d`: one run at its time limit, which passed alone, everything else green)**: EDG to the merged fork `9a224d16f2` with a closed list of pragmas and the front end's own events; the mark on the first declaration, question 745's contracts in C; constants checked for what was written, library class sizes and GNU C++'s run-time bounds refused (1607 to 1615; gaps 1616, 1617); vlibc `3d992b4` |
| **S18 A header's contracts, and a link read under a flag** (records 0076 items 25 to 30 and 0073 item 19; plan `.claude/plans/s18-header-contracts-and-guarded-links.md`) | **done (2026-12-27/28, two sessions of the planned two, likely three)**: the owner's answers 842 (b) and 1210 (b). Nothing that a `.c` file writes reaches a header's contract (`61148e34f8`, `3c79f25573`); the condition of a read stands in front of the `unfold` of its chain of links, in functions that write a `fold` or an `unfold` by hand (`6c152508db`). Left: `internal/notes/m8.md`, "From S18 session 1" and "session 2" |
| **M4.5e3 Quantifiers over structure members** (record 0082; plan `.claude/plans/m4-5e3-quantifiers-over-structure-members.md`) | **done (2026-12-26 to 12-28, five sessions of the planned five, likely six)**: the owner's request and his answers 1950 to 1953. The function of a `cerastes_forall` reads members of the indexed element (`!p[i].used \|\| p[i].value >= 0`), in contracts, loop invariants and `check`s, with `cerastes_old` of one in a loop; a global array in a contract and an array in a structure (`t->val`) are its argument, and a `pure` function's; the count is read from memory (`cerastes_forall(nonneg, s->items, s->top)`). Commits 1 to 7 (`fae29c0296` the last), the refusal texts on the branch `m4.5e3-texts`. Not built, with homes (M8): `m8.md`, "From M4.5e3 session 2" to "session 5"; what a later change of a quantifier's code needs: `m4.5e3.md` |
| **M4.5e1f Range call rows** (record 0081; plan `.claude/plans/m4-5e1f-range-call-rows.md`) | **done (2026-12-26 to 12-29, two sessions of the planned two, likely three)**: questions 238 and 242, the owner's 1900 to 1904. After a callee kept part of one element's read share (`requires reads(*x)`, no `reads` in its `ensures`), the function lends, copies and loops over the range at the least share over its slots, which the encoder's first tagged `inhale` defines with a witness (record item 1: it cuts no path); a function that forwards more of a range of structures, rows or matrices than it owns gets one error, not two. Time rules, each measured with wrong programs, keep the old false alarm where a wrong program would be answered late or never (1917, 1919, 1923, 1924). Read-only blocks: a table, nothing built (1925). Commits 1 to 3 (`625f0fa821`, `4f3bfb20ac`, `2c19cc452b`), 4 (`77007a45bb`), 5 (the lint), `7dd7c0c8f2`. Not built, with homes: `m8.md`, `m4.8.md`; what the row taught: `m4.5e1f.md` |
| **S15 `const` objects** (record 0078; plans `.claude/plans/s15-const-objects.md` and `s15-session-6-const-member-arrays.md`) | **done (2026-12-25 to 12-30, seven sessions of the planned five, likely six; the last two on the branch `s15`, their full check owed)**: the owner's answer to question 78, everything the row names (1501, 1504, 1546 (a)). A `const` object is held at half of `write` from the end of its initialization on, so a write to it through whatever pointer is `permission`: locals, scalars, structures, arrays of every element kind, function pointers, with automatic and static storage; the conversions that drop `const`, and contracts across it, are accepted (record 0040 item 2 went); `sizeof("abc")`; a string atom on a result (`strchr`'s contract); the address of a `const` object as a pointer's first value; `const` members of structures (session 5), arrays of such structures (session 6: `cdf5b315d7`, `12e93700af`), and `cerastes_owns(*c)` over such a structure in a loop invariant (session 7: `d8ee4f9172`, `ca145e79c3`); the tutorial chapter "Constant objects". Closed on the way, unsound: a mutable global reached through a `const` pointer cell (Audit P), a contract without a body that says nothing of a `const` member (1547, 1549), an index that the C++ library fixes (1539). Not built, with homes: `m8.md` and `m4.8.md`, "From S15 session 1" to "session 7" |

## Moved by the planning of MA (2026-12-26)

`plan.md` was at its size limit when the assembly lane's section went in, so these went out, verbatim
(`git show 6be6ba957d:plan.md` has them in place).

Rows 1 and 2 of "The order of what is left" (M4), as they stood:

| # | Session | Needs | Estimate (likely) |
|---|---|---|---|
| 1 | **M4.6 Chars and strings** | done sessions only | **done** (2026-12-20; the full check of `1e4a48da` green): 8 sessions of the planned 8 (likely 9; ten accepted, question 627), against the 1 (2) of its row; record 0075 accepted; Commits R and 1 to 10 (`.claude/plans/m4-6-chars-and-strings.md`; each session's result in `internal/status.md`); session 9 (2026-12-20/21): question 663's rule P (`d73ea998`, decision 0037 item 12) and question 668's lend (`3ed5d389`); session 10 (2026-12-21/22): question 667, no configuration macro read in a verified file (`0d353fb0`, decision 0011 item 4; the source scan's reader, question 676); **session 11, the final** (2026-12-22): questions 679 and 683, text that the front end, gcc and clang read or evaluate differently is refused (`3a69b4aa`, `2e0ad030`; decisions 0074 item 18, 0011 item 4); the row is closed |
| 2 | **M4.7 Function pointers** | done sessions only | **done** (2026-12-24; its full check: red on one Silicon time limit under load, that test passes alone, every other result green): 8 sessions: 5 for the planned parts (of the planned 9, likely 11) and the 3 that the owner added (`.claude/plans/m4-7-sessions-6-to-8.md`); record 0076; beside the parts, the older holes found on the way closed (738 and its kind, 824, 828, 832 to 836, 838, 839, 841); left: `internal/notes/m8.md` and `m4.8.md`, "From M4.7 session 6" to "8" |

Rows of the Done table whose lists of amended records were cut (the record numbers stay in `plan.md`):

| Milestone | Dates | Records |
|---|---|---|
| M4.5e1a Arrays inside one function | 2026-11-11 | 0059 (0011, 0012, 0024, 0028, 0032, 0038, 0039, 0042, 0043, 0054 amended) |
| M4.5e1b Ranges in contracts | 2026-11-11/12 | 0060 (0011, 0028, 0029, 0037, 0038, 0039, 0040, 0042, 0059 amended) |
| M4.5e1c Quantifiers | 2026-11-23/24 | 0061 (0006, 0011, 0028, 0029, 0037, 0038, 0041, 0059, 0060 amended) |
| M4.5e1d Pure functions and the exact sum | 2026-11-24/25 | 0062 (0006, 0010, 0011, 0012, 0013, 0024, 0025, 0037, 0041, 0042, 0044, 0061 amended) |
| M4.5e1e1 Arrays of scalars in structures and static storage | 2026-11-25 | 0063 (0012, 0024, 0028, 0041, 0043, 0044, 0059, 0060, 0061, 0062 amended) |
| M4.5e1e2 Arrays of structures and arrays of arrays | 2026-11-25/12-02 | 0064 (0012, 0024, 0028, 0037, 0040, 0043, 0044, 0045, 0047, 0052, 0054, 0055, 0058, 0059, 0060, 0061, 0062, 0063 amended) |
| M4.6 Chars and strings (eleven sessions) | 2026-12-15/22 | 0075 (0011, 0016, 0028, 0037, 0038, 0041, 0046, 0047, 0048, 0059, 0060, 0061, 0063, 0064, 0065, 0067, 0074 amended) |
| M4.5d2v vlibc's allocator | 2026-11-04/05 | 0050 (0047 amended) |
| S8 CI toolchain profiles | 2026-11-06 | 0053 (0001, 0016, 0031 amended) |
| M4.5d2b2d `not_invalidating`, `--strict-owner`, marked fields | 2026-11-10 | 0058 (0029, 0042, 0052, 0054, 0055 amended) |
| M4.5e2 Pointer arithmetic and heap arrays (five sessions) | 2026-12-02/05 | 0065, 0067 (0028, 0039, 0047, 0059, 0060 amended) |
| M4.5f1 Predicates (two sessions) | 2026-12-05/06 | 0069, 0067 item 17 (0006, 0011, 0028, 0047, 0062, 0067 amended) |
| S11 The loop place of a pointer into a heap structure's member, the loop place's guard residuals (one session) | 2026-12-21/22 | 0065 item 19 amended (0047 item 10 pointed) |
| S12 A `return` inside a loop (one session) | 2026-12-23 | 0038 items 3, 7 and 9 amended (0012, 0014, 0015, 0032, 0040, 0047, 0056, 0064, 0071, 0073 pointed) |

Rows 5 and 6 of "The order of what is left" (M4), as they stood:

| # | Session | Needs | Estimate (likely) |
|---|---|---|---|
| 5 | **S12 A `return` inside a loop** | done sessions only | **done** (2026-12-23; its full check, joined with M4.7's: the full check green but for one Silicon time limit under load, which passes alone): 1 session of the planned 1 |
| 6 | **S13 Deeper automatic folds** | done sessions only | **done** (2026-12-24; its full check, the joint one with M4.7 and S17: `8680fa92`, green): 1 session of the planned 1; one Fable read of its diff is owed before row 9 (`m4.8.md`) |

## Moved from `plan.md` by the planning of S15's session 6 (2026-12-29)

Word for word, to bring `plan.md` to its budget of about 45 KB (it had 51 KB).

**The section "Done" (the finished milestones in short), as it stood:**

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

**Rows 11 to 13 of M4 and M5b "keep what was written", as they stood:**

**Row 11, M5b's pin move** (the owner, question 1001): **done** (2026-12-26, `.claude/plans/m5b-pin-move.md`): 1 session of the planned 1 (likely 2); EDG `9a224d16f2`, vlibc `3d992b4`; Commits R, 1 to 4 (`9e83b3fe0d`, `5408be799f`, `9ee8ac2ba2`, `53dd9983f8`);
older wrong verifications closed on the way (questions 1607 to 1615), two gaps stated (1616, 1617). **Done when the joint full check with S15's session 2 is green.** Rows 3 and 9 needed it.

**Row 12, S17 Contracts that also run** (the owner, 2026-12-24): **done** (2026-12-24; its full check, joined with M4.7's and S13's: `8680fa92`, green): 1 session of the planned 1; record 0008, "Amended by S17".

**Row 13, S18** (the owner, 2026-12-25, questions 842 (b) and 1210 (b)): **done** (2026-12-27/28, `.claude/plans/s18-header-contracts-and-guarded-links.md`): 2 sessions of the planned 2 (likely 3); nothing of a `.c` file reaches a header's
contract (records 0076 items 25 to 30; `61148e34f8`, `3c79f25573`), a link read under a flag is opened under that flag (record 0073 item 19; `6c152508db`). **Its full check is the joint one of the tree `67c4f6525e`, with S15's session 3, half B of "keep what was written" and M4.5e3's session 3 (its Commit 3 only): green (2026-12-27, 23:28 New York; 44,574 results, none lost).**

**What `internal/notes/s18.md` held beyond the paragraph on row 13** (the file was removed by the planning of S10 and S23, 2026-12-31: `git show 7faf9ae71b:internal/notes/s18.md`): reports, generators and tools in `internal/pending/s18/s1/` and `s2/`; not mended: question 1737 (the root variable's own `unfold`) and what question 1738 leaves; what later rows owe: `m8.md`, "From S18 session 1" and "From S18 session 2", and `m5.md` (templates over the `.c` file's own types). **If a full check is red in a program with a header of its own,** look at Part H's two readers (`IncludesFirst` in the driver, `CompletedByThisFile` in the encoder); in a program with a hand-written `fold` or `unfold` of a list, at Part U's guard (`chain_when`, `encode.cpp`).

**M5b "keep what was written"** (owner, 2026-12-26, questions 1610, 1616 and 2000 to 2010; `.claude/plans/m5b-keep-written.md`, record 0084): 2 (4), 3 used. **Half A, the EDG fork, is done (2026-12-27):** a mark on every constant written as a literal, the expressions that upstream dropped, seven bug branches for the owner to file. **Half B, session b1 (2026-12-27; in `main`):** the pin `27b2162025`, the acceptance rule, the 62 must-fail tests; closed too: 2011, 2013, 2014, 2018, 2020, 2025, 2027, 2033. **Session b2 (2026-12-28; branch `m5b-keep-written`, checked joined with the C++ library row and S15): the row is done:** the pin `9613577df0`, the operand of `sizeof` and its kin (2026), literals (2029), C4, C5; closed too: 2030, 2034 to 2039, 2143.

**Three rows of the scope table of M4, as they stood:**

| Session | Scope (the full lists: `internal/notes/<session>.md`) |
|---|---|
| **M4.6 Chars and strings** (record 0075) | **done** (2026-12-22); what it built: `internal/notes/done.md`; not built, with homes (M8, S15): its plan's §1 |
| **M4.5e1f Range call rows** (record 0081) | **done** (2026-12-29): 2 sessions of the planned 2 (likely 3); what it built: `internal/notes/done.md`; not built, with homes: `m8.md`, `m4.8.md`, "From M4.5e1f session 1" and "session 2" |
| **S14 Walks that keep their structure (magic wands)** (record 0077) | **built** (2026-12-25); what it built: `internal/notes/done.md`; not built, with homes (M8): `m8.md`, "From S14 session 1" and "session 2" |

**Rows 7 and 8 of "The order of what is left" (M4), as they stood:**

| # | Session | Needs | Estimate (likely) |
|---|---|---|---|
| 7 | **S14 Walks that keep their structure (magic wands)** | done sessions only (any time before row 9) | **built** (2026-12-25): 2 sessions of the planned 2 (likely 3); record 0077 and question 1421 (`.claude/plans/s14-kept-walks.md`); its full check, the joint one with row 8's session 1 and the CI side session (`994d35924b`): **not green**, 12 runs of its seven long tests at their own time limits, every other result green; the seven pass with limits set by record 0057 item 5 (question 1524). Accepted by the owner on 2026-12-26 (question 1525): done |
| 8 | **S15 `const` objects** | M4.6 (before row 9) | **sessions 1 to 5 of 5 (likely 6) are built** (2026-12-25 to 12-28; `.claude/plans/s15-const-objects.md`, record 0078): `const` locals, the pointer conversions, `const` scalars, function pointers, structures and arrays of static storage, `sizeof("abc")`, a string atom on a result (`strchr`'s contract), a `const` object's address as a pointer's initial value, `const` members of structures, the tutorial chapter "Constant objects". **Left: session 6** (question 1546, the owner, 2026-12-28): arrays of structures with `const` members, and `cerastes_owns(*c)` over such a structure in a loop; then the row closes |

**The sentence on the last change in the head, as it stood:**

The last change is the opening of the lane MF (2026-12-27, documents only), after the close of S15's session 2 and of M5b's pin move (2026-12-26), after the planning of MA and its rows A1 and A2; 

## Moved from `plan.md` by the planning of M4.8 (2026-12-29), word for word

Seven done rows of M4's table "The order of what is left", and row 9 and M4.8's scope sentence as they stood before M4.8 was planned again as four rows.

| # | Session | Needs | Estimate (likely) |
|---|---|---|---|
| 1 | **M4.6 Chars and strings** | done sessions only | **done** (2026-12-22): 11 sessions against the 1 (2) of its row; record 0075 (as it stood: `internal/notes/done.md`, "Moved by the planning of MA") |
| 2 | **M4.7 Function pointers** | done sessions only | **done** (2026-12-24): 8 sessions: 5 of the planned 9 (likely 11) and the 3 that the owner added; record 0076 (as it stood: `done.md`); left: `internal/notes/m8.md` and `m4.8.md`, "From M4.7 session 6" to "8" |
| 4 | **S11 The loop place of a pointer into a heap structure's member** | done sessions only | **done** (2026-12-22): 1 session; record 0065 item 19 (`.claude/plans/s11-loop-places.md`) |
| 5 | **S12 A `return` inside a loop** | done sessions only | **done** (2026-12-23): 1 session of the planned 1 |
| 6 | **S13 Deeper automatic folds** | done sessions only | **done** (2026-12-24): 1 session of the planned 1; one Fable read of its diff is owed before row 9 (`m4.8.md`) |
| 7 | **S14 Walks that keep their structure (magic wands)** | done sessions only | **done** (2026-12-25): 2 sessions of the planned 2 (likely 3); record 0077, question 1421 (`.claude/plans/s14-kept-walks.md`; as it stood: `done.md`) |
| 10 | **S16 Three older holes** (questions 727, 763 and 671) | done sessions only | **done** (2026-12-23): 2 sessions (`.claude/plans/s16-leak-receiver-lend.md`); left: `internal/notes/m8.md` and `m4.8.md`, "From S16" |
| 9 | **M4.8 C parity close-out** | rows 1, 2, 4 to 8, 10 and 11, M4.5e1f (done) | 1 (2) |

| Session | Scope |
|---|---|
| **M4.8 C parity close-out** | the VeriFast C differential set, the M4 mutation run (record 0067's check over the whole corpus), the Memory and ownership page complete, M4's acceptance, the deferred list for M8; the internal errors and false alarms of `internal/notes/m4.8.md`, to which its planning applies the consumer rule (the owner, question 499: "we are deferring too much to M4.8"); question 529 against CH2O's semantics of `<` |
## Moved from `plan.md` by the close of S15 (2026-12-30), as they stood

| 8 | **S15 `const` objects** | M4.6 (before row 9) | **sessions 1 to 5 of 5 (likely 6) are built** (2026-12-25 to 12-28; `.claude/plans/s15-const-objects.md`, record 0078; what they built: `done.md`). **Session 6 built Part E** (2026-12-29, `.claude/plans/s15-session-6-const-member-arrays.md`; questions 1546 (a), 1551, 1552, 1560): arrays of structures with `const` members; on the branch `s15`, its full check owed. **Session 7** (same plan): Part W, `cerastes_owns(*c)` over such a structure in a loop, written but not proved or audited; then the row closes. 6 used |
| **S15 `const` objects** | question 78's model, everything the row names (the owner, 1501, 1504): every `const` object held below `write` (locals, static storage, members, arrays of every element kind); then record 0040 item 2's rules go (`(int *)cp`, contracts and `owns`/`owning` across `const`); a string atom on a result (`strchr`); not: compound literals, a string table (its plan; `internal/notes/s15.md`) |

## Moved from `plan.md` by the close of M4.8 (2026-12-31), as they stood on their own branches

| # | Session | Needs | Estimate (likely) |
|---|---|---|---|
| 8 | **S15 `const` objects** | M4.6 (before row 9) | **done** (2026-12-25 to 12-30): 7 sessions of the planned 5 (likely 6); record 0078 (`.claude/plans/s15-const-objects.md`, `s15-session-6-const-member-arrays.md`); its last two sessions stand on the branch `s15`, their full check owed (handoff §1); what it built: `done.md` |
| 9 | **M4.8 C parity close-out** | session 1: done sessions only; its last session: rows 14 to 16, S15 and the C++ library row's session 3 | **planned again 2026-12-29 as four flat rows that run beside each other** (rows 9 and 14 to 16; `.claude/plans/m4-8-c-parity-close-out.md`; the owner's 2200 to 2203; `internal/notes/m4.8-triage.md`, section 12): 3 (4), its section §6, record 0088; **2 used** (2026-12-30: Parts P and N, lanes V, A and M; lane F: `internal/notes/m4.8-s2.md`); the last session joins the four branches and hosts the one full check **Closed on 2026-12-31 with 3 sessions used of 3 (likely 4).** |
| 14 | **S19 Repairs at calls** | done sessions only | 3 (4), 2 used: **done** (2026-12-30) but for the full check, owed to the join; §3; `internal/notes/s19.md`; branch `s19`; record 0086 |
| 15 | **S20 Loop values** | done sessions only | 2 (3), 2 used: **done** (2026-12-30) but for the full check, owed to the join; §4; `internal/notes/s20.md`; branch `s20`; record 0085 |
| 16 | **S21 Loop owners** | done sessions only | **closed 2026-12-31, 2 used of 2 (3)**: E4, E21, F5 and the hole of question 2314 are in, F3, F4 and E9 are M8's; its full check owed: `internal/notes/s21.md`; branch `s21`; record 0087 |

| Session | Scope |
|---|---|
| **M4.8 C parity close-out** | session 1: the order of two pointers into members of one object (question 529, the owner's 2201), the driver's note for an internal check that fails beside the user's own error (1709), the VeriFast C differential set (`internal/differential.md`), the measurement of Silicon's flags (1707), the M4 mutation run (record 0067's check over the whole corpus); the last session: the join of rows 9 and 14 to 16, the messages that name M4.8, the Memory and ownership page complete, the deferred list for M8, M4's acceptance |
| **S19 Repairs at calls** | the amounts a call lends, named, bound and capped (ten calls over one list, a structure lent whole (1528), three internal errors on right calls); internal errors of calls with quantified contracts, and `cerastes_forall` under `\|\|`, in a `?:` arm, left of `\|\|` and in a `do … while (0)` invariant (2200); a diagnostic for a by-value structure too large; the table of costs |
| **S20 Loop values** | question 318's false alarm, whole (1706 (d)): a loop's store reaches only the object and the member it can write, a call only the local it is given, and for an array of structures stored at a growing index the elements below it keep their values (2202); the crash of a function that holds only an array member of a structure |
| **S21 Loop owners** | as built: a written site on an address-taken owner (215); two internal errors of loops (a literal's pointer beside a heap call, a loop after a callee kept a share of a `const` array); the false ownership claim of 2314. M8's: questions 212 and 216, the `must_init` filler |
